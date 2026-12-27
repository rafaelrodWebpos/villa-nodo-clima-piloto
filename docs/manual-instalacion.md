# Manual de instalación: nodo clima

**Placa:** Waveshare ESP32-S3-DEV-KIT-N8R8 · **Sensor:** SHT41 · **FSD:** 0.9.14 · **Datos tomados del commit:** 9c94bbf

Para el dueño de la casa y quien instala. Este nodo **solo mide y avisa**: no enciende ni corta nada.
No se ha probado en obra.

**Cómo leerlo.** «FSD:280» es la línea 280 de `docs/Functionality/FSD-nodo-clima.md`; las demás fuentes llevan su archivo y línea.
**Por confirmar** significa que ni el FSD ni el código lo dicen: no lo invente.
Donde el FSD y el código no coinciden, este manual no elige: está en la sección 5.

## 1. Pines y borneras

Los colores son **sugeridos**. Los de SDA y SCL son los que se usaron en el banco (`testing/sintomas.md:30`).

| Pin | Señal | Bornera | Color sugerido | Protección | Largo máximo | Estado |
|---|---|---|---|---|---|---|
| GPIO8 (IO8) | I²C SDA del SHT41 | por confirmar | Morado | pull-up a 3,3 V: la del módulo del sensor o una externa de 4,7–10 kΩ (FSD:281); contra picos, por confirmar | por confirmar | en el código (`components/sht41/sht41.c:8`) y en el FSD (FSD:280) |
| GPIO9 (IO9) | I²C SCL del SHT41 | por confirmar | Amarillo | igual que SDA | por confirmar | en el código (`components/sht41/sht41.c:9`) y en el FSD (FSD:280) |
| 3V3 | Alimentación del SHT41 | por confirmar | Rojo | por confirmar | por confirmar | solo en el FSD (FSD:280) |
| GND | Tierra del SHT41 | por confirmar | Negro | por confirmar | por confirmar | solo en el manual de usuario (`docs/UserDocumentation/Manual-de-usuario.md:30`) |
| USB-C | Alimentación de la placa, 5 V | — (en la placa) | — | por confirmar | por confirmar | solo en el FSD (FSD:282) |
| GPIO43 / 44 | Consola serie, por el mismo USB-C | — (en la placa) | — | — | — | reservados: no conecte nada (FSD:283, FSD:284) |
| GPIO19 / 20 | USB de la placa | — (en la placa) | — | — | — | reservados: no conecte nada (FSD:283) |
| GPIO0, 3, 45, 46 | Pines de arranque | — | — | — | — | reservados: no conecte nada (FSD:283) |
| GPIO38 / 48 | Luz RGB de la placa, según la revisión | — (en la placa) | — | — | — | el nodo no la usa (FSD:283) |
| por confirmar | Control del aire acondicionado por infrarrojo | — | — | — | — | fase futura, sin pines reservados (FSD:455) |

Otros datos del sensor: dirección 0x44 (variante SHT41-AD1B, FSD:280; `components/sht41/sht41.c:11`) y bus a 100 kHz (FSD:281; `components/sht41/sht41.c:10`).
La pull-up interna de la placa está apagada en el código (`components/sht41/sht41.c:26`): sin la del módulo o una externa, el sensor no contesta.

El pin de alimentación del sensor puede venir marcado «VDD» o «VIN», según el módulo. Los dos nombres aparecen en este repo (`docs/UserDocumentation/Manual-de-usuario.md:30`, `testing/sintomas.md:20`).

## 2. Montaje

- [ ] La placa se alimenta **solo por su USB-C**, a 5 V. Nada de alimentarla por los pines 5V o 3V3 (FSD:315).
- [ ] El sensor va **a 5 cm o más de la placa**: el calor de la placa falsea la temperatura (`docs/UserDocumentation/Manual-de-usuario.md:30`).
- [ ] Conecte los cables guiándose por los nombres impresos en el **reverso** de la placa: SDA en IO8 y SCL en IO9. En el banco, un cable puesto un pin al lado dejó el sensor sin contestar (`testing/sintomas.md:30`).
- [ ] El Wi-Fi del lugar es de **2,4 GHz**, con clave WPA2 o abierto. El nodo no usa 5 GHz (FSD:531).
- [ ] Caja, grado de protección, altura, ventilación del sensor, fuente de 5 V y si el circuito va respaldado: **por confirmar**.

