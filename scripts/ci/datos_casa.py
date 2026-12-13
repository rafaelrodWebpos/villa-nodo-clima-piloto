#!/usr/bin/env python3
"""Escáner de datos de la casa en lo que se sube (repositorio público; decisión del 12-dic-2026).

Revisa las líneas añadidas y los mensajes de los commits de un rango de git y falla si
encuentra:
  * una MAC real: solo pasan los marcadores AA:BB:CC:DD:EE:FF (ejemplo) y XX:XX:XX:XX:XX:XX;
  * una IPv4 privada (10/8, 172.16/12, 192.168/16) o de CGNAT (100.64/10) fuera de la red
    genérica del AP del banco (192.168.4.0/24), de 127/8 y de las direcciones de red x.x.x.0;
  * un ID de nodo (<tipo>-<6 hex>, p. ej. clima-a1b2c3) que no sea uno de los ID inventados de
    EJEMPLOS_ID: el real sale de la MAC del equipo.
El nombre de la villa, el SSID y la dirección no están aquí, porque escribirlos en el repo sería
justo la fuga: los revisa el paso de NODO_DENYLIST (secreto del repo) en ci.yml.

Solo mira lo nuevo: lo que ya está en el historial es una decisión del propietario
(testing/pendientes-propietario.md). La salida da archivo, línea y tipo, NUNCA el valor (los
registros de la CI de un repo público los lee cualquiera).

Uso:  python3 scripts/ci/datos_casa.py <base>..<head>     (dos puntos; en un PR, base = merge-base)
"""
import ipaddress
import re
import subprocess
import sys

MARCADORES_MAC = {"aa:bb:cc:dd:ee:ff"}          # XX:XX:… no es hexadecimal: nunca coincide
MAC = re.compile(r"(?<![0-9A-Fa-f:-])(?:[0-9A-Fa-f]{2}[:-]){5}[0-9A-Fa-f]{2}(?![0-9A-Fa-f:-])")
IPV4 = re.compile(r"(?<![0-9.])(?:\d{1,3}\.){3}\d{1,3}(?![0-9]|\.\d)")
TIPOS_NODO = ("clima", "agua", "seg", "seguridad", "tab", "tablero", "piscina", "sauna", "nodo")
ID_NODO = re.compile(r"(?<![A-Za-z0-9_-])(?:" + "|".join(TIPOS_NODO) + r")-([0-9a-f]{6})(?![0-9A-Za-z_])")
# ID inventados que ya usan la documentación y las pruebas. Uno nuevo se agrega aquí, y nunca
# sale de un equipo real.
EJEMPLOS_ID = {"a1b2c3", "ddeeff", "000bf0", "0a0b0c", "000000", "ffffff", "abcdef", "123456"}

PRIVADAS = [ipaddress.ip_network(n) for n in ("10.0.0.0/8", "172.16.0.0/12", "192.168.0.0/16", "100.64.0.0/10")]
PERMITIDAS = [ipaddress.ip_network(n) for n in ("192.168.4.0/24", "127.0.0.0/8")]


def _ip_de_la_casa(texto):
    try:
        ip = ipaddress.ip_address(texto)
    except ValueError:
        return False                             # 10.0.0.256 y similares no son una dirección
    if not any(ip in n for n in PRIVADAS) or any(ip in n for n in PERMITIDAS):
        return False
    return not texto.endswith(".0")              # dirección de red (p. ej. 172.16.0.0 en una regla)


def hallazgos(linea):
    """Tipos de dato de la casa en una línea: lista de 'MAC', 'IP' o 'ID de nodo'."""
    tipos = []
    if any(m.group(0).lower().replace("-", ":") not in MARCADORES_MAC for m in MAC.finditer(linea)):
        tipos.append("MAC")
    if any(_ip_de_la_casa(m.group(0)) for m in IPV4.finditer(linea)):
        tipos.append("IP")
    if any(m.group(1) not in EJEMPLOS_ID for m in ID_NODO.finditer(linea)):
        tipos.append("ID de nodo")
    return tipos


def revisar_diff(diff):
    """Recorre un `git diff -U0`/`git log -p` y devuelve [(archivo, línea, tipos)] de lo añadido."""
    salida, archivo, n = [], "?", 0
    for linea in diff.splitlines():
        if linea.startswith("+++ "):
            archivo = linea[6:] if linea.startswith("+++ b/") else linea[4:]
        elif linea.startswith("@@"):
            m = re.search(r"\+(\d+)", linea)
            n = int(m.group(1)) if m else 0
        elif linea.startswith("+"):
            t = hallazgos(linea[1:])
            if t:
                salida.append((archivo, n, t))
            n += 1
    return salida


def revisar_mensajes(mensajes):
    return [("(mensaje de commit)", i, t) for i, l in enumerate(mensajes.splitlines(), 1) if (t := hallazgos(l))]


def main(rango):
    git = lambda *a: subprocess.run(["git", *a], check=True, capture_output=True, text=True,
                                    errors="replace").stdout
    encontrados = revisar_diff(git("diff", "-U0", "--no-color", "--no-ext-diff", rango))
    encontrados += revisar_mensajes(git("log", "--format=%B", rango))
    for archivo, n, tipos in encontrados:
        print(f"::error file={archivo},line={n},title=Datos de la casa::{', '.join(tipos)} (valor oculto)")
    if encontrados:
        print(f"datos_casa: {len(encontrados)} línea(s) con datos de la casa en {rango}. Cambia las MAC "
              "por XX:XX:XX:XX:XX:XX (scripts/sin_mac.py), la IP por una de ejemplo y el ID de nodo "
              "por uno de EJEMPLOS_ID.")
        return 1
    print(f"datos_casa: sin MAC, IP privadas ni ID de nodo reales en lo añadido ({rango})")
    return 0


if __name__ == "__main__":
    if len(sys.argv) != 2 or ".." not in sys.argv[1] or "..." in sys.argv[1]:
        sys.exit("uso: datos_casa.py <base>..<head>")
    sys.exit(main(sys.argv[1]))
