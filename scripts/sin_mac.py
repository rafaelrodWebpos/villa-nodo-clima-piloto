#!/usr/bin/env python3
"""Ninguna MAC real va al repo (regla del propietario, 2026-12-07).

sin_mac(texto) cambia toda MAC (con «:» o «-») por XX:XX:XX:XX:XX:XX; solo se deja el
marcador de ejemplo AA:BB:CC:DD:EE:FF. Como programa, limpia en su sitio los archivos de
texto de las rutas dadas (archivos o carpetas, p. ej. test-results/):

    python3 scripts/sin_mac.py test-results
"""
import pathlib
import re
import sys

MARCA = "XX:XX:XX:XX:XX:XX"
EJEMPLO = "aa:bb:cc:dd:ee:ff"
MAC = re.compile(r"(?<![0-9A-Fa-f:-])(?:[0-9A-Fa-f]{2}[:-]){5}[0-9A-Fa-f]{2}(?![0-9A-Fa-f:-])")


def sin_mac(texto):
    return MAC.sub(lambda m: m.group(0) if m.group(0).lower().replace("-", ":") == EJEMPLO else MARCA, texto)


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