### Preparación de la placa definitiva

Los tres puntos están **pendientes: se hacen al preparar la placa definitiva**. Aprobados por el propietario el 26-dic-2026.

- [ ] **Barniz protector.** Se aplica después de probar la placa y antes de instalarla. No cubra conectores, antena, relés ni sensores. Antes de aplicarlo, compruebe en la hoja de datos del módulo si pone condiciones. *Pendiente: se hace al preparar la placa definitiva.*
- [ ] **Temperatura del regulador de 3,3 V.** Mídala con la caja cerrada y el nodo funcionando, antes de instalar. El límite sale de la hoja de datos del regulador que traiga la placa: **por definir** mientras no se conozca. *Pendiente: se hace al preparar la placa definitiva.*
- [ ] **Conectores enchufables con tornillo** en los cables de campo, con la misma etiqueta en las dos mitades. *Pendiente: se hace al preparar la placa definitiva.*

## 3. Primera configuración

1. Encienda el nodo. Sin configuración, abre un Wi-Fi sin clave llamado `clima-` y seis letras o números (FSD:1287, FSD:1487, `main/main.c:874`).
2. Únase a ese Wi-Fi con el teléfono. Si el formulario no sale solo, abra `http://192.168.4.1/` (`components/portal/include/portal_cautivo.h:8`).
3. Llene Wi-Fi, servidor MQTT, sitio y zona. «Servidor de hora (opcional)» se deja vacío: el nodo pide la hora al mismo servidor MQTT de la casa y, de respaldo, a `pool.ntp.org` (`components/portal/include/portal_textos.h:20`, `components/portal/include/portal_textos.h:21`, `components/hora/include/hora.h:12`). Toque «Guardar y conectar» (`components/portal/include/portal_textos.h:34`).
4. Si sale «Conectado. El nodo se reinicia…», quedó guardado (`components/portal/include/portal_textos.h:41`). Si sale «No se pudo conectar…», no se guardó nada: revise los datos (`components/portal/include/portal_textos.h:40`).

- El formulario cierra a los **10 minutos** (FSD:1307, `main/main.c:110`). Para abrirlo otra vez, desenchufe el nodo y vuelva a enchufarlo.
- Un nodo ya configurado **no** vuelve a abrir ese Wi-Fi aunque falle la red (FSD:758). Para cambiarle los datos hay que borrar su memoria por USB, y eso es del técnico (FSD:546). El comando está pendiente en el manual de usuario (`docs/UserDocumentation/Manual-de-usuario.md:63`).
- Quien tenga el nodo en la mano puede sacarle la clave del Wi-Fi (FSD:1659). Si se pierde o se bota, cambie la clave.

## 4. Diagnóstico en el sitio sin tableta ni celular

El programa del nodo **no maneja ninguna luz, pantalla, sirena ni botón** (FSD:283, FSD:546). Si la placa trae una luz de encendido propia: por confirmar.
Una falla aquí **nunca es una emergencia** (`docs/UserDocumentation/Guia-avisos-clima.md:3`): solo se pierden las lecturas de ese cuarto (`docs/UserDocumentation/Guia-avisos-clima.md:7`).

