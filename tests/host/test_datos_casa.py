"""Escáner de datos de la casa (scripts/ci/datos_casa.py; decisión del 12-dic-2026).
Los valores «reales» se arman al correr la prueba: escritos tal cual, el pre-push y el propio
escáner bloquearían este archivo. Corre con `python3 tests/host/test_datos_casa.py`."""
import os
import pathlib
import subprocess
import sys
import tempfile
import unittest

RAIZ = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(RAIZ / "scripts" / "ci"))
import datos_casa as dc  # noqa: E402
import sin_mac  # noqa: E402  (scripts/, ya en sys.path por datos_casa)

MAC_REAL = ":".join(["3c", "84", "27", "1a", "2b", "4d"])
IP_CASA = ".".join(["192", "168", "68", "77"])
IP_CGNAT = ".".join(["100", "101", "2", "3"])
IP_10 = ".".join(["10", "1", "2", "3"])
IP_172 = ".".join(["172", "20", "1", "9"])
ID_REAL = "clima-" + "9e" + "7f" + "13"


class Linea(unittest.TestCase):
    def test_mac_real_falla_con_dos_puntos_y_guiones_y_mayusculas(self):
        for v in (MAC_REAL, MAC_REAL.replace(":", "-"), MAC_REAL.upper()):
            self.assertEqual(dc.hallazgos(f"mac={v}"), ["MAC"], v)

    def test_marcadores_de_mac_pasan(self):
        self.assertEqual(dc.hallazgos("AA:BB:CC:DD:EE:FF y aa-bb-cc-dd-ee-ff y XX:XX:XX:XX:XX:XX"), [])

    def test_ip_privada_y_cgnat_fallan(self):
        for v in (IP_CASA, IP_CGNAT, IP_10, IP_172):
            self.assertEqual(dc.hallazgos(f"http://{v}:8080/api"), ["IP"], v)

    def test_ip_del_ap_del_banco_local_red_y_publica_pasan(self):
        for v in ("192.168.4.1", "192.168.4.250", "127.0.0.1", "172.16.0.0", "10.0.0.0", "8.8.8.8",
                  "10.0.0.256", "1.2.3.4.5"):
            self.assertEqual(dc.hallazgos(f"x {v} y"), [], v)

    def test_version_no_es_ip(self):
        self.assertEqual(dc.hallazgos("esp-idf v6.0.3 y 10.1.2.3.4"), [])

    def test_id_de_nodo_real_falla_en_cada_tipo(self):
        for tipo in ("clima", "agua", "seg", "tablero", "piscina", "sauna"):
            v = ID_REAL.replace("clima", tipo)
            self.assertEqual(dc.hallazgos(f"villa/{v}/estado"), ["ID de nodo"], v)

    def test_unique_id_de_ha_con_guion_bajo_falla(self):
        # el unique_id de las entidades de HA es <id>_<medida> (visto en test-results el 12-dic)
        self.assertEqual(dc.hallazgos(f'"unique_id":"{ID_REAL}_temperatura"'), ["ID de nodo"])

    def test_entity_id_de_ha_con_guion_bajo_falla(self):
        # HA cambia «-» por «_» en el entity_id (AGUA #95, 13-dic)
        v = ID_REAL.replace("-", "_")
        for linea in (f"sensor.{v}_temperatura", f"{v}", f"binary_sensor.{v.replace('clima', 'agua')}_fuga"):
            self.assertEqual(dc.hallazgos(linea), ["ID de nodo"], linea)

    def test_entity_id_de_ejemplo_y_palabras_con_guion_bajo_pasan(self):
        for linea in ("sensor.clima_a1b2c3_temperatura", "clima_zona1", "sensor.clima_sala_humedad",
                      "mi_clima_9e7f13", "clima_9e7f13a"):
            self.assertEqual(dc.hallazgos(linea), [], linea)

    def test_id_de_ejemplo_pasa(self):
        self.assertEqual(dc.hallazgos("villa/clima-a1b2c3/estado tab-0a0b0c clima-ddeeff"), [])

    def test_palabras_parecidas_no_son_id(self):
        # 7 hex (un SHA corto), mayúsculas, sin tipo conocido o pegado a más letras: no es un ID
        for v in ("clima-9e7f13a", "CLIMA-9E7F13", "build-9e7f13", "preclima-9e7f13"):
            self.assertEqual(dc.hallazgos(v), [], v)

    def test_varios_tipos_en_una_linea(self):
        self.assertEqual(dc.hallazgos(f"{ID_REAL} en {IP_CASA} con {MAC_REAL}"), ["MAC", "IP", "ID de nodo"])


