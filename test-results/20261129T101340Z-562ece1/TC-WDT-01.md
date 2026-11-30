# TC-WDT-01 — Estabilidad 24 h

- imagen: `0.0.0-15ca457-bench` (variante bench, run CI None)
- broker del banco (abierto); tópicos bajo `sitio1/zona1/clima-f3c6d4/` y `homeassistant/sensor/clima-f3c6d4/`

- Precondiciones: grabar la imagen de la CI en SLOT1
- Precondiciones: P-NVS-ERASE y reset; el DUT debe arrancar en PORTAL
- El banco se une al AP abierto clima-f3c6d4 (intento 1)
- sta_join intento 1: ip del banco `192.168.4.2` (10:14:15.888 → 10:14:27.107 UTC)
- Precondiciones: POST / con los datos de un AP desechable nuevo
- precondición: DUT configurado contra un AP desechable nuevo (redactado); AP del banco apagado

- ventana: 86400 s; cortes de 300 s: broker a t=7200 s, wifi a t=21600 s, broker a t=36000 s, wifi a t=50400 s, broker a t=64800 s

- Resetear el DUT y levantar el AP desechable (canal 1); esperar T11
- Ventana de 24 h 0 min con 5 cortes
- Corte de broker 5 min (t=7202 s)
- Corte de wifi 5 min (t=21610 s)
- Corte de broker 5 min (t=36019 s)
- Corte de wifi 5 min (t=50427 s)
- Corte de broker 5 min (t=64805 s)
- log: `TC-WDT-01-serie.log` (13329 líneas)
- log: `TC-WDT-01-mqtt.log` (5711 líneas)

## Resultado

- status en vivo: 1422 (1422 en la ventana); primero: uptime_s=15, lecturas=1, err_sensor=0, reset=usb; último: uptime_s=86460, lecturas=1442, err_sensor=0, reset=usb
- entre el primer y el último status: 86445 s = 1441 ciclos; Δlecturas = 1441 (esperado 1441 ± 2); Δerr_sensor = 0
- ciclos en OPERATIVO (status en vivo): 1421; sin OPERATIVO: 20; publicaciones por medida: {'temperatura': 1421, 'humedad': 1421, 'punto_rocio': 1421}
- corte de broker a t=7202 s: primer status en vivo a 3.4 s de devolverlo
- corte de wifi a t=21610 s: primer status en vivo a 25.9 s de devolverlo
- corte de broker a t=36019 s: primer status en vivo a 3.4 s de devolverlo
- corte de wifi a t=50427 s: primer status en vivo a 26.0 s de devolverlo
- corte de broker a t=64805 s: primer status en vivo a 3.3 s de devolverlo
- uptime_s no creciente: ninguno; valores de reset: ['usb']
- relecturas del banco descartadas: 0 bloque(s) de [] líneas; líneas viejas reenviadas (#89): 0; retrocesos del reloj de esp_log en la ventana: ninguno; líneas boot:/rst: en la ventana tras descartarlas: 18; líneas con task_wdt: 0
- control de la consola: 1440 líneas med: en la ventana; tramos de 10 min con < 5: ninguno

**Resultado: PASS** — 24.01 h, 5 cortes: 0 reinicios, uptime_s monótono, reset=usb, Δlecturas=1441 (1441 ± 2), publicaciones {'temperatura': 1421, 'humedad': 1421, 'punto_rocio': 1421} con 1421 ciclos en OPERATIVO
