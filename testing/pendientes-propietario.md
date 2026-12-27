# Pendientes del propietario

Tareas que necesitan una decisión o una acción física del propietario. Cada entrada
lleva el contexto y las opciones; cuando se resuelve, se marca con la fecha y lo decidido.

Resueltos: FR-SEN-03 (2026-11-08, TC-SEN-04, H-70); JRN-01.7 con la imagen nueva (2026-11-08, H-69).

## 2026-11-08 · TC-TIME-03 — FR-TIME-03 y FR-MQTT-03 (acción física)

- **Contexto.** H-75. El contrato de FR-TIME-03 (también el de FR-MQTT-03) pide, con SNTP
  bloqueado, cortar y devolver la alimentación del DUT, mantener el bloqueo 5 min y
  desbloquear: antes, medidas con `"ts": null` y `hora_valida` = false; después, en ≤ 30 s
  (más un ciclo), `ts` entero con |ts − llegada| ≤ 2 s. La salida a Internet y el bloqueo
  de SNTP ya los da el fork (por API); falta el corte, que es desenchufar el USB-C.
- **Acción.** Con el test en marcha, un corte a los avisos del banco (como JRN-01.7), unos
  8 minutos en total. El test (TC-TIME-03) está declarado y se escribe cuando se fije la fecha.
- **Estado.** Pendiente.

## 2026-11-08 · NFR-SEN-01 — instrumento de referencia (acción física)

- **Contexto.** Criterio de salida de la Fase 2 sin fila en el plan. Necesita el
  termohigrómetro de referencia junto al sensor (capacidad `reference-instrument`, agenda de
  depuración fila 5, abierta: contraste con los sobres del 33 % y 75 % sin hacer).
- **Acción.** Contrastar la referencia y, después, 30 min de estabilización y 10 lecturas de
  la referencia a ± 30 s de cada publicación.
- **Estado.** Preparado (H-77, 2026-11-09): referencia WH32B de la WS-2000, contrastada solo al
  75 % con la prueba de la sal; test TC-SEN-05 escrito, sin lanzar. FSD 0.9.7 (H-77): la prueba de
  la sal basta para la HR; la temperatura es informativa. Hecho el 2026-11-09: TC-SEN-05 en verde
  (ΔHR medio +1,19 %HR; ΔT medio +0,37 °C informativo).

## 2026-11-14 · bench-serial-write no llega al lector de comandos E13 (bloquea TC-TIME-08 y TC-WDT-02)

- **Contexto.** El banco solo expone el puerto `/dev/ttyACM0` del slot, que es el USB-Serial/JTAG del DUT.
  El lector de comandos E13 lee de UART0 (el CH343), como dice el FSD (§18). Lo que escribe
  `POST /api/serial/write` nunca llega al lector: en TC-TIME-08, «reiniciar» no produjo ninguna línea `boot:`.
- **Opciones.**
  - (a) FSD: que E13 también lea del USB-Serial/JTAG en la imagen de banco. Exige el driver de USJ,
    que H-58 dejó sin aplicar por el riesgo de bloqueos.
  - (b) Banco: asignar el puerto del CH343 (VID:PID `1a86:55d3`) a un slot y escribir ahí. Es configuración
    de la Pi, a decidir por el propietario.
- **Estado.** Resuelto (2026-11-14): opción (a). TC-TIME-08 y TC-WDT-02 en verde; el texto del FSD está en `fsd_pending` (E13-USJ).

## 2026-11-15 · Auditoría de cierre de la Fase 3 (H-91): pendientes antes de la instalación (S2)

- **Contexto.** El informe de H-91 está fuera del repositorio. Veredicto: sin puerta trasera, S1 sí y S3 sí con
  condiciones. A3-01, A3-04 y A3-05 quedan corregidos en el firmware y en la CI.
- **Pendientes antes de la instalación (puerta S2), por decisión del propietario:**
  - A3-02 (baja, `ota_politica.c`): un salto que volvía a github.com no se revisaba contra la ruta del repo ni contra
    ota-test-*. **Corregido el 2026-11-18** (TC-OTA-02 ampliado).
  - A3-03 (baja, robustez, `ota_descarga.c`): estado compartido entre una tarea abortada y una descarga nueva.
    **Corregido el 2026-11-18** (contexto propio de cada tarea y turno `ota_turno`; TC-OTA-16).
