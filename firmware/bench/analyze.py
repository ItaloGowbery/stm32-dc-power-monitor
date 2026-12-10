"""Analyze the eFuse bench captures for energy and command cutoff time."""

import argparse
import csv
import hashlib
import json
import sys
from dataclasses import dataclass
from decimal import Decimal, InvalidOperation
from itertools import chain, pairwise
from pathlib import Path


SCOPE_FIELDS = ('t_s', 'i_a', 'load_en_v', 'vout_v')
UART_FIELDS = ('t_ms', 'kind', 'vin_mv', 'vout_mv', 'i_ma', 'p_mw',
               'e_uwh', 'lim_ma', 'state', 'cause', 'valid', 'seq')
ENERGY_DURATION_MS = 600_000
ENERGY_TOLERANCE = Decimal('5')
CUTOFF_TARGET_MS = Decimal('10')
SEQ_MASK = (1 << 32) - 1
PASS, FAIL, INCONCLUSIVE = 'dentro_da_meta', 'fora_da_meta', 'inconclusivo'


def finite(value):
    try:
        number = Decimal(value)
    except (InvalidOperation, TypeError) as error:
        raise ValueError(f'Valor numérico inválido: {value!r}.') from error
    if not number.is_finite():
        raise ValueError(f'Valor numérico não finito: {value!r}.')
    return number


def number(value):
    return format(value, '.9f').rstrip('0').rstrip('.') or '0'


def file_evidence(path):
    with path.open('rb') as source:
        return {'arquivo': path.name, 'sha256': hashlib.file_digest(source, 'sha256').hexdigest()}


@dataclass(frozen=True)
class ScopeSample:
    t_s: Decimal
    current: Decimal
    enable: Decimal
    output: Decimal


@dataclass(frozen=True)
class Edge:
    before: Decimal
    after: Decimal
    estimate: Decimal


def scope_samples(source):
    reader = csv.DictReader(source, strict=True)
    headers = reader.fieldnames or []
    if len(headers) != len(set(headers)) or any(field not in headers for field in SCOPE_FIELDS):
        raise ValueError('Cabeçalho esperado no osciloscópio: ' + ','.join(SCOPE_FIELDS))
    for row in reader:
        if None in row:
            raise ValueError(f'Linha {reader.line_num}: colunas além do cabeçalho.')
        yield ScopeSample(*(finite(row[name]) for name in SCOPE_FIELDS))


def crossing(left, right, a, b, threshold):
    estimate = left.t_s + (threshold - a) * (right.t_s - left.t_s) / (b - a)
    return Edge(left.t_s, right.t_s, estimate)