class Diff(unittest.TestCase):
    def test_solo_cuenta_lo_anadido_con_su_linea(self):
        diff = "\n".join([
            "+++ b/test-results/x.md", "@@ -1,0 +10,2 @@", "+todo bien", f"+nodo {ID_REAL}",
            "--- a/viejo.md", "+++ b/viejo.md", "@@ -3 +3 @@", f"-borrada {MAC_REAL}", "+limpia XX:XX:XX:XX:XX:XX",
        ])
        self.assertEqual(dc.revisar_diff(diff), [("test-results/x.md", 11, ["ID de nodo"])])

    def test_mensaje_de_commit(self):
        self.assertEqual(dc.revisar_mensajes(f"Arreglo\n\nprobado en {IP_CASA}"), [("(mensaje de commit)", 3, ["IP"])])


class Redactor(unittest.TestCase):
    """El barrido de la evidencia (scripts/sin_mac.py) deja lo que el escáner acepta."""

    def test_id_real_sale_tapado_y_el_ejemplo_queda(self):
        t = sin_mac.sin_mac(f"boot: {ID_REAL} y villa/{ID_REAL.replace('clima', 'tab')}/x y clima-a1b2c3")
        self.assertEqual(t, "boot: clima-xxxxxx y villa/tab-xxxxxx/x y clima-a1b2c3")
        self.assertEqual(dc.hallazgos(t), [])

    def test_mac_y_id_juntos(self):
        t = sin_mac.sin_mac(f"{MAC_REAL} {ID_REAL}")
        self.assertEqual(t, "XX:XX:XX:XX:XX:XX clima-xxxxxx")
        self.assertEqual(dc.hallazgos(t), [])

    def test_unique_id_de_ha_sale_tapado(self):
        self.assertEqual(sin_mac.sin_mac(f"{ID_REAL}_humedad"), "clima-xxxxxx_humedad")

    def test_entity_id_de_ha_sale_tapado_con_su_guion_bajo(self):
        v = ID_REAL.replace("-", "_")
        t = sin_mac.sin_mac(f"sensor.{v}_temperatura")
        self.assertEqual(t, "sensor.clima_xxxxxx_temperatura")
        self.assertEqual(dc.hallazgos(t), [])

    def test_sha_corto_no_se_toca(self):
        self.assertEqual(sin_mac.sin_mac("clima-9e7f13a build-9e7f13"), "clima-9e7f13a build-9e7f13")


class Programa(unittest.TestCase):
    """De punta a punta en un repo temporal: rojo con un dato, verde sin él, y nunca imprime el valor."""

    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.d = self.tmp.name
        self.git("init", "-q", "-b", "main")
        self.commit("LEEME.md", "hola\n", "inicio")

    def tearDown(self):
        self.tmp.cleanup()

    def git(self, *a):
        env = dict(os.environ, GIT_AUTHOR_NAME="t", GIT_AUTHOR_EMAIL="t@t", GIT_COMMITTER_NAME="t",
                   GIT_COMMITTER_EMAIL="t@t")
        return subprocess.run(["git", "-c", "core.hooksPath=/dev/null", *a], cwd=self.d, env=env,
                              check=True, capture_output=True, text=True).stdout.strip()

    def commit(self, nombre, texto, msg):
        pathlib.Path(self.d, nombre).write_text(texto)
        self.git("add", nombre)
        self.git("commit", "-q", "-m", msg)
        return self.git("rev-parse", "HEAD")

    def correr(self, rango):
        return subprocess.run([sys.executable, str(RAIZ / "scripts" / "ci" / "datos_casa.py"), rango],
                              cwd=self.d, capture_output=True, text=True)

    def test_rojo_con_dato_y_sin_mostrar_el_valor(self):
        base = self.git("rev-parse", "HEAD")
        self.commit("ev.md", f"broker {IP_CASA}\nnodo {ID_REAL}\n", "evidencia")
        r = self.correr(f"{base}..HEAD")
        self.assertEqual(r.returncode, 1, r.stdout + r.stderr)
        self.assertIn("file=ev.md,line=1", r.stdout)
        self.assertIn("file=ev.md,line=2", r.stdout)
        for v in (IP_CASA, ID_REAL, "9e7f13"):
            self.assertNotIn(v, r.stdout + r.stderr)

    def test_verde_sin_dato(self):
        base = self.git("rev-parse", "HEAD")
        self.commit("ev.md", "broker 192.168.4.1\nnodo clima-a1b2c3\n", "evidencia limpia")
        r = self.correr(f"{base}..HEAD")
        self.assertEqual(r.returncode, 0, r.stdout + r.stderr)

    def test_quitar_un_dato_viejo_no_falla(self):
        sucio = self.commit("ev.md", f"nodo {ID_REAL}\n", "viejo")
        self.commit("ev.md", "nodo clima-xxxxxx\n", "redactado")
        self.assertEqual(self.correr(f"{sucio}..HEAD").returncode, 0)

    def test_rango_con_tres_puntos_se_rechaza(self):
        self.assertNotEqual(self.correr("main...HEAD").returncode, 0)


if __name__ == "__main__":
    unittest.main()
