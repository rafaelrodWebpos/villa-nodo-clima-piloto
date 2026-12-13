"""Diagnóstico del escaneo de la sonda tests/target/i2c_probe (TC-HW-05, P-009 del 13-dic-2026).

En el bus del piloto solo cuelga el SHT41 (0x44). Si «contestan» muchas direcciones, no hay tantos
dispositivos: la línea está al aire (sin pull-up que la sostenga) o el cable está en otro pin que el
firmware no maneja. Lección P-009: el 13-dic, SDA y SCL de la ES32-1 estaban un pin al lado (IO3 e
IO10 en vez de IO8 e IO9) y la sonda dio ACK en 33 direcciones. El primer paso es una foto del
reverso (serigrafía IO) y comparar cada cable con los pines del firmware.
"""

MUCHAS = 4   # el bus real tiene 1 dispositivo; 4 o más ACK no pueden ser reales


def diagnostico_acks(acks: list) -> str:
    """Texto de diagnóstico para la lista de direcciones con ACK, o "" si no hay nada raro."""
    if len(acks) >= MUCHAS:
        return (f"ACK en {len(acks)} direcciones: pin al aire o cable en otro pin. Primero foto del "
                "reverso de la placa (serigrafía IO) y comparar cada cable con SDA=IO8 y SCL=IO9 "
                "del firmware (P-009)")
    if not acks:
        return ("ninguna dirección contesta: sensor sin alimentación, SDA/SCL cruzados o en otro pin; "
                "primero foto del reverso y comparar los pines con el firmware (P-009)")
    return ""