def cutoff(path, limit, enable_threshold, output_threshold):
    report = file_evidence(path)
    report.update(limite_a=number(limit), referencia_tp7_v=number(enable_threshold), meta_ms=10)
    current_edge = enable_edge = output_edge = None
    current_return = None
    with path.open(encoding='utf-8-sig', newline='') as source:
        samples = scope_samples(source)
        first = next(samples, None)
        if first is None:
            return dict(report, resultado=INCONCLUSIVE, motivo='Captura sem amostras.')
        if abs(first.current) >= limit or first.enable <= enable_threshold:
            return dict(report, resultado=INCONCLUSIVE,
                        motivo='Inclua corrente abaixo do limite e TP7 em nível alto antes do degrau.')
        last = first
        for left, right in pairwise(chain((first,), samples)):
            if right.t_s <= left.t_s:
                raise ValueError('Os tempos da captura devem estar em ordem estritamente crescente.')
            if current_edge is None and abs(left.current) < limit <= abs(right.current):
                direction = Decimal(1) if right.current > 0 else Decimal(-1)
                current_edge = crossing(left, right, direction * left.current, direction * right.current, limit)
            if current_edge is not None and current_return is None and abs(left.current) >= limit > abs(right.current):
                current_return = (left.t_s, right.t_s)
            if enable_edge is None and left.enable > enable_threshold >= right.enable:
                enable_edge = crossing(left, right, left.enable, right.enable, enable_threshold)
            if (output_threshold is not None and current_edge is not None and output_edge is None
                    and left.output > output_threshold >= right.output):
                output_edge = crossing(left, right, left.output, right.output, output_threshold)
            last = right

    if current_edge is None:
        return dict(report, resultado=INCONCLUSIVE, motivo='A captura não contém o cruzamento do limite de corrente.')
    report['t_cruzamento_corrente_s'] = number(current_edge.estimate)
    if output_edge is not None:
        report['tp2_v_referencia'] = number(output_threshold)
        report['tp2_atraso_ms_estimado'] = number((output_edge.estimate - current_edge.estimate) * 1000)
    returned_before_cutoff = current_return is not None and (
        enable_edge is None or current_return[1] <= enable_edge.before
    )
    if returned_before_cutoff:
        held_ms = (current_return[0] - current_edge.after) * 1000
        result = FAIL if held_ms > CUTOFF_TARGET_MS else INCONCLUSIVE
        return dict(report, resultado=result, motivo='A corrente voltou abaixo do limite com TP7 ainda alto.',
                    tempo_minimo_sem_corte_ms=number(held_ms))
    if enable_edge is None:
        lower_ms = (last.t_s - current_edge.after) * 1000
        result = FAIL if lower_ms > CUTOFF_TARGET_MS else INCONCLUSIVE
        return dict(report, resultado=result, motivo='TP7 permaneceu alto até o fim da captura.',
                    tempo_minimo_sem_corte_ms=number(lower_ms))
    if enable_edge.before < current_edge.after:
        return dict(report, resultado=INCONCLUSIVE,
                    motivo='A resolução da captura ou a ordem das bordas não confirma o corte após o degrau.')

    estimate_ms = (enable_edge.estimate - current_edge.estimate) * 1000
    lower_ms = (enable_edge.before - current_edge.after) * 1000
    upper_ms = (enable_edge.after - current_edge.before) * 1000
    result = PASS if upper_ms <= CUTOFF_TARGET_MS else FAIL if lower_ms > CUTOFF_TARGET_MS else INCONCLUSIVE
    return dict(report, resultado=result, tp7_atraso_ms_estimado=number(estimate_ms),
                tp7_atraso_ms_minimo=number(lower_ms), tp7_atraso_ms_maximo=number(upper_ms))


@dataclass(frozen=True)
class UartRecord:
    time_ms: int
    sequence: int
    energy_uwh: int
    kind: str
    state: str
    valid: str
    cause: str


def read_uart(path):
    with path.open(encoding='utf-8-sig', newline='') as source:
        lines = source.readlines()
    if lines and not lines[-1].endswith('\n'):
        lines.pop()  # The capture may stop in the middle of the last frame.
    if not lines or not lines[0].startswith('BOOT '):
        raise ValueError('Inicie a captura na linha BOOT de uma sessão.')
    boot = dict(token.split('=', 1) for token in lines[0].split()[1:] if '=' in token)
    if boot.get('csv') != '1' or any(not boot.get(key) for key in ('fw', 'hw', 'cal')):
        raise ValueError('A linha BOOT deve identificar firmware, PCB, perfil de calibração e CSV v1.')
    reader = csv.DictReader(lines[1:], strict=True)
    if tuple(reader.fieldnames or ()) != UART_FIELDS:
        raise ValueError('O cabeçalho CSV da sessão está ausente ou difere do protocolo v1.')
    records = []
    for row in reader:
        if None in row or any(value is None for value in row.values()):
            raise ValueError('Sessão incompleta ou novo BOOT na captura. Use um arquivo para cada sessão.')
        record = UartRecord(int(row['t_ms']), int(row['seq']), int(row['e_uwh']),
                            row['kind'], row['state'], row['valid'], row['cause'])
        if (record.time_ms < 0 or not 0 <= record.sequence <= SEQ_MASK or record.energy_uwh < 0
                or record.kind not in ('SAMPLE', 'EVENT')):
            raise ValueError('Campos de tempo, sequência, energia ou tipo inválidos.')
        if records and records[-1].time_ms > record.time_ms:
            raise ValueError('A UART contém registros fora de ordem ou mais de uma sessão.')
        records.append(record)
    return boot, records


