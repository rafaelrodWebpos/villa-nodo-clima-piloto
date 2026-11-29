# TC-WDT-01 — Estabilidad 24 h

- imagen: `0.0.0-15ca457-bench` (variante bench, run CI None)
- broker del banco (abierto); tópicos bajo `sitio1/zona1/clima-f3c6d4/` y `homeassistant/sensor/clima-f3c6d4/`

- Precondiciones: grabar la imagen de la CI en SLOT1
- Precondiciones: P-NVS-ERASE y reset; el DUT debe arrancar en PORTAL
- El banco se une al AP abierto clima-f3c6d4 (intento 1)
- sta_join intento 1: ip del banco `192.168.4.2` (17:05:05.965 → 17:05:15.937 UTC)
- Precondiciones: POST / con los datos de un AP desechable nuevo
- precondición: DUT configurado contra un AP desechable nuevo (redactado); AP del banco apagado

- ventana: 86400 s; cortes de 300 s: broker a t=7200 s, wifi a t=21600 s, broker a t=36000 s, wifi a t=50400 s, broker a t=64800 s

- Resetear el DUT y levantar el AP desechable (canal 1); esperar T11
- Ventana de 24 h 0 min con 5 cortes
- Corte de broker 5 min (t=7203 s)
- Corte de wifi 5 min (t=21610 s)
- Corte de broker 5 min (t=36018 s)

**Resultado: FAIL** — CommandTimeout: GET /api/serial/output?slot=SLOT1&lines=500&since=1795935591.1775165: <urlopen error [Errno 101] Network is unreachable>
