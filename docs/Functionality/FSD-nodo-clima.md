# Nodo Clima Piloto — Especificación Funcional (FSD)

```yaml
document_status: vigente — Load defined
fsd_version: 0.9.14
repository: villa-nodo-clima-piloto (público)
baseline_commit: (commit que introduce este documento)
applicable_firmware_version: ninguna todavía
author: Rafael Rodriguez
reviewers: []
approval_status: decisiones D1–D22 y FR-OTA-11 aceptadas por el propietario (2026-10-11); D23 aceptada por el propietario (2026-11-02); faltas G2 y G6 abiertas por el propietario
  (2026-12-05, FSD del tablero 0.9.0 §26.6)
created: 2026-10-11
last_updated: 2026-12-05
change_history:
  - 0.1.0 (2026-10-11): versión inicial; incluye sincronización SNTP (FR-TIME-*) y lista OTA
    verificada contra la cadena de redirección real de GitHub Releases.
  - 0.2.0 (2026-10-11): aceptadas D1–D20 y FR-OTA-11; ota_repo enlazado a
    rafaelrodWebpos/villa-nodo-clima-piloto; D21–D22 abiertas.
  - 0.3.0 (2026-10-11): aceptadas D21–D22; sin decisiones abiertas.
  - 0.4.0 (2026-10-11): supuestos confirmados por el propietario; Fase 0 cerrada (Load defined).
  - 0.5.0 (2026-10-11): log UDP hacia el banco (FR-LOG-01…03, C-LOG-01), desactivado en
    producción; nivel field y pruebas OTA contra releases reales de GitHub (§22.0).
  - 0.6.0 (2026-10-31): la placa es la Waveshare ESP32-S3-DEV-KIT-N8R8 (C-HW-01, C-HW-06);
    consola primaria en UART0 por el CH343 con copia por USB-Serial/JTAG (C-HW-08, §18);
    GPIO43/44 añadidos a los pines reservados (C-HW-07).
  - 0.6.1 (2026-10-31): FR-LOG-01 y FR-LOG-03 pasan a los criterios de salida de la Fase 2:
    sus contratos necesitan OPERATIVO y publicaciones MQTT, que la Fase 1 no entrega.
  - 0.7.0 (2026-10-31): límites y resultados prohibidos de T04, T08, T09, T10, T12, T13 y T17
    (propietario); la Fase 2 depende de la salida a Internet del banco (SNTP con
    pool.ntp.org) y sus contratos de hora pasan a bench⁺; nota del NTP del hub local en la
    instalación definitiva; §18 en lugar de §9.3 en el contrato de T01–T23; FR-SEN-01
    (target) se observa en el log.
  - 0.7.1 (2026-10-31): §18 añade la línea de progreso OTA `ota: <n> %` (propietario), y el
    estímulo de FR-OTA-08 la usa.
  - 0.7.2 (2026-10-31): resultados prohibidos de C-HW-06, NFR-SEN-01 y C-CFG-01; el contrato
    de C-CFG-01 nombra los 6 campos de cadena de §17 (propietario).
  - 0.7.3 (2026-10-31): FR-CON-03/04 observan la llegada en vivo al broker en lugar de `ts`
    (siguen en bench); FR-MED-06 y FR-TIME-02 (target) pasan a bench⁺; guardas de T17/T18
    deterministas, con el orden de evaluación del comando y las comprobaciones de la descarga
    en T20 (propietario).
  - 0.8.0 (2026-10-31): barrido completo de los contratos (propietario). Bloque A: nivel por
    fila en T01–T23 y niveles corregidos (FR-CFG-01 de OTA, FR-OTA-01/03/04, FR-TIME-05,
    NFR-WDT-01, C-HW-08); ventanas y valores definidos en los contratos; observaciones
    reescritas con lo que se puede observar; ts de ejemplo de 2026, §22.0 y §22.1 coherentes.
    Bloque B: §18 fija los formatos de log E0–E12. Bloque C: motivos OTA `error:red`,
    `error:http` y `rechazado:host` en un salto (FR-OTA-12, C1); `ota` = último evento OTA
    (C2); imagen de rollback construida con `CONFIG_NODO_TEST_SIN_MQTT=y` (C3); fuera
    `releases/latest/download/` de §7.3 y del contrato de FR-OTA-02 (C4); reintento SNTP cada
    ≤ 15 s sin hora válida (FR-TIME-06, C5); un intento SNTP falla a los 30 s sin respuesta
    (C6); comandos serie `wdt-test` y `reiniciar` solo en la imagen de banco (E13, C-LOG-02,
    C7); NVS y slot activo se comprueban con un reset y las líneas `boot:`/`cfg:` (C8);
    capacidades declaradas por fase (C9); el contrato de FR-LOG-02 de la Fase 1 sin el
    prohibido de destino (C10); fila bench del backoff MQTT en la Fase 2 (C11).
  - 0.8.1 (2026-10-31): FR-MQTT-09 admite publicar el cambio de `ota` al volver a OPERATIVO
    si no hay MQTT (T22); el timeout de FR-OTA-12 es 30 s sin datos (propietario).
  - 0.8.2 (2026-10-31): el contrato de FR-OTA-04 publica el retained con el DUT desconectado
    y reconecta cortando el AP (el broker no se reinicia y conserva el retained); E0 incluye T18.
  - 0.8.3 (2026-10-31): T23 no emite `con:` (se observa con `ota: rollback`) y su límite se mide
    desde el `boot:` de la imagen nueva; T22 escribe `ota: estado error:red` en el cambio; URL del
    repo en el contrato host de FR-OTA-02; NFR-OTA-01 alterna A y B.
  - 0.8.4 (2026-10-31): el caso «redirecciones» de T20 queda solo en host (con releases reales
    GitHub da un único salto); FR-OTA-04 fija la sesión MQTT limpia.
  - 0.9.0 (2026-11-02): multi-sitio (propietario). Nuevo campo de configuración `sitio`
    (§17, D23), por el portal, sin valor por defecto; los tópicos pasan de `villa/<zona>/…` a
    `<sitio>/<zona>/…` (§9.2, FR-MQTT-01, §12) y el firmware no fija ningún prefijo de sitio
    (C-CFG-01). Discovery: `device.name` = «Clima <sitio> <zona>»; `unique_id` no depende del
    sitio (FR-HA-02). Portal con 8 campos (FR-POR-03/04); E2 = `cfg: sitio=<sitio> zona=<zona>`.
    El repo `villa-nodo-clima-piloto` se mantiene por D20 (nombre del repo del piloto, no un
    sitio). Las alertas son de Home Assistant: el firmware no emite ninguna.
  - 0.9.1 (2026-11-02): D23 en su orden (tras D22), en §4.4 y en `approval_status`; §22.0
    describe FR-OTA-04 como su contrato (corta y restablece el AP; el broker no se reinicia).
  - 0.9.2 (2026-11-05): T08 se reparte entre fases (propietario): la Fase 1 verifica su
    transición, su línea `con:`, el reinicio del backoff y «no abrir el AP» (lo que ya piden
    el contrato de FR-POR-06 y el journey de la Fase 1); la Fase 2, el arranque de SNTP y del
    cliente MQTT y «no publicar antes de T11». Sin cambios en requisitos ni contratos.
  - 0.9.3 (2026-11-05): sin cambios en requisitos (propietario). La fila bench de §6.6 que
    cubría T01–T16 y T18 con el broker se separa por fase: T01–T10 sin broker (Fase 1) y el
    arranque de SNTP y MQTT de T08, T11–T16 y T18 con el broker (Fase 2). El reinicio del
    backoff de Wi-Fi de T08 se verifica en la Fase 2, junto con T14, que es donde se observa.
    La fila Wi-Fi de FR-CON-02 se verifica en la Fase 1 con el AP apagado desde el arranque
    (T09/T10). (T18 no es de la Fase 2: corregido en 0.9.4.)
  - 0.9.4 (2026-11-06): sin cambios en requisitos (propietario). (1) T18 sale de la fila
    bench de la Fase 2 y tiene una fila propia de Fase 3 con el broker del banco. (2) En la
    fila T01–T10, la Fase 1 observa de T08 solo la transición, su línea `con:` y que no abre
    el AP. (3) El reinicio del backoff de T08 (Fase 2, tras T14) exige ≥ 3 fallos previos y se
    mide desde la línea de T14 (≤ 2 s). (4) La fila Wi-Fi de FR-CON-02 deja el AP apagado hasta
    observar los 10 intervalos. (5) SNTP pasa del alcance de la Fase 1 al de la Fase 2.
    (6) FR-CON-06 por fase: AP apagado desde el arranque (Fase 1) o tras conectar (Fase 2).
    (7) La fila de cortes de alimentación de FR-CFG-01 se observa con el primer `status` tras
    cada corte y pasa a la Fase 2 (la consola del banco no captura el arranque tras un corte,
    CR-TB-10). (8) `reset` añade `ext`, `usb`, `jtag`, `wdt` y `deepsleep` (amplía la lista de
    valores de `reset`, D18, FR-MQTT-08; corregido en 0.9.6). (9) FR-POR-02 se
    divide en dos filas; la de `http://example.com/` admite evidencia manual con un teléfono
    real mientras CR-TB-09 siga abierta, válida solo para el código del commit anotado (§22.0);
    H-40 la satisface para ea41d50.
  - 0.9.5 (2026-11-06): sin cambios en requisitos (propietario). (1) FR-CON-05 se mide con el
    reloj de la placa: primer `status` con `reset` = `poweron` y `uptime_s` ≤ 25, y la primera
    medida en vivo ≤ 5 s después (CR-TB-10). (2) §3.1 nombra la evidencia manual de §22.0.
    (3) Dependencias: la Fase 1 deja `bench-operator-prompt` y añade `bench-portal-dns`
    (CR-TB-09, con su alternativa manual); la Fase 2 añade `bench-operator-prompt` para los
    cortes. (4) NFR-SEN-01: «instrumento de referencia leído por el operador», no «manual».
    (5) El reinicio del backoff de T08 exige ≥ 4 fallos previos (último intervalo ≥ 8 s).
    (6) La primera fila de FR-POR-02 cubre `/generate_204` y `/hotspot-detect.html`: el 302 en
    host y, en bench, el formulario servido por el portal (el relé sigue la redirección).
    (7) La fila bench de FR-ID-01 reinicia por la línea de reset del banco, no por corte.
  - 0.9.6 (2026-11-06): sin cambios en requisitos (propietario). (1) FR-CON-05: encendido
    estimado = llegada del primer `status` en vivo − `uptime_s` − 2 s, y primera medida en vivo
    ≤ 30 s desde ahí. (2) Cortes de FR-CFG-01: solo mensajes en vivo, suscriptor conectado antes
    del corte. (3) FR-TIME-05 usa el encendido estimado de FR-CON-05. (4) `ext` puede salir como
    `poweron` en el ESP32-S3; en este banco el EN no está cableado al DUT. (5) «Reset posterior»
    = reset por la línea de reset del banco (§22.0). (6) FR-CON-06 en la Fase 2 pasa por T14 o
    T16. (7) §3.1 sin avisos al operador. (8) Nivel manual en las convenciones. (9)
    `last_updated`. (10) §3.2 cita los cuatro contratos con cortes. (11) Límite escrito de la
    fila bench de FR-POR-02. (12) C-HW-* y C-BLD-* pasan a criterio de salida de la Fase 1,
    salvo la fila bench de C-HW-08 (`bench-dual-console`).
  - 0.9.7 (2026-11-09): NFR-SEN-01 y su contrato (propietario, H-77). La referencia vale si
    está contrastada con los sobres del 33 % y del 75 %HR o con la prueba de sal saturada
    (NaCl, 75 %HR); la humedad cuenta con ± 3 %HR. La temperatura se compara y se registra
    como informativa mientras la referencia no esté contrastada en temperatura.
  - 0.9.8 (2026-11-10): puerta de seguridad S1 (propietario, H-81 a H-84), a partir de la
    auditoría de `testing/auditoria-seguridad-fase-2.md`. (1) SEC-04: estado ESPERA y filas
    T24/T25; el portal dura 10 min desde T02 y luego se cierra hasta el siguiente reinicio
    (FR-POR-08, D24). (2) SEC-05: un POST incompleto se corta con 408 (FR-POR-09, D25).
    (3) SEC-06: el DNS y el HTTP del portal solo atienden por la IP del AP (FR-POR-10).
    (4) SEC-07: el STA exige WPA2 como mínimo si hay clave y anuncia PMF (FR-CON-07); el
    test de banco usa un AP gemelo abierto con el SSID de prueba del banco, nunca el de la
    casa (H-83). (5) SEC-10, Fase 3: rollback del bootloader activado (C-BLD-04).
    (6) SEC-11, Fase 3 (H-84): anti-downgrade para las releases `v*` en las dos imágenes
    (FR-OTA-05); las pre-releases `ota-test-*` solo en la imagen de banco y fuera del
    anti-downgrade (FR-OTA-13); URL validada con un análisis estricto (FR-OTA-14);
    verificación del nombre del certificado (FR-OTA-03). NFR-OTA-01 alterna entre dos
    `ota-test-*`; las pruebas OTA corren en la imagen de banco, y las alternativas field
    con producción solo usan releases `v*` (§22.0). (7) Riesgos aceptados y revisión antes
    de cada release (§19.3): SEC-01, SEC-02, SEC-03 y SEC-12 a SEC-15. (8) Puerta S1 en §3.5.
  - 0.9.9 (2026-11-10): verificación de S1 (propietario, H-85, opción A), a partir de
    `testing/verificacion-seguridad-fase-2.md`. (1) SEC-05: además de las 3 esperas, un plazo
    total de 20 s para recibir el cuerpo del POST desde su inicio (FR-POR-09, D25). (2) SEC-04
    (a): con el cierre pendiente (T25), un envío en PORTAL se responde «ocupado» sin probar la
    unión (T26); la ventana de 10 min no cambia. (3) N-02: T24 apaga el AP antes de detener el
    HTTP y el DNS. (4) N-01 y N-03: E14 (`portal: dns detenido` al terminar el DNS en T24;
    `portal: dns no disponible` si no se pudo ligar en T02). (5) SEC-06: el DNS y el HTTP
    atienden solo a clientes de 192.168.4.0/24 dirigidos a 192.168.4.1, y el DNS se liga
    además a la interfaz del AP; lwIP de ESP-IDF 6.0.2 acepta por cualquier interfaz un
    paquete dirigido a una IP propia (host débil, `ip4_input`), comprobado en sus fuentes
    (FR-POR-10).
  - 0.9.10 (2026-11-14): E13 en la imagen de banco (propietario, 2026-11-14, opción a). El nodo
    lee los comandos por la consola primaria (UART0) y también por el USB-Serial/JTAG (FIFO de
    recepción por sondeo, sin driver), porque `bench-serial-write` solo llega al USB-Serial/JTAG.
    La imagen de producción no cambia (C-LOG-02). Sin otros cambios.
  - 0.9.11 (2026-11-15): FR-POR-10 (propietario, 2026-11-15, tras H-83). El DNS del portal aplica
    SEC-06 por consulta con `IP_PKTINFO` (destino 192.168.4.1, interfaz del AP y origen
    192.168.4.0/24) en lugar de ligar el socket a esa IP y a la interfaz con `SO_BINDTODEVICE`,
    porque así ligado no contestaba a un iPhone real. La protección es la misma. Sin otros cambios.
  - 0.9.12 (2026-11-21): robustez ante cortes parciales de red (propietario, H-94; valores de H-95,
    los mismos que AGUA). (1) H1: `wifi_down` incluye la pérdida de la IP (`IP_LOST`) y 60 s asociado
    sin IP (FR-CON-08, E15). (2) H2: con el Wi-Fi asociado y el broker inalcanzable 10 min, una
    reasociación del Wi-Fi sin reiniciar, como máximo una cada 10 min (FR-CON-09, evento
    `broker_ausente`, T27); FR-CON-04 lo exceptúa. (3) §3.6, ronda de robustez de red antes de la
    instalación. El firmware va en la ronda siguiente. Sin otros cambios. Correcciones de texto tras la
    puerta 01 (2026-11-21, propietario): salvedad de §3.6, rig de la fila bench de FR-CON-08 (contrato
    DHCP de 30 s), caso CONECTANDO_WIFI en su núcleo, nota en FR-CON-04 y FR-MED-02, tolerancia de
    FR-CON-09 y orden de T27; los valores aprobados no cambian.
  - 0.9.13 (2026-11-28): aclaración del propietario (2026-11-23) en FR-CON-08: `IP_LOST` solo
    cuenta en los estados que tienen IP (CONECTANDO_BROKER, OPERATIVO y OTA_DESCARGA). ESP-IDF
    6.0.3 emite `IP_EVENT_STA_LOST_IP` unos 120 s después de cada desconexión aunque el nodo nunca
    haya tenido IP; en nodo-agua eso soltaba la asociación cada 120 s (su TC-CON-06, FSD de agua
    0.8.2). En los demás estados se ignora. Contrato host ampliado. Sin otros cambios.
  - 0.9.14 (2026-12-05): faltas G2 y G6 (origen: FSD del tablero 0.9.0 §26.6, decisión del
    propietario de abrirlas en los FSD de agua, seguridad y clima). (1) G2: `status` suma
    `caidas_red`, `caidas_broker` y `ultima_caida` (tipo, inicio, inicio_uptime_s y duracion_s)
    (FR-MQTT-10, FR-MQTT-11; §9.3, D18), con los mismos nombres y criterio que seguridad 0.7.6. Los contadores viven en RAM y vuelven a 0
    solo al reiniciar; los campos de antes no cambian. (2) G6: el servidor SNTP principal sale
    de la configuración del nodo: `sntp_host` si no está vacío y, si lo está, `mqtt_host`, que es
    la Pi del broker y de HA (C-CAJ-01 del tablero); `pool.ntp.org` queda como respaldo
    (FR-TIME-01, FR-TIME-07, FR-TIME-08; D6). Nuevo campo opcional `sntp_host` en el portal
    (§17, FR-POR-03 pasa a 9 campos; C-CFG-01 a 8 campos de cadena). Nada fijo de una casa en
    el firmware. (3) §3.7, ronda de la caja negra. (4) §23, modos de falla de esta ronda (regla
    del propietario). El firmware va en la ronda siguiente. Sin otros cambios.
superseded_requirements: []
open_decisions: []
related_test_baseline: ninguna todavía (testing/test-plan.yaml, propiedad de /build)
```

## Convenciones de este documento

- **Identificadores estables** `FR-<ÁREA>-nn` (funcional), `NFR-<ÁREA>-nn`
  (calidad), `C-<ÁREA>-nn` (restricción) y `T-nn` (fila normativa de la tabla
  de transiciones). Un identificador no se renumera nunca: si un requisito
  queda obsoleto, se marca `deprecated` o `superseded`.
- **Prioridad**: `[Must]`, `[Should]` o `[May]`. Los requisitos se redactan con
  «deberá»; las restricciones, con «debe».
- **Procedencia**: `[user]` (lo dijo el usuario), `[derived]` (consecuencia
  lógica de un requisito `[user]`), `[pack:esp32]` (propuesto por el paquete
  ESP32 y aceptado por el usuario).
- **Estado**: un requisito es `aprobado` salvo que contenga un valor marcado
  **(propuesto, Dnn)**. En ese caso queda `propuesto` hasta que se acepte el valor
  (§4.4). Ningún valor propuesto pasa a normativo de forma implícita. Los
  valores de las decisiones aceptadas (§4.4) llevan su número, no la marca.
- **Contratos de verificación**: cada Must/Should lleva su contrato. Se usa la
  forma compacta (tabla) salvo donde un aprobado erróneo es plausible
  (recuperación, rollback, ausencia de reinicios), donde se usa YAML completo.
  La columna **No debe ocurrir** es obligatoria.
- **Niveles de prueba**: `host` (lógica pura en el PC), `target` (el ESP32-S3
  real), `bench` (dispositivo con pares reales: AP Wi-Fi, broker, HA), `field` (el nodo
  instalado, con los pares reales de la vivienda; solo se observa y se manda,
  nunca se inyectan fallos), `other` (CI o revisión) y `manual` (un teléfono real con
  fecha, commit y pasos anotados; solo como alternativa declarada en un contrato y válida solo
  para su commit). `bench⁺` es `bench` cuyo AP da salida a Internet. Ver §22.0.

---

## 1. Visión general del sistema

### 1.1 Propósito

Nodo de sensado climático interior para una vivienda con Home Assistant. El
mismo firmware sirve en varias propiedades: cada nodo se configura con el
identificador de su sitio (§17) [user]. Un
ESP32-S3 mide temperatura y humedad relativa con un SHT41, calcula el punto de
rocío y publica las tres magnitudes por MQTT cada 60 s. Se configura sin
herramientas mediante un portal cautivo y se actualiza por OTA. Es un piloto:
valida el formato de tópicos y la robustez de conectividad que heredarán los
nodos posteriores.

### 1.2 Usuarios y partes interesadas

| Rol | Interacción |
|---|---|
| Instalador (el propietario) | Flashea el primer firmware, aprovisiona por el portal y lanza las OTA |
| Home Assistant | Consume los tópicos y la configuración de Discovery |
| Mantenedor (persona o agente IA) | Evoluciona el firmware contra este FSD |

### 1.3 Objetivos

- Publicar temperatura, humedad y punto de rocío cada 60 s, con el formato
  `{"v","u","ts"}` [user].
- Aparecer en Home Assistant sin configuración manual (MQTT Discovery) [user].
- Configurarse por portal cautivo, sin credenciales en el código [user].
- Sobrevivir a cortes de Wi-Fi y broker sin reiniciarse en bucle [user].
- Actualizarse por OTA con rollback automático [user].

### 1.4 No-objetivos

- Control de aire acondicionado por IR. Es una fase futura, no especificada
  aquí (§3.4) [user].
- Almacenar lecturas durante las desconexiones para reenviarlas después [user].
- Confidencialidad del tráfico MQTT en la LAN (sin TLS) [user].
- Funcionar a batería o con sueño profundo [user].

### 1.5 Flujo de alto nivel

```text
SHT41 ──I²C──▶ ESP32-S3 ──Wi-Fi/MQTT──▶ Broker (LAN) ──▶ Home Assistant
                  ▲                         │
                  │ HTTPS (OTA pull)        └── cmd/ota (URL) ──▶ nodo
            github.com (releases)
