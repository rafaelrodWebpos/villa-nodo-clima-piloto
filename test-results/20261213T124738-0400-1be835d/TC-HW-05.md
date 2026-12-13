# TC-HW-05 — Escaneo del bus I²C del SHT41

- Precondiciones: construir la sonda tests/target/i2c_probe con ESP-IDF
- Grabar la sonda en SLOT1 y capturar su arranque
- log: `TC-HW-05-sonda.log` (61 líneas)
- Restaurar la imagen de la CI del commit bajo prueba

## Resultado

- `i2c: scan sda=8 scl=9 hz=100000 ack=ninguno`
- el que cuenta (pull-ups externos): `I (287) i2c: scan sda=8 scl=9 hz=100000 ack=ninguno`

**Resultado: FAIL** — AssertionError: la sonda no llegó a «Init complete»
assert None is not None
