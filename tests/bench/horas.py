"""Horas de la evidencia y de los sellos en la zona horaria de la casa (reglas §1.6, 2026-12-12).

Lo que lee una persona va en hora local con su desfase («19:15:03.123-04:00»), nunca en UTC ni
sin zona; los nombres de carpeta llevan el desfase («20261212T191503-0400»). Nunca se suma ni
resta a mano: se usa la zona (ZONA_HORA, por defecto America/Santo_Domingo). El resultado no
depende de la zona de la máquina que corre la prueba (laptop, contenedor o Pi)."""
import datetime
import os
from zoneinfo import ZoneInfo

ZONA_POR_DEFECTO = "America/Santo_Domingo"


def zona() -> ZoneInfo:
    return ZoneInfo(os.environ.get("ZONA_HORA") or ZONA_POR_DEFECTO)


def instante(t: float) -> datetime.datetime:
    return datetime.datetime.fromtimestamp(t, zona())


def hora(t: float) -> str:
    """HH:MM:SS.mmm±HH:MM de un instante epoch (para cruzar la evidencia con el log del banco)."""
    return instante(t).isoformat(timespec="milliseconds")[11:]   # la hora con su desfase, sin la fecha


def sello(t: float = None) -> str:
    """AAAAMMDDTHHMMSS±HHMM para nombres de carpeta de evidencia."""
    import time
    return instante(time.time() if t is None else t).strftime("%Y%m%dT%H%M%S%z")
