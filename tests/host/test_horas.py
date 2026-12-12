"""§1.6 (2026-12-12): la evidencia y los sellos del banco van en hora de la casa con su desfase,
sin depender de la zona de la máquina. La CI lo corre con TZ=UTC y con TZ=America/Santo_Domingo.
Corre con `python3 tests/host/test_horas.py`."""
import os
import pathlib
import re
import subprocess
import sys
import unittest

RAIZ = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(RAIZ / "tests" / "bench"))
import horas  # noqa: E402

T = 1765584903.123   # 2025-12-13T00:15:03.123Z: ya es otro día en UTC, sigue el 12 en la casa


class Horas(unittest.TestCase):
    def setUp(self):
        os.environ.pop("ZONA_HORA", None)

    def test_hora_con_desfase_de_la_casa(self):
        self.assertEqual(horas.hora(T), "20:15:03.123-04:00")

    def test_sello_con_desfase_y_dia_de_la_casa(self):
        self.assertEqual(horas.sello(T), "20251212T201503-0400")

    def test_nunca_utc_ni_z(self):
        self.assertNotIn("Z", horas.hora(T) + horas.sello(T))
        self.assertNotIn("+00", horas.hora(T) + horas.sello(T))

    def test_la_zona_sale_de_la_configuracion(self):
        os.environ["ZONA_HORA"] = "Europe/Madrid"
        self.assertEqual(horas.hora(T), "01:15:03.123+01:00")

    def test_zona_invalida_falla_en_voz_alta(self):
        os.environ["ZONA_HORA"] = "Marte/Olympus"
        with self.assertRaises(Exception):
            horas.hora(T)

    def test_sin_resta_a_mano(self):
        for f in ("tests/bench/horas.py", "tests/bench/benchlib.py", "tests/bench/conftest.py",
                  "scripts/regresion/cadena.sh"):
            s = (RAIZ / f).read_text(encoding="utf-8")
            self.assertNotRegex(s, r"(-|−)\s*4\s*\*\s*3600|timedelta\(hours=-?4\)|date -u|gmtime|hora_utc", f)

    def test_cadena_usa_la_zona(self):
        s = (RAIZ / "scripts/regresion/cadena.sh").read_text(encoding="utf-8")
        self.assertEqual(len(re.findall(r"TZ=\$ZONA_HORA date", s)), 3)
        r = subprocess.run(["bash", "-c", "TZ=America/Santo_Domingo date -d @1765584903 +%Y%m%dT%H%M%S%z"],
                           capture_output=True, text=True, check=True)
        self.assertEqual(r.stdout.strip(), "20251212T201503-0400")


if __name__ == "__main__":
    unittest.main()
