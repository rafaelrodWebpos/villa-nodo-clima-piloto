# JRN-01.6 — Hora por SNTP y medidas con ts

- imagen: `0.0.0-9605139-bench` (variante bench, run CI None)
- broker del banco (abierto); tópicos bajo `sitio1/zona1/clima-xxxxxx/` y `homeassistant/sensor/clima-xxxxxx/`

- Precondiciones: grabar la imagen de la CI en SLOT1
- Precondiciones: P-NVS-ERASE y reset; el DUT debe arrancar en PORTAL
- El banco se une al AP abierto clima-xxxxxx (intento 1)
- sta_join intento 1: ip del banco `192.168.4.2` (07:30:09.580-04:00 → 07:30:27.810-04:00)
- Precondiciones: POST / con los datos de un AP desechable nuevo
- precondición: DUT configurado contra un AP desechable nuevo (redactado); AP del banco apagado

- reloj del suscriptor (laptop) frente a pool.ntp.org: -0.66 s

- Resetear el DUT y levantar el AP desechable (canal 1, con salida a Internet); esperar T11
- Esperar dos ciclos de medida (≈ 130 s)
- log: `JRN-01.6-serie.log` (126 líneas)
- log: `JRN-01.6-mqtt.log` (6 líneas)

## Resultado

- salida del AP: True (rules_ok True)
- wifi_up: `I (15963) nodo: con: CONECTANDO_WIFI -> CONECTANDO_BROKER (wifi_up)`
- sincronización: `I (20503) nodo: sntp: sincronizado ts=1797161462` → 4.54 s desde wifi_up (≤ 30 s)
- primer status posterior: uptime_s=60, hora_valida=True
- temperatura: ninguna
- humedad: ninguna
- punto_rocio: ninguna
- intervalos entre medidas de temperatura (sin la de T11): [] s
- ts − llegada en las 0 medidas con ts: []

**Resultado: FAIL** — AssertionError: falta algún tópico: ['temperatura', 'humedad', 'punto_rocio']
assert False
 +  where False = all(<generator object test_jrn_01_6_sntp_and_measures.<locals>.<genexpr> at 0x74874d7d8a00>)
