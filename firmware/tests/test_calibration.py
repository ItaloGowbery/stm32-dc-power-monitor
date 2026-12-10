import csv
import io
import re
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path


SCRIPT = Path(__file__).resolve().parents[1] / 'calibration' / 'fit.py'
FIELD_NAMES = ['channel', 'stage', 'point', 'device', 'reference']


def paired_measurements(*, calibrated=False, fault=False):
    data = io.StringIO()
    out = csv.writer(data)
    out.writerow(FIELD_NAMES)
    for channel, gains, fit, check in (
        ('vin_mv', (1010, 20), (9900, 12900), (10680, 11267, 11860)),
        ('vout_mv', (1005, 0), (11400, 12000), (11500, 11700, 11900)),
        ('current_ua', (1020, -4000), (4000, 1_180_000), (250_000, 890_000, 1_370_000)),
    ):
        gain, offset = gains
        stages = {'cold': check}
        if not calibrated:
            stages['fit'] = fit
        if channel != 'vin_mv':
            stages['warm'] = check
        for stage, values in stages.items():
            for number, raw in enumerate(values):
                ref = (raw * gain + 500) // 1000 + offset
                val = ref if calibrated else raw
                if fault and channel == 'current_ua' and stage == 'warm' and number == 2:
                    ref -= 110_000
                out.writerow([channel, stage, f'{stage}-{number}', val, ref])
    return data.getvalue()


class CalibrationTests(unittest.TestCase):
    def invoke(self, *args):
        return subprocess.run([sys.executable, str(SCRIPT), *map(str, args)],
                              capture_output=True, text=True)

    def test_exports_integer_coefficients_and_validates_post_flash_session(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            pairs, header = root / 'nominal.csv', root / 'local.h'
            pairs.write_text(paired_measurements(), encoding='utf-8')
            fit = self.invoke('fit', pairs, '--board', 'unit-test', '--header', header)
            self.assertEqual(fit.returncode, 0, fit.stderr)
            contents = header.read_text()
            for expected in ('VIN_GAIN_PPM 1010000', 'VIN_OFFSET_MV 20', 'VOUT_GAIN_PPM 1005000',
                             'I_GAIN_PPM 1020000', 'I_OFFSET_UA -4000'):
                self.assertIn(expected, contents)
            self.assertEqual(fit.stdout.count(',OK'), 15)
            profile = re.search(r'EFUSE_CAL_ID "([^"]+)"', contents)[1]
            actual, log = root / 'actual.csv', root / 'serial.txt'
            actual.write_text(paired_measurements(calibrated=True), encoding='utf-8')
            log.write_text('BOOT fw=0.5.0 cal=nominal\n', encoding='ascii')
            args = ('verify', actual, '--profile', profile, '--boot-log', log)
            self.assertNotEqual(self.invoke(*args).returncode, 0)
            log.write_text(f'BOOT fw=0.5.0 cal={profile}\n', encoding='ascii')
            verified = self.invoke(*args)
            self.assertEqual(verified.returncode, 0, verified.stderr)
            actual.write_text(paired_measurements(calibrated=True, fault=True), encoding='utf-8')
            rejected = self.invoke(*args)
            self.assertEqual(rejected.returncode, 1)
            self.assertIn(',FORA', rejected.stdout)

    def test_rejects_out_of_tolerance_check_and_keeps_previous_header(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            pairs, header = root / 'bench.csv', root / 'local.h'
            args = ('fit', pairs, '--board', 'unit-test', '--header', header)
            pairs.write_text(paired_measurements(fault=True), encoding='utf-8')
            failed = self.invoke(*args)
            self.assertEqual(failed.returncode, 1)
            self.assertIn(',FORA', failed.stdout)
            self.assertFalse(header.exists())
            pairs.write_text(paired_measurements(), encoding='utf-8')
            header.write_text('existing calibration', encoding='ascii')
            self.assertEqual(self.invoke(*args).returncode, 1)
            self.assertEqual(header.read_text(), 'existing calibration')
