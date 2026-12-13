# JRN-01.2 — Aprovisionar por el portal

- AP desechable del banco con SSID y clave aleatorios de esta ejecución (redactados en la evidencia)
- broker `192.168.4.1:1883` (el del banco en la red de su AP, JRN-01.4), sitio `sitio1`, zona `zona1` (ficticios, NFR-SEC-01)

- Precondiciones: AP del banco apagado; el DUT sigue en PORTAL (JRN-01.1)
- El banco se une al AP abierto clima-xxxxxx (intento 1)
- sta_join intento 1: ip del banco `192.168.4.2` (07:24:58.567-04:00 → 07:25:17.823-04:00)
- POST / con los datos del AP desechable
- respuesta al envío: HTTP 200, probando=True
- El banco levanta su AP desechable (canal 1); el DUT debe unirse, guardar y reiniciar
- log: `JRN-01.2-log.log` (70 líneas)
- T04 → T05 en 8.1 s; reinicio (rst:) a los 4.0 s de T05 (límite 5 s)

**Resultado: PASS** — aprovisionado: T04 → T05, nvs: config escrita, reinicio a los 4.0 s