Teléfono ──Wi-Fi AP abierto──▶ portal cautivo (solo sin configuración)
```

---

## 2. Arquitectura del sistema

### 2.1 Arquitectura lógica

Un único firmware con cuatro flujos concurrentes: el **ciclo de medición**
(periódico, independiente de la conectividad), el **gestor de conectividad**
(máquina de estados, §6), el **publicador** (MQTT y Discovery) y el **gestor
OTA** (descarga bajo demanda). El ciclo de medición nunca espera a la red: si
el publicador no está conectado, la lectura se descarta (§5, FR-MED-06).

### 2.2 Plataforma hardware y restricciones que lee el build

| ID | Restricción | Procedencia |
|---|---|---|
| C-HW-01 [Must] | La placa debe ser una **Waveshare ESP32-S3-DEV-KIT-N8R8** con módulo ESP32-S3-WROOM-1 **N8R8** (8 MB de flash y 8 MB de PSRAM): un solo USB-C con un hub interno que expone a la vez el USB-Serial/JTAG nativo (`303a:1001`) y un puente CH343 a UART0 (`1a86:55d3`). | [user] |
| C-HW-02 [Must] | Una unidad con menos de 8 MB de flash no puede ejecutar este firmware; el build debe fijar `esptool` a 8 MB y no autodetectar. | [derived] |
| C-HW-03 [Must] | El firmware no debe requerir PSRAM; debe arrancar y funcionar con la PSRAM deshabilitada. | [derived] (D22) |
| C-HW-04 [Must] | El SHT41 debe conectarse por I²C a **SDA = GPIO8** y **SCL = GPIO9** (D1), con alimentación de 3V3, en la dirección **0x44** (variante SHT41-AD1B). | [user] sensor; pines D1 |
| C-HW-05 [Must] | El bus I²C debe operar a **100 kHz** (D1), con resistencias pull-up en SDA y SCL (las del breakout o externas de 4,7–10 kΩ). | [derived] |
| C-HW-06 [Must] | La alimentación debe ser de 5 V por el USB-C de la placa. | [user] |
| C-HW-07 [Must] | El firmware no debe usar GPIO0, GPIO3, GPIO45, GPIO46 (strapping), GPIO19/20 (USB), GPIO43/44 (UART0, consola de C-HW-08) ni el LED RGB integrado (GPIO38/48, según revisión), para dejarlos libres de efectos de arranque. | [derived] |
| C-HW-08 [Must] | La consola serie primaria debe ser UART0 (a través del CH343), con copia de la salida por USB-Serial/JTAG como consola secundaria. | [user] |

**Tabla de particiones (normativa).** El build debe usar exactamente esta
tabla. Cualquier otra, incluida la que el toolchain aplica por defecto, es un
defecto.

| Nombre | Tipo | Subtipo | Offset | Tamaño |
|---|---|---|---|---|
| nvs | data | nvs | 0x9000 | 0x6000 (24 KB) |
| otadata | data | ota | 0xF000 | 0x2000 (8 KB) |
| phy_init | data | phy | 0x11000 | 0x1000 (4 KB) |
| ota_0 | app | ota_0 | 0x20000 | 0x300000 (3 MB) |
| ota_1 | app | ota_1 | 0x320000 | 0x300000 (3 MB) |

- **C-BLD-01** [Must] [derived] (D2): la tabla de particiones debe
  ser la anterior; termina en 0x620000, dentro de los 8 MB.
- **C-BLD-02** [Must] [derived]: una imagen de aplicación mayor de 0x300000
  bytes (3 MB) no cabe en un slot OTA, y el build debe fallar si se supera.
- **C-BLD-03** [Must] [user]: el firmware debe construirse con **ESP-IDF 6.x**
  para el target `esp32s3`; la versión exacta se fija en el Method y en la CI.
- **C-BLD-04** [Must] [derived] (Fase 3, SEC-10): el bootloader y la aplicación deben
  construirse con el rollback de aplicación activado
  (`CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y`), del que dependen FR-OTA-07 y T23. Cambiar
  el bootloader exige grabar por USB. El anti-rollback por eFuse no se adopta (§19.3).

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| C-HW-01, C-HW-02 | `esptool flash-id` sobre la placa del banco; inspeccionar la cabecera de la imagen de build | El chip informa de 8 MB; la cabecera declara un tamaño de flash de 8 MB | Cabecera con «detect» o con un tamaño distinto de 8 MB; chip que informa de un tamaño distinto de 8 MB | target + other (CI) |
| C-HW-03 | Build con la PSRAM deshabilitada; reset | En ≤ 120 s desde el reset, `con: ARRANQUE -> CONECTANDO_WIFI (fin_arranque)` o `con: ARRANQUE -> PORTAL (fin_arranque)` (§18) | `Guru Meditation` o `abort()` en el log; una segunda línea `boot:` en la ventana | target |
| C-HW-04, C-HW-05 | Firmware de prueba que escanea el bus I²C; arrancar con el SHT41 conectado | Línea `i2c: scan sda=8 scl=9 hz=100000 ack=<lista>` (§18) con 0x44 en la lista | `ack=ninguno`; una lista sin 0x44 | target |
| C-HW-04, C-HW-05 | Revisión de la configuración del driver I²C en el código, más grep en la CI | SDA = GPIO8, SCL = GPIO9 y 100 kHz en la única configuración del bus | Otros pines u otra frecuencia configurados para el bus del SHT41 | other (revisión + CI con grep) |
| C-HW-06 | Revisión del montaje | Alimentación por el USB de 5 V | Alimentación externa por los pines 5V o 3V3 | other (revisión) |
| C-HW-07 | Revisión de las configuraciones de GPIO en el código (lista de pines usados) | Ningún pin de la lista prohibida | Uso de GPIO0/3/19/20/38/43/44/45/46/48 | other (revisión + CI con grep) |
| C-HW-08 | Revisar `sdkconfig.defaults` | Consola primaria UART0 y secundaria USB-Serial/JTAG | Consola primaria en USB-Serial/JTAG; sin consola secundaria | other (revisión) |
| C-HW-08 | Reset; leer a la vez los dos devnodes del slot (`bench-dual-console`) | La línea `boot:` (§18) aparece en ambos | Log solo en uno de los dos | bench |
| C-BLD-01 | `gen_esp32part.py` sobre la tabla de la imagen | Coincide fila a fila con la tabla de §2.2 | Tabla por defecto del toolchain | other (CI) |
| C-BLD-02 | Build de una imagen de 3 MB + 1 byte (prueba de la regla) | El build falla con un mensaje de tamaño | Que la imagen se genere | other (CI) |
| C-BLD-03 | Log de la CI | ESP-IDF v6.x, target esp32s3 | Otra versión mayor | other (CI) |
| C-BLD-04 | `sdkconfig` generado de cada imagen de la CI | `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y` | «is not set» | other (CI) |

### 2.3 Arquitectura software

- Tareas FreeRTOS: medición, conectividad y publicación, y OTA (solo durante
  una descarga). La pila Wi-Fi, el cliente MQTT y el servidor HTTP del portal
  corren en las tareas propias de ESP-IDF.
- **Persistencia.** Solo la configuración (§17) en NVS y el estado de la imagen
  OTA en `otadata`. Contadores, backoff y estado de conexión son volátiles y se
  reinician en cada arranque.
- **Modelo de actualización.** Dos slots OTA con validación de la imagen nueva
  y rollback del bootloader (§12).

### 2.4 Capas de componentes

Dependencia estricta en un solo sentido: cada capa usa solo las que tiene
debajo. La frontera entre L0 y L1 es de propiedad: L1 es código propio
(drivers, handlers y codificadores); L0 son bibliotecas de ESP-IDF que se
configuran y usan, pero no se implementan.

```text
┌──────────────────────────────────────────────────────────────────────────┐
│ L2 Lógica de aplicación                                                  │
│   [Ciclo de medición + punto de rocío] [Gestor de conectividad] [Política OTA] │
├──────────────────────────────────────────────────────────────────────────┤
│ L1 Interfaces                                                            │
│   [Driver SHT41] [Publicador MQTT] [Discovery HA] [Portal cautivo]       │
│   [Receptor de comandos OTA]                                             │
├──────────────────────────────────────────────────────────────────────────┤
│ L0 Fundación                                                             │
│   [Wi-Fi STA/AP + DNS] [Cliente esp-mqtt] [esp_https_ota + bootloader]   │
│   [NVS] [SNTP] [Driver I²C maestro] [FreeRTOS + TWDT]                    │
└──────────────────────────────────────────────────────────────────────────┘
```

| Capa | Componente | Capítulo |
|---|---|---|
| L2 | Ciclo de medición y punto de rocío | §5 |
| L2 | Gestor de conectividad (máquina de estados) | §6 |
| L2 | Política OTA | §7 |
| L1 | Driver SHT41 | §8 |
| L1 | Publicador MQTT | §9 |
| L1 | Discovery de Home Assistant | §10 |
| L1 | Portal cautivo | §11 |
| L1 | Receptor de comandos OTA | §12 |
| L0 | Wi-Fi, DNS, MQTT, HTTPS OTA, NVS, SNTP, I²C, FreeRTOS/TWDT | §13–§15 |

La correspondencia de estas capas con el código fuente es HOW y está en
`docs/Method/project/arquitectura.md`.

---

## 3. Fases de implementación

Cada fase se entra solo con lo que entregaron las anteriores.

### 3.1 Fase 1 — Fundación: medir y aprovisionar

- **Alcance.** Driver SHT41, ciclo de medición, punto de rocío, identidad,
  configuración en NVS, portal cautivo, Wi-Fi STA con backoff y tabla de
  particiones.
- **Entregables.** Un firmware que, sin configuración, abre el portal; una vez
  aprobado, se une al Wi-Fi y registra las tres medidas por consola serie cada
  60 s.
- **Criterios de salida.** Pasan FR-SEN-01, FR-SEN-02, FR-MED-03…05, FR-ID-01,
  FR-POR-* (la fila de FR-POR-02 con `http://example.com/` se cumple con la evidencia manual
  de §22.0 mientras CR-TB-09 siga abierta; H-40 la satisface para su commit), FR-CON-02 (host,
  y la fila Wi-Fi con el AP apagado desde el arranque), FR-CON-06 (con el AP apagado desde el
  arranque),
  NFR-SEC-01, C-CFG-01, C-LOG-01, FR-LOG-02 (fila del receptor), las filas T01–T07, T09 y T10, y T08 en su
  transición, su línea `con:` y «no abrir el AP». La fila de cortes de alimentación de
  FR-CFG-01 es de la Fase 2: se observa con `status` (CR-TB-10). También pasan C-HW-01…08 y
  C-BLD-01…03 (§2.2), salvo la fila bench de C-HW-08 (`bench-dual-console`, que el banco no
  ofrece).
  Todo se verifica en host, en target, en bench sin broker ni salida a Internet (log serie, AP
  del banco y su corte, escaneo Wi-Fi y portal manejados por el banco y receptor UDP) y en
  other (CI y revisión), más la evidencia manual de §22.0 para la fila de
  `http://example.com/` de FR-POR-02; nada requiere MQTT.
- **Dependencias.** Hardware (Waveshare ESP32-S3-DEV-KIT-N8R8 y SHT41) y el harness del
  proyecto (`/harness`). No depende de ninguna fase anterior. Sus criterios de salida
  necesitan estas capacidades de `testing/test-plan.yaml` [derived]: `bench-driver`,
  `bench-flash`, `bench-serial-monitor`, `bench-wifi-ap`, `bench-wifi-ap-outage`,
  `bench-portal-driver`, `bench-udp-log-receiver`, `bench-portal-dns` (CR-TB-09; mientras
  siga en `no`, su fila de FR-POR-02 se cumple con la evidencia manual), `hosted-ci`,
  `dut-board` y `sht41-wiring`.

### 3.2 Fase 2 — Telemetría: MQTT y Home Assistant

- **Alcance.** SNTP, publicador MQTT, LWT, `status` con diagnóstico, Discovery,
  recuperación de broker y Wi-Fi, watchdog y ausencia de reinicios por
  conectividad.
- **Entregables.** Las tres entidades aparecen en Home Assistant y se recuperan
  solas tras cortes.
- **Criterios de salida.** Pasan FR-MQTT-01…08, FR-HA-*, FR-MED-01, -02 y -06,
  FR-SEN-03, NFR-SEN-01, FR-CON-01, FR-CON-02 (fila bench de MQTT), FR-CON-03, -04 y -05,
  FR-CON-06 (con el AP apagado después de conectar: pasa por T14 o T16), FR-CFG-01 (fila de cortes
  de alimentación),
  FR-TIME-*, NFR-WDT-01, FR-SEC-03, FR-LOG-01, FR-LOG-02 (fila de captura), FR-LOG-03,
  C-LOG-02, la fila T08 en el arranque de SNTP y del cliente MQTT, en el reinicio del
  backoff de Wi-Fi (se observa tras T14) y en «no publicar por MQTT antes de T11», y las
  filas T11–T16.
- **Dependencias.** Fase 1: la configuración del broker llega por el portal y
  la conexión, por el Wi-Fi de la Fase 1. Además, salida a Internet desde la
  red de prueba para SNTP con `pool.ntp.org` (FR-TIME-*, FR-MQTT-03; §22.0,
  capacidad `bench-ap-internet`): es la misma que necesita la Fase 3. Sus
  criterios de salida necesitan, además de las capacidades de la Fase 1, estas
  [derived]: `bench-mqtt-broker`, `bench-broker-outage`, `bench-operator-prompt` (cortes de
  alimentación: FR-CFG-01, FR-CON-05, FR-MQTT-05 y FR-TIME-03), `bench-ap-internet`
  (CR-TB-01), `bench-sntp-block` (CR-TB-02), `bench-mqtt-auth` (CR-TB-03),
  `bench-traffic-capture` (CR-TB-04), `bench-serial-write` (comandos de E13, §18),
  `home-assistant-test`, `reference-instrument` y `sda-disconnect`. Mientras alguna siga
  en `no`, los contratos que la usan quedan bloqueados y la fase no puede salir [user].

### 3.3 Fase 3 — Actualización OTA

- **Alcance.** Receptor de comandos OTA, política de hosts, descarga HTTPS,
  validación de imagen y rollback.
- **Entregables.** Actualización desde una release de GitHub con un comando
  MQTT, y rollback automático si la imagen nueva no alcanza OPERATIVO.
- **Criterios de salida.** Pasan FR-OTA-*, NFR-OTA-01, FR-MQTT-09, NFR-SEC-02,
  C-BLD-04, FR-CFG-01 (fila de OTA) y las filas T17–T23.
- **Dependencias.** Salida a Internet desde la red de prueba (§22.0, capacidad
  `bench-ap-internet`, o el nivel field como alternativa). Fase 2, porque el comando llega por MQTT y la validación de
  la imagen exige alcanzar OPERATIVO. Además, al menos una release publicada en
  GitHub con una versión distinta a la instalada, que la CI del proyecto
  (`/harness`, setup-action) produce. Sus criterios de salida necesitan
  [derived]: las capacidades de la Fase 2 que usan sus contratos
  (`bench-mqtt-broker`, `bench-broker-outage`, `bench-wifi-ap-outage`,
  `bench-serial-monitor` y la línea de reset del banco para el reset posterior), `bench-ap-internet` (CR-TB-01), `github-test-releases` y `bench-dns-override`
  (CR-TB-05), que incluye el servidor HTTPS con certificado autofirmado al que resuelve.
  Con el nivel field (`field-site`) en lugar de `bench-ap-internet` solo se cierran los
  contratos marcados «alt. field»; FR-OTA-08 y T22 siguen necesitando bench⁺ [user].

### 3.4 Fase futura — Emisor IR (no especificada)

El control de un aire acondicionado por IR se especificará con un delta de
este FSD (`/define update`). Nada de este documento lo presupone. No hay pines
reservados ni tópicos de comando definidos para él.

### 3.5 Puerta de seguridad S1 (entre la Fase 2 y la Fase 3)

- **Origen.** Auditoría de seguridad de cierre de la Fase 2
  (`testing/auditoria-seguridad-fase-2.md`), decisiones H-81 a H-84 [user].
- **Criterios de salida.** Antes de empezar la Fase 3 pasan FR-POR-08, FR-POR-09,
  FR-POR-10, FR-CON-07 y las filas T24, T25 y T26, y la regresión de banco de la Fase 1 y
  de la Fase 2 que toque el cambio. Los cambios de la CI de SEC-08 y SEC-09 se
  comprueban en la propia CI. SEC-10 y SEC-11 son requisitos de la Fase 3
  (C-BLD-04, FR-OTA-05, FR-OTA-13, FR-OTA-14, FR-OTA-03) y no se implementan en S1.
  La verificación independiente de S1 (`testing/verificacion-seguridad-fase-2.md`, H-85)
  añadió en 0.9.9 el plazo total del POST, T26, E14 y el filtro por subred de FR-POR-10.
- **Salvedad.** Cambiar `components/portal` caduca la evidencia manual H-51 de
  FR-POR-02 (§22.0). La prueba con el teléfono se repite una sola vez al final de la
  Fase 3, con las demás pruebas físicas de esa fase (H-83); hasta entonces FR-POR-02
  queda con la evidencia caducada, declarada como salvedad.

### 3.6 Ronda de robustez de red (antes de la instalación, H-94)

- **Origen.** Análisis de cortes parciales (`testing/analisis-cortes-parciales.md`, huecos H1 y H2),
  aprobado en H-94, con los valores de H-95 [user].
- **Alcance.** FR-CON-08, FR-CON-09, el evento `broker_ausente`, la fila T27 y la línea E15.
- **Criterios de salida.** Pasan los contratos de FR-CON-08, FR-CON-09 y T27 de §6.6 (salvo la fila
  bench de FR-CON-08 mientras `bench-dhcp-off` no exista: salvedad declarada abajo), y la
  regresión de banco de conectividad (T08–T16, FR-CON-01 a FR-CON-04) sobre el mismo firmware.
- **Dependencias.** La fila bench de FR-CON-08 necesita apagar solo el DHCP del AP del banco
  (`bench-dhcp-off`, CR-TB-24, próxima ronda del fork). Hasta que exista, esa fila queda
  bloqueada por el banco y se declara como salvedad; las filas host y la de FR-CON-09 no
  dependen de ella.

### 3.7 Ronda de la caja negra: caídas sin reinicio y hora local (G2, G6)

- **Origen.** FSD del tablero 0.9.0 §26.6 (faltas G2 y G6), abiertas en este FSD por decisión del
  propietario (2026-12-05) [user]. HA guarda la causa de cada falla (A-32, «caja negra»).
- **Alcance.** FR-MQTT-10, FR-MQTT-11 y los 3 campos nuevos de §9.3; FR-TIME-01 enmendado,
  FR-TIME-07 y FR-TIME-08; el campo `sntp_host` (§17) con FR-POR-03, FR-POR-04 y C-CFG-01.
- **Nivel por riesgo.** IMPORTANTE (caja negra A-32): CI y prueba corta de banco. No pide 24 h
  (no cambia ESP-IDF, Wi-Fi, MQTT ni el watchdog; del reloj solo cambia el servidor al que se
  pide la hora). Si el propietario lo cuenta como cambio del reloj, se añade la 24 h.
- **Criterios de salida.** Pasan las filas host y bench⁺ de FR-MQTT-10 y FR-MQTT-11, las host,
  other y bench⁺ de FR-TIME-07 y FR-TIME-08, y las de FR-POR-03 (9 campos), FR-POR-04 y C-CFG-01 (8 campos de cadena);
  más la regresión corta de banco de hora y conectividad (TC-TIME-03…06, TC-CON-19) sobre el
  mismo firmware.
- **Dependencias.** La fila bench de FR-TIME-07 necesita un servidor NTP en la red del AP del
  banco (`bench-ntp-lan`, petición al banco CR-TB-33). Hasta que exista,
  esa fila queda bloqueada y se declara como salvedad; la cubre la fila field (casa sin
  internet, FR-CAJ-T3 del tablero).

---

## 4. Riesgos, supuestos y dependencias

### 4.1 Riesgos

| Riesgo | Prob. | Impacto | Mitigación |
|---|---|---|---|
| El autocalentamiento de la placa sesga la temperatura | Alta | Medio | Montar el SHT41 separado de la placa (manual §2); NFR-SEN-01 lo detecta |
| Al pasar el AP al canal del router durante la prueba de unión, el teléfono se desconecta y no ve la página de resultado | Media | Bajo | Si la unión tiene éxito, el AP desaparece y el nodo reinicia, lo que ya indica éxito; si falla, el AP sigue y la página de error se ve al recargar (§11) |
| GitHub cambia los hosts de redirección de los assets de release (ya migró de `objects.` a `release-assets.githubusercontent.com`) | Media | Medio | La OTA se rechaza de forma segura con `rechazado:host` (FR-OTA-02), lo que hace visible el cambio; la lista se amplía con un delta del FSD y se flashea por USB una vez |
| Una cuenta de GitHub comprometida publica un firmware malicioso | Baja | Alto | Riesgo aceptado: no hay firma de imagen (§19) |
| Un atacante en la LAN lee las credenciales MQTT o falsea medidas | Media | Bajo | Riesgo aceptado: MQTT sin TLS en la LAN [user] |
| Una configuración de broker errónea deja el nodo reintentando para siempre | Media | Medio | El diagnóstico del broker lo muestra ausente; se reaprovisiona borrando la NVS por USB (manual) |
| Sin acceso a Internet no hay SNTP | Baja | Bajo | Desde 0.9.14 la hora la da la Pi del broker (FR-TIME-07) y `pool.ntp.org` es solo el respaldo. Si no contesta ninguno, se publica con `ts: null` y `hora_valida: false` (FR-TIME-03, §9.3); la medición y la publicación no se detienen (FR-TIME-05) |
| Tras una OTA con el Wi-Fi caído, una imagen buena se revierte por no validarse a tiempo | Baja | Bajo | Se reintenta la OTA cuando vuelva el Wi-Fi |