def energy(path, reference_w, from_ms):
    report = file_evidence(path)
    boot, records = read_uart(path)
    report.update(firmware=boot['fw'], pcb=boot['hw'], calibracao=boot['cal'],
                  referencia_w=number(reference_w), tolerancia_pct=5)
    start_index = next((i for i, row in enumerate(records) if row.time_ms >= from_ms
                        and row.kind == 'SAMPLE' and row.state == 'ON' and row.valid == '3'), None)
    if start_index is None:
        return dict(report, resultado=INCONCLUSIVE, motivo='Falta uma amostra válida em ON após o início informado.')
    first = records[start_index]
    stop_index = next((i for i, row in enumerate(records) if row.kind == 'SAMPLE'
                       and row.time_ms >= first.time_ms + ENERGY_DURATION_MS), None)
    if stop_index is None:
        return dict(report, resultado=INCONCLUSIVE, motivo='A janela analisada requer pelo menos 600 segundos.')
    window = records[start_index:stop_index + 1]
    last = window[-1]
    elapsed = last.time_ms - first.time_ms
    report.update(inicio_ms=first.time_ms, fim_ms=last.time_ms, duracao_s=number(Decimal(elapsed) / 1000))
    if any(row.state != 'ON' or row.valid != '3' or row.cause in ('GAP', 'ENERGY_MAX') for row in window):
        return dict(report, resultado=INCONCLUSIVE, motivo='A janela contém desarme, medição inválida ou lacuna de energia.')
    if any(((a.sequence + 1) & SEQ_MASK) != b.sequence or a.energy_uwh > b.energy_uwh
           for a, b in pairwise(window)):
        return dict(report, resultado=INCONCLUSIVE, motivo='A janela contém perda de registros ou recuo da energia acumulada.')

    reference_wh = reference_w * elapsed / 3_600_000
    measured_wh = Decimal(last.energy_uwh - first.energy_uwh) / 1_000_000
    error_pct = (measured_wh - reference_wh) * 100 / reference_wh
    reference_product = reference_w * elapsed
    measured_product = Decimal(last.energy_uwh - first.energy_uwh) * Decimal('3.6')
    result = PASS if abs(measured_product - reference_product) * 100 <= reference_product * ENERGY_TOLERANCE else FAIL
    return dict(report, resultado=result, referencia_wh=number(reference_wh),
                medido_wh=number(measured_wh), erro_pct=number(error_pct))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    scope = commands.add_parser('cutoff', help='medir o tempo de queda de TP7')
    scope.add_argument('captures', nargs='+', type=Path)
    scope.add_argument('--limit-a', required=True, choices=('0.5', '1.5'))
    scope.add_argument('--load-en-v', default='1.65')
    scope.add_argument('--vout-below-v')
    uart = commands.add_parser('energy', help='comparar a energia da UART com a referência')
    uart.add_argument('capture', type=Path)
    uart.add_argument('--reference-w', required=True)
    uart.add_argument('--from-ms', type=int, default=0)
    args = parser.parse_args()
    try:
        if args.command == 'cutoff':
            level = finite(args.load_en_v)
            output = None if args.vout_below_v is None else finite(args.vout_below_v)
            if level <= 0 or (output is not None and output <= 0):
                raise ValueError('Use referências de tensão positivas.')
            reports = [cutoff(path, Decimal(args.limit_a), level, output) for path in args.captures]
            report = {'ensaio': 'T05_tempo_comando', 'medicoes': reports}
        else:
            reference_w = finite(args.reference_w)
            if reference_w <= 0 or args.from_ms < 0:
                raise ValueError('A potência de referência deve ser positiva e o início deve ser maior ou igual a zero.')
            reports = [energy(args.capture, reference_w, args.from_ms)]
            report = {'ensaio': 'T04_energia', **reports[0]}
        print(json.dumps(report, indent=2))
        results = {item['resultado'] for item in reports}
        return 1 if FAIL in results else 2 if INCONCLUSIVE in results else 0
    except (OSError, ValueError, csv.Error, InvalidOperation) as error:
        print(f'Análise: {error}', file=sys.stderr)
        return 2


if __name__ == '__main__':
    raise SystemExit(main())
