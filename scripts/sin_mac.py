#!/usr/bin/env python3
"""Ninguna MAC real va al repo (regla del propietario, 2026-12-07), ni el ID de nodo que sale
de ella (2026-12-12: lo bloquea scripts/ci/datos_casa.py).

sin_mac(texto) cambia toda MAC (con «:» o «-») por XX:XX:XX:XX:XX:XX; solo se deja el
marcador de ejemplo AA:BB:CC:DD:EE:FF. También cambia todo ID de nodo (<tipo>-<6 hex>, p. ej.
clima-a1b2c3, o clima_a1b2c3 en un entity_id de HA) que no sea uno de los inventados de
EJEMPLOS_ID por <tipo>-xxxxxx (o <tipo>_xxxxxx). Como programa, limpia en su sitio los archivos de
texto de las rutas dadas (archivos o carpetas, p. ej. test-results/):

    python3 scripts/sin_mac.py test-results
"""
import pathlib
import re
import sys

MARCA = "XX:XX:XX:XX:XX:XX"
EJEMPLO = "aa:bb:cc:dd:ee:ff"
MAC = re.compile(r"(?<![0-9A-Fa-f:-])(?:[0-9A-Fa-f]{2}[:-]){5}[0-9A-Fa-f]{2}(?![0-9A-Fa-f:-])")
# ID de nodo: el mismo patrón y los mismos ejemplos que usa el escáner de la CI.
TIPOS_NODO = ("clima", "agua", "seg", "seguridad", "tab", "tablero", "piscina", "sauna", "nodo")
# Con «-» (ID, tópicos, unique_id) o con «_» (entity_id de HA: sensor.clima_<id>_temperatura;
# AGUA lo vio escaparse en su #95, 13-dic). Grupos: 1 tipo, 2 separador, 3 los 6 hex.
ID_NODO = re.compile(r"(?<![A-Za-z0-9_-])(" + "|".join(TIPOS_NODO) + r")([-_])([0-9a-f]{6})(?![0-9A-Za-z])")
# ID inventados que ya usan la documentación y las pruebas. Uno nuevo se agrega aquí, y nunca
# sale de un equipo real.
EJEMPLOS_ID = {"a1b2c3", "ddeeff", "000bf0", "0a0b0c", "000000", "ffffff", "abcdef", "123456"}


def sin_mac(texto):
    texto = MAC.sub(lambda m: m.group(0) if m.group(0).lower().replace("-", ":") == EJEMPLO else MARCA, texto)
    return ID_NODO.sub(lambda m: m.group(0) if m.group(3) in EJEMPLOS_ID else m.group(1) + m.group(2) + "xxxxxx",
                       texto)


def limpiar(rutas):
    """Devuelve cuántos archivos cambió. Los binarios (no UTF-8) no se tocan."""
    cambiados = 0
    for r in map(pathlib.Path, rutas):
        for f in ([r] if r.is_file() else sorted(p for p in r.rglob("*") if p.is_file())):
            try:
                t = f.read_text(encoding="utf-8")
            except (UnicodeDecodeError, OSError):
                continue
            n = sin_mac(t)
            if n != t:
                f.write_text(n, encoding="utf-8")
                cambiados += 1
    return cambiados


if __name__ == "__main__":
    print(f"sin_mac: {limpiar(sys.argv[1:] or ['test-results'])} archivo(s) limpiados")
