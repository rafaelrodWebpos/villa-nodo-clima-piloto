"""Nivel host de tests/bench/sonda_i2c.py (P-009, 13-dic-2026): con ACK en muchas direcciones la
sonda dice «pin al aire o cable en otro pin»; con solo 0x44, nada. Corre con
`python3 tests/host/test_sonda_i2c.py`."""
import pathlib
import sys
import unittest

RAIZ = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(RAIZ / "tests" / "bench"))
from sonda_i2c import diagnostico_acks  # noqa: E402


class Diagnostico(unittest.TestCase):
    def test_solo_sht41_sin_aviso(self):
        self.assertEqual(diagnostico_acks(["0x44"]), "")

    def test_33_direcciones_pin_al_aire(self):
        acks = [hex(a) for a in range(0x08, 0x78, 3)][:33]
        self.assertIn("pin al aire o cable en otro pin", diagnostico_acks(acks))

    def test_tope_es_amplio(self):
        # dos o tres ACK no disparan el aviso (un segundo dispositivo real es posible)
        self.assertEqual(diagnostico_acks(["0x44", "0x45", "0x46"]), "")
        self.assertIn("pin al aire", diagnostico_acks(["0x44", "0x45", "0x46", "0x47"]))

    def test_ninguno_pide_foto(self):
        self.assertIn("foto del reverso", diagnostico_acks([]))


if __name__ == "__main__":
    unittest.main()
