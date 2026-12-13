# TC-POR-09 — Clave Wi-Fi errónea

- Precondiciones: reset; el DUT debe arrancar en PORTAL
- DUT en PORTAL: `clima-xxxxxx`, fw `0.0.0-9605139-bench`
- El banco se une al AP abierto clima-xxxxxx (intento 1)
- sta_join intento 1: ip del banco `192.168.4.2` (07:35:43.666-04:00 → 07:35:54.052-04:00)
- POST / válido con la clave errónea del AP desechable del banco
- respuesta al envío: HTTP 200, probando=True
- El banco levanta su AP desechable (canal 1) con la clave correcta
- T06 a los 20.0 s de T04 (límite 20 s + 5 s por el cambio de canal)
- El AP del portal sigue visible: el banco vuelve a unirse y pide /
- El banco se une al AP abierto clima-xxxxxx (intento 1)
- sta_join intento 1: ip del banco `192.168.4.2` (07:36:17.131-04:00 → 07:36:31.719-04:00)
- GET / tras T06: HTTP 200, no-conecta=True
- Reset: la NVS sigue sin configuración
- log: `TC-POR-09-log.log` (133 líneas)

**Resultado: PASS** — clave errónea: T06 a los 20.0 s, AP visible, «no se pudo conectar», NVS sin cambios