| Paso | Qué mirar | Si está mal |
|---|---|---|
| 1 | ¿Hay luz en el cuarto? | Sin corriente, el nodo está apagado. Al volver la luz arranca solo y tarda unos 30 segundos en dar la primera medida, si hay red y servidor (FSD:755) |
| 2 | ¿El cargador está en el tomacorriente y el USB-C entra hasta el fondo en la placa? | Empuje el que esté flojo |
| 3 | ¿El router está encendido? | Enciéndalo. El nodo se reconecta solo, sin reiniciarlo |
| 4 | ¿El servidor de la casa (Home Assistant) está encendido? | Avise a mantenimiento. El nodo sigue midiendo y vuelve solo |
| 5 | ¿Hay agua, óxido, o verde o blanco en el cobre del cable del sensor? ¿Algún cable flojo? | No cambie nada. Avise a mantenimiento (`docs/UserDocumentation/Guia-avisos-clima.md:19`) |
| 6 | Todo lo anterior está bien y sigue sin dar señal | Desenchufe el cargador. Después, vuelva a enchufarlo. No se pierde la configuración (FSD:1517) |

Al llamar, diga qué vio, a qué hora (hora de RD), y si había luz y red.

El mensaje `status` del nodo lleva desde el arranque cuántas veces perdió el Wi-Fi (`caidas_red`) y el servidor (`caidas_broker`), y los datos de la última caída (`ultima_caida`) (`components/publicador/publicador.c:75`). Los contadores vuelven a cero al reiniciar.

### Para el técnico: consola por USB-C

Con una computadora y el mismo USB-C se lee la consola. El nodo mide cada 60 segundos (`main/main.c:935`).

| Línea | Qué significa | Qué hacer |
|---|---|---|
| `med: T=… HR=… Td=…` | El sensor contesta (FSD:1545) | Si no llegan datos, el problema es de red o servidor |
| `med: invalida (nack)` siempre | El sensor no contesta | Compare cada cable con IO8 e IO9 en el reverso de la placa. Luego, 3V3 y GND del sensor (`testing/sintomas.md:20`) |
| `med: invalida (crc)` o `(nack)` a ratos | Contacto flojo o sulfatado | Revise el conector y las puntas del cable (`testing/sintomas.md:21`) |
| `autoprueba: … res=falla …` | Falló tras tres lecturas seguidas (`components/autoprueba/include/autoprueba.h:23`) | Igual que «el sensor no contesta». Solo sale en firmware posterior a la v0.0.2 (sección 5) |
| `con: … -> CONECTANDO_WIFI (…)` | Sin Wi-Fi, o el servidor faltó 10 minutos y el nodo se volvió a unir (FSD:654, FSD:696) | Revise router, señal y servidor |
| `con: … -> CONECTANDO_BROKER (…)` | Tiene Wi-Fi, pero todavía no servidor MQTT (FSD:655) | Si no pasa de ahí, revise el servidor, su dirección y el usuario |
| `sntp: inicio <servidor>` sin un `sntp: sincronizado` después | El nodo pide la hora y no le contestan (`main/main.c:390`). Sigue midiendo y publica sin hora (FSD:522) | Revise que el servidor de la casa dé la hora en la red |
| `con: PORTAL -> ESPERA (portal_vence)` | Pasaron 10 minutos sin configurarlo (FSD:693) | Desenchufe y vuelva a enchufar |

## 5. Contradicciones entre el FSD y el código

Sin resolver: este manual no elige. Las decide el propietario o la próxima ronda del FSD.

| Tema | El FSD dice | El código o el repo dice |
|---|---|---|
| Línea `autoprueba` | No está en la lista de líneas de consola (FSD:1543) | Sale al arrancar y cada hora (`main/main.c:944`). La v0.0.2 publicada no la trae |

El FSD (FSD:8) y el manual de usuario (`docs/UserDocumentation/Manual-de-usuario.md:6`) dicen que no hay firmware, pero la v0.0.2 está publicada (`testing/release-v0.0.2.md:25`).

## 6. Qué falta

- Todo lo marcado «por confirmar»: borneras, largos, protección contra picos, caja, fuente y luz de la placa.
- Decidir las contradicciones de la sección 5.
- El comando para borrar la memoria por USB.
- Qué versión del firmware se instala. La v0.0.2 no trae los cambios de red del FSD §3.6, ni la autoprueba, ni el servidor de hora y los contadores de caídas descritos en este manual: hace falta publicar una versión nueva.
