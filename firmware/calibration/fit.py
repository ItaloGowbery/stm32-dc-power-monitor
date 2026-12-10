"""Fit and check eFuse calibration using paired readings from the bench."""

import argparse
import csv
import hashlib
import io
import re
import sys
from dataclasses import dataclass
from fractions import Fraction
from pathlib import Path


SCALE = 1_000_000
FIELDS = ['channel', 'stage', 'point', 'device', 'reference']
CHANNELS = ('vin_mv', 'vout_mv', 'current_ua')
STAGES = ('fit', 'cold', 'warm')
BOARD_ID = re.compile(r'[A-Za-z0-9][A-Za-z0-9_-]{0,23}')


@dataclass(frozen=True)
class Pair:
    channel: str
    stage: str
    point: str
    device: int
    reference: int


@dataclass(frozen=True)
class Adjustment:
    gain: int
    offset: int = 0

    def apply(self, channel, nominal):
        value = rounded(Fraction(nominal * self.gain, SCALE)) + self.offset
        return value if channel == 'current_ua' else max(0, value)


def rounded(value):
    """Round half away from zero, matching calibration_apply() in firmware."""
    numerator, denominator = abs(value.numerator), value.denominator
    absolute = (2 * numerator + denominator) // (2 * denominator)
    return absolute if value >= 0 else -absolute


def read_pairs(capture):
    reader = csv.DictReader(io.StringIO(capture.decode('utf-8-sig')), strict=True)
    if reader.fieldnames != FIELDS:
        raise ValueError('Cabeçalho esperado: ' + ','.join(FIELDS))
    pairs = []
    seen = set()
    for row in reader:
        if None in row or any(row[key] is None for key in FIELDS):
            raise ValueError(f'Linha {reader.line_num}: preencha as cinco colunas.')
        channel, stage, point, device, reference = (row[key].strip() for key in FIELDS)
        if channel not in CHANNELS or stage not in STAGES or not point:
            raise ValueError(f'Linha {reader.line_num}: canal, etapa ou ponto inválido.')
        if (channel, point) in seen:
            raise ValueError(f'Linha {reader.line_num}: ponto repetido em {channel}.')
        seen.add((channel, point))
        device, reference = int(device), int(reference)
        if channel == 'current_ua':
            if not -4_000_000 <= device <= 4_000_000 or not 0 <= reference < 1_500_000:
                raise ValueError(f'Linha {reader.line_num}: corrente fora da faixa da ficha.')
        elif not 0 <= device <= 60_000 or not 0 < reference <= 14_000:
            raise ValueError(f'Linha {reader.line_num}: tensão fora da faixa da ficha.')
        pairs.append(Pair(channel, stage, point, device, reference))
    return pairs


def check_coverage(pairs):
    for channel in CHANNELS:
        for stage in (('cold',) if channel == 'vin_mv' else ('cold', 'warm')):
            levels = {pair.reference for pair in pairs if pair.channel == channel and pair.stage == stage}
            if len(levels) < 3:
                raise ValueError(f'{channel}: registre três referências distintas em {stage}.')


def fit(channel, points):
    if len(points) < 2:
        raise ValueError(f'{channel}: informe pelo menos dois pontos de ajuste.')
    xs = [p.device for p in points]
    ys = [p.reference for p in points]
    min_span = {'vin_mv': 2000, 'vout_mv': 100, 'current_ua': 800_000}[channel]
    if min(max(xs) - min(xs), max(ys) - min(ys)) < min_span:
        raise ValueError(f'{channel}: pontos de ajuste muito próximos; use uma faixa de {min_span} na unidade do canal.')

    xx = sum(x * x for x in xs)
    xy = sum(x * y for x, y in zip(xs, ys))
    if channel == 'vout_mv':
        gain = rounded(Fraction(SCALE * xy, xx))
        offset = 0
    else:
        count = len(points)
        sum_x, sum_y = sum(xs), sum(ys)
        slope = Fraction(count * xy - sum_x * sum_y, count * xx - sum_x * sum_x)
        gain = rounded(SCALE * slope)
        offset = rounded(Fraction(SCALE * sum_y - gain * sum_x, SCALE * count))
    limit = 50_000 if channel == 'current_ua' else 500
    if not 900_000 <= gain <= 1_100_000 or abs(offset) > limit:
        raise ValueError(f'{channel}: ganho {gain} ppm ou offset {offset} excede a faixa do perfil.')
    return Adjustment(gain, offset)


