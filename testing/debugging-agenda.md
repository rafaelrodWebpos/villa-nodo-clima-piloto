# Agenda de depuración — Nodo Clima Piloto

Piezas **del proyecto** que todavía no se han visto funcionar aquí. Mientras una
siga abierta, un test que falle puede estar midiendo el montaje y no el código.
La lista la dio el propietario en la pregunta 1 del harness (2026-10-31).
`/commission` la trabaja de arriba abajo. DUT ready exige cerradas las filas
que dicen «DUT ready»; las demás se cierran antes del primer test que las
necesita (cambio de la puerta 03 aprobado por el propietario el 2026-10-31).

El testbench no aparece en esta lista. Sus capacidades se declaran tal como el
banco las reporta (`testing/test-plan.yaml` → `capabilities`) y este proyecto
no las prueba. La alimentación (USB del Pi) y la red (router de casa) ya
funcionan y tampoco aparecen.

Cada punto cierra una capacidad `unproven` del plan. Cuando se cierra, se anota
la fecha, el commit y la evidencia, y la capacidad pasa a `yes`.

| # | Pieza | Capacidad | Sin probar porque | Se prueba con | Se cierra antes de | Estado |
|---|---|---|---|---|---|---|
| 1 | Waveshare ESP32-S3-DEV-KIT-N8R8 en SLOT1 | `dut-board` | El banco la lista presente e idle (USB-JTAG `303a:1001` y CH343 `1a86:55d3`), pero nadie ha leído el chip: no se sabe si es la unidad de C-HW-01 | **(a) Identidad:** `esptool --port rfc2217://<banco>:4001 flash_id` desde el devcontainer (capacidad `bench-flash`; reinicia el DUT). La línea `Chip is` debe decir ESP32-S3, la línea `Features` debe incluir `Embedded PSRAM 8MB` y `Detected flash size` debe ser `8MB` (C-HW-01/02). Se anota la MAC. Si algo no coincide, se para: es la placa equivocada. `POST /api/chip/info` (`bench-chip-info`) sirve para contrastar el chip y la flash, pero no informa de la PSRAM. **(b) Camino de ida:** `gh workflow run build.yml -f variant=bench -f version=0.0.0 --ref main`, se descarga el artefacto `firmware-v0.0.0-bench` de ese run y se graba por el banco con los offsets de su `flash_args`. **(c) Marcador:** procedimiento P-BOOT-CAPTURE. El marcador se emite una sola vez, así que primero se abre el monitor y luego se resetea. Deben aparecer `NODO-BENCH-IMAGE` e `Init complete` en la consola del slot | DUT ready (puerta 03) | cerrado 2026-11-01 (05735b7) — ESP32-S3 v0.2, PSRAM 8 MB, flash 8 MB, MAC XX:XX:XX:XX:XX:XX; run 41307192774 flasheado con su flash_args; NODO-BENCH-IMAGE e Init complete en la consola (plan → dut.identity, commissioning.forward_path) |
| 2 | Cableado del SHT41 (GPIO8/9, 0x44, pull-ups, 100 kHz) | `sht41-wiring` | Aún no montado (el propietario lo monta el 2026-11-01; la sonda vio el bus vacío, ack=ninguno). Irá en protoboard con Dupont y nunca se ha observado: SDA y SCL pueden estar cruzados, puede faltar un pull-up o fallar un contacto | Escaneo I²C desde una imagen de prueba: ACK en 0x44 en GPIO8/9 a 100 kHz. Luego 3 lecturas con CRC válido y T entre 0 y 50 °C (contrato target de C-HW-04/05 y FR-SEN-01) | DUT ready (puerta 03) | cerrado 2026-11-01 (fd2dbf7) — ack=0x44 en GPIO8/9 a 100 kHz con solo pull-ups externos; lecturas con CRC válido, T ≈ 30,4 °C (plan → capabilities.sht41-wiring) |
| 3 | Corte de SDA por el operador | `sda-disconnect` | No hay conmutador. El corte lo hace el operador desconectando a mano el Dupont de SDA en la protoboard, y nunca se ha ensayado | Aviso bloqueante del banco «desconecta SDA» → la siguiente lectura sale inválida (CRC o NACK). Aviso «reconecta SDA» → la siguiente sale válida. La observación la hace el log del DUT, no el operador | DUT ready (puerta 03) | cerrado 2026-11-01 (1587098) — con SDA desconectado: invalida (nack, nack, crc); al reconectar, válida en la primera lectura; sin reinicio (plan → capabilities.sda-disconnect) |
| 4 | Home Assistant de prueba | `home-assistant-test` | Todavía no existe. Falta decidir dónde corre: en el Pi del banco o en el PC con Docker | Instancia levantada con la integración MQTT apuntando al broker del banco. Se publica a mano una configuración `…/config` retained y HA crea la entidad; se borra al terminar | el primer test que la necesita (JRN-01.5, Fase 2) | abierto — primero decidir dónde corre |
| 5 | Termohigrómetro de referencia | `reference-instrument` | Existe, junto con sobres de calibración de HR del 33 % y del 75 %, pero no se ha contrastado y no constan ni el modelo ni la tolerancia | Contraste con cada sobre hasta que la lectura se estabilice: el error en el 33 % y en el 75 % queda dentro de la tolerancia del fabricante. Se anotan el modelo, la tolerancia y los errores medidos en la capacidad | el primer test que la necesita (NFR-SEN-01, Fase 2) | cerrado 2026-11-09 (H-77, FSD 0.9.7) — sensor interior WH32B de la WS-2000, ± 1 °C declarado de fábrica, resolución 0,1 °C y 1 % HR; prueba de la sal saturada: 75 % a 29,7 °C, corrección 0; sin punto del 33 % (sobres no llegados); temperatura sin contrastar (plan → capabilities.reference-instrument) |
| 6 | Pre-releases `ota-test-*` del repositorio | `github-test-releases` | No se han publicado: faltan la versión B, la imagen que no alcanza OPERATIVO, la imagen para otro chip y la imagen truncada (FSD §22.0) | `gh release list` muestra los tags `ota-test-*` marcados como pre-release, y `gh release view` lista el asset de cada una | el primer test que la necesita (JRN-02, Fase 3); las imágenes las produce la CI cuando exista el código OTA | abierto |

## Hallazgos de las herramientas del repo

No son piezas del montaje ni cierran capacidades; quedan aquí para que no se repitan.

| Fecha | Hallazgo | Arreglo | Estado |
|---|---|---|---|
| 2026-12-07 | El hook `scripts/git-hooks/pre-push` dejaba subir desde un worktree sin `.env`: solo pasaba gitleaks y no revisaba la dirección del banco ni las MAC del DUT (visto al subir el PR #19) | Sin `.env` el hook falla con «falta .env»; la MAC del SLOT1 sale del plan a `DUT_MAC` de `.env` (`.env.example` lleva el marcador) | arreglado en la rama `mac-slot1-a-env` (2026-12-12) |
