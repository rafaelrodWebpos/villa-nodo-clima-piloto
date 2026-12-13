# TC-POR-07 — Redirecciones del portal cautivo

- Precondiciones: reset; el DUT debe arrancar en PORTAL
- DUT en PORTAL: `clima-xxxxxx`, fw `0.0.0-9605139-bench`
- El banco se une al AP abierto clima-xxxxxx (intento 1)
- sta_join intento 1: ip del banco `192.168.4.2` (07:35:16.550-04:00 → 07:35:28.391-04:00)
- GET http://192.168.4.1/generate_204
- GET /generate_204: 07:35:28.403-04:00 → 07:35:28.476-04:00
- GET http://192.168.4.1/hotspot-detect.html
- GET /hotspot-detect.html: 07:35:28.484-04:00 → 07:35:28.546-04:00
- log: `TC-POR-07-serie.log` (109 líneas)
- arranques del DUT (hora del banco, UTC):
  - 07:35:12.735-04:00 `rst:0x15 (USB_UART_CHIP_RESET),boot:0x28 (SPI_FAST_FLASH_BOOT)`
  - 07:35:12.735-04:00 `I (433) nodo: boot: clima-xxxxxx fw=0.0.0-9605139-bench reset=usb part=ota_0 img=valida`
- /generate_204: respuesta final HTTP 200, 3510 bytes, formulario=True
- /hotspot-detect.html: respuesta final HTTP 200, 3510 bytes, formulario=True

**Resultado: PASS** — /generate_204 y /hotspot-detect.html terminan en el formulario del portal
