# Manual de instalación: nodo clima

**Placa:** «ES32-1» es la de banco (Waveshare ESP32-S3-DEV-KIT-N8R8); la etiqueta de la placa de cada cuarto, por fijar · **FSD:** 0.9.14 · **Datos tomados del commit:** e96a696

Para la persona dueña de la casa y el electricista. Lo que dice **por fijar** no está decidido: no lo invente.
El nodo **solo mide** temperatura y humedad y calcula el punto de rocío. No enciende, apaga, abre ni cierra nada.

## 1. Pines y borneras

«FSD» es `docs/Functionality/FSD-nodo-clima.md`. El sensor es un SHT41 en una plaquita, dirección 0x44. No hay borneras definidas.

**1a. Señales**

| Pin | Señal | Bornera | Etiqueta impresa del cable | Tensión o tipo | NO/NC | Destino |
|---|---|---|---|---|---|---|
| GPIO8 (IO8) | I²C SDA (datos) | por fijar | por fijar | 3,3 V, 100 kHz | — | SDA del SHT41 |
| GPIO9 (IO9) | I²C SCL (reloj) | por fijar | por fijar | 3,3 V, 100 kHz | — | SCL del SHT41 |
| 3V3 | Alimentación del sensor | por fijar | por fijar | 3,3 V | — | VDD del SHT41 |
| GND | Tierra del sensor | por fijar | por fijar | 0 V | — | GND del SHT41 |
| USB-C | Alimentación de la placa | — | por fijar | 5 V; corriente de la fuente por fijar | — | fuente USB |

**1b. Cableado**

| Pin | Color sugerido | Protección | Largo máximo | Estado |
|---|---|---|---|---|
| GPIO8 (SDA) | por fijar | resistencia a 3,3 V: la de la plaquita o una de 4,7 a 10 kΩ | menos de 30 cm | en el código: `components/sht41/sht41.c:8`; FSD §2.2 (C-HW-04, C-HW-05) |
| GPIO9 (SCL) | por fijar | igual | menos de 30 cm | en el código: `components/sht41/sht41.c:9`; FSD §2.2 |
| 3V3 | por fijar | por fijar | menos de 30 cm | FSD §2.2 (C-HW-04) |
| GND | por fijar | — | menos de 30 cm | `docs/UserDocumentation/Manual-de-usuario.md`, sección 2 |
| USB-C | por fijar | por fijar | por fijar | FSD §2.2 (C-HW-06) |

- El firmware no activa las resistencias internas de la placa (`sht41.c:26`). **Sin resistencia en SDA y SCL el sensor no contesta.**
- No se alimenta la placa por los pines 5V o 3V3: solo por el USB-C (FSD C-HW-06).
- El largo de 30 cm sale del catálogo de cableado del proyecto. El cable I²C no sale de la caja. Si el sensor tiene que ir más lejos, **se mueve el nodo**; no se alarga el cable.

## 2. Montaje en caja

- [ ] Lo de 120 V (un tomacorriente nuevo, por ejemplo) lo hace **solo un electricista**, con el breaker abajo.
- [ ] La placa lleva un solo cable de afuera: el USB-C. Déjelo sujeto, sin tensión en el conector.
- [ ] Sensor a 5 cm o más de la placa: el calor de la placa falsea la temperatura.
- [ ] El sensor tiene que sentir el aire del cuarto, no el aire caliente encerrado. **La caja y su ventilación están por fijar.**
- [ ] Cable del sensor de menos de 30 cm.
- [ ] Si se usa cable con malla: malla a tierra **solo en el extremo del gabinete**. El otro extremo, cortado y aislado.
- [ ] Punteras en todo cable flexible que entre a una bornera.
- [ ] En borneras o conectores expuestos a humedad o salitre, grasa dieléctrica. **No la ponga sobre el sensor ni tape su abertura.**
- [ ] Antes de dar corriente, compare cada cable con la tabla 1a: SDA en IO8 y SCL en IO9.

## 3. Diagnóstico en la villa sin tableta ni celular

**Si hay humo u olor a quemado: salga y llame al 9-1-1 desde afuera.** No se quede mirando el nodo.

El nodo **no usa ninguna luz, zumbador ni botón**. El firmware no maneja la luz de color de la placa (FSD C-HW-07): **lo que se vea en la placa no indica nada**. No hay colores que leer.

| Paso | Qué mirar | Si está mal |
|---|---|---|
| 1 | ¿Hay luz en el cuarto? | Sin corriente, el nodo está apagado. Al volver la luz arranca solo |
| 2 | ¿La fuente sigue enchufada y el cable USB-C puesto y sin daño? | Enchúfela. Cable o fuente dañados: llame a mantenimiento |
| 3 | ¿El router está encendido? ¿Otros equipos tienen red? | Sin red el nodo sigue midiendo y se reconecta solo |
| 4 | ¿La caja está seca, sin salitre ni golpes? | No toque los cables del sensor. Llame a mantenimiento |

Un fallo de este nodo **no es una emergencia**: solo se pierden las lecturas de ese cuarto.
Al llamar, diga qué vio, la hora (de RD) y si había luz.

**Para quien repara:** si el sensor no contesta, primero compare cada cable con los pines (SDA en IO8, SCL en IO9), antes del tester y antes de cambiar piezas. Pasos: `diagnostico/historico_fallas.yaml` (`PIL-I2C-01`, `PIL-I2C-02`, `PIL-SEN-01`).

## 4. Qué falta

- Borneras, etiquetas impresas, colores de cable y cómo se empalma el sensor.
- Fuente USB (corriente y marca) y si va en un circuito con respaldo.
- Caja, dónde va en cada cuarto y cómo se ventila el sensor.
- Las alertas en Home Assistant todavía no están instaladas (`docs/UserDocumentation/Guia-avisos-clima.md`).
- **Luz en el nodo (propuesta, no existe):** verde fijo = normal; verde cada 1 s = sin red o sin servidor; rojo cada 1 s = falla; sin luz = sin energía. Hoy el FSD prohíbe usar la luz de la placa (C-HW-07): habría que cambiarlo antes.
