import csv
import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

SCRIPT = Path(__file__).resolve().parents[1] / 'bench' / 'analyze.py'


class BenchTests(unittest.TestCase):
    def run_analysis(self, *args):
        run = subprocess.run([sys.executable, str(SCRIPT), *map(str, args)],
                             capture_output=True, encoding='utf-8')
        return run.returncode, json.loads(run.stdout)

    def scope(self, root, times_and_levels):
        path = root / 'scope.csv'
        path.write_text('t_s,i_a,load_en_v,vout_v\n' + times_and_levels, encoding='ascii')
        return path

    def uart(self, root, *, gain_ppm=1_000_000, gap=False, dropped=False):
        path = root / 'uart.txt'
        with path.open('w', encoding='ascii', newline='') as output:
            output.write('BOOT fw=0.5.1 hw=4768b8b csv=1 cal=teste\r\n')
            writer = csv.writer(output)
            writer.writerow('t_ms,kind,vin_mv,vout_mv,i_ma,p_mw,e_uwh,lim_ma,state,cause,valid,seq'.split(','))
            for i in range(6001):
                if dropped and i == 335:
                    continue
                t = i * 100
                cause = 'GAP' if gap and i == 128 else 'NONE'
                kind = 'EVENT' if cause == 'GAP' else 'SAMPLE'
                count = gain_ppm * t // 600_000
                writer.writerow((t + 1000, kind, 12000, 12000, 500, 6000, count, 1500, 'ON', cause, 3, i))
            output.write('601100,SAMPLE,12000,12000')  # The final UART record was interrupted.
        return path

    def test_cutoff_estimates_the_edge_and_bounds_it_by_scope_samples(self):
        with tempfile.TemporaryDirectory() as temp:
            path = self.scope(Path(temp),
                              '-0.001,0.4,3.3,12\n0,0.6,3.3,12\n'
                              '0.004,0.6,3.3,12\n0.005,0.3,0,10\n0.009,0,0,0\n')
            code, report = self.run_analysis('cutoff', path, '--limit-a', '0.5', '--vout-below-v', '2')
            item = report['medicoes'][0]
            self.assertEqual(code, 0)
            self.assertEqual(item['tp7_atraso_ms_estimado'], '5')
            self.assertEqual(item['tp7_atraso_ms_minimo'], '4')
            self.assertEqual(item['tp7_atraso_ms_maximo'], '6')
            self.assertEqual(item['tp2_atraso_ms_estimado'], '8.7')
            self.assertEqual(len(item['sha256']), 64)

    def test_cutoff_reports_late_unresolved_and_missing_edges(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            for end, expected in (
                ('0.011,0.6,3.3,12\n0.013,0,0,0\n', 1),
                ('0.008,0.6,3.3,12\n0.012,0,0,0\n', 2),
                ('0.014,0.6,3.3,12\n', 1),
                ('0.005,0.6,3.3,12\n', 2),
                ('0.003,0.4,3.3,12\n0.020,0.4,3.3,12\n', 2),
            ):
                path = self.scope(root, '-0.001,0.4,3.3,12\n0,0.6,3.3,12\n' + end)
                with self.subTest(expected=expected, edge=end):
                    self.assertEqual(self.run_analysis('cutoff', path, '--limit-a', '0.5')[0], expected)

    def test_energy_uses_actual_window_and_respects_five_percent_boundary(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            path = self.uart(root, gain_ppm=1_050_000)
            code, report = self.run_analysis('energy', path, '--reference-w', '6')
            self.assertEqual(code, 0)
            self.assertEqual((report['inicio_ms'], report['fim_ms']), (1000, 601000))
            self.assertEqual((report['referencia_wh'], report['medido_wh'], report['erro_pct']), ('1', '1.05', '5'))
            path = self.uart(root, gain_ppm=1_050_001)
            self.assertEqual(self.run_analysis('energy', path, '--reference-w', '6')[0], 1)

    def test_energy_flags_gap_or_dropped_serial_record(self):
        with tempfile.TemporaryDirectory() as temp:
            root = Path(temp)
            for fault in ({'gap': True}, {'dropped': True}):
                with self.subTest(fault=fault):
                    path = self.uart(root, **fault)
                    code, report = self.run_analysis('energy', path, '--reference-w', '6')
                    self.assertEqual(code, 2)
                    self.assertEqual(report['resultado'], 'inconclusivo')
                    self.assertNotIn('erro_pct', report)