def check_points(pairs, adjustments=None):
    output = csv.writer(sys.stdout, lineterminator='\n')
    output.writerow((*FIELDS, 'avaliado', 'erro', 'resultado'))
    passed = True
    for pair in pairs:
        if pair.stage == 'fit':
            continue
        channel, device, reference = pair.channel, pair.device, pair.reference
        value = adjustments[channel].apply(channel, device) if adjustments else device
        error = value - reference
        tolerance_x100 = max(3 * reference, 1_000_000) if channel == 'current_ua' else 2 * reference
        within = abs(error) * 100 <= tolerance_x100
        output.writerow((channel, pair.stage, pair.point, device, reference,
                         value, error, 'OK' if within else 'FORA'))
        passed &= within
    return passed


def write_header(path, profile, adjustments):
    vin, vout, current = (adjustments[channel] for channel in CHANNELS)
    # Exclusive creation keeps an earlier calibrated profile intact.
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open('x', encoding='ascii', newline='\n') as header:
        header.write(
            '#ifndef EFUSE_LOCAL_CALIBRATION_H\n#define EFUSE_LOCAL_CALIBRATION_H\n\n'
            f'#define EFUSE_CAL_ID "{profile}"\n'
            f'#define EFUSE_VIN_GAIN_PPM {vin.gain}\n#define EFUSE_VIN_OFFSET_MV {vin.offset}\n'
            f'#define EFUSE_VOUT_GAIN_PPM {vout.gain}\n'
            f'#define EFUSE_I_GAIN_PPM {current.gain}\n#define EFUSE_I_OFFSET_UA {current.offset}\n'
            '\n#endif\n'
        )


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='action', required=True)
    calibration = commands.add_parser('fit', help='calcular e exportar os coeficientes')
    calibration.add_argument('pairs', type=Path)
    calibration.add_argument('--board', required=True)
    calibration.add_argument('--header', type=Path, required=True)
    verify = commands.add_parser('verify', help='avaliar as leituras do firmware já calibrado')
    verify.add_argument('pairs', type=Path)
    verify.add_argument('--profile', required=True)
    verify.add_argument('--boot-log', type=Path, required=True)
    args = parser.parse_args()

    try:
        capture = args.pairs.read_bytes()
        pairs = read_pairs(capture)
        check_coverage(pairs)
        if args.action == 'verify':
            if any(p.stage == 'fit' for p in pairs):
                raise ValueError('Use somente pontos cold e warm no arquivo da verificação pós-gravação.')
            if not re.fullmatch(r'[A-Za-z0-9][A-Za-z0-9_-]{0,23}-[0-9a-f]{12}', args.profile):
                raise ValueError('Informe o identificador gerado durante o ajuste.')
            boot = [line for line in args.boot_log.read_text(encoding='utf-8-sig').splitlines()
                    if line.startswith('BOOT ')]
            if len(boot) != 1 or f'cal={args.profile}' not in boot[0].split():
                raise ValueError('Use o log da sessão com um único boot e o perfil de calibração informado.')
            return 0 if check_points(pairs) else 1

        if not BOARD_ID.fullmatch(args.board):
            raise ValueError('Use de 1 a 24 caracteres ASCII alfanuméricos, hífen ou sublinhado no ID da placa.')
        adjustments = {channel: fit(channel, [p for p in pairs if p.channel == channel and p.stage == 'fit'])
                       for channel in CHANNELS}
        if not check_points(pairs, adjustments):
            raise ValueError('Pontos de conferência fora da tolerância. O perfil não foi escrito.')
        digest = hashlib.sha256(capture).hexdigest()[:12]
        profile = f'{args.board}-{digest}'
        write_header(args.header, profile, adjustments)
        print(f'Perfil {profile} exportado em {args.header}.', file=sys.stderr)
        return 0
    except (ValueError, OSError, csv.Error) as error:
        print(f'Calibração: {error}', file=sys.stderr)
        return 1


if __name__ == '__main__':
    raise SystemExit(main())