### 4.2 Supuestos

- La LAN doméstica tiene un broker MQTT accesible por usuario y contraseña en
  un puerto TCP sin TLS (por defecto 1883) [user].
- Home Assistant usa el prefijo de Discovery `homeassistant` [user] (es el valor
  por defecto de HA).
- El router Wi-Fi es de 2,4 GHz, WPA2-PSK o abierto [user] (el ESP32-S3 no
  soporta 5 GHz).
- La LAN tiene salida a Internet para descargar desde GitHub [user]. Para la hora
  no hace falta: la da la Pi del broker (FR-TIME-07, C-CAJ-01 del tablero) y
  `pool.ntp.org` solo es el respaldo (0.9.14).

### 4.3 Explícitamente fuera de alcance

| Elemento | Origen |
|---|---|
| Buffer de lecturas offline (en RAM o flash) y reenvío | Rechazado por el usuario |
| OTA push (endpoint HTTP en el nodo) | Rechazado por el usuario |
| TLS hacia el broker | Rechazado por el usuario; riesgo aceptado |
| Secure Boot v2 y firma de imagen | Rechazado por el usuario; riesgo aceptado |
| Cifrado de flash/NVS | No justificado por el perfil (§19); riesgo aceptado |
| Botón BOOT para reabrir el portal con el nodo configurado | Propuesto por pack:esp32, no aceptado. Para reaprovisionar se borra la NVS por USB |
| Log por UDP en la imagen de producción | Rechazado por el usuario; solo existe en la imagen de banco (§18, C-LOG-01) |
| Emisor IR para aire acondicionado | Fase futura [user] |

### 4.4 Decisiones de valores

D1–D25 están **aceptadas** por el propietario y son normativas. No hay
decisiones abiertas.

| # | Valor | Requisitos |
|---|---|---|
| D1 | Pines I²C SDA=GPIO8, SCL=GPIO9; 100 kHz | C-HW-04, C-HW-05 |
| D2 | Tabla de particiones de §2.2 | C-BLD-01 |
| D3 | Tolerancia del periodo: 60 s ± 1 s | FR-MED-01 |
| D4 | Redondeo a 1 decimal en las tres medidas | FR-MED-05 |
| D5 | Nombres de medida `temperatura`, `humedad`, `punto_rocio`; unidades `°C`, `%`, `°C` | FR-MQTT-01, FR-MQTT-02 |
| D6 | `ts` en segundos Unix UTC del instante de medida; servidor principal `sntp_host` o, vacío, `mqtt_host`, y respaldo `pool.ntp.org` (G6, propietario 2026-12-05); primera sincronización ≤ 30 s con el principal y ≤ 75 s si solo contesta el respaldo; resincronización cada 1 h. La regla de `null` y la prohibición de 1970 son [user] | FR-MQTT-03, FR-TIME-01, FR-TIME-04, FR-TIME-07, FR-TIME-08 |
| D7 | Medidas retained con QoS 0; `status` retained con QoS 1; keepalive 60 s | FR-MQTT-04, FR-MQTT-05 |
| D8 | Backoff 1 s ×2 hasta un techo de 60 s | FR-CON-02 |
| D9 | Plazos: arranque → 1.ª publicación ≤ 30 s; vuelta del Wi-Fi → ≤ 90 s; vuelta del broker → ≤ 75 s | FR-CON-03, -04, -05 |
| D10 | Identificador `clima-` + 3 últimos bytes de la MAC STA | FR-ID-01 |
| D11 | Validación de campos del portal (§17) y regex de zona `^[a-z0-9_-]{1,32}$` | FR-POR-04 |
| D12 | Prueba de unión del portal ≤ 20 s; reinicio tras guardar ≤ 5 s | FR-POR-05, FR-POR-06 |
| D13 | `expire_after` = 180 s en Discovery | FR-HA-03 |
| D14 | Hosts OTA permitidos: `github.com` y `release-assets.githubusercontent.com` (verificados contra la cadena real, §7.3); máximo 3 redirecciones | FR-OTA-02 |
| D19 | Restringir la URL inicial a `https://github.com/rafaelrodWebpos/villa-nodo-clima-piloto/releases/download/`, fijada en el build | FR-OTA-11 |
| D15 | Validación de imagen nueva ≤ 300 s; versión nueva visible ≤ 120 s | FR-OTA-06, FR-OTA-07 |
| D16 | Timeout del watchdog de tareas: 30 s | NFR-WDT-01 |
| D17 | Exactitud frente a referencia: ± 0,5 °C y ± 3 %HR | NFR-SEN-01 |
| D18 | Campos y periodo del diagnóstico en `status` (§9.3); desde 0.9.14, también `caidas_red`, `caidas_broker` y `ultima_caida` (G2, propietario 2026-12-05) | FR-MQTT-08, FR-MQTT-10, FR-MQTT-11 |
| D20 | `ota_repo` = `rafaelrodWebpos/villa-nodo-clima-piloto`. Es público y no identifica el lugar de instalación | FR-OTA-11 |
| D21 | Límites de T01 (configuración → STA en ≤ 2 s) y de T02 (sin configuración → AP en ≤ 10 s) | T01, T02 |
| D22 | El firmware no requiere PSRAM (permite usar la variante N8) | C-HW-03 |
| D24 | Duración del portal: 10 min desde T02; después, ESPERA hasta el siguiente reinicio (H-82, opción A) | FR-POR-08, T24, T25 |
| D25 | POST del portal: 3 esperas de lectura consecutivas sin datos (5 s cada una, la de `esp_http_server`) o 20 s desde el inicio del cuerpo, lo primero que llegue → 408 | FR-POR-09 |
| D23 | Identificador de sitio configurable `sitio`, regex `^[a-z0-9_-]{1,32}$`, sin valor por defecto, primer nivel de los tópicos; `device.name` de Discovery = «Clima <sitio> <zona>»; `unique_id` sin el sitio [user] (2026-11-02) | FR-MQTT-01, FR-HA-02, FR-POR-03, C-CFG-01 |

---

# Parte A — Lógica de aplicación (L2)

## 5. Ciclo de medición y punto de rocío

### 5.1 Propósito

Disparar una lectura del SHT41 cada 60 s, calcular el punto de rocío y
entregar las medidas válidas al publicador. Funciona en todos los estados de
conectividad salvo ARRANQUE (§6).

### 5.2 Requisitos

- **FR-MED-01** [Must] [user]: el nodo deberá iniciar un ciclo de medición
  cada 60 s **± 1 s**, medidos con reloj monotónico e
  independientemente del estado de conectividad.
- **FR-MED-02** [Must] [user]: el nodo deberá ejecutar el ciclo de medición en
  los estados PORTAL, VALIDANDO, CONECTANDO_WIFI, CONECTANDO_BROKER, OPERATIVO
  y OTA_DESCARGA; la evidencia es el contador `lecturas` del diagnóstico
  (§9.3).
- **FR-MED-03** [Must] [user]: el nodo deberá calcular el punto de rocío con
  la fórmula de Magnus (constantes de Sonntag, §5.4) con un error ≤ 0,1 °C
  respecto a la fórmula de referencia en doble precisión, para T ∈ [−10, 50] °C
  y HR ∈ [1, 100] %.
- **FR-MED-04** [Must] [derived]: el nodo no deberá publicar el punto de rocío
  de un ciclo en el que la temperatura o la humedad sean inválidas (FR-SEN-02),
  o en el que la HR sea ≤ 0 %.
- **FR-MED-05** [Must] [derived]: el campo `v` deberá redondearse a **1
  decimal**, alejando de cero los empates.
- **FR-MED-06** [Must] [user]: una lectura tomada mientras el nodo no está en
  OPERATIVO no deberá publicarse nunca; al entrar en OPERATIVO, solo se
  publicará la lectura válida más reciente de cada medida.

### 5.3 Contratos de verificación

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| FR-MED-01 | OPERATIVO; capturar 11 mensajes consecutivos de `temperatura` recibidos en vivo (retain = 0) | Los 10 intervalos entre llegadas están en [59, 61] s | Deriva acumulada > 2 s en 10 ciclos; dos publicaciones en el mismo ciclo | bench |
| FR-MED-02 | Broker detenido 10 min | Entre el último `status` previo al corte y el primero posterior, Δ`lecturas` = ⌊Δ`uptime_s`/60⌋ ± 1. Con 10 min de broker detenido es normal una reasociación por FR-CON-09 (`broker_ausente`, T27): no es un fallo de esta prueba | `lecturas` sin cambio; reinicio del nodo (uptime menor) | bench |
| FR-MED-03 | Tabla de 200 pares (T, HR) en la rejilla del rango, incluidos los extremos | \|Td − Td_ref\| ≤ 0,1 °C en todos | NaN o infinito para HR ∈ [1, 100] | host |
| FR-MED-04 | Entrada con HR = 0 y entrada con T inválida | La salida es «no publicar punto_rocio» | Que se publique punto_rocio con 0, NaN, −273 o el valor anterior | host |
| FR-MED-05 | Entradas en float32: 21,45 · −0,05 · 21,449 · 99,96 | 21,5 · −0,1 · 21,4 · 100,0 | Más de 1 decimal en el JSON; `v` como string | host |
| FR-MED-06 | Broker detenido 5 min; luego se restablece; suscriptor en `<sitio>/#` con retained descartados | En la ventana [`status` online de la reconexión, +5 s] llega exactamente 1 mensaje por medida, con `ts` ≤ 60 s anterior a la llegada | Ráfaga de mensajes con `ts` de la ventana sin conexión | bench⁺ |

### 5.4 Algoritmo

```text
γ(T, HR) = ln(HR/100) + (b·T)/(c + T)      b = 17.62, c = 243.12 °C
Td       = c·γ / (b − γ)
```

Cada ciclo: leer el SHT41 → si la lectura es válida, calcular Td → redondear
→ si el estado es OPERATIVO, publicar `temperatura`, `humedad` y `punto_rocio`,
en ese orden; si no, descartar → incrementar `lecturas` si la lectura fue
válida, o `err_sensor` si no lo fue.

## 6. Gestor de conectividad (máquina de estados)

### 6.1 Propósito

Llevar el nodo del arranque a OPERATIVO y mantenerlo ahí, recuperándose de
pérdidas de Wi-Fi y de broker **sin reiniciarse** [user].

### 6.2 Estados

| Estado | Significado | Persistente |
|---|---|---|
| ARRANQUE | Inicialización; dura hasta leer la NVS | No |
| PORTAL | Sin configuración válida; el AP y el portal están activos | No (se deriva de la NVS) |
| VALIDANDO | El portal recibió un formulario válido; el nodo prueba la unión STA | No |
| CONECTANDO_WIFI | Configurado; el STA se intenta unir con backoff | No |
| CONECTANDO_BROKER | Wi-Fi con IP; el cliente MQTT se intenta conectar con backoff | No |
| OPERATIVO | MQTT conectado; se publican las medidas | No |
| OTA_DESCARGA | Descarga y escritura de una imagen en curso | No |
| ESPERA | Sin configuración válida y con el portal cerrado por tiempo (FR-POR-08): sin AP, sin DNS y sin HTTP; el ciclo de medición sigue. Solo se sale con un reinicio (reset o corte de alimentación) | No |

Región ortogonal **Validación de imagen**: `PENDIENTE` (primer arranque de una
imagen recién instalada) → `VÁLIDA`. Su estado persiste en `otadata`.

### 6.3 Tabla de transiciones (normativa)

Todas las filas son requisitos [Must]. Procedencia: [user] para la ausencia de
reinicios y los reintentos; [derived] para el resto. Los plazos proceden de §4.4.

| ID | Estado | Evento | Guarda | Siguiente | Acción | Límite | No debe ocurrir |
|---|---|---|---|---|---|---|---|
| T01 | ARRANQUE | fin_arranque | Configuración válida en NVS | CONECTANDO_WIFI | Arrancar el STA y el ciclo de medición | 2 s (D21) | Abrir el AP |
| T02 | ARRANQUE | fin_arranque | No hay configuración válida | PORTAL | Arrancar el AP, el DNS, el HTTP y el ciclo de medición | 10 s (D21) | Intentar el STA |
| T03 | PORTAL | envío | Algún campo inválido (§17) | PORTAL | Responder con un error por campo | 1 s | Escribir en la NVS |
| T04 | PORTAL | envío | Todos los campos válidos | VALIDANDO | Probar la unión STA (AP+STA) con los datos del formulario | 1 s hasta iniciar la prueba de unión | Escribir en la NVS |
| T05 | VALIDANDO | wifi_up | — | ARRANQUE (reinicio) | Persistir la configuración, responder con éxito y reiniciar | 5 s | Reiniciar sin haber persistido |
| T06 | VALIDANDO | wifi_down o 20 s sin IP | — | PORTAL | Responder «no se pudo conectar» y descartar los datos | 20 s | Persistir; apagar el AP |
| T07 | VALIDANDO | envío | — | VALIDANDO | Responder «ocupado» | 1 s | Iniciar una segunda prueba |
| T08 | CONECTANDO_WIFI | wifi_up | — | CONECTANDO_BROKER | Reiniciar el backoff de Wi-Fi; arrancar SNTP y el cliente MQTT | 1 s | Publicar por MQTT antes de T11; abrir el AP |
| T09 | CONECTANDO_WIFI | wifi_down (intento fallido) | — | CONECTANDO_WIFI | Programar un reintento con el backoff (FR-CON-02) | 1 s para programarlo; el intento, al vencer el backoff de FR-CON-02 (±10 %) | Reiniciar el nodo; abrir el AP |
| T10 | CONECTANDO_WIFI | backoff | — | CONECTANDO_WIFI | Lanzar un intento de unión | ≤ 1 s tras vencer el backoff | Dos intentos de unión a la vez; abrir el AP |
| T11 | CONECTANDO_BROKER | mqtt_up | — | OPERATIVO | Publicar `status` online, luego Discovery, luego las medidas más recientes; reiniciar el backoff MQTT; si la imagen está PENDIENTE, marcarla VÁLIDA | 5 s | Publicar medidas antes que `status` |
| T12 | CONECTANDO_BROKER | mqtt_down (intento fallido) | — | CONECTANDO_BROKER | Programar un reintento con el backoff | 1 s para programarlo; el intento, al vencer el backoff MQTT de FR-CON-02 (±10 %) | Reiniciar el nodo; desconectar el Wi-Fi |
| T13 | CONECTANDO_BROKER | backoff | — | CONECTANDO_BROKER | Lanzar un intento de conexión MQTT | ≤ 1 s tras vencer el backoff MQTT | Dos conexiones MQTT a la vez; desconectar el Wi-Fi |
| T14 | CONECTANDO_BROKER | wifi_down | — | CONECTANDO_WIFI | Detener los intentos MQTT; programar un reintento Wi-Fi | 1 s | Reiniciar el nodo |
| T15 | OPERATIVO | mqtt_down | — | CONECTANDO_BROKER | Programar un reintento MQTT | 1 s | Reiniciar el nodo; desconectar el Wi-Fi |
| T16 | OPERATIVO | wifi_down | — | CONECTANDO_WIFI | Programar un reintento Wi-Fi | 1 s | Reiniciar el nodo |
| T17 | OPERATIVO | cmd_ota | Payload conforme a §12.1 (FR-OTA-09), URL inicial bien formada (FR-OTA-14), con esquema y host permitidos (FR-OTA-02) y con la ruta del repo (FR-OTA-11, FR-OTA-13) | OTA_DESCARGA | Iniciar la descarga; diagnóstico `ota` = `en_curso` | 2 s | Aceptar un segundo cmd_ota durante la descarga; marcar arrancable el slot nuevo antes de verificar la imagen completa |
| T18 | OPERATIVO | cmd_ota | Incumple alguna regla de la guarda de T17, evaluadas en el orden payload → host → ruta; el motivo es la primera que falla | OPERATIVO | Publicar `status` con `ota` = `rechazado:payload`, `rechazado:host` o `rechazado:ruta` | 2 s | Descargar; cambiar de partición |
| T19 | OTA_DESCARGA | ota_ok | — | ARRANQUE (reinicio) | Publicar `status` con `ota` = `ok`, publicar `offline` y reiniciar en el nuevo slot | 5 s | Reiniciar sin cambiar de slot |
| T20 | OTA_DESCARGA | ota_err | — | OPERATIVO | Publicar `status` con `ota` = `error:<motivo>` (redirecciones, FR-OTA-02; TLS, FR-OTA-03; imagen, FR-OTA-05; http y red, FR-OTA-12), `rechazado:host` (un salto de redirección a un host no permitido o mal formado, FR-OTA-02, FR-OTA-14), `rechazado:misma_version` o `rechazado:version_anterior` (FR-OTA-05); conservar la imagen en ejecución | 2 s | Reiniciar; marcar el slot nuevo como arrancable |
| T21 | OTA_DESCARGA | cmd_ota | — | OTA_DESCARGA | Publicar `ota` = `rechazado:ocupado` | 2 s | Abortar o reiniciar la descarga en curso |
| T22 | OTA_DESCARGA | mqtt_down o wifi_down | — | CONECTANDO_BROKER o CONECTANDO_WIFI, según el evento | Abortar la descarga; conservar la imagen en ejecución; diagnóstico `ota` = `error:red` (FR-OTA-12; la línea `ota: estado error:red` se escribe en el momento del cambio y el `status` se publica al volver a OPERATIVO, FR-MQTT-09) | 2 s | Reiniciar; activar una imagen parcial |
| T23 | (Validación) PENDIENTE | 300 s sin T11 desde el arranque | — | Reinicio → rollback | Reiniciar; el bootloader arranca la imagen anterior | 300 s | Seguir con la imagen no validada |
| T24 | PORTAL | portal_vence (10 min desde T02, D24) | — | ESPERA | Apagar el AP y, después, detener el HTTP y el DNS del portal (E14) | 2 s | Mantener el AP o el HTTP; escribir en la NVS; reiniciar |
| T26 | PORTAL | envío | El portal ya venció y su cierre está pendiente (T25) | PORTAL | Responder «ocupado» sin validar ni probar la unión; el cierre (T24) llega en ≤ 2 s | 1 s | Iniciar una prueba de unión; escribir en la NVS; alargar la ventana de 10 min |
| T25 | VALIDANDO | portal_vence | — | VALIDANDO | Aplazar el cierre: la prueba de unión en curso sigue; si termina por T05, el nodo guarda y reinicia; si termina por T06, `portal_vence` se vuelve a emitir al llegar a PORTAL y se aplica T24 | — | Interrumpir la prueba de unión; responder «no se pudo conectar» por el cierre |
| T27 | CONECTANDO_BROKER | broker_ausente | — | CONECTANDO_WIFI | Detener los intentos MQTT, desasociar el STA y lanzar un intento de unión con el backoff de Wi-Fi a 1 s (FR-CON-09) | 1 s | Reiniciar el nodo; abrir el AP; volver a PORTAL |

**Acciones globales.** Si salta el watchdog de tareas (NFR-WDT-01), el nodo se
reinicia desde cualquier estado. Es el único reinicio no ordenado por T05, T19
o T23.

**Eventos de red (0.9.12, H-94).**
- `wifi_down` es la desasociación del STA, la pérdida de su IP (`IP_LOST`) o 60 s asociado sin
  obtener IP (FR-CON-08). En los dos últimos casos el nodo desasocia el STA antes de aplicar la fila
  de `wifi_down` del estado (T09, T14, T16 o T22) y escribe E15. En VALIDANDO sigue valiendo
  el plazo propio de 20 s sin IP de T06.
- `broker_ausente` se emite cuando el nodo lleva 600 s seguidos en CONECTANDO_BROKER desde su
  última entrada en ese estado (FR-CON-09). El temporizador se arma al entrar en
  CONECTANDO_BROKER y se cancela al salir.

### 6.4 Completitud (estado × evento)

`Tnn` = la fila que lo trata · `ign` = se ignora y se registra a nivel debug ·
`imp` = imposible por construcción (motivo al pie).

| Estado \ Evento | fin_arranque | envío | wifi_up | wifi_down | backoff | mqtt_up | mqtt_down | cmd_ota | ota_ok/err | portal_vence | broker_ausente |
|---|---|---|---|---|---|---|---|---|---|---|---|
| ARRANQUE | T01/T02 | imp¹ | imp² | imp² | imp³ | imp⁴ | imp⁴ | imp⁴ | imp⁵ | imp⁸ | imp¹⁰ |
| PORTAL | imp⁶ | T03/T04/T26 | imp² | imp² | imp³ | imp⁴ | imp⁴ | imp⁴ | imp⁵ | T24 | imp¹⁰ |
| VALIDANDO | imp⁶ | T07 | T05 | T06 | imp³ | imp⁴ | imp⁴ | imp⁴ | imp⁵ | T25 | imp¹⁰ |
| CONECTANDO_WIFI | imp⁶ | imp¹ | T08 | T09 | T10 | imp⁴ | imp⁴ | imp⁴ | imp⁵ | imp⁸ | imp¹⁰ |
| CONECTANDO_BROKER | imp⁶ | imp¹ | ign | T14 | T13 | T11 | T12 | imp⁴ | imp⁵ | imp⁸ | T27 |
| OPERATIVO | imp⁶ | imp¹ | ign | T16 | ign⁷ | ign | T15 | T17/T18 | imp⁵ | imp⁸ | imp¹⁰ |
| OTA_DESCARGA | imp⁶ | imp¹ | ign | T22 | ign⁷ | ign | T22 | T21 | T19/T20 | imp⁸ | imp¹⁰ |
| ESPERA | imp⁶ | imp¹ | imp² | imp² | imp³ | imp⁴ | imp⁴ | imp⁴ | imp⁵ | imp⁹ | imp¹⁰ |

