# TC-CON-10 — Pérdida del Wi-Fi en OPERATIVO

- imagen: `0.0.0-9605139-bench` (variante bench, run CI None)
- broker del banco (abierto); tópicos bajo `sitio1/zona1/clima-f3c6d4/` y `homeassistant/sensor/clima-f3c6d4/`

- Precondiciones: grabar la imagen de la CI en SLOT1
- Precondiciones: P-NVS-ERASE y reset; el DUT debe arrancar en PORTAL
- El banco se une al AP abierto clima-f3c6d4 (intento 1)
- sta_join intento 1: ip del banco `192.168.4.2` (00:33:50.877 → 00:34:01.681 UTC)
- Precondiciones: POST / con los datos de un AP desechable nuevo
- precondición: DUT configurado contra un AP desechable nuevo (redactado); AP del banco apagado

- Resetear el DUT y levantar el AP desechable (canal 1); esperar T11
- Apagar el AP 45 s
- Levantar el AP; esperar T11 y la primera medida
- log: `TC-CON-10-serie.log` (120 líneas)
- log: `TC-CON-10-mqtt.log` (15 líneas)

## Resultado

- T16 a +0.6 s de apagar el AP; siguiente «wifi: intento» a 1.0 s (límite 2 s)
- AP de vuelta: T11 sí; primer mensaje del nodo: <base>/status; Last Will de la sesión anterior publicado por el broker: 1
- primera medida: +96.7 s (límite 90 s)

**Resultado: FAIL** — AssertionError: ninguna medida válida en ≤ 90 s tras volver el AP (FR-CON-03)
assert ({'payload': '{"v":30.8,"u":"°C","ts":null}', 'qos': 0, 'retain': False, 't': 1796171819.0112448, ...} and (1796171819.0112448 - 1796171722.3259716) <= 90)
