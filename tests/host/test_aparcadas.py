"""Nivel host de tests/bench/aparcadas.py (regla 4.11, 13-dic-2026): solo una capacidad con
`available: no` Y `aparcada:` pone en xfail a los tests de banco que la necesitan; una
capacidad en «no» sin aparcar (p. ej. bench-power-cycle) no toca nada. Corre con
`python3 tests/host/test_aparcadas.py`."""
import pathlib
import sys
import unittest

RAIZ = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(RAIZ / "tests" / "bench"))
import aparcadas  # noqa: E402

PLAN = """project: x
capabilities:
  cable-a:
    what: algo
    available: no
    aparcada: >
      dupont suelto
      (F-001)
    reason: >
      motivo largo
  corte:
    what: otra
    available: no
    reason: el banco no lo hace
  sano:
    what: bien
    available: yes
    aparcada: no debería contar
  linea:
    available: no
    aparcada: 'en una línea'
tests:
  - id: T-1
    needs: [bench-driver, cable-a]
    impl: tests/bench/test_a.py::test_uno   # comentario
  - id: T-2
    needs: [corte]
    impl: tests/bench/test_a.py::test_dos
  - id: T-3
    needs: [sano, linea]
    impl: tests/bench/test_b.py::test_tres
  - id: T-4
    needs: [cable-a]
    impl: null
"""


class Aparcadas(unittest.TestCase):
    def test_solo_aparcadas_con_available_no(self):
        self.assertEqual(aparcadas.capacidades_aparcadas(PLAN),
                         {"cable-a": "dupont suelto (F-001)", "linea": "en una línea"})

    def test_tests_afectados(self):
        r = aparcadas.tests_aparcados(PLAN)
        self.assertEqual(set(r), {"tests/bench/test_a.py::test_uno", "tests/bench/test_b.py::test_tres"})
        self.assertEqual(r["tests/bench/test_a.py::test_uno"][:2], ("T-1", "cable-a"))

    def test_plan_real_sht41_desaparcado(self):
        # F-007 resuelto (13-dic): era un pin equivocado, no el banco (P-009). Ningún test del
        # SHT41 va a xfail; el mecanismo sigue probado con el PLAN de arriba.
        r = aparcadas.leer(RAIZ / "testing" / "test-plan.yaml")
        self.assertNotIn("tests/bench/test_bench_plus.py::test_jrn_01_6_sntp_and_measures", r)
        self.assertNotIn("tests/bench/test_hw.py::test_tc_hw_05_i2c_scan", r)
        self.assertFalse(any(cap == "sht41-wiring" for _, cap, _ in r.values()))

    def test_sin_aparcadas_nada(self):
        self.assertEqual(aparcadas.tests_aparcados(PLAN.replace("aparcada", "nota")), {})


if __name__ == "__main__":
    unittest.main()