¹ El servidor HTTP del portal solo existe en PORTAL y VALIDANDO.
² El STA no está iniciado. ³ No hay temporizador de backoff armado.
⁴ El cliente MQTT no está conectado; no se pueden recibir comandos.
⁵ No hay descarga en curso. ⁶ Se emite una sola vez por arranque.
⁷ Un temporizador residual se cancela al entrar en OPERATIVO; si dispara, se
ignora. ⁸ El temporizador del portal solo se arma en T02, y un nodo configurado no
pasa por T02. ⁹ ESPERA solo se alcanza por T24, ya emitido. ¹⁰ El temporizador de
`broker_ausente` solo está armado en CONECTANDO_BROKER y se cancela al salir de ese estado.

Un comando OTA entregado con el flag retain no genera el evento `cmd_ota`: se
ignora y se registra (FR-OTA-04). Las redirecciones, el certificado, la
respuesta HTTP, la red y la imagen solo se pueden comprobar durante la descarga,
y sus fallos llegan como `ota_err` (T20).

### 6.5 Requisitos adicionales de conectividad

- **FR-CON-01** [Must] [user]: el nodo no deberá ejecutar ningún reinicio por
  software a causa de la pérdida del Wi-Fi o del broker, sea cual sea la
  duración de la pérdida.
- **FR-CON-02** [Must] [user]: los reintentos de Wi-Fi y de MQTT deberán seguir
  un backoff exponencial que empieza en **1 s, se duplica en cada fallo y tiene
  un techo de 60 s**, y que vuelve a 1 s tras cada conexión
  lograda.
- **FR-CON-03** [Must] [user]: después de que el AP Wi-Fi vuelva a estar
  disponible, el nodo deberá publicar una medida válida en ≤ **90 s**.
- **FR-CON-04** [Must] [user]: después de que el broker vuelva a estar
  disponible, el nodo deberá publicar una medida válida en ≤ **75 s**, sin desasociarse del Wi-Fi
  (salvo la reasociación de FR-CON-09, si el broker estuvo inalcanzable 10 min o más).
- **FR-CON-05** [Must] [derived]: desde el encendido de un nodo configurado,
  con Wi-Fi y broker disponibles, la primera medida válida deberá llegar al
  broker en ≤ **30 s**.
- **FR-CON-06** [Must] [derived]: un nodo configurado no deberá volver a PORTAL
  por fallos de conexión; solo vuelve a PORTAL si la NVS no contiene una
  configuración válida.
- **FR-CON-07** [Must] [derived] (SEC-07): con `wifi_pass` no vacía, el STA deberá
  exigir como mínimo WPA2-PSK (umbral de autenticación) y anunciar PMF como capaz, de
  modo que no se una a una red abierta con el mismo SSID («evil twin»). Con
  `wifi_pass` vacía (red abierta, §17) admite una red abierta. Aplica en
  CONECTANDO_WIFI y en la prueba de unión de VALIDANDO.
- **FR-CON-08** [Must] [user] (H-94, H-95): fuera de VALIDANDO, si el STA pierde su IP
  (`IP_LOST`) o pasa **60 s** asociado sin obtener IP, el nodo deberá desasociar el STA,
  escribir E15 y tratarlo como `wifi_down` en ≤ **1 s** (T09, T14, T16 o T22, según el estado),
  sin reiniciarse. `IP_LOST` solo cuenta en los estados que tienen IP (CONECTANDO_BROKER,
  OPERATIVO y OTA_DESCARGA); en los demás deberá ignorarse, sin desasociar ni escribir E15,
  porque ESP-IDF 6.0.3 lo emite unos 120 s después de cada desconexión aunque el nodo nunca haya
  tenido IP [user, 2026-11-23].
- **FR-CON-09** [Must] [user] (H-94, H-95): con el Wi-Fi asociado y con IP, si el nodo lleva
  **600 s** seguidos en CONECTANDO_BROKER, deberá desasociar el STA y volver a unirse
  (`broker_ausente`, T27) en ≤ **1 s**, sin reiniciarse. Como cada entrada en CONECTANDO_BROKER
  vuelve a armar el plazo, el nodo no hace más de **una reasociación cada 600 s**.

### 6.6 Contratos de verificación

```yaml
id: FR-CON-01
verification:
  preconditions:
    - DUT en OPERATIVO, con uptime y motivo de reset conocidos (diagnóstico).
  stimulus:
    - Caso A — apagar el AP Wi-Fi durante 60 min y volver a encenderlo.
    - Caso B — detener el broker durante 60 min (Wi-Fi activo) y volver a arrancarlo.
  expected_observations:
    - En el primer `status` tras la recuperación, `uptime_s` ≥ duración del corte.
    - El motivo de reset (`reset`) no cambia respecto al previo al corte.
    - La consola serie no muestra ninguna línea `boot:` (§18) en la ventana.
    - Ningún SSID `clima-*` en los escaneos Wi-Fi de la ventana.
  timing: ventana de observación = corte + 120 s
  tolerance: ninguna — un solo reinicio es un fallo
  prohibited_outcomes:
    - Cualquier línea `boot:` en la ventana.
    - Un `reset` distinto del previo al corte, o un `uptime_s` menor que la duración del corte.
    - Apertura del AP del portal (un SSID `clima-*` en algún escaneo).
    - Necesidad de reaprovisionar.
  tier: bench
  evidence:
    - Instantes de corte y restablecimiento.
    - Log serie completo de la ventana.
    - `status` previo y posterior.
    - Escaneo Wi-Fi del banco cada ≤ 60 s durante la ventana.
  cleanup:
    - AP y broker activos; DUT en OPERATIVO.
```

```yaml
id: FR-CON-03
verification:
  preconditions:
    - DUT en OPERATIVO; suscriptor en <sitio>/<zona>/<nodo>/# sin retained.
  stimulus:
    - Apagar el AP Wi-Fi 5 min (el backoff llega al techo); encender el AP.
  expected_observations:
    - Llega un mensaje válido de `temperatura` (JSON conforme a FR-MQTT-02).
    - Llega en vivo (retain = 0), con hora de llegada al broker posterior al restablecimiento del AP.
  timing: ≤ 90 s desde que el AP emite balizas hasta el mensaje
  tolerance: +5 s (arranque del AP del banco)
  prohibited_outcomes:
    - Reinicio del DUT (uptime menor en `status`).
    - Que la «recuperación» sea un mensaje retained antiguo.
    - Apertura del portal.
  tier: bench
  evidence: [instantes AP off/on, primer mensaje con su hora de llegada, status posterior]
  cleanup: [AP activo, DUT en OPERATIVO]
```

```yaml
id: FR-CON-04
verification:
  preconditions:
    - DUT en OPERATIVO; Wi-Fi estable.
  stimulus:
    - Detener el broker 5 min; arrancarlo.
  expected_observations:
    - Llega en vivo (retain = 0) un mensaje válido de medida, con hora de llegada al broker posterior a su arranque.
    - `rssi` aparece en el `status` posterior y la asociación Wi-Fi no se perdió (ninguna línea `con: … -> CONECTANDO_WIFI (wifi_down)` en la ventana).
  timing: ≤ 75 s desde que el broker acepta conexiones
  tolerance: +5 s
  prohibited_outcomes:
    - Reinicio del DUT.
    - Una línea `con: … -> CONECTANDO_WIFI (wifi_down)` en la ventana.
    - Ráfaga — más de 1 mensaje por medida en [`status` online de la reconexión, +5 s] (viola FR-MED-06).
  notes:
    - Con 5 min de broker detenido no aplica la reasociación de FR-CON-09 (600 s); con 600 s o más, la línea `con: CONECTANDO_BROKER -> CONECTANDO_WIFI (broker_ausente)` y su `wifi_up` son esperadas y no cuentan como pérdida de la asociación.
  tier: bench
  evidence: [instantes de stop/start del broker, primer mensaje, log serie]
  cleanup: [broker activo]
```

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| FR-CON-02 | Función de backoff alimentada con 10 fallos y luego un éxito | 1, 2, 4, 8, 16, 32, 60, 60, 60, 60 s; tras el éxito, 1 s | Superar 60 s; no reiniciar a 1 s | host |
| FR-CON-02 | Wi-Fi: AP apagado hasta observar los 10 intervalos (≈ 6 min); se mide cada intervalo desde una línea `con: … -> CONECTANDO_WIFI (wifi_down)` hasta el siguiente inicio de intento, `con: CONECTANDO_WIFI -> CONECTANDO_WIFI (backoff)` o `wifi: intento <n>` (§18) | Los 10 primeros intervalos dentro de ±10 % de 1, 2, 4, 8, 16, 32, 60, 60, 60, 60 s | Intentos en ráfaga (< 1 s); un intervalo fuera de ±10 % | bench |
| FR-CON-02 | MQTT: broker detenido 5 min con el Wi-Fi activo; se mide cada intervalo desde una línea `con: … -> CONECTANDO_BROKER (mqtt_down)` hasta el siguiente inicio de intento, `con: CONECTANDO_BROKER -> CONECTANDO_BROKER (backoff)` o `mqtt: intento <n>` (§18) | Los 10 primeros intervalos dentro de ±10 % de 1, 2, 4, 8, 16, 32, 60, 60, 60, 60 s | Intentos en ráfaga (< 1 s); un intervalo fuera de ±10 % | bench |
| FR-CON-05 | Cortar y devolver la alimentación a un DUT configurado, con Wi-Fi y broker disponibles (Fase 2) | Suscriptor conectado desde antes del corte; solo cuentan mensajes en vivo (retain = 0). Encendido estimado = llegada del primer `status` − `uptime_s` − 2 s (1 s porque `uptime_s` es entero y 1 s por el arranque previo a la aplicación). La primera medida en vivo llega ≤ 30 s después del encendido estimado. No depende de la consola (CR-TB-10). En este banco el EN no está cableado al DUT (2026-11-06), así que `poweron` solo puede venir del corte. | El primer `status` sin `reset` = `poweron`; una primera medida a más de 30 s del encendido estimado; pasar por PORTAL | bench |
| FR-CON-06 | Aprovisionar contra el AP del banco y apagar ese AP (desde el arranque en la Fase 1; después de conectar, pasando por T14 (broker caído) o T16 (desde OPERATIVO), en la Fase 2); esperar 15 min | Ninguna línea `con:` con destino distinto de CONECTANDO_WIFI en los 15 min; el AP del portal no aparece en el escaneo | AP `clima-*` visible; una línea `con: … -> PORTAL` | bench |
| FR-CON-07 | Función que prepara la configuración del STA con clave vacía y con clave de 8–63 caracteres | Umbral `WIFI_AUTH_OPEN` con clave vacía y `WIFI_AUTH_WPA2_PSK` con clave; PMF `capable` = true en los dos | Umbral abierto con clave; PMF `required` (dejaría fuera routers sin PMF) | host |
| FR-CON-07 | DUT configurado contra el AP desechable del banco con clave; el banco levanta en su lugar un AP abierto con el mismo SSID de prueba (nunca el SSID de la casa, H-83) durante 3 min; después, el AP con clave otra vez | Con el AP abierto: líneas `wifi: intento` y ninguna `con: CONECTANDO_WIFI -> CONECTANDO_BROKER (wifi_up)` ni asociación (la lista de estaciones del AP del banco no muestra la MAC del DUT); con el AP con clave: T08 en ≤ 90 s | Que el DUT obtenga IP del AP abierto | bench |
| FR-CON-08 | Núcleo: un STA asociado sin IP durante 59 s y durante 60 s en CONECTANDO_WIFI; un evento `IP_LOST` en CONECTANDO_BROKER, OPERATIVO y OTA_DESCARGA; el mismo plazo en VALIDANDO | En CONECTANDO_WIFI, 60 s sin IP → `wifi_down` con desasociación (T09); 59 s → nada; `IP_LOST` → `wifi_down` en cada estado (T14, T16, T22); `IP_LOST` en ARRANQUE, PORTAL, VALIDANDO, CONECTANDO_WIFI y ESPERA → sin efecto (ni desasociación ni E15); en VALIDANDO solo el plazo de T06 (20 s) | `wifi_down` antes de 60 s; `IP_LOST` que suelta la asociación en un estado sin IP; ninguna acción en VALIDANDO distinta de T06 | host |
| FR-CON-08 | DUT en OPERATIVO con el AP desechable del banco, que da contratos DHCP de **30 s**; en el instante t0 el banco apaga solo su DHCP con el AP arriba (`bench-dhcp-off`, CR-TB-24); 5 min después lo vuelve a encender | El DUT pierde la IP al vencer su contrato sin renovarlo (≤ t0 + 30 s) y lwIP la retira a los 120 s (`IP_LOST_TIMER`); E15 `wifi: sin ip (perdida)` y `con: … -> CONECTANDO_WIFI (wifi_down)` en ≤ t0 + 30 s + 120 s + 1 s; después, en CONECTANDO_WIFI, cada unión sin IP acaba en E15 `wifi: sin ip (60s)` a 60 s (+ 1 s) de su `wifi: intento`; nuevos intentos de unión; al volver el DHCP, `wifi_up` y una medida en ≤ 90 s; ninguna línea `boot:` | Quedarse en CONECTANDO_BROKER u OPERATIVO sin IP más de 61 s; reiniciar | bench |
| FR-CON-09 | Núcleo: entrada en CONECTANDO_BROKER y reloj simulado a 599 s, 600 s, y otra vez tras la reasociación; salida a OPERATIVO a los 300 s | `broker_ausente` a 600 s, no a 599 s; tras T27 y T08, el siguiente a 600 s de la nueva entrada; salir del estado cancela el temporizador | Dos `broker_ausente` en menos de 600 s; `broker_ausente` fuera de CONECTANDO_BROKER | host |
| FR-CON-09 | DUT en OPERATIVO; broker del banco detenido 25 min con el AP arriba; luego arrancado | `con: CONECTANDO_BROKER -> CONECTANDO_WIFI (broker_ausente)` dos veces, a 600 s (tolerancia −0 s / +5 s: nunca antes de 600 s) de cada entrada en CONECTANDO_BROKER, cada una seguida de `wifi_up`; `uptime_s` monótono y ninguna línea `boot:`; al volver el broker, una medida en ≤ 75 s | Más de una reasociación cada 600 s; reiniciar; abrir el AP | bench |
| T24 | DUT sin configuración; reset y esperar 10 min sin enviar nada | `con: PORTAL -> ESPERA (portal_vence)` a 600 s ± 5 s de `con: ARRANQUE -> PORTAL (fin_arranque)`; `portal: dns detenido` (E14) en ≤ 5 s; el SSID `clima-*` desaparece de los escaneos en ≤ 2 s + un escaneo; las líneas `med:` siguen; tras otro reset, el AP vuelve | El AP o el HTTP siguen tras el cierre; `nvs: config escrita`; un reinicio sin reset | bench |
| T25 | Núcleo: VALIDANDO + portal_vence; luego T06 y T05 | VALIDANDO sigue; tras T06, el evento repetido lleva a ESPERA por T24; con T05 se guarda y se reinicia | Abandonar la prueba de unión | host |
| T26 | Núcleo: PORTAL + envío válido con el cierre pendiente | PORTAL, responder «ocupado» | T04 (probar la unión) | host |
| T01–T27 | Una prueba por fila: forzar el estado de origen, inyectar el evento y comprobar la guarda | Estado siguiente y acción de la fila dentro del límite | Lo indicado en la columna «No debe ocurrir» de la fila | host (lógica de la tabla, todas las filas) |
| T01–T10 | Una prueba por fila con el portal y el AP reales del banco, sin broker (Fase 1); tras T08 el DUT queda en CONECTANDO_BROKER | La línea `con:` de la fila (§18) y su acción, observada con `boot:`, `med:`, `wifi: intento` y `nvs: config escrita` (§18), dentro del límite; en T03, T04 y T06, un reset posterior muestra `con: ARRANQUE -> PORTAL (fin_arranque)` y ninguna `nvs: config escrita`; en T08, la Fase 1 observa solo la transición, su línea `con:` y que el AP `clima-*` no aparece en el escaneo; su acción se observa en la fila siguiente (Fase 2) | Lo indicado en la columna «No debe ocurrir» de la fila; en T08, «abrir el AP» (la parte MQTT es de la fila siguiente) | bench |
| T08 (arranque de SNTP y MQTT), T11–T16 | Una prueba por fila con el AP y el broker reales del banco (Fase 2) | La línea `con:` de la fila (§18) y su acción, observada con `mqtt: intento`, `sntp:`, `wifi: intento`, `med:` y `ota: estado` (§18) o con `status`, dentro del límite; en T08, `sntp:` y `mqtt: intento 1` tras su línea `con:`; el reinicio de su backoff, con al menos 4 fallos de unión antes de T08, de modo que el último intervalo observado antes de T08 fue de 8 s o más: el siguiente `wifi: intento` llega en ≤ 2 s desde la línea `con: CONECTANDO_BROKER -> CONECTANDO_WIFI (wifi_down)` de T14 | Lo indicado en la columna «No debe ocurrir» de la fila | bench |
| T18 | Comando OTA con un payload, un host o una ruta que incumplen la guarda de T17, por el broker del banco (Fase 3) | `status` con `ota` = `rechazado:payload`, `rechazado:host` o `rechazado:ruta` y ninguna línea `con:` de descarga | Lo indicado en la columna «No debe ocurrir» de T18 | bench |
| T17, T19, T20 (imagen, misma_version, http), T21, T23 | Comandos OTA con releases y pre-releases `ota-test-*` reales del repo (§22.0) | La línea `con:` de la fila (en T23, `ota: rollback`) y su acción (`ota: estado`, `ota: imagen validada`, `ota: rollback`, `boot:`), dentro del límite; en T17 (descarga abortada por un reset) y T20, un reset posterior muestra `boot: … fw=A part=<slot de A>` | Lo indicado en la columna «No debe ocurrir» de la fila | bench⁺ · alt. field |
| T20 (tls) | Como el contrato de FR-OTA-03 | `con: OTA_DESCARGA -> OPERATIVO (ota_err)` y `ota: estado error:tls` | Lo indicado en la columna «No debe ocurrir» de T20 | bench (`bench-dns-override`) |
| T22 | Como el contrato de FR-OTA-08, y la misma prueba deteniendo el broker en lugar del AP | `con: OTA_DESCARGA -> CONECTANDO_WIFI (wifi_down)` o `con: OTA_DESCARGA -> CONECTANDO_BROKER (mqtt_down)` seguida de `ota: estado error:red`; el primer `status` al volver a OPERATIVO lleva `ota` = `error:red`; un reset posterior muestra `boot: … fw=A part=<slot de A>` | Lo indicado en la columna «No debe ocurrir» de T22 | bench⁺ (sin alternativa field) |

Los límites de T03–T22 se miden desde la línea `con:` de la fila; los de T01 y T02,
desde la línea `boot:`, y el de T23, desde la línea `boot:` de la imagen nueva
(como FR-OTA-07). Donde la acción es «programar un reintento», se observa el
intento siguiente (`wifi: intento <n>` o `mqtt: intento <n>`) en ≤ backoff vigente + 1 s
desde la línea `con:` de la fila.

## 7. Política OTA

### 7.1 Propósito

Decidir si un comando OTA se acepta y gobernar el ciclo descarga → validación →
reinicio → confirmación o rollback. La política es una función pura (URL,
estado, versión → aceptar o rechazar con motivo) que se prueba en host.

### 7.2 Requisitos

- **FR-OTA-02** [Must] [user]: el nodo deberá rechazar con `rechazado:host`
  toda URL que no empiece por `https://` o cuyo host no esté en la lista
  permitida — **`github.com` y `release-assets.githubusercontent.com`** —, y deberá aplicar la misma regla a cada redirección HTTP,
  con un máximo de **3 redirecciones**; la siguiente se aborta con
  `error:redirecciones`.
- **FR-OTA-11** [Must] [user]: el nodo deberá rechazar con
  `rechazado:ruta` toda URL inicial que no empiece por
  `https://github.com/rafaelrodWebpos/villa-nodo-clima-piloto/releases/download/`. Sin esta regla, el host
  `github.com` permitiría instalar la release de cualquier cuenta de GitHub
  desde un comando enviado por la LAN.
- **FR-OTA-03** [Must] [derived]: el nodo deberá abortar con `error:tls`
  cualquier descarga cuyo certificado de servidor no verifique contra el
  bundle de CAs del firmware, incluido el nombre del servidor (sin desactivar la
  comprobación del nombre común ni de los nombres alternativos, SEC-11).
- **FR-OTA-04** [Must] [derived]: el nodo deberá ignorar, sin actuar y con
  registro, todo mensaje de comando OTA entregado con el flag retain.
- **FR-OTA-05** [Must] [derived]: el nodo deberá rechazar con `error:imagen`
  una imagen que no sea una aplicación ESP-IDF válida para `esp32s3` (cabecera,
  chip o SHA-256), y con `rechazado:misma_version` una cuya versión coincida
  con la que está en ejecución. Para las releases `v*`, en las dos imágenes, deberá
  rechazar además con `rechazado:version_anterior` una versión semver menor que la
  que está en ejecución (anti-downgrade, SEC-11, H-84). Las pre-releases `ota-test-*`
  (FR-OTA-13) quedan fuera de esta regla.
- **FR-OTA-13** [Must] [derived] (SEC-11, H-84): la imagen de producción deberá
  rechazar con `rechazado:ruta` toda URL inicial de una pre-release de prueba
  (`…/releases/download/ota-test-*/…`); solo la imagen de banco las acepta.
