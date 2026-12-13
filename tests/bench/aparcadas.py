"""Capacidades del banco aparcadas (regla 4.11 del propietario, 13-dic-2026).

Una pieza o un cable del banco de juguete (dupont y protoboard) que falla en una señal que ya
pasó con equipo real se aparca: en testing/test-plan.yaml su capacidad queda con
`available: no` y un campo `aparcada:` con el motivo. Cada test de banco que la necesita
(`needs`) queda en xfail sin correr: no es un fallo del firmware ni un verde.

Lee el plan sin PyYAML (no está en el venv del banco), igual que conftest._plan_scalar.
"""
import pathlib
import re


def _bloque(texto: str, seccion: str) -> str:
    m = re.search(rf"^{seccion}:\n((?:[ #].*\n|\n)+)", texto, re.M)
    return m.group(1) if m else ""


def capacidades_aparcadas(texto: str) -> dict:
    """{capacidad: motivo} de las que tienen `available: no` y `aparcada:`."""
    out = {}
    for m in re.finditer(r"^  ([a-z0-9-]+):\n((?:    .*\n|\n)+)", _bloque(texto, "capabilities"), re.M):
        cuerpo = m.group(2)
        if not re.search(r"^    available: no\b", cuerpo, re.M):
            continue
        a = re.search(r"^    aparcada:\s*(>\s*\n((?:      .*\n)+)|(.+)\n)", cuerpo, re.M)
        if a:
            motivo = a.group(2) if a.group(2) is not None else a.group(3)
            out[m.group(1)] = " ".join(motivo.split()).strip("'\"")
    return out


def tests_aparcados(texto: str) -> dict:
    """{"ruta::función": (id, capacidad, motivo)} de los tests cuyo `needs` toca una aparcada."""
    caps = capacidades_aparcadas(texto)
    out = {}
    if not caps:
        return out
    for m in re.finditer(r"^  - id: (\S+)\n((?:    .*\n|\n)+)", _bloque(texto, "tests"), re.M):
        cuerpo = m.group(2)
        n = re.search(r"^    needs: \[([^\]]*)\]", cuerpo, re.M)
        i = re.search(r"^    impl: (\S+::\w+)", cuerpo, re.M)
        if not (n and i):
            continue
        for cap in (x.strip() for x in n.group(1).split(",")):
            if cap in caps:
                out[i.group(1)] = (m.group(1), cap, caps[cap])
                break
    return out


def leer(plan: pathlib.Path) -> dict:
    return tests_aparcados(plan.read_text(encoding="utf-8"))
