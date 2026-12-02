# TC-CON-19 — Broker ausente 10 min: reasociar

- imagen: `0.0.0-9605139-bench` (variante bench, run CI None)
- broker del banco (abierto); tópicos bajo `sitio1/zona1/clima-f3c6d4/` y `homeassistant/sensor/clima-f3c6d4/`

- Precondiciones: grabar la imagen de la CI en SLOT1
- Precondiciones: P-NVS-ERASE y reset; el DUT debe arrancar en PORTAL
- El banco se une al AP abierto clima-f3c6d4 (intento 1)
- sta_join intento 1: ip del banco `192.168.4.2` (01:08:57.252 → 01:09:10.164 UTC)
- Precondiciones: POST / con los datos de un AP desechable nuevo
- precondición: DUT configurado contra un AP desechable nuevo (redactado); AP del banco apagado

- Resetear el DUT y levantar el AP desechable (canal 1); esperar T11
- Detener el broker 25 min con el AP arriba (dos broker_ausente esperados)
- Arrancar el broker; esperar T11 y una medida
- log: `TC-CON-19-serie.log` (617 líneas)
- log: `TC-CON-19-mqtt.log` (15 líneas)

## Resultado

- entradas en CONECTANDO_BROKER: 3; T27 (broker_ausente): 2
- T27 1: a 603.45 s de su entrada (esperado 600 s, + 5 s); wifi_up a 2.08 s
- T27 2: a 603.38 s de su entrada (esperado 600 s, + 5 s); wifi_up a 2.07 s
- líneas «wifi: sin ip»: 0
- broker de vuelta: T11 sí; primera medida a +14.5 s (límite 75 s)

**Resultado: PASS** — 2 T27 a [603.45, 603.38] s de su entrada, wifi_up a [2.08, 2.07] s; sin reinicio; medida a 14.5 s