- **FR-OTA-14** [Must] [derived] (SEC-11): la URL inicial y cada redirección deberán
  analizarse de forma estricta antes de aplicar FR-OTA-02 y FR-OTA-11: esquema
  exactamente `https`, host comparado entero y sin distinguir mayúsculas, sin
  `usuario@`, sin puerto o con el 443, sin `%` en el host ni en la ruta, sin
  segmentos `.` o `..`, sin `\` y sin caracteres de control. Una URL que no lo cumple
  se rechaza con `rechazado:host` si el defecto está antes de la ruta, y con
  `rechazado:ruta` si está en la ruta.
- **FR-OTA-06** [Must] [user]: tras una descarga válida, el nodo deberá
  reiniciar en la imagen nueva y publicar su versión en el campo `fw` de
  `status` en ≤ **120 s** desde el final de la descarga.
- **FR-OTA-07** [Must] [user]: si la imagen nueva no alcanza OPERATIVO en ≤
  **300 s** desde su primer arranque, el nodo deberá volver a la
  imagen anterior.
- **FR-OTA-08** [Must] [derived]: una pérdida de Wi-Fi o de MQTT durante la
  descarga deberá abortarla sin reiniciar y sin cambiar la imagen arrancable.
- **FR-OTA-10** [Must] [derived]: un comando OTA recibido durante una descarga
  deberá rechazarse con `rechazado:ocupado`, sin afectar a la descarga en
  curso.
- **FR-OTA-12** [Must] [user]: el nodo deberá abortar con `error:http` una
  descarga cuya respuesta final no sea 2xx, y con `error:red` una descarga que
  falle por DNS, por TCP o por timeout (**30 s** sin recibir datos, al conectar
  o durante la descarga) [user], o que se aborte por T22; en ambos casos
  conservará la imagen en ejecución.
- **NFR-OTA-01** [Should] [derived]: durante una descarga, los ciclos de
  medición deberán mantener un periodo de 60 s ± 5 s.

### 7.3 Cadena de redirección de GitHub Releases (base de FR-OTA-02)

Comprobada con peticiones reales a assets públicos de GitHub Releases:

| URL pedida | Respuesta | Destino |
|---|---|---|
| `https://github.com/<o>/<r>/releases/download/<tag>/<asset>` | 302 | `https://release-assets.githubusercontent.com/github-production-release-asset/…` (URL firmada y temporal) |
| `https://release-assets.githubusercontent.com/…` | 200 | Contenido del asset (fin de la cadena) |

Por tanto, la lista permitida cubre la URL de FR-OTA-11 con 1 salto, por debajo
del límite de 3. La forma `releases/latest/download/` no empieza por el prefijo
de FR-OTA-11 y se rechaza con `rechazado:ruta` [user]. `objects.githubusercontent.com` no aparece en la
cadena y no se permite. La URL firmada caduca en minutos, así que el comando
debe llevar la URL de `github.com`, nunca la de `release-assets` copiada.

### 7.4 Contratos de verificación