- **Estado.** Abiertos. No bloquean el tag v0.0.1; sí bloquean la instalación en la villa (S2). Van en el paquete
  pendiente antes de S2 con ESP-IDF 6.0.3 y #52 (`testing/plan-fase-3.md`, aprobado el 2026-11-15).

## 2026-11-23 · Prueba de 24 h (TC-WDT-01) según la regla nueva del propietario

- **Regla:** la prueba de 24 h se corre solo en la primera versión completa antes de instalar (S2) y tras un
  cambio grande (ESP-IDF, dependencia, Wi-Fi, MQTT, reloj o watchdog). Para cambios pequeños basta la regresión
  corta. Está en la fila TC-WDT-01 de `testing/test-plan.yaml`.
- **Qué implica ahora:** v0.0.2 es la primera versión completa y trae ESP-IDF 6.0.3, y en su regresión la 24 h se
  dejó como salvedad (2026-11-20). **Antes de la instalación (S2) hay que correr TC-WDT-01 de 24 h** con el
  firmware de v0.0.2, en un hueco del banco que no choque con AGUA.
- **Estado:** pendiente; necesita 24 h de banco en el SLOT1, con el candado.

## 2026-12-12 · ID real del nodo y una MAC vieja en el repo público (decisión)

- **Contexto.** Al armar el escáner de datos de la casa (PR #23) salió que el **ID real del nodo
  del SLOT1** (`clima-` + los 3 últimos bytes de su MAC, la de `DUT_MAC` en `.env`) está en el
  árbol unas 18 600 veces, casi todo en `test-results/` (la evidencia del banco desde noviembre),
  y en 93 commits del historial. También hay una MAC «de ejemplo» antigua en el **mensaje** del
  commit 73ffe59 (no es la del SLOT1; parece de una placa Espressif). Ningún valor se copia aquí.
- **Lo que ya queda hecho (PR #23).** La CI bloquea MAC, IP privadas e ID de nodo reales en
  todo lo **nuevo**, y el barrido de la evidencia (`scripts/sin_mac.py`) tapa también el ID
  (`clima-xxxxxx`), así que la evidencia nueva sale limpia. Lo viejo no se toca sin decisión.
- **Opciones.**
  1. **Tapar el árbol actual** (`python3 scripts/sin_mac.py test-results docs testing`, un PR de
     evidencia) y dejar el historial como está. Barato y sin riesgo; el ID sigue en el historial
     público y en los clones que ya existan. **(Recomendada.)** Si la placa del SLOT1 es la que se
     instala en la villa, su ID ya se conoce; el riesgo es bajo (solo identifica la placa ante
     alguien en el alcance de su Wi-Fi).
  2. Opción 1 **más reescribir el historial** (`git filter-repo`) y forzar el push de main.
     Borra datos y cambia todos los SHA (las etiquetas v0.0.1/v0.0.2, los PR y las referencias
     del plan apuntan a SHA viejos); GitHub guarda cachés de los PR. Riesgo alto: solo con tu
     autorización.
  3. Dejarlo como está.
- **Estado:** resuelto el 2026-12-12 (propietario: opción 1). El árbol queda sin ID real
  (`sin_mac.py` sobre `test-results/` y `testing/`, y el ejemplo de `tests/host/test_consola.py`
  pasa a `clima-a1b2c3`); el historial no se reescribe. De paso se corrigió el patrón: el
  `unique_id` de HA (`<id>_temperatura`) no se tapaba ni se detectaba.

## 2026-12-13 · Estado de HARNESS al cierre del día (guardado del chat)

- **Unidos hoy.** Piloto: #26 (requests), #28 (el escáner y el redactor detectan también
  `clima_<id>_<sensor>`), #25 (pytest 9 y pygments 2.21.0 fijado con sus hashes: sin ese pin la
  imagen del banco no se construía, y la CI no lo detecta porque no construye esa imagen) y #29
  (autoprueba: línea `autoprueba: v=1 motivo=arranque|hora res=… sht41=…` al arrancar y cada
  hora, formato común con nodo-agua #96). Tablero: #79 (FSD 0.24.0: línea T9 de arranque en
  EE01, fila host de FR-ETH-T7), #80 (firmware de esa línea y `eth_log.py`) y #81
  (`tests/bench/nvs_prueba.py`). Fork villa-2: #12 (`bench-i2c-health`) y #13 (`bench-gpio-read`).
