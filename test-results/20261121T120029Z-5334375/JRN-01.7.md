# JRN-01.7 — Corte de alimentación visto por MQTT

- imagen: `0.0.0-9e80669` (variante production, run CI None)
- broker del banco (abierto); tópicos bajo `sitio1/zona1/clima-xxxxxx/` y `homeassistant/sensor/clima-xxxxxx/`

- Precondiciones: grabar la imagen de la CI en SLOT1

**Resultado: FAIL** — AssertionError: el AP del banco está activo: no es nuestro, no se toca