```yaml
id: FR-OTA-07
verification:
  preconditions:
    - DUT en OPERATIVO con la versión A.
    - Pre-release de prueba `ota-test-*` con la versión B construida con
      `CONFIG_NODO_TEST_SIN_MQTT=y` (§17), que no arranca el cliente MQTT y por
      eso no alcanza OPERATIVO; sin ningún literal de host de broker [user].
  stimulus:
    - Publicar el comando OTA con la URL de B.
  expected_observations:
    - "Bench⁺: el log serie muestra, en este orden, `boot: … fw=B … img=pendiente`, `ota: rollback` y `boot: … fw=A` (§18)."
    - En ≤ 300 s desde el `boot:` de B, el DUT reinicia y arranca A.
    - El primer `status` tras la vuelta muestra `fw` = A.
    - En los 15 min siguientes al primer `status` de A, `uptime_s` crece de forma monótona y no aparece ninguna línea `boot:`.
    - "Field (sin log serie): `status` con `ota` = `ok`; LWT `{\"estado\":\"offline\"}`; ningún `status` con `fw` = B en 310 s; después, `status` con `fw` = A y `reset` = `sw`."
  timing: ≤ 300 s desde el primer arranque de B hasta el reinicio de rollback
  tolerance: +10 s
  prohibited_outcomes:
    - Que el DUT quede en B sin publicar.
    - Bucle de reinicios entre A y B (más de un rollback, o una línea `boot:` en los 15 min siguientes al primer `status` de A).
    - Necesidad de flasheo por USB para recuperarlo.
  tier: bench⁺ · alternativa field (el rollback se provoca con una release, no con un fallo)
  evidence: [log serie con las líneas boot de B y de A (bench⁺), instantes, status final]
  cleanup: [DUT en A, OPERATIVO]
```

```yaml
id: FR-OTA-08
verification:
  preconditions:
    - DUT en OPERATIVO con la versión A; release B válida de ≥ 1 MB.
  stimulus:
    - Publicar el comando OTA de B; cuando el log muestre `ota: 30 %` (§18),
      apagar el AP Wi-Fi 30 s y volver a encenderlo.
  expected_observations:
    - El log registra el aborto con `con: OTA_DESCARGA -> CONECTANDO_WIFI (wifi_down)` o `con: OTA_DESCARGA -> OPERATIVO (ota_err)`, y `ota: estado error:red` (§18).
    - Tras la recuperación, `status` muestra `fw` = A y `ota` = `error:red`.
    - Un reset posterior muestra `boot: … fw=A part=<slot de A>`.
  timing: recuperación conforme a FR-CON-03
  tolerance: —
  prohibited_outcomes:
    - Reinicio del DUT antes del reset de la comprobación.
    - Arranque de una imagen parcial o de B.
    - Tras el reset, una línea `boot:` con `fw` = B o con una partición distinta de la de A.
  tier: bench⁺ (exige cortar el AP; no hay alternativa field)
  evidence: [log serie, status final, uptime antes y después, línea boot tras el reset]
  cleanup: [AP activo; DUT en A]
```

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| FR-OTA-02 | Política con `http://github.com/x`, `https://evil.example/x`, `https://github.com/rafaelrodWebpos/villa-nodo-clima-piloto/releases/download/v1/x.bin` → redirección a `objects.githubusercontent.com`, y una cadena de 4 redirecciones | `rechazado:host` en las tres primeras; `error:redirecciones` en la cuarta | Aceptar alguna; que la política devuelva «seguir» para un salto no permitido | host (política) |
| FR-OTA-02 | Dos comandos sucesivos con URLs `https://github.com/rafaelrodWebpos/villa-nodo-clima-piloto/releases/download/<tag>/<asset>` reales, a dos versiones distintas | Para cada uno, `status` con `ota` = `ok` y después `fw` = la versión de destino | `rechazado:host` en una URL legítima | bench⁺ · alt. field |
| FR-OTA-11 | Política con `https://github.com/otro/repo/releases/download/v1/x.bin` y `https://github.com/rafaelrodWebpos/villa-nodo-clima-piloto/archive/x` | `rechazado:ruta` en ambas | Descargar la release de otra cuenta | host |
| FR-OTA-03 | Comando con la URL `https://github.com/rafaelrodWebpos/villa-nodo-clima-piloto/releases/download/<tag>/<asset>`; el DNS del banco resuelve `github.com` hacia un servidor HTTPS con certificado autofirmado | `ota: estado error:tls` sin ninguna línea `ota: <n> %` antes; `status` con `ota` = `error:tls` | Una línea `ota: <n> %` (escritura en el slot inactivo) | bench (`bench-dns-override`) |
| FR-OTA-04 | DUT en OPERATIVO sin eventos OTA, con sesión MQTT limpia (`clean_session` = 1, la de ESP-IDF por defecto); apagar el AP del banco (el DUT pierde la conexión y el broker sigue en marcha); publicar con retain el comando OTA con una URL que cumple FR-OTA-02 y FR-OTA-11 (`https://github.com/rafaelrodWebpos/villa-nodo-clima-piloto/releases/download/ota-test-b/<asset>`); encender el AP; repetir el corte del AP 2 veces más (3 reconexiones; el broker conserva el retained porque no se reinicia) | En cada reconexión, el broker entrega el comando con retain = 1 y el log muestra `ota: ignorado retained` (§18); `status` con `ota` = `ninguno`; ninguna línea `con: … (cmd_ota)` | Descarga (`ota: estado en_curso` o `ota: <n> %`); bucle de OTA en cada reconexión | bench |
| FR-OTA-12 | Clasificador de fallos de descarga con: fallo de DNS, fallo de TCP, timeout, respuesta 404 y respuesta 500 | `error:red`, `error:red`, `error:red`, `error:http`, `error:http` | Otro motivo; `ok` | host |
| FR-OTA-12 | Comando con la URL de un asset inexistente bajo `https://github.com/rafaelrodWebpos/villa-nodo-clima-piloto/releases/download/<tag>/` | `ota: estado error:http`; `status` con `ota` = `error:http` y `fw` sin cambio | Reinicio; una línea `ota: <n> %` | bench⁺ · alt. field |
| FR-OTA-05 | Imagen para esp32 (no S3); imagen truncada; imagen con la misma versión | `error:imagen`, `error:imagen`, `rechazado:misma_version` | Cambio de slot; reinicio | bench⁺ · alt. field |
| FR-OTA-05 | Política de versión con (en ejecución, destino) = (1.2.0, 1.1.9), (1.2.0, 1.2.0), (1.2.0, 1.2.1) para releases `v*`, y (1.2.0, ota-test 0.0.1) en la imagen de banco | `rechazado:version_anterior`, `rechazado:misma_version`, aceptar, aceptar | Aceptar un downgrade de una release `v*` | host |
| FR-OTA-13 | Política con la URL de una pre-release `ota-test-*` en la imagen de producción y en la de banco | `rechazado:ruta` en producción; aceptada en banco | Que producción la acepte | host + other (CI: la verificación de release comprueba que la imagen del tag la rechaza) |
| FR-OTA-14 | Política con URLs con `usuario@`, `:8443`, `%2e`, `/../`, `\`, mayúsculas en el esquema, un control y un host con un sufijo extra (`github.com.evil.example`) | El motivo de rechazo de FR-OTA-14 en cada una | Aceptar alguna | host |
| FR-OTA-06 | Comando con la release B válida | `status` con `fw` = B en ≤ 120 s desde el `status` con `ota` = `ok` | En los 310 s siguientes, un `status` con `fw` ≠ B o con `uptime_s` decreciente (rollback de una imagen buena) | bench⁺ · alt. field |
| FR-OTA-10 | Segundo comando durante una descarga | `ota` pasa por `en_curso` → `rechazado:ocupado` → `ok`, y después `fw` = B | Aborto de la primera | bench⁺ · alt. field |
| NFR-OTA-01 | OTA en la imagen de banco alternando entre dos pre-releases `ota-test-*` (B1 → B2 → B1 …, fuera del anti-downgrade de FR-OTA-05, H-84) hasta reunir ≥ 3 intervalos entre lecturas con un extremo dentro de OTA_DESCARGA | Bench⁺: esos intervalos, medidos entre líneas `med:` (§18), en [55, 65] s. Field: Δ`lecturas` = ⌊Δ`uptime_s`/60⌋ ± 1 entre el último `status` previo al comando y el `status` con `ota` = `ok` | Ciclo perdido sin conexión caída | bench⁺ · alt. field |

---

# Parte B — Interfaces (L1)

## 8. Driver SHT41

### 8.1 Par y protocolo

Sensor Sensirion SHT41 en I²C (C-HW-04, C-HW-05). Medida con repetibilidad
alta (comando `0xFD`, 10 ms de conversión) y sin calentador. Respuesta de
6 bytes: T (2 bytes + CRC-8) y HR (2 bytes + CRC-8; polinomio 0x31, valor
inicial 0xFF). Conversión según la hoja de datos: T = −45 + 175·S_T/65535 y
HR = −6 + 125·S_RH/65535, con la HR recortada a [0, 100].

### 8.2 Requisitos

- **FR-SEN-01** [Must] [user]: en cada ciclo, el nodo deberá obtener del SHT41
  una temperatura en °C y una humedad relativa en %, convertidas según §8.1.
- **FR-SEN-02** [Must] [derived]: una lectura con NACK, timeout de I²C o CRC
  incorrecto deberá tratarse como inválida: no se publica ninguna medida de
  ese ciclo y se incrementa `err_sensor`.
- **FR-SEN-03** [Must] [derived]: cuando el sensor vuelva a responder después
  de lecturas inválidas, el nodo deberá publicar medidas válidas en el primer
  ciclo con lectura válida, sin reiniciarse.
- **NFR-SEN-01** [Should] [derived]: tras 30 min de estabilización, la
  temperatura y la HR publicadas deberán coincidir con las de un instrumento de
  referencia situado junto al sensor dentro de **± 0,5 °C y ± 3 %HR**. La
  referencia vale si está contrastada en HR con los sobres de calibración del 33 % y
  del 75 %HR o con la prueba de sal saturada (NaCl, 75 %HR). Mientras no esté
  contrastada en temperatura, la temperatura se compara y se registra como
  informativa y el resultado lo decide la HR (0.9.7).

### 8.3 Contratos de verificación

```yaml
id: FR-SEN-03
verification:
  preconditions:
    - DUT en OPERATIVO publicando medidas válidas.
  stimulus:
    - Desconectar SDA del SHT41 (acción del operador o conmutador del banco)
      durante 3 ciclos; reconectar.
  expected_observations:
    - Durante la desconexión no llegan mensajes de temperatura, humedad ni punto_rocio.
    - `err_sensor` aumenta en 3 (± 1).
    - En el primer ciclo tras reconectar llegan las tres medidas válidas.
  timing: ≤ 61 s desde la reconexión
  tolerance: un ciclo
  prohibited_outcomes:
    - Publicar 0, −45, −6, NaN o el último valor válido durante la desconexión.
    - Reinicio del DUT.
    - Bloqueo del bus que requiera reinicio.
  tier: bench
  evidence: [mensajes recibidos, status antes y después, log serie]
  cleanup: [SDA conectado]
```

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| FR-SEN-01 | Vectores crudos (S_T, S_RH) = (0, 0), (65535, 65535) y (0x6666, 0x8000) | T = −45,00 / 130,00 / 25,00 °C; HR = 0 (recortada) / 100 (recortada) / 56,50 % | HR fuera de [0, 100] | host |
| FR-SEN-02 | Trama con el CRC de T alterado; trama con el CRC de HR alterado | Lectura inválida en ambos casos | Que una mitad válida se publique sola | host |
| FR-SEN-01 | DUT con el sensor conectado, 3 ciclos | 3 líneas `med: T=<t> HR=<h> Td=<td>` (§18) con T ∈ [0, 50] °C | Alguna línea `med: invalida (…)` | target |
| NFR-SEN-01 | Tras 30 min, comparar 10 publicaciones consecutivas, cada una con una lectura de la referencia tomada a ± 30 s de su llegada | Diferencia media de HR dentro de ± 3 %HR; diferencia media de temperatura dentro de ± 0,5 °C si la referencia está contrastada en temperatura, y si no, registrada como informativa | Diferencia media > 3 %HR; diferencia media > 0,5 °C con la referencia contrastada en temperatura; comparar contra un instrumento no contrastado en HR ni con los sobres de 33 % y 75 %HR ni con la prueba de sal saturada (NaCl, 75 %HR) | bench (instrumento de referencia leído por el operador) |

## 9. Publicador MQTT

### 9.1 Par y protocolo

Broker MQTT 3.1.1 en la LAN, TCP sin TLS, autenticación por usuario y
contraseña [user]. Keepalive de **60 s**. El Last Will se registra
al conectar.

### 9.2 Tópicos y payloads

| Tópico | Dirección | Payload | QoS | Retain |
|---|---|---|---|---|
| `<sitio>/<zona>/<nodo>/temperatura` | nodo → broker | `{"v":21.4,"u":"°C","ts":1791720000}` | 0 | sí |
| `<sitio>/<zona>/<nodo>/humedad` | nodo → broker | `{"v":48.2,"u":"%","ts":1791720000}` | 0 | sí |
| `<sitio>/<zona>/<nodo>/punto_rocio` | nodo → broker | `{"v":10.0,"u":"°C","ts":1791720000}` | 0 | sí |
| `<sitio>/<zona>/<nodo>/status` | nodo → broker | Diagnóstico (§9.3), o LWT `{"estado":"offline"}` | 1 | sí |
| `<sitio>/<zona>/<nodo>/cmd/ota` | broker → nodo | `{"url":"https://…"}` (§12) | 1 | no (FR-OTA-04) |

`<sitio>` y `<zona>` salen de la configuración (§17); `<nodo>` es el identificador de §16.
El firmware no contiene ningún prefijo de tópico fijo (C-CFG-01).

### 9.3 Diagnóstico en `status` [pack:esp32]

```json
{"estado":"online","fw":"0.3.0","rssi":-61,"reset":"poweron",
 "uptime_s":3600,"lecturas":60,"err_sensor":0,"ota":"ninguno","hora_valida":true,
 "caidas_red":2,"caidas_broker":1,
 "ultima_caida":{"tipo":"red","inicio":1791719500,"inicio_uptime_s":3100,"duracion_s":42}}
```

| Campo | Tipo | Valores |
|---|---|---|
| `estado` | string | `online` (publicado por el nodo) · `offline` (LWT o salida ordenada) |
| `fw` | string | Versión de la aplicación en ejecución (descriptor de la app) |
| `rssi` | entero dBm | RSSI del AP en el momento de publicar |
| `reset` | string | `poweron`, `ext` (pin EN, si el chip lo distingue; en el ESP32-S3 un reset por EN puede salir como `poweron`), `sw`, `panic`, `task_wdt`, `int_wdt`, `wdt` (otros watchdogs, p. ej. RTC), `deepsleep`, `brownout`, `usb` (reinicio por USB), `jtag` u `otro` (cualquier otra causa) |
| `uptime_s` | entero | Segundos desde el arranque |
| `lecturas` | entero | Lecturas válidas desde el arranque |
| `err_sensor` | entero | Lecturas inválidas desde el arranque |
| `ota` | string | `ninguno`, `en_curso`, `ok`, `rechazado:<payload\|host\|ruta\|misma_version\|version_anterior\|ocupado>` o `error:<redirecciones\|tls\|imagen\|http\|red>`: último evento OTA (decisión o resultado) desde el arranque [user] |
| `hora_valida` | booleano | `true` si la hora es válida según FR-TIME-02 |
| `caidas_red` | entero ≥ 0 | Caídas de la red desde el arranque (FR-MQTT-10) [user] (0.9.14) |
| `caidas_broker` | entero ≥ 0 | Caídas del broker desde el arranque (FR-MQTT-10) [user] (0.9.14) |
| `ultima_caida` | objeto o `null` | La última caída terminada desde el arranque: `tipo` (`red` o `broker`), `inicio` (segundos Unix UTC, o `null` sin hora válida), `inicio_uptime_s` (entero) y `duracion_s` (entero); `null` si no ha habido ninguna (FR-MQTT-11) [user] (0.9.14) |

Los tres campos de 0.9.14 van al final y no cambian el nombre, el tipo ni el orden de los
nueve anteriores: un consumidor que ignora las claves que no conoce sigue igual. Discovery
(§10) no cambia; HA lee estos campos del `status` (A-32 del tablero).

### 9.4 Requisitos

- **FR-MQTT-01** [Must] [user]: el nodo deberá publicar cada medida en
  `<sitio>/<zona>/<nodo>/<medida>`, con `<medida>` ∈ {**`temperatura`,
  `humedad`, `punto_rocio`**}.
- **FR-MQTT-02** [Must] [user]: el payload de medida deberá ser un objeto JSON
  con exactamente las claves `v` (número), `u` (string: **`°C`, `%`, `°C`**) y `ts` (entero o `null`).
- **FR-MQTT-03** [Must] [user]: con hora válida (FR-TIME-02), `ts` deberá
  ser el instante de la medida en **segundos Unix UTC**; sin hora
  válida, `ts` deberá ser `null` (FR-TIME-03).
- **FR-MQTT-04** [Must] [derived]: los mensajes de medida deberán publicarse
  con **retain y QoS 0**.
- **FR-MQTT-05** [Must] [user]: el nodo deberá registrar como Last Will
  `{"estado":"offline"}` en `status`, con retain y QoS 1, de modo que un
  suscriptor lo reciba en ≤ 100 s tras un corte de alimentación del nodo.
- **FR-MQTT-06** [Must] [user]: en cada conexión MQTT, el nodo deberá publicar
  `status` con `estado` = `online` antes que cualquier otro mensaje.
- **FR-MQTT-07** [Must] [user]: el nodo deberá autenticarse con el usuario y
  la contraseña configurados; con el usuario vacío, deberá conectarse sin
  credenciales.
- **FR-MQTT-08** [Must] [pack:esp32]: el nodo deberá publicar `status` con los
  campos de §9.3 al conectar y en cada ciclo de medición.
- **FR-MQTT-09** [Must] [pack:esp32]: el nodo deberá publicar `status` en ≤ 2 s
  tras cualquier cambio del campo `ota` si hay conexión MQTT; si no la hay
  (p. ej., T22), el cambio deberá ir en el primer `status` al volver a
  OPERATIVO (T11) [user].
- **FR-MQTT-10** [Must] [user] (G2, 2026-12-05): el nodo deberá contar en `status` sus caídas
  sin reinicio. Una **caída** empieza cuando el nodo sale de OPERATIVO o de OTA_DESCARGA por una
  pérdida que él no provocó, y termina en la siguiente T11. Es **de red** si sale por `wifi_down`
  (incluidos los casos de FR-CON-08): T16, o T22 por `wifi_down`. Es **del broker** si sale por
  `mqtt_down`: T15, o T22 por `mqtt_down`. Cada caída suma 1 a `caidas_red` o a `caidas_broker`,
  solo al de su tipo, en el momento en que empieza. No suman: lo que pasa dentro de una caída ya
  empezada (T09, T12, T14, T27), los intentos antes de la primera OPERATIVO desde el arranque, la
  prueba de unión del portal (T06) ni un reinicio (tampoco T19). Los contadores viven en RAM:
  valen 0 solo tras un arranque, sea cual sea su causa; sin reinicio no bajan nunca ni vuelven a 0,
  y al llegar a 2³² − 1 se quedan ahí. (Mismo criterio que seguridad FR-RED-S2/S3, FSD 0.7.6.)
- **FR-MQTT-11** [Must] [user] (G2, 2026-12-05): al terminar una caída (T11), `ultima_caida`
  deberá pasar a esa caída: `tipo` = `red` o `broker`; `inicio_uptime_s` = el `uptime_s` al
  empezar; `duracion_s` = segundos enteros (por truncamiento) del reloj monótono entre el inicio y
  la T11; e `inicio` = hora de publicación − (`uptime_s` actual − `inicio_uptime_s`) si la hora es
  válida al publicar (FR-TIME-02), o `null` si no lo es. El `status` que publica esa T11 deberá
  llevar ya los contadores y `ultima_caida` de esa caída. Antes de la primera caída del arranque,
  `ultima_caida` = `null`. Ningún `inicio` deberá ser anterior a la fecha de build (FR-TIME-03).
  (Mismo formato que seguridad FR-RED-S4.)

### 9.5 Contratos de verificación

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| FR-MQTT-01 | OPERATIVO, sitio `sitio1`, zona `zona1`; suscribirse a `#` durante 2 ciclos (≥ 120 s) | Sin contar `status` ni Discovery, exactamente los 3 tópicos de medida bajo `sitio1/zona1/clima-xxxxxx/` | Tópicos con mayúsculas, espacios o `//`; algún tópico del nodo fuera de `sitio1/` (p. ej., `villa/…`) | bench |
| FR-MQTT-02 | Serializador con T = 21,4 y ts = 1791720000; con ts ausente | `{"v":21.4,"u":"°C","ts":1791720000}` y `…"ts":null}` | Claves adicionales; `v` como string | host |
| FR-MQTT-03 | SNTP bloqueado y luego desbloqueado (contrato de FR-TIME-03) | `ts` = null antes; tras la sincronización, \|ts − hora de llegada al suscriptor\| ≤ 2 s, con el reloj del suscriptor sincronizado por NTP | `ts` = 0, 1970 o anterior al build | bench⁺ |
| FR-MQTT-04 | Suscriptor nuevo tras una publicación | Recibe el último valor de cada medida con retain = 1 | Retain ausente | bench |
| FR-MQTT-05 | OPERATIVO; cortar la alimentación del DUT | `{"estado":"offline"}` retained en ≤ 100 s | Que el último `status` retained siga diciendo online pasado ese tiempo | bench |
| FR-MQTT-06 | Capturar los primeros mensajes tras una reconexión | El primero es `status` online | Medidas antes que `status` | bench |
| FR-MQTT-07 | Broker con autenticación; DUT con credenciales erróneas, y después correctas | Con las erróneas: CONECTANDO_BROKER con backoff; con las correctas: OPERATIVO | Reinicio; bucle de conexión sin backoff | bench |
| FR-MQTT-08 | 3 ciclos tras conectar | Un `status` al conectar y uno por ciclo, todos con los 12 campos y sus tipos (§9.3; 9 antes de 0.9.14) | Campos ausentes o con otro tipo; un campo de antes con otro nombre, tipo u orden | bench |
| FR-MQTT-08 | Serializador de `status` con `ultima_caida` nula; con una caída con hora; con una sin hora | Los 12 campos en el orden de §9.3; `"ultima_caida":null`; el objeto con sus 4 claves; `"inicio":null` sin hora | Claves ausentes o adicionales; `inicio` = 0; `null` entre comillas | host |
| FR-MQTT-09 | Publicar un comando OTA con `http://` | `status` con `ota` = `rechazado:host` en ≤ 2 s | Esperar al ciclo siguiente | bench |
| FR-MQTT-09 | Descarga en curso; apagar el AP del banco hasta que el log muestre `ota: estado error:red`; encenderlo | El primer `status` tras `con: CONECTANDO_BROKER -> OPERATIVO (mqtt_up)` lleva `ota` = `error:red` | Un `status` posterior a la reconexión con `ota` = `en_curso`; perder el cambio | bench⁺ |
| FR-MQTT-10 | Núcleo de caídas (lógica pura): arranque; T09 ×2; T08; T14; T08; T11 (primera OPERATIVO); T16; T09 ×3; T08; T14; T08; T11; T15; T12 ×2; T11; T17; T22 por `mqtt_down`; T27; T08; T11; reinicio. Aparte, `caidas_red` cargado en 2³² − 1 y una caída de red más | `caidas_red` 0 → 1 (T16); `caidas_broker` 0 → 1 (T15) → 2 (T22); lo de antes de la primera OPERATIVO, T09, T12, el T14 dentro de la caída y T27 no suman; tras el reinicio los dos valen 0; el cargado se queda en 2³² − 1 | Contar un intento fallido, el T14 de dentro o T27; un contador que baja o vuelve a 0 sin reinicio | host |
| FR-MQTT-11 | Mismo núcleo con reloj simulado: T16 en uptime 100 s, T08 en 120 s, T14 en 130 s, T08 y T11 en 190 s; luego T15 en 300 s y T11 en 310 s; hora válida desde 200 s | Tras la primera T11: `tipo` `red`, `inicio_uptime_s` 100, `duracion_s` 90, `caidas_red` 1 y una sola caída; tras la segunda: `broker`, 300, 10, e `inicio` = hora de publicación − (uptime − 300); sin hora válida, `inicio` = `null`; antes de la primera caída, `ultima_caida` = `null` | Dos caídas por T16 + T14; `duracion_s` contado desde T14; un `inicio` sin hora válida | host |
| FR-MQTT-11 | Contrato de FR-MQTT-10 (bench⁺) con el suscriptor sincronizado por NTP | Primer `status` tras cada vuelta: `ultima_caida.tipo` `red` y luego `broker`; `duracion_s` entre 110 y 210 (red) y entre 110 y 195 (broker); \|`inicio` − instante del corte en el suscriptor\| ≤ 15 s | `ultima_caida` = `null` tras un corte; `tipo` cambiado; `inicio` anterior a la fecha de build | bench⁺ |

```yaml
id: FR-MQTT-10
verification:
  preconditions:
    - DUT en OPERATIVO con hora válida (AP del banco con salida a Internet), suscriptor a `status` conectado; se anotan `caidas_red`, `caidas_broker` y `uptime_s` del último `status`.
  stimulus:
    - Apagar el AP del banco 120 s y encenderlo; esperar el primer `status` en vivo.
    - Parar el broker del banco 120 s y arrancarlo; esperar el primer `status` en vivo.
    - Reset posterior (§22.0); esperar el primer `status` en vivo.
  expected_observations:
    - Tras el corte del AP, `caidas_red` = anotado + 1 y `caidas_broker` sin cambio.
    - Tras el corte del broker, `caidas_broker` = anotado + 1 y `caidas_red` sin cambio respecto al paso anterior.
    - En cada `status` entre cortes, los dos contadores son iguales al anterior o mayores, y `uptime_s` es monótono.
    - Tras el reset, `caidas_red` = 0, `caidas_broker` = 0 y `ultima_caida` = null.
  timing: primer `status` ≤ 90 s tras encender el AP (FR-CON-03) y ≤ 75 s tras arrancar el broker (FR-CON-04)
  tolerance: un ciclo de medición
  prohibited_outcomes:
    - Un contador que baja sin una línea `boot:` (reinicio).
    - Sumar más de 1 por un solo corte (contar T09, T12 o T14 dentro de la caída), o sumar en el otro contador.
    - Una línea `boot:` durante los cortes (viola FR-CON-01).
  tier: bench⁺
  evidence: [todos los `status` de la ventana, instantes de corte y vuelta, log serie]
  cleanup: [AP y broker del banco arriba]
```

## 10. Discovery de Home Assistant

### 10.1 Par

Integración MQTT de Home Assistant, con el prefijo `homeassistant` (§4.2).

### 10.2 Esquema (una configuración por medida)

Tópico `homeassistant/sensor/<nodo>/<medida>/config`, retain, QoS 1:

```json
{"name":"Temperatura","unique_id":"clima-a1b2c3_temperatura",
 "state_topic":"sitio1/zona1/clima-a1b2c3/temperatura",
 "value_template":"{{ value_json.v }}","unit_of_measurement":"°C",
 "device_class":"temperature","state_class":"measurement","expire_after":180,
 "availability_topic":"sitio1/zona1/clima-a1b2c3/status",
 "availability_template":"{{ value_json.estado }}",
 "payload_available":"online","payload_not_available":"offline",
 "device":{"identifiers":["clima-a1b2c3"],"name":"Clima sitio1 zona1",
           "model":"Waveshare ESP32-S3-DEV-KIT-N8R8 + SHT41","sw_version":"0.3.0"}}
```

`humedad`: `device_class` = `humidity`, unidad `%`. `punto_rocio`:
`device_class` = `temperature`, unidad `°C`, nombre «Punto de rocío».

### 10.3 Requisitos

- **FR-HA-01** [Must] [user]: en cada conexión MQTT, el nodo deberá publicar
  con retain las tres configuraciones de Discovery, después de `status` y antes
  de la primera medida.
- **FR-HA-02** [Must] [derived]: cada configuración deberá contener los campos
  de §10.2, con `unique_id` = `<nodo>_<medida>` y `sw_version` = la versión en
  ejecución.
- **FR-HA-03** [Should] [derived]: cada configuración deberá declarar
  `expire_after` = **180 s**.

### 10.4 Contratos de verificación

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| FR-HA-01 | Broker limpio; conectar el DUT | 3 tópicos `…/config` retained, en orden status → config → medidas | Configuraciones tras las medidas | bench |
| FR-HA-02 | Generador de configuración con nodo `clima-a1b2c3`, sitio `sitio1`, zona `zona1` y fw `0.3.0` | JSON idéntico campo a campo a §10.2 | `unique_id` dependiente de la zona o del sitio | host |
| FR-HA-01/02 | Home Assistant real con la integración MQTT; parar y arrancar el broker una vez y reiniciar el DUT una vez | Aparece 1 dispositivo con 3 entidades y valores en °C/% | Entidades duplicadas tras reconectar | bench |
| FR-HA-03 | DUT en OPERATIVO; desconectar SDA del SHT41 > 180 s (`status` sigue online) | HA marca las 3 entidades como no disponibles en ≤ 190 s desde el último mensaje de medida | Valor obsoleto mostrado como actual | bench |

## 11. Portal cautivo

### 11.1 Par

Teléfono u ordenador del instalador, unido al AP abierto del nodo. Servidor
HTTP en `192.168.4.1`, puerto 80; el DNS responde con `192.168.4.1` a toda
consulta A.

### 11.2 Requisitos

- **FR-POR-01** [Must] [user]: en PORTAL, el nodo deberá emitir un AP Wi-Fi
  abierto con SSID = el identificador del nodo (§16).
- **FR-POR-02** [Must] [derived]: el portal deberá responder a
  `GET /generate_204` y `GET /hotspot-detect.html` con una redirección 302 a
  `http://192.168.4.1/`, y el DNS deberá resolver cualquier nombre a
  `192.168.4.1`.
- **FR-POR-03** [Must] [user]: `GET /` deberá servir un formulario con los
  nueve campos de §17 que se configuran por el portal (ocho antes de 0.9.14; el
  noveno, `sntp_host`, es opcional y puede ir vacío).
- **FR-POR-04** [Must] [derived]: un envío con algún campo fuera de las reglas
  de validación de §17 deberá responderse con el error del
  campo y no deberá modificar la NVS.
- **FR-POR-05** [Must] [derived]: un envío válido cuya unión STA no obtenga IP
  en ≤ **20 s** deberá responderse con «no se pudo conectar»,
  dejando el AP activo y la NVS sin cambios.
- **FR-POR-06** [Must] [derived]: un envío válido con unión STA exitosa deberá
  persistir la configuración y reiniciar el nodo en ≤ **5 s**;
  tras el reinicio, el nodo arranca por T01.
- **FR-POR-07** [Must] [derived]: fuera de PORTAL y VALIDANDO (también en ESPERA),
  el nodo no deberá emitir ningún AP ni servir HTTP.
- **FR-POR-08** [Must] [user] (SEC-04, H-82 opción A): el portal deberá estar abierto
  como máximo **10 min** desde T02 (D24). Al vencer, el nodo deberá apagar el AP y
  detener el DNS y el HTTP del portal y pasar a ESPERA (T24), de la que solo sale con
  un reinicio, que vuelve a abrir el portal otros 10 min. Una prueba de unión en curso
  termina antes del cierre (T25).
- **FR-POR-09** [Must] [derived] (SEC-05): un `POST /` cuyo cuerpo no llega completo
  tras 3 esperas de lectura consecutivas sin datos, o en 20 s desde el inicio de la
  lectura del cuerpo aunque lleguen datos poco a poco (D25), deberá responderse con
  `408 Request Timeout` y cerrar la conexión, sin generar el evento «envío» ni tocar
  la NVS; el portal deberá seguir atendiendo a otros clientes.
- **FR-POR-10** [Must] [derived] (SEC-06): el DNS y el HTTP del portal deberán atender
  solo a clientes de la red del AP (192.168.4.0/24) que se dirigen a la IP del AP
  (192.168.4.1). El socket DNS escucha en todas las direcciones y, con cada consulta,
  lee con `IP_PKTINFO` su destino y su interfaz de entrada: solo contesta si va a
  192.168.4.1, entró por la interfaz del AP y viene de 192.168.4.0/24; lo demás se
  descarta sin respuesta. Ligado a 192.168.4.1 y a la interfaz con `SO_BINDTODEVICE`, el
  socket no contestaba a un iPhone real (H-83, 2026-11-15). El servidor HTTP cierra
  al aceptarla toda conexión cuya dirección local no sea 192.168.4.1 o cuya dirección
  remota no esté en 192.168.4.0/24. Motivo: lwIP acepta por cualquier interfaz un paquete
  dirigido a una IP propia (host débil); en VALIDANDO, un equipo de la red doméstica
  podría llegar a 192.168.4.1 a través del STA. Una dirección de origen falsificada de
  192.168.4.0/24 no sirve: la respuesta sale por el AP.

### 11.3 Contratos de verificación

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| FR-POR-01 | NVS borrada; arrancar | SSID `clima-xxxxxx` abierto en el escaneo en ≤ 10 s | AP con contraseña; SSID con la zona o el sitio | bench |
| FR-POR-02 | `GET /generate_204` y `GET /hotspot-detect.html` | host: 302 a `http://192.168.4.1/` en los dos; bench, unido al AP y por el relé del banco (que sigue la redirección): el formulario de §17 servido por el portal; esta fila no distingue un 302 de un 200 con el formulario, el 302 lo prueba la fila host | 204 o 200 sin pasar por el portal; una respuesta que no venga del portal | host + bench |
| FR-POR-02 | Unido al AP, un cliente del portal que resuelve con el DNS del nodo: `GET http://example.com/` | 302 a `http://192.168.4.1/` o el formulario de §17 | Una respuesta que no venga del portal | bench (`bench-portal-dns`) · alt. manual |
| FR-POR-03 | `GET /` | HTML con los 9 campos nombrados en §17 | Campos rellenos con secretos | bench |
| FR-POR-04 | Validador con cada caso límite de §17 (longitud 0, máximo y máximo + 1; `zona` y `sitio` con `/`, `+`, `#`, mayúsculas o espacio; `sntp_host` vacío, válido, de 64 caracteres, con `_` o espacio y con una IPv4 mala) | Rechazo con el campo nombrado; en el DUT, tras el envío por el portal, un reset muestra `con: ARRANQUE -> PORTAL (fin_arranque)` y ninguna `nvs: config escrita` (§18) | Aceptar un valor inválido; escribir en la NVS (una línea `nvs: config escrita`) | host + bench |
| FR-POR-05 | Envío con una contraseña Wi-Fi errónea | «no se pudo conectar» en ≤ 20 s (+ 5 s de tolerancia por el cambio de canal); el AP sigue visible; tras el caso, un reset muestra `con: ARRANQUE -> PORTAL (fin_arranque)` y ninguna `nvs: config escrita` | Persistir; reiniciar | bench |
| FR-POR-06 | Envío con datos correctos | El AP desaparece en ≤ 5 s desde `con: VALIDANDO -> ARRANQUE (wifi_up)`; el log serie muestra, en orden, `boot:`, `cfg: sitio=<sitio enviado> zona=<zona enviada>`, `con: ARRANQUE -> CONECTANDO_WIFI (fin_arranque)` y `con: CONECTANDO_WIFI -> CONECTANDO_BROKER (wifi_up)` (§18) | Volver a PORTAL tras reiniciar | bench |
| FR-POR-07 | DUT configurado (CONECTANDO_WIFI o posterior); escaneo y `GET http://<ip-dut>/` | Ningún SSID `clima-*`; conexión rechazada | Respuesta HTTP | bench |
| FR-POR-08 | Como el contrato de T24 | Como T24 | Como T24 | bench |
| FR-POR-09 | Función que decide, por cada resultado de lectura del cuerpo y el tiempo desde su inicio, si seguir, esperar otra vez o cortar: 2 esperas sin datos y luego datos; 3 esperas seguidas; 1 byte por espera; error de socket | Seguir; 408 a la tercera espera; 408 al pasar 20 s aunque lleguen datos; cortar sin respuesta | Esperar sin límite; 408 con el cuerpo completo dentro del plazo | host |
| FR-POR-10 | Función que decide si se atiende una conexión según su dirección local y la del cliente: (192.168.4.1, 192.168.4.x), (la IP del STA, …), (192.168.4.1, una IP de la red doméstica), 0.0.0.0; y, para el DNS, además la interfaz de entrada (la del AP, la del STA, desconocida); revisión del uso de `IP_PKTINFO` en el socket DNS | Solo (192.168.4.1, 192.168.4.0/24) se atiende; el DNS, además, solo por la interfaz del AP | Atender por la IP del STA o a un cliente de fuera de 192.168.4.0/24 | host + other (revisión) |

## 12. Receptor de comandos OTA

### 12.1 Esquema

Tópico `<sitio>/<zona>/<nodo>/cmd/ota`. Payload `{"url":"<string, 1–512 bytes>"}`.
Un payload que no sea JSON, que no tenga `url` o que tenga claves extra se
rechaza con `rechazado:payload`.

### 12.2 Requisitos

- **FR-OTA-01** [Must] [user]: en OPERATIVO, el nodo deberá aceptar comandos
  OTA en `<sitio>/<zona>/<nodo>/cmd/ota` con el esquema de §12.1 y entregarlos a
  la política de §7.
- **FR-OTA-09** [Must] [derived]: un payload que no cumpla §12.1 deberá
  rechazarse con `rechazado:payload` sin descargar nada.

### 12.3 Contratos de verificación

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| FR-OTA-01 | Publicar `{"url":"https://github.com/rafaelrodWebpos/villa-nodo-clima-piloto/releases/download/<tag>/<asset>"}` | `status` con `ota` = `en_curso` en ≤ 2 s | Ignorar el comando | bench |
| FR-OTA-09 | Parser con `{}`, `{"url":5}`, `no-json`, URL de 513 bytes y `{"url":"…","x":1}` | `rechazado:payload` en todos | Fallo de memoria; aceptación | host |

---

# Parte C — Fundación (L0)

## 13. Wi-Fi, DNS y sincronización de hora (SNTP)

ESP-IDF `esp_wifi` (STA, y AP+STA solo en PORTAL y VALIDANDO), `esp_netif`,
DHCP y el cliente SNTP de lwIP. Se configuran y se usan; no se implementan, y
se prueban de forma transitiva a través de §6, §9 y §11. Orden de arranque: la
NVS, después la pila Wi-Fi y, tras T08, SNTP.

La **regla de validez de la hora** sí es código propio: una función pura
(sincronizado en este arranque, reloj actual, fecha de build → válida o no) que
se prueba en host.

### 13.1 Requisitos de hora

- **FR-TIME-01** [Must] [user]: tras cada `wifi_up` (T08), el nodo deberá
  sincronizar el reloj por SNTP con los servidores de FR-TIME-07 y tener hora
  válida en ≤ **30 s** si el principal es alcanzable, o en ≤ **75 s** si solo lo
  es el respaldo (FR-TIME-08). (Hasta 0.9.13: `pool.ntp.org` y 30 s.)
- **FR-TIME-02** [Must] [user]: la hora deberá considerarse válida solo si se
  completó una sincronización SNTP desde el último arranque **y** el reloj
  resultante no es anterior a la fecha de build del firmware. En cualquier
  otro caso, la hora no es válida.
- **FR-TIME-03** [Must] [user]: sin hora válida, el nodo deberá publicar cada
  medida con `"ts": null` y `status` con `hora_valida` = `false`; ningún
  mensaje deberá llevar un `ts` anterior a la fecha de build (en particular,
  ninguna fecha de 1970).
- **FR-TIME-04** [Should] [derived]: el nodo deberá resincronizar cada **1 h**; una resincronización fallida no deberá invalidar una hora ya
  válida. Un intento de sincronización falla cuando pasan **30 s** desde su
  inicio sin respuesta del servidor [user].
- **FR-TIME-05** [Must] [user]: la falta de hora válida no deberá retrasar ni
  impedir la medición ni la publicación.
- **FR-TIME-06** [Must] [user]: mientras tenga IP y no tenga hora válida, el
  nodo deberá enviar una petición SNTP al menos cada **15 s**.
- **FR-TIME-07** [Must] [user] (G6, 2026-12-05): el servidor SNTP **principal** deberá ser
  `sntp_host` si no está vacío y, si lo está, `mqtt_host`: la Pi del broker, que también es la
  de HA y da la hora a la casa sin internet (C-CAJ-01 del tablero). El **respaldo** deberá ser
  `pool.ntp.org`. Ninguna dirección de una casa deberá ir compilada en el firmware: el
  principal sale siempre de la configuración del nodo (§17, C-CFG-01), y el repo solo trae
  ejemplos genéricos.
- **FR-TIME-08** [Must] [user] (G6, 2026-12-05): cada intento de sincronización deberá ir
  a un solo servidor. El primero tras `wifi_up` y el primero de cada resincronización van al
  principal; tras un intento fallido (FR-TIME-04), el siguiente va al otro servidor, y así
  alternando hasta sincronizar. La línea E6 `sntp: inicio <srv>` nombra el servidor de cada
  petición. Si no contesta ninguno, el nodo sigue alternando sin parar (FR-TIME-06), publica sin
  hora (FR-TIME-03, FR-TIME-05) y no se reinicia ni cambia de estado por eso.

> **Nota (0.9.14):** la nota de 0.1.0 («el servidor NTP será el hub local») queda cumplida por
> FR-TIME-07 (G6). Seguridad: SNTP sin autenticación en la LAN, igual que antes con
> `pool.ntp.org`; FR-TIME-02 sigue rechazando una hora anterior a la fecha de build.

### 13.2 Contratos de verificación

```yaml
id: FR-TIME-03
verification:
  preconditions:
    - DUT configurado; el banco bloquea UDP/123 (SNTP) hacia fuera; broker accesible.
  stimulus:
    - Cortar y devolver la alimentación del DUT; mantener SNTP bloqueado 5 min; desbloquearlo.
  expected_observations:
    - Mientras SNTP está bloqueado, todas las medidas llegan con "ts": null y `status` con hora_valida = false.
    - Tras desbloquear, en ≤ 30 s, las medidas llevan ts entero con |ts − hora de llegada al suscriptor| ≤ 2 s (reloj del suscriptor sincronizado por NTP), y hora_valida = true.
  timing: ≤ 30 s desde el desbloqueo hasta el primer ts válido (más hasta 60 s de ciclo)
  tolerance: un ciclo de medición
  prohibited_outcomes:
    - Cualquier ts < fecha de build del firmware (incluidos 0 y 1970).
    - Que falte una publicación por no tener hora (viola FR-TIME-05).
    - Que la clave ts desaparezca del JSON (viola FR-MQTT-02).
  tier: bench⁺
  evidence: [todos los mensajes de medida y status de la ventana, instantes de bloqueo y desbloqueo]
  cleanup: [SNTP desbloqueado]
```

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| FR-TIME-01 | SNTP accesible; `wifi_up` | `sntp: sincronizado ts=<epoch>` (§18) en ≤ 30 s desde `con: CONECTANDO_WIFI -> CONECTANDO_BROKER (wifi_up)`; `hora_valida` = true en el primer `status` posterior | Ninguna `sntp: sincronizado` en 30 s; `hora_valida` = false en el primer `status` posterior a la sincronización | bench⁺ |
| FR-TIME-02 | Función de validez: (sincronizado = no, reloj = 2030), (sí, reloj = 1970), (sí, reloj = build − 1 s), (sí, reloj = build + 1 s) | No válida, no válida, no válida, válida | Considerar válido un reloj solo porque «parece reciente» | host |
| FR-TIME-02 | Imagen de banco; tras una sincronización, bloquear SNTP (`bench-sntp-block`) y enviar el comando serie `reiniciar` (E13, §18) | `boot: … reset=sw`; `hora_valida` = false en los `status` tras el reinicio | Reutilizar sin resincronizar la hora del RTC del arranque anterior | bench⁺ |
| FR-TIME-04 | Hora válida; bloquear SNTP 2 h | `hora_valida` sigue en true; el log registra `sntp: fallo` (§18) en el intento de resincronización | Pasar a `ts` = null | bench⁺ |
| FR-TIME-05 | AP del banco sin salida a Internet (SNTP inalcanzable) desde el arranque | Primera medida en vivo ≤ 30 s después del encendido estimado como en FR-CON-05, con `ts` = null | Esperar a la hora para publicar | bench (sin salida a Internet) |
| FR-TIME-06 | AP del banco sin salida a Internet (SNTP inalcanzable); DUT con IP durante 5 min | Intervalos entre líneas `sntp: inicio <srv>` (§18) consecutivas ≤ 15 s | Un intervalo > 15 s; dejar de intentar tras un `sntp: fallo` | bench (sin salida a Internet) |
| FR-TIME-07 | Función de elección con (`sntp_host` vacío, `mqtt_host` = `broker.example`), (`ntp.example`, `broker.example`) y (`192.0.2.10`, `broker.example`) | Principal `broker.example`, `ntp.example` y `192.0.2.10`; respaldo siempre `pool.ntp.org` | Principal vacío; el respaldo como principal con `mqtt_host` puesto | host |
| FR-TIME-07 | Revisión del código, Kconfig y `sdkconfig*.defaults` (con C-CFG-01) | El único servidor compilado es `pool.ntp.org`; el principal se lee de la NVS | Un nombre o una IP de una casa o del banco compilados como servidor | other (revisión + CI) |
| FR-TIME-07 | Banco con servidor NTP en la red de su AP (`bench-ntp-lan`) y sin salida a Internet; `sntp_host` vacío; reset posterior | `sntp: inicio <mqtt_host>` y `sntp: sincronizado` en ≤ 30 s desde `wifi_up`; `hora_valida` = true | Ninguna petición al principal; `ts` = null pasado el plazo | bench (bloqueada hasta `bench-ntp-lan`) |
| FR-TIME-07 | Casa sin internet; la Pi con su NTP local (C-CAJ-01); reiniciar el nodo | `hora_valida` = true y `ts` real en el primer `status` tras sincronizar, en ≤ 30 s desde `wifi_up` | `ts` = null más allá del plazo; hora de 1970 | field |
| FR-TIME-08 | Planificador SNTP (lógica pura) con el principal sin respuesta y el respaldo con ella; luego los dos sin respuesta 5 min; luego hora válida y resincronización | Intentos a principal, respaldo, principal…; sincroniza en el primer intento al respaldo; sin ninguno, alterna cada 30 s y pide cada ≤ 15 s; la resincronización empieza por el principal | Dos intentos seguidos al mismo servidor tras un fallo; dejar de pedir | host |
| FR-TIME-08 | AP del banco con salida a Internet; el broker del banco sin servidor NTP (el banco de hoy); `sntp_host` vacío; reset posterior | Primera `sntp: inicio <mqtt_host>`; tras su `sntp: fallo`, `sntp: inicio pool.ntp.org` y `sntp: sincronizado` en ≤ 75 s desde `wifi_up`; `hora_valida` = true | Quedarse solo en el principal; un reinicio; una medida perdida por esperar la hora | bench⁺ |

## 14. Cliente MQTT y HTTPS OTA

`esp-mqtt` (componente gestionado en ESP-IDF 6.x) y `esp_https_ota` con el
bundle de certificados de ESP-IDF. El rollback lo ejecuta el bootloader con la
validación de la aplicación habilitada. Se prueban de forma transitiva a
través de §7, §9 y §12.

## 15. NVS, I²C, FreeRTOS y watchdog

- NVS en la partición `nvs` (§2.2); la configuración se escribe de forma
  atómica (todo o nada) en T05.
- Driver I²C maestro de ESP-IDF (C-HW-04, C-HW-05).
- **NFR-WDT-01** [Must] [pack:esp32]: si la tarea de medición o la de
  conectividad dejan de alimentar el watchdog de tareas durante **30 s**, el nodo deberá reiniciarse, y su siguiente `status` deberá
  mostrar `reset` = `task_wdt`.

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| NFR-WDT-01 | Imagen de banco; comando serie `wdt-test` (E13, §18; `bench-serial-write`) | `wdt: bloqueando medicion` y, en 30 s (+ 2 s) desde esa línea, `boot: … reset=task_wdt` | Que el nodo quede colgado (ninguna línea `boot:` en 40 s); que la imagen de producción incluya el comando (C-LOG-02) | target |
| NFR-WDT-01 | Funcionamiento de 24 h con ≥ 3 cortes de broker de 5 min | `uptime_s` monótono en todos los `status` y `reset` sin cambio | Una línea `boot:` con `reset=task_wdt`; un `uptime_s` decreciente | bench |

---

# Parte D — Aspectos transversales

## 16. Identidad del nodo

- **FR-ID-01** [Must] [derived]: el identificador del nodo deberá ser
  **`clima-` seguido de los 3 últimos bytes de la MAC STA en hexadecimal en
  minúsculas** (p. ej., `clima-a1b2c3`), y deberá ser estable entre
  reinicios y OTA.

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| FR-ID-01 | Función con la MAC `AA:BB:CC:DD:EE:FF` | `clima-ddeeff` | Mayúsculas; otro prefijo | host |
| FR-ID-01 | Comparar el `<nodo>` de la línea `boot:` (§18) (y el SSID del portal) a lo largo de 3 reinicios por la línea de reset del banco, no por corte de alimentación (CR-TB-10) | Idéntico | Cambio del id | bench |

## 17. Catálogo de configuración

| Nombre | Tipo | Por defecto | Validación (D11) | Persistencia | Sensibilidad | Interfaz | Efecto | Reset |
|---|---|---|---|---|---|---|---|---|
| `wifi_ssid` | string | ninguno | 1–32 bytes | NVS | operativa (identifica la red) | portal | reinicio (T05) | se borra con la NVS |
| `wifi_pass` | string | vacío | vacío (red abierta) u 8–63 ASCII imprimible | NVS | **secreto** | portal | reinicio | se borra con la NVS |
| `mqtt_host` | string | ninguno | 1–63 caracteres `[A-Za-z0-9.-]`, nombre de host o IPv4 decimal | NVS | operativa | portal | reinicio | se borra con la NVS |
| `mqtt_port` | entero | 1883 | 1–65535 | NVS | pública | portal | reinicio | se borra con la NVS |
| `mqtt_user` | string | vacío | 0–64 bytes | NVS | operativa | portal | reinicio | se borra con la NVS |
| `mqtt_pass` | string | vacío | 0–64 bytes | NVS | **secreto** | portal | reinicio | se borra con la NVS |
| `zona` | string | ninguno | `^[a-z0-9_-]{1,32}$` | NVS | operativa (puede identificar la vivienda) | portal | reinicio | se borra con la NVS |
| `sitio` | string | ninguno | `^[a-z0-9_-]{1,32}$` (D23) | NVS | operativa (identifica la propiedad) | portal | reinicio | se borra con la NVS |
| `sntp_host` | string | vacío (= usar `mqtt_host`, FR-TIME-07) | vacío, o la regla de `mqtt_host`: 1–63 caracteres `[A-Za-z0-9.-]`, nombre de host o IPv4 decimal | NVS | operativa | portal | reinicio | se borra con la NVS |
| Hosts OTA permitidos | lista | §7 | — | firmware | pública | build | nueva imagen | — |
| Servidor SNTP de respaldo | string | `pool.ntp.org` | — | firmware | pública | build | nueva imagen | — |
| `ota_repo` | string | `rafaelrodWebpos/villa-nodo-clima-piloto` | `owner/repo` de GitHub | firmware | pública | build | nueva imagen | — |
| `CONFIG_NODO_UDP_LOG`, `_HOST`, `_PORT` | bool / IPv4 / entero | `n` / `192.168.4.1` / `5555` | §18.1 | firmware | operativa | build (Kconfig) | nueva imagen | — |
| `CONFIG_NODO_BENCH_BUILD` | bool | `n` | `y` solo en la imagen de banco; habilita los comandos serie de §18 (E13, C-LOG-02) | firmware | pública | build (Kconfig) | nueva imagen | — |
| `CONFIG_NODO_TEST_SIN_MQTT` | bool | `n` | `y` solo en la imagen de prueba de FR-OTA-07 (pre-release `ota-test-*`): no arranca el cliente MQTT | firmware | pública | build (Kconfig) | nueva imagen | — |

- **FR-CFG-01** [Must] [user]: la configuración aprobada en el portal deberá
  mantenerse tras cortes de alimentación y OTA, hasta que se borre la NVS.
- **C-CFG-01** [Must] [user]: ningún campo de configuración en tiempo de
  ejecución debe tener un valor por defecto compilado que identifique una red,
  un broker o una ubicación.

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| FR-CFG-01 | Nodo configurado; 5 cortes de alimentación (Fase 2; la consola del banco no captura el arranque tras un corte, CR-TB-10) | Suscriptor conectado desde antes de cada corte; tras cada corte, el primer `status` en vivo (retain = 0) llega con `reset` = `poweron`, publicado bajo `<sitio>/<zona>/<nodo>/status` con el sitio y la zona configurados. En este banco el EN no está cableado al DUT (2026-11-06), así que `poweron` solo puede venir del corte. | Abrir el portal; un `status` con otro sitio o zona | bench |
| FR-CFG-01 | Nodo configurado; OTA A → B (Fase 3) | B publica en los mismos tópicos `<sitio>/<zona>/…` | Abrir el portal | bench⁺ · alt. field |
| C-CFG-01 | Revisar `sdkconfig.defaults`, Kconfig y el código fuente | Los 8 campos de cadena de §17 (`wifi_ssid`, `wifi_pass`, `mqtt_host`, `mqtt_user`, `mqtt_pass`, `zona`, `sitio`, `sntp_host`; 7 antes de 0.9.14) arrancan en «ninguno» o en cadena vacía, y los tópicos se construyen solo a partir de `sitio`, `zona` y el identificador del nodo | Un literal no vacío como valor inicial de cualquiera de ellos (SSID, IP, host, usuario, clave, zona o sitio) en `sdkconfig.defaults`, Kconfig o el código; un prefijo de tópico literal (p. ej., `villa/`) | other (revisión + CI) |

## 18. Observabilidad

El log serie (UART0 por el CH343, con copia por USB-Serial/JTAG; C-HW-08) registra cada transición de §6.3 como
`con: <ESTADO> -> <ESTADO> (<evento>)`, cada ciclo de medición y cada decisión
OTA. Durante una descarga OTA registra además el progreso como `ota: <n> %`
cada vez que lo descargado cruza un múltiplo de 10 % (10, 20 … 100) [user]. Los tests consumen ese formato de log; cambiarlo es un cambio de
interfaz. El diagnóstico remoto es `status` (§9.3).

Además, estas líneas son normativas [user]. Ninguna escribe secretos; `sitio` y `zona` son
operativos, no secretos (§17).

| Ref. | Línea | Cuándo se escribe |
|---|---|---|
| E0 | `con: <ESTADO> -> <ESTADO> (<evento>)` | En cada fila de §6.3, incluidas las autotransiciones T03, T07, T09, T10, T12, T13, T18 y T21, salvo T23: es de la región de validación de imagen, no del gestor de conectividad, y se observa con `ota: rollback` (E9) |
| E1 | `boot: <nodo> fw=<versión> reset=<causa> part=<ota_0\|ota_1> img=<pendiente\|valida>` | Una vez por arranque, antes de cualquier otra línea de la aplicación; `<causa>` toma los valores de `reset` de §9.3 y `part` es el slot en ejecución |
| E2 | `cfg: sitio=<sitio> zona=<zona>` | Al leer de la NVS una configuración válida, antes de T01 |
| E3 | `med: T=<t> HR=<h> Td=<td\|->` · `med: invalida (<nack\|timeout\|crc>)` | En cada ciclo de medición, en cualquier estado; `Td=-` cuando no se calcula (FR-MED-04) |
| E4 | `wifi: intento <n>` | Al lanzar cada intento de unión STA; `<n>` vuelve a 1 tras cada conexión lograda |
| E5 | `mqtt: intento <n>` | Al lanzar cada intento de conexión MQTT; `<n>` vuelve a 1 tras cada conexión lograda |
| E6 | `sntp: inicio <srv>` · `sntp: sincronizado ts=<epoch>` · `sntp: fallo` | Al enviar cada petición SNTP, con el servidor al que va (principal o respaldo, FR-TIME-08) · al sincronizar · al fallar un intento (FR-TIME-04) |
| E7 | `ota: estado <valor>` | En cada cambio del campo `ota` de `status` (§9.3), con su nuevo valor |
| E8 | `ota: ignorado retained` | Al ignorar un comando OTA retained (FR-OTA-04) |
| E9 | `ota: imagen validada` · `ota: rollback` | Al marcar VÁLIDA la imagen (T11) · al reiniciar por T23 |
| E10 | `nvs: config escrita` | Al terminar la escritura atómica de la configuración en T05; en ningún otro caso |
| E11 | `UDP logging -> <host>:<port>` | Con `CONFIG_NODO_UDP_LOG=y`, al obtener IP, como primera línea enviada por UDP (FR-LOG-02) |
| E12 | `i2c: scan sda=<g> scl=<g> hz=<f> ack=<lista\|ninguno>` | Solo en el firmware de prueba de C-HW-04/05, tras escanear el bus |
| E14 | `portal: dns detenido` · `portal: dns no disponible` | Al terminar la tarea del DNS cautivo en T24 · en T02, si el socket DNS no se pudo ligar; el portal sigue sin DNS cautivo (FR-POR-08, FR-POR-10) |
| E15 | `wifi: sin ip (<perdida\|60s>)` | Al tratar como `wifi_down` la pérdida de la IP del STA o 60 s asociado sin IP, fuera de VALIDANDO (FR-CON-08) |

**Comandos serie de la imagen de banco (E13) [user].** Solo con
`CONFIG_NODO_BENCH_BUILD=y`, el nodo lee comandos terminados en salto de línea
por la consola primaria (UART0) y también por el USB-Serial/JTAG (FIFO de recepción
por sondeo, sin driver), y atiende estos dos:

| Comando | Efecto | Línea | Contratos |
|---|---|---|---|
| `wdt-test` | La tarea de medición deja de alimentar el watchdog de tareas | `wdt: bloqueando medicion` | NFR-WDT-01 (target) |
| `reiniciar` | Reinicio por software (`esp_restart`) | la siguiente `boot:` con `reset=sw` | FR-TIME-02 (bench⁺) |

Escribir en la consola es la capacidad `bench-serial-write` del plan de pruebas.

- **C-LOG-02** [Must] [user]: los comandos serie (E13) deben existir solo en la
  imagen de banco (`CONFIG_NODO_BENCH_BUILD=y`); la imagen de producción no debe
  leer comandos de la consola.

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| C-LOG-02 | Imagen de producción e imagen de banco del mismo commit: buscar las cadenas `wdt-test` y `wdt: bloqueando medicion` en ambos binarios; revisar que el lector de comandos solo se compila con `CONFIG_NODO_BENCH_BUILD=y` | Cadenas ausentes en la de producción y presentes en la de banco; el lector, solo bajo ese símbolo | Una release `v*.*.*` con alguna de las dos cadenas; un lector de consola compilado sin el símbolo | other (CI + revisión) |

### 18.1 Log por UDP hacia el banco [user]

La imagen de banco puede enviar una copia de cada línea de log, como texto
plano en un datagrama UDP, al receptor del testbench. Se gobierna por Kconfig:

| Símbolo | Tipo | Por defecto | Valor en la imagen de banco |
|---|---|---|---|
| `CONFIG_NODO_UDP_LOG` | bool | `n` | `y` |
| `CONFIG_NODO_UDP_LOG_HOST` | IPv4 decimal | `192.168.4.1` | IP del testbench en su AP [derived: contrato del testbench; se confirma en /commission] |
| `CONFIG_NODO_UDP_LOG_PORT` | entero | `5555` | `5555` [derived: contrato del testbench] |

- **C-LOG-01** [Must] [user]: la imagen de producción (la de las releases
  `v*.*.*`) debe construirse con `CONFIG_NODO_UDP_LOG=n`.
- **FR-LOG-01** [Must] [user]: con `CONFIG_NODO_UDP_LOG=n`, el nodo no deberá
  emitir ningún datagrama de log por la red.
- **FR-LOG-02** [Must] [user]: con `CONFIG_NODO_UDP_LOG=y`, el nodo deberá
  enviar cada línea del log serie, en ≤ 1 s desde que la escribe, solo al
  host:puerto de Kconfig y por unicast, una vez que tenga IP.
- **FR-LOG-03** [Must] [derived]: un receptor UDP ausente o inalcanzable no
  deberá retrasar el ciclo de medición ni la publicación, ni provocar
  reinicios.

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| C-LOG-01 | Imagen de producción e imagen de banco del mismo commit; buscar el marcador de banco en ambos binarios | El marcador está ausente en la de producción y presente en la de banco | Una release con el marcador | other (CI) |
| FR-LOG-01 | Imagen de producción en OPERATIVO; capturar el tráfico UDP del DUT durante el arranque y 3 ciclos (`bench-traffic-capture`, CR-TB-04; bloqueado hasta que el banco la reporte) | Solo DHCP, DNS y SNTP | Datagramas al puerto 5555 o a cualquier otro destino | bench |
| FR-LOG-02 | Imagen de banco; receptor en el host:puerto configurado; arrancar y observar 3 ciclos tras obtener IP | Llega `UDP logging -> <host>:<port>` (E11, §18) y, durante los 3 ciclos, cada línea del log serie llega al receptor en ≤ 1 s | Líneas perdidas con el receptor activo; una línea que llega más de 1 s después de escribirse | bench |
| FR-LOG-02 | Imagen de banco; capturar el tráfico UDP del DUT durante el arranque y 3 ciclos (`bench-traffic-capture`, CR-TB-04) | Los datagramas de log van por unicast solo al host:puerto de Kconfig | Broadcast; otro destino | bench |
| FR-LOG-03 | Imagen de banco con `CONFIG_NODO_UDP_LOG_HOST` apuntando a una IP sin uso de la red del banco, durante 10 ciclos | En cada ciclo, 3 medidas en vivo y un `status`; intervalos entre medidas en [59, 61] s | Un hueco > 61 s entre medidas; un `uptime_s` menor (reinicio); bloqueo | bench |

## 19. Seguridad

### 19.1 Perfil de amenazas — «LAN doméstica, repositorio público»

| Elemento | Supuesto |
|---|---|
| Actores | (a) Cualquiera en Internet que lea el repositorio público y las releases; (b) un dispositivo o persona dentro de la LAN; (c) alguien al alcance de radio durante el aprovisionamiento; (d) alguien con acceso físico al nodo |
| Red de confianza | Ninguna para la confidencialidad; la LAN se considera observable |
| Exposición remota | Ningún puerto de escucha en OPERATIVO (FR-POR-07); solo conexiones salientes (MQTT, SNTP, HTTPS) |
| Confidencialidad | Las credenciales no deben salir del nodo por ninguna interfaz que este controle. **No se reclama confidencialidad en reposo** ni en el tránsito MQTT |
| Integridad / autenticidad del firmware | Origen autenticado por TLS frente a una lista de hosts permitidos; sin firma de imagen |
| Ciclo de vida de credenciales | Se introducen por el portal y solo se borran con la NVS; nunca se muestran de vuelta |
| Secure Boot / cifrado de flash | Deshabilitados (riesgos aceptados en §4) |
| Recuperación | Borrar la NVS por USB devuelve el nodo a PORTAL |

**Riesgos aceptados.** (b) puede leer las credenciales MQTT y falsear medidas
o comandos, pero no puede instalar un firmware fuera de los hosts permitidos.
(c) puede leer las credenciales Wi-Fi enviadas al AP abierto durante el
aprovisionamiento y, mientras el portal está abierto, configurar el nodo antes que
el propietario (SEC-04); la ventana se limita a 10 min desde el arranque
(FR-POR-08). (d) puede extraer las credenciales leyendo la flash. Una
cuenta de GitHub comprometida puede distribuir firmware.

### 19.2 Requisitos

- **NFR-SEC-01** [Must] [user]: el repositorio no deberá contener
  credenciales, SSIDs, direcciones de broker o IP de la instalación, nombres de
  zona o de sitio reales ni datos que identifiquen el lugar de instalación, en ningún
  fichero ni en el historial de git.
- **NFR-SEC-02** [Must] [derived]: las imágenes de firmware publicadas no
  deberán contener SSIDs, contraseñas, hosts de broker, zonas ni sitios.
- **FR-SEC-03** [Must] [derived]: el nodo no deberá emitir `wifi_pass` ni
  `mqtt_pass` por el log serie, por el log UDP, por MQTT ni por HTTP.
- Las reglas OTA de seguridad son FR-OTA-02, FR-OTA-03, FR-OTA-04, FR-OTA-05,
  FR-OTA-13 y FR-OTA-14 (§7); las del portal y del STA, FR-POR-08 a FR-POR-10 y
  FR-CON-07.

| ID | Precondición · estímulo | Observación esperada | No debe ocurrir | Nivel |
|---|---|---|---|---|
| NFR-SEC-01 | Escáner de secretos (p. ej., gitleaks) sobre el árbol y el historial, más una lista de patrones prohibidos guardada fuera del repo, en cada push | 0 hallazgos | Que la CI pase con hallazgos | other (CI) |
| NFR-SEC-02 | Todas las releases y pre-releases publicadas (`v*`, `ota-test-*`) + `strings`, buscando los valores del banco (que residen fuera del repo) | 0 coincidencias | Cualquier coincidencia | other (CI) / bench |
| FR-SEC-03 | Aprovisionar con contraseñas marcador únicas; capturar el log serie y el log UDP del arranque, del portal y de 3 ciclos, las respuestas HTTP del portal, y suscribirse a `#` | El marcador no aparece en ninguna captura | Una subcadena del marcador de ≥ 4 caracteres, en claro o en base64, en el log serie, el log UDP, el broker o las respuestas HTTP del portal | bench |

### 19.3 Riesgos aceptados y revisión antes de cada release (auditoría S1)

Hallazgos de `testing/auditoria-seguridad-fase-2.md` que no llevan código (H-82, H-84).

| Hallazgo | Tratamiento | Qué se comprueba antes de cada release |
|---|---|---|
| SEC-01 — runner self-hosted con `--network=host` en un repositorio público | Riesgo aceptado con mitigación verificada el 2026-11-10: el repositorio exige aprobación de workflows para todos los colaboradores externos, y no había ningún runner registrado | Que la política siga en «todos los colaboradores externos»; que el runner se registre (`scripts/runner/register.sh`) solo durante la release y se pare después |
| SEC-02 — MQTT por TCP plano, sin TLS (§4.3) | Riesgo aceptado | `mqtt_host` por IP si es posible; usuario MQTT con ACL mínima (`<sitio>/<zona>/<nodo>/#` y `homeassistant/sensor/<nodo>/#`) |
| SEC-03 — sin Secure Boot, sin cifrado de flash ni de NVS, descarga ROM y JTAG abiertos (§4.3) | Riesgo aceptado: el nodo físico equivale a la clave del Wi-Fi (lo dice el manual) | Ninguna; se revisa si cambia el perfil de amenazas |
| SEC-12 — imagen de banco: comandos serie, log UDP en claro, 512 B de pila por tarea en el gancho del log | Mitigado por la CI (marcador de variante, E13 solo en banco, un tag construye producción) | Que la imagen del tag sea de producción (lo comprueba la CI) |
| SEC-13 — volcado de pánico por la consola | Riesgo aceptado (exige acceso físico, SEC-03) | Ninguna |
| SEC-14 — huella: MAC parcial en el SSID, versión en `status` y Discovery | Riesgo aceptado | Ninguna |
| Campo `sntp_host` del portal (G6, FSD 0.9.14) | Decisión del propietario 2026-12-05: se queda, validado con la misma regla que `mqtt_host` | Entra en la próxima auditoría del portal (S1): que el validador sea el de `mqtt_host` y que C-CFG-01 lo revise |
| SEC-15 — CVE y avisos de ESP-IDF 6.0.x y `espressif/mqtt` 1.1.0 | Revisión | Leer los «Espressif Security Advisories» de ESP-IDF 6.0.x y el changelog de `espressif/mqtt` posterior a la versión del `dependencies.lock` |
| SEC-08 — publicación de la release con `gh release create` | Implementado; el job solo corre con un tag `v*` | En el primer tag, comprobar que la release lleva el `.bin` y el `.elf` del build verificado |
| SEC-10 — anti-rollback por eFuse | No adoptado (queman eFuses); el rollback de aplicación es C-BLD-04 | Ninguna |

## 20. Build

Las restricciones C-HW-* y C-BLD-* (§2.2) y C-CFG-01 (§17) son las que lee el
build. Los componentes gestionados, el `sdkconfig` y la versión exacta de
ESP-IDF son HOW y están en `docs/Method/project/arquitectura.md`.

---

# Parte E — Operación y verificación

## 21. Procedimientos operativos (ruta de lectura)

Flashear por USB (C-BLD-*) → aprovisionar por el portal (§11) → operar: las
medidas llegan a HA (§5, §9, §10) → actualizar por OTA (§7, §12) →
recuperarse: automático ante cortes (§6), rollback (FR-OTA-07); manual,
borrando la NVS para reaprovisionar (§19.1). Los pasos concretos están en
`docs/UserDocumentation/Manual-de-usuario.md`.

## 22. Verificación y validación

### 22.0 Arquitectura de pruebas

| Nivel | Dónde | Qué cubre aquí |
|---|---|---|
| host | PC, compilador nativo, sin ESP-IDF | Validez de la hora, punto de rocío, redondeo, conversión y CRC del SHT41, serialización JSON, generador de Discovery, validación de §17, política OTA, parser de comandos, backoff, lógica de la tabla de transiciones, identificador |
| target | ESP32-S3 real | Lectura I²C, NVS, servidor HTTP del portal, watchdog |
| bench | DUT + AP Wi-Fi + broker + HA + operador | Recuperación, LWT, OTA y rollback, portal de extremo a extremo, ausencia de reinicios, exactitud |
| bench⁺ | bench cuyo AP da salida a Internet | SNTP con `pool.ntp.org`, que desde 0.9.14 es el respaldo (FR-TIME-01…04, FR-TIME-08, FR-MQTT-03, FR-MED-06; Fase 2), las caídas con hora (FR-MQTT-10, FR-MQTT-11) y OTA contra releases reales de GitHub del repo (Fase 3) |
| field | El nodo instalado en la vivienda, con su router, su broker y su HA | Alternativa a bench⁺ solo en los contratos marcados «alt. field» (OTA); solo se manda y se observa |
| other | CI / revisión | Secretos en el repo y en las releases, C-CFG-01, C-LOG-01 |
| manual | Un teléfono real unido al AP del nodo, con fecha, commit y pasos anotados | Solo como alternativa declarada en un contrato («alt. manual»: la fila de `http://example.com/` de FR-POR-02 mientras CR-TB-09 siga abierta). Vale solo para el commit anotado: si cambia el código del portal o de su DNS (`components/portal` o lo que sirva FR-POR-02), la prueba se repite antes de cerrar una fase o de publicar un release, y el plan la marca como vencida hasta entonces [user] |

**Reset posterior.** En un contrato, «un reset posterior» es un reset por la línea de reset
del banco (`/api/serial/reset`), nunca un corte de alimentación: tras un corte, la consola del
banco no captura el arranque (CR-TB-10).

**OTA contra GitHub real.** Las pruebas OTA usan releases reales de este
repositorio: los tags `v*.*.*` para versiones de producto, y pre-releases de
prueba con tags `ota-test-*` para las imágenes de prueba (versión B, imagen que
no alcanza OPERATIVO construida con `CONFIG_NODO_TEST_SIN_MQTT=y`, imagen para
otro chip, imagen truncada), fuera del espacio de nombres de las releases. Se
ejecutan en bench⁺ y, como la imagen de producción rechaza las `ota-test-*`
(FR-OTA-13, H-84), sobre la imagen de banco; la verificación de la release solo
comprueba que la imagen del tag rechaza una `ota-test-*`. Las alternativas field
con la imagen de producción solo usan releases `v*`. Si el banco no puede dar salida a Internet, pasan a field
solo los contratos marcados «alt. field». No valen en field y quedan bloqueados
en bench⁺ FR-OTA-08 y T22 (cortan el AP o el broker durante la descarga). No
necesitan Internet y se quedan en bench FR-OTA-01, FR-OTA-04 (corta y
restablece el AP del banco; el broker sigue en marcha) y FR-OTA-03 con T20 (tls), que usan el DNS del banco
(`bench-dns-override`) y un servidor HTTPS con certificado autofirmado. Los
contratos de hora en bench⁺ (FR-TIME-01…04, FR-MQTT-03, FR-MED-06) no tienen
alternativa field.

Correspondencia con capas: L2 en host como funciones puras; L1 con su núcleo
puro en host y el cable/flujo en target o bench; L0 de forma transitiva, sin
tests propios. La matriz componente × nivel se genera desde
`testing/test-plan.yaml` (`/build`), no se mantiene a mano.

### 22.1 Pruebas de aceptación

1. **Instalación en limpio.** NVS borrada → portal → aprovisionamiento → las
   entidades aparecen en HA en ≤ 2 min desde el envío del formulario.
2. **24 h de estabilidad.** Con 3 cortes de broker y 2 de Wi-Fi intercalados:
   `lecturas` = 1440 ± 2; publicaciones por medida = 1440 − ciclos sin
   OPERATIVO ± 2; 0 reinicios.
3. **Ciclo OTA completo.** A → B por comando; luego B → C, con C provocando el
   rollback a B.

### 22.2 Trazabilidad

Es generada: la produce el informe de `/build` a partir de los IDs de este
documento y de las entradas de `testing/test-plan.yaml`. No hay columna de
cobertura en este FSD.

---

## 23. Modos de falla (ronda 0.9.14: G2 y G6)

Regla del propietario (2026-12-05): cada ronda del FSD de un nodo recorre la lista completa de
la plantilla de modos de falla. Esta tabla la aplica a lo que cambia en 0.9.14: los contadores de
caídas (G2) y el servidor de hora (G6). El nodo de clima es CONFORT; G2 y G6 alimentan la caja
negra (A-32), que es IMPORTANTE. El nodo no tiene actuadores ni avisos propios: los avisos los da
HA (las alertas son de HA, 0.9.0). «Caja negra» es el historial de HA del tablero (FR-CAJ-T1).

| # | Modo | Cómo lo detecta | Qué hace solo (estado seguro) | Qué avisa y a quién | Cómo se recupera | Qué guarda la caja negra (A-32) | FR / TC que lo cubren |
|---|---|---|---|---|---|---|---|
| 1 | Corte de luz total, largo | El nodo no lo ve: se apaga. Al volver, `reset` = `poweron` | Arranca de cero: contadores en 0 y `ultima_caida` = `null`; con G6 toma la hora de la Pi aunque no haya internet | HA: `offline` del LWT (≤ 100 s, G3 del tablero) y vuelta con `reset`; el resumen lo manda HA | Solo al volver la luz: T01 → OPERATIVO | `offline`, el reinicio con `reset` y `uptime_s`, y la hora de arranque = hora − `uptime_s` (FR-CAJ-T7) | FR-MQTT-05, FR-MQTT-10, FR-TIME-07 · TC-MQTT-07, TC-TIME-12 |
| 2 | Corte breve o parpadeo, y vuelta en bucle | Igual que el 1; en bucle, varios `poweron` seguidos con `uptime_s` corto | Cada arranque pone los contadores en 0 (no se pueden sumar a través de reinicios: los suma HA) | HA: varios reinicios seguidos; parpadeos de 1–5 s sin alerta inmediata (tablero) | Solo | Cada reinicio con su `reset`; los contadores en 0 no borran lo ya guardado | FR-MQTT-10 · TC-DIAG-02 |
| 3 | Corte parcial: el nodo vive, pero cae la red, el AP, el broker o la Pi | `wifi_down` (incluida la pérdida de IP, FR-CON-08) o `mqtt_down`; sin hora: los intentos SNTP fallan | Sigue midiendo; reintenta con backoff; sube `caidas_red` o `caidas_broker`; si cae la Pi, la hora pasa al respaldo (FR-TIME-08) | HA ve `offline` si cayó el broker o la red; al volver, `ultima_caida` con tipo, inicio y duración | Solo (T08, T11; FR-CON-09 si el broker falta 10 min) | La caída con su tipo, inicio y duración, aunque no hubo reinicio (eso es G2) | FR-CON-08, FR-CON-09, FR-MQTT-10, FR-MQTT-11 · TC-MQTT-07, TC-DIAG-02 |
| 4 | Batería o fuente baja; batería agotada en un corte largo | `reset` = `brownout` al volver; si se agota, como el 1 | Igual que el 1 | HA: reinicio con `brownout` | Solo al volver la alimentación | El reinicio con `brownout` | FR-MQTT-08 · TC-DIAG-01 |
| 5 | Pérdida de Wi-Fi o de IP; reconexión | `wifi_down` (desasociación, `IP_LOST` en estados con IP o 60 s sin IP) | T16/T22 (o T14 si ya estaba en una caída); `caidas_red` + 1 solo al salir de OPERATIVO u OTA_DESCARGA, no en cada reintento ni en el T14 de dentro; la caída queda abierta hasta T11 | Al volver, el primer `status` lleva `caidas_red` y `ultima_caida` (`red`) | Solo, ≤ 90 s tras volver el AP (FR-CON-03) | Inicio y duración de la caída de red | FR-MQTT-10, FR-MQTT-11 · TC-DIAG-02, TC-MQTT-07 |
| 6 | Broker caído o lento; mensajes acumulados | `mqtt_down` en OPERATIVO u OTA_DESCARGA | T15/T22; `caidas_broker` + 1; no se acumulan medidas (fuera de alcance, §4.3); los contadores no se pierden porque viven en RAM, no en el broker | Al volver, `status` con `caidas_broker` y `ultima_caida` (`broker`) | Solo, ≤ 75 s (FR-CON-04) | Inicio y duración de la caída del broker | FR-MQTT-10, FR-MQTT-11 · TC-DIAG-02, TC-MQTT-07 |
| 7 | Pi o HA caído | Como el 6 si cae el broker; para la hora, el principal no contesta | Sigue midiendo; la hora pasa al respaldo si hay internet; con hora ya válida, la conserva (FR-TIME-04) | HA no puede avisar mientras está caído; al volver ve las caídas del nodo con su hora | Solo, al volver la Pi | La caída del broker vista desde el nodo, con su hora | FR-TIME-04, FR-TIME-08, FR-MQTT-11 · TC-TIME-09, TC-TIME-10 |
| 8 | Internet caído; Telegram no disponible | El respaldo SNTP no contesta | Nada distinto: con G6 la hora sale de la Pi, que no necesita internet (C-CAJ-01) | Nada desde el nodo; Telegram es de HA | No hace falta | Nada nuevo desde el nodo | FR-TIME-07 · TC-TIME-11, TC-TIME-12 |
| 9 | Sin hora (SNTP no responde), reloj que salta o zona horaria mal puesta | `hora_valida` = false; FR-TIME-02 rechaza un reloj anterior a la fecha de build | Mide y publica igual con `ts` = null (FR-TIME-03/05); alterna principal y respaldo cada 30 s (FR-TIME-08); `ultima_caida.inicio` = null, pero `inicio_uptime_s` y `duracion_s` siguen; la zona horaria no aplica (todo en UTC) | `status` con `hora_valida` = false; HA lo ve | Solo, cuando contesta cualquiera de los dos | `inicio_uptime_s`, para que HA ubique la caída con el `uptime_s` y la hora de llegada | FR-TIME-03, FR-TIME-08, FR-MQTT-11 · TC-TIME-09, TC-MQTT-06 |
| 10 | NVS vacía, corrupta o llena; configuración inválida o faltante | Configuración no válida al leer la NVS (T02) | PORTAL (y ESPERA a los 10 min); los contadores no usan la NVS, así que no la llenan ni dependen de ella; un `sntp_host` inválido no se puede guardar (FR-POR-04) y, vacío, vale `mqtt_host` | HA: el nodo no aparece | Reaprovisionar por el portal (o borrar la NVS por USB) | El `offline` del nodo | FR-POR-04, FR-TIME-07 · TC-POR-15 |
| 11 | Reinicio por watchdog, en bucle, o arranque tras un corte a mitad de escritura | `reset` = `task_wdt` u otro; la escritura de la NVS es atómica (T05) | Los contadores vuelven a 0 por diseño (FR-MQTT-10): el reinicio ya lo informa `reset`. Una caída abierta se pierde y no se publica | HA: reinicio con su `reset`; la caída abierta la reconstruye HA con el `offline` y el `online` | Solo | El reinicio; la duración del hueco la da HA (`offline` → `online`) | NFR-WDT-01, FR-MQTT-10 · TC-DIAG-02 |
| 12 | Sensor desconectado, fuera de rango, atascado o con ruido | No aplica a G2 ni a G6: lo cubren FR-SEN-02 y `err_sensor` (sin cambios) | — | — | — | — | FR-SEN-02 |
| 13 | Actuador que no responde | No aplica: el nodo de clima no tiene actuadores (el emisor IR es fase futura, §3.4) | — | — | — | — | — |
| 14 | Contradicción entre dos fuentes | Aplica a la hora: el principal y el respaldo pueden dar horas distintas. El nodo usa la primera sincronización válida (FR-TIME-02) y no compara | No se mezclan dentro de un intento (FR-TIME-08) | No avisa; la deriva entre la Pi y `pool.ntp.org` la vigila la Pi (FR-CAJ-T3 del tablero) | La resincronización de cada hora vuelve al principal | Nada nuevo | FR-TIME-08 |
| 15 | Orden remota duplicada, vieja o fuera de ventana | No aplica a G2 ni a G6: no añaden órdenes. La única orden es OTA (FR-OTA-04 ignora las retained) | — | — | — | — | FR-OTA-04 |
| 16 | Evento crítico que se pierde (cola llena, sin red), nunca en silencio | Una caída es justo un tiempo sin red: el nodo la guarda en RAM y la publica en el primer `status` al volver | No hay cola: los contadores no se pierden aunque haya varias caídas, y `ultima_caida` guarda la última. Las anteriores se ven por el contador | HA compara el contador con lo que ya guardó; si subió más de 1, sabe que hubo caídas que no vio | Solo | Cada subida del contador; la última con su detalle | FR-MQTT-10, FR-MQTT-11 · TC-MQTT-07 |
| 17 | Dos automatizaciones que se pisan | No aplica: el nodo no tiene automatizaciones; las de HA no cambian en esta ronda | — | — | — | — | — |
| 18 | OTA interrumpida o imagen mala | Como hoy (T20, T22, T23); T22 por red o broker cuenta como caída | Conserva la imagen; la caída se cuenta; tras T19 o T23 los contadores vuelven a 0 | `status` con `ota` = `error:red` y la caída | Solo (rollback del bootloader) | La caída y el resultado OTA | FR-OTA-12, FR-MQTT-10 · TC-DIAG-02 |
| 19 | Degradación lenta por salitre, humedad o calor | Para G2: más caídas de red con los meses (antena o placa): el contador lo muestra. Para G6 no aplica | Nada | HA puede comparar los contadores de los nodos semana a semana (no se pide en esta ronda) | Revisión física | Las caídas con su hora | FR-MQTT-10 |
| 20 | Casa cerrada 4 días: nadie ve el fallo en persona | Las caídas cortas sin reinicio ya no pasan en silencio (G2); la hora no depende de internet (G6) | Sigue midiendo y contando | HA manda el resumen por Telegram (tablero); el nodo no manda nada por sí mismo | Solo, o en la siguiente visita | Todo lo anterior, con hora local de la Pi | FR-MQTT-10, FR-MQTT-11, FR-TIME-07 |

---

## Apéndice A — Constantes

| Constante | Valor | Requisito |
|---|---|---|
| Periodo de medición | 60 s | FR-MED-01 |
| Backoff inicial / techo | 1 s / 60 s | FR-CON-02 |
| Keepalive MQTT | 60 s | FR-MQTT-05 |
| Prueba de unión del portal | 20 s | FR-POR-05 |
| Duración del portal | 10 min desde T02 | FR-POR-08 |
| Lectura del cuerpo del POST del portal | 3 esperas de 5 s sin datos o 20 s en total → 408 | FR-POR-09 |
| Ventana de validación de imagen | 300 s | FR-OTA-07 |
| Timeout del watchdog | 30 s | NFR-WDT-01 |
| `expire_after` | 180 s | FR-HA-03 |
| Magnus b / c | 17,62 / 243,12 °C | FR-MED-03 |
| Dirección del SHT41 / comando | 0x44 / 0xFD | §8.1 |
| IP del portal | 192.168.4.1 | §11 |
| Servidor SNTP principal / respaldo | `sntp_host` o, vacío, `mqtt_host` / `pool.ntp.org` | FR-TIME-07 |
| Plazo SNTP (principal / solo respaldo) / resincronización | 30 s / 75 s / 1 h | FR-TIME-01, FR-TIME-04, FR-TIME-08 |
| Fallo de un intento SNTP / reintento sin hora válida | 30 s sin respuesta / ≤ 15 s | FR-TIME-04, FR-TIME-06 |
| Hosts OTA / redirecciones máx. | `github.com`, `release-assets.githubusercontent.com` / 3 | FR-OTA-02 |

## Relacionado

- `docs/00-Overview.md` — mapa de planos.
- `docs/Method/AI-Workflow.md` — contrato de build.
- `docs/UserDocumentation/Manual-de-usuario.md` — manual.
