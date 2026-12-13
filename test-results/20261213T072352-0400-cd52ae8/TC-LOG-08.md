# TC-LOG-08 — Log UDP solo por unicast al receptor

- imagen: `0.0.0-9605139-bench` (variante bench, run CI None)
- broker del banco (abierto); tópicos bajo `sitio1/zona1/clima-xxxxxx/` y `homeassistant/sensor/clima-xxxxxx/`

- Precondiciones: grabar la imagen de la CI en SLOT1
- Precondiciones: P-NVS-ERASE y reset; el DUT debe arrancar en PORTAL
- El banco se une al AP abierto clima-xxxxxx (intento 1)
- sta_join intento 1: ip del banco `192.168.4.2` (08:02:52.620-04:00 → 08:03:03.117-04:00)
- Precondiciones: POST / con los datos de un AP desechable nuevo
- precondición: DUT configurado contra un AP desechable nuevo (redactado); AP del banco apagado

- Captura del tráfico del DUT durante el arranque y 3 ciclos

## Flujos del DUT (captura de cabeceras)

- UDP → 192.168.4.1:53 (unicast): 23
- TCP → 192.168.4.1:1883 (unicast): 32
- UDP → 192.168.4.1:5555 (unicast): 40
- UDP → 255.255.255.255:67 (broadcast): 2

**Resultado: PASS** — 40 datagramas de log, todos unicast a 192.168.4.1:5555