- **Decisiones del propietario (13-dic).**
  1. Ruta I²C: en la Pi solo debe responder 0x60 (MCP4728 rojo); las ADS1115 azules (0x48,
     0x49, 0x4A) están en el I²C de la ES32-A y van como `absent` (si responden, los buses
     quedaron unidos).
  2. NVS del tablero: el valor `cfg` (espacio `nodo`) es texto «clave=valor\n» ordenado con
     los campos de §15 y «crc=<8 hex>\n» al final (CRC-32 de zlib, como `casa_cfg`). Anotado en
     el `fsd_pending` del tablero para la próxima ronda.
  3. Lector de IO23–26 (pedido de AGUA): hecho como `GET /api/gpio/read` (#13).
  4. Placas: siempre por su etiqueta, ES32-1 (SLOT1, piloto), ES32-A (SLOT2, agua) y
     ES32-T (SLOT4, tablero).
- **Banco.** Fork villa-2 `ff3fb9f` (#12 + #13) instalado en la Pi el 13-dic a las 8:23 a. m.
  por el propietario. Salud igual que antes (API 200; SLOT1, SLOT2 y SLOT4 en reposo).
  `/api/i2c/health` está activa y da `ok` (solo 0x60). `/api/gpio/read` responde, con el
  formato de `pinctrl` confirmado. **Vuelta atrás:** reinstalar `a2483df` (#11) con
  `install.sh --update`; el script `instalar-fork.sh` quedó solo en el scratchpad de la sesión
  (decisión del 12-dic, opción b). AGUA fue avisada («banco listo»).
- **Pendiente físico: SHT41 de la ES32-1 sin revisar.** En la regresión corta del 13-dic el
  sensor dio NACK en las 43 lecturas (`med: invalida (nack)`); en la regresión de #17 leía
  bien. Por eso falló JRN-01.6, no por pytest 9 (evidencia en
  `test-results/20261213T072352-0400-cd52ae8/`). AGUA no tocó la ES32-1 en el cambio de cables
  del 12-dic. Revisar: el 3V3 de la Pi alimenta la línea + del protoboard, y ese día se movieron
  cables del protoboard. El propietario pidió la foto. **No se corren pruebas de la ES32-1
  hasta que esté revisada.** Con el #29 grabado, la línea `autoprueba` lo dirá sola al
  arrancar (`sht41=ok:…` o `falla:nack`).
- **Próximo paso.** Con la foto, dar el paso de cables del SHT41; cuando esté revisado, grabar
  en la ES32-1 la imagen con la autoprueba y comprobar `sht41=ok`. En el tablero quedan la
  ronda del FSD con la forma de `cfg` (`fsd_pending`), el firmware del portal que lee `cfg` y
  TC-ETH-16 en la ES32-T con la NVS de prueba (la grabación necesita autorización).

## 2026-12-13, 12:55 p. m. · SHT41 de la ES32-1 después del arreglo F-007

- **Qué se hizo:** el propietario reasentó el dupont rojo (VIN del SHT41, F-007 en la bitácora) y cambió el cable rojo del 3V3 de la ES32-1 al SHT41. Con el candado (AGUA avisada), se grabó en la ES32-1 la imagen de banco de main `1be835d` (run 49134893259, con la autoprueba del #29).
- **Resultado: el SHT41 sigue sin responder.**
  - JRN-01.0 a JRN-01.4 pasan. JRN-01.5 se saltó porque no había HA de prueba. **JRN-01.6 falla:** todas las mediciones dan `med: invalida (nack)` y la autoprueba da `res=falla sht41=falla:nack` en cada arranque. Evidencia en `test-results/20261213T123754-0400-1be835d/`.
  - La sonda TC-HW-05 (`test-results/20261213T124738-0400-1be835d/`) da `idle sin_pull sda=1 scl=1`: las dos líneas están en alto, o sea que hay pull-ups externos en GPIO8/9.
  - El escaneo da `ack=ninguno` en GPIO8/9, y también con SDA y SCL cruzados. **Ningún dispositivo contesta en el bus**, no es solo 0x44. La prueba marcó FAIL además porque la sonda no llegó a «Init complete»; la imagen de la CI se volvió a grabar (paso `finally`).
- **Lectura:** con las líneas en alto y nadie que conteste, lo más probable es que el SHT41 no tenga GND, que no tenga 3,3 V en su pata VDD, o que SDA y SCL no lleguen a sus patas. Si los tres están bien, el sensor está dañado.
- **Próximo paso (físico, del propietario):** medir con el tester en las patas del SHT41 (VDD contra GND ≈ 3,3 V) y la continuidad de GND, SDA (GPIO8) y SCL (GPIO9) desde la ES32-1 hasta el sensor. Antes de dar el paso exacto hace falta la foto del protoboard. Hasta entonces no se corren pruebas de la ES32-1.

## 2026-12-13, 1:10 p. m. · SHT41 nuevo en la ES32-1: sigue en NACK, la falla es común a los dos sensores

- **Qué se hizo:** el propietario puso un SHT41 nuevo en la ES32-1, con los mismos 4 cables (VIN rojo, GND negro, SCL amarillo, SDA azul; 3Vo libre). Del lado de la ES32-1 no se tocó nada. Corrida con el candado: la sonda TC-HW-05 y JRN-01.0–01.6 con la imagen `1be835d` (evidencia en `test-results/20261213T125614-0400-e30ffd1/`).
- **Resultado:**
  - Las 9 autopruebas dan `res=falla sht41=falla:nack` y todas las mediciones dan `nack`. JRN-01.6 falla.
  - Con los pull-ups internos, la sonda da `ack=ninguno`. Con solo los externos, «contestan» 33 direcciones en un patrón regular (0x0a, 0x0d, 0x11… 0x75). Eso no son dispositivos: es ruido o un contacto que cae y vuelve en SDA o SCL.
- **Conclusión:** como fallan igual el sensor viejo y el nuevo, la causa está en lo que comparten: el protoboard, los cables amarillo y azul, el negro (GND), o las patas GPIO8, GPIO9 o GND de la ES32-1. **No se anota «sensor dañado» en F-007.**
- **Prueba corregida:** TC-HW-05 daba PASSED si 0x44 aparecía en cualquier lista de ACK. Ahora exige que conteste solo 0x44, como en el cierre de la puerta 03 (2026-11-01). El PASSED de esta corrida no vale.
- **Próximo paso (físico):** foto del protoboard y de las patas de la ES32-1 donde llegan los cables amarillo, azul y negro. Con ella, un paso con el tester: continuidad de cada cable desde la pata de la ES32-1 hasta la del SHT41, y VIN contra GND ≈ 3,3 V en el sensor.

## 2026-12-13 · SHT41 de la ES32-1 APARCADO (decisión del propietario, regla 4.11)

> **Ya no vale (mismo 13-dic):** se desaparcó al corregir los pines (F-007). Ver `sht41-wiring` en `testing/test-plan.yaml`.

- La capacidad `sht41-wiring` está en `available: no`, con el campo `aparcada:` y su motivo: el cableado de dupont y protoboard del banco (F-007, ya actualizado por el PM). La señal I²C del SHT41 pasó con equipo real el 2026-11-01, y el clima es CONFORT.
- `tests/bench/aparcadas.py` y el conftest ponen en xfail sin correr los 14 tests de banco que la necesitan: JRN-01.6, TC-LOG-03, TC-MED-01/02/06, TC-SEN-03/04/05, TC-HW-05, TC-WDT-01 y TC-TIME-03/04/05/06. Prueba de host: `tests/host/test_aparcadas.py`, que corre en la CI.
- No se piden más fotos ni mediciones. El cableado definitivo se prueba en la villa (A-34). Para desaparcar: quitar `aparcada:` y volver a poner `available: yes` cuando la señal pase.
