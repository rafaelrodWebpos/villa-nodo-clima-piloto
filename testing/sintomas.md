# Síntomas → causa → primer paso → prueba (nodo clima piloto, A-34)

Base de conocimiento para el diagnóstico en la villa (A-34). Cada fila: la **firma** que ve el nodo
(consola, MQTT o la sonda), la **causa probable** en la instalación, el **primer paso físico**
(una foto o mirar, nada de herramientas todavía) y la **prueba** que lo detecta. Los códigos `PIL-…`
siguen el estilo de los procedimientos A-34 de villa-nodo-seguridad (`diagnostico/`), para pasarlos
a YAML cuando el motor común llegue a este nodo.

**Regla P-009 (13-dic-2026):** ante «el sensor no contesta», el **primer** paso es una foto del
**reverso** de la placa (serigrafía IO) y comparar cada cable con los pines del firmware: SDA = IO8 y
SCL = IO9 (C-HW-04). Eso va antes del tester, de cambiar cables y de cambiar el sensor. Una foto del
frente en perspectiva no sirve para contar pines. Nada se aparca (regla 4.11) hasta descartar un pin
equivocado.

## Pin al aire, cable en otro pin, cable cortado o sulfatado

| Código | Firma que ve el nodo | Causa probable en la villa | Primer paso físico | Prueba que lo detecta |
|---|---|---|---|---|
| PIL-I2C-01 | La sonda da ACK en **4 o más** direcciones (`i2c: scan … ack=0x08,0x0b,…`); el SHT41 sigue en NACK | Línea **al aire** (sin pull-up que la sostenga) o SDA/SCL **en otro pin** que el firmware no maneja | Foto del reverso; seguir cada cable hasta su pin IO y compararlo con SDA = IO8, SCL = IO9 | TC-HW-05 (la sonda dice «pin al aire o cable en otro pin», `tests/bench/sonda_i2c.py`); prueba de host `tests/host/test_sonda_i2c.py` |
| PIL-I2C-02 | Bus **sin ACK** con las líneas en alto (`ack=ninguno`); cada ciclo `med: invalida (nack)` | Sensor **sin alimentación** (VIN o GND sueltos), **cable cortado**, SDA y SCL **cruzados** o en otro pin | Foto del reverso (pines contra el firmware) y mirar que VIN y GND del sensor lleguen a 3V3 y GND | TC-HW-05 (`ack=ninguno` pide la foto); TC-SEN-04 (SDA desconectado en marcha) |
| PIL-SEN-01 | **Lecturas que saltan**: a ratos `med: invalida (crc)` o (nack) entre lecturas buenas, sin patrón de hora | Contacto **sulfatado** (salitre de playa), conector flojo, cable largo sin trenzar cerca de una carga | Foto de cerca del conector y de las puntas del cable: buscar verde o blanco en el cobre, o un cable que se mueve | TC-SEN-02 (CRC alterado → inválida, sin publicar basura); TC-MED-04 (lectura inválida no publica punto de rocío) |

## Caso real: F-007 (13-dic-2026, banco)

- **Firma:** el SHT41 de la ES32-1 en NACK en todas las lecturas, con el sensor original y con uno
  nuevo. Con los pull-ups internos, `ack=ninguno`. Con los externos, ACK en **33 direcciones** en un
  patrón regular (PIL-I2C-01).
- **Lo que se hizo mal:** se probó con fotos del frente, cambio de dupont, sensor nuevo y la sonda, y
  se aparcó como falla del banco de juguete. Casi un día perdido.
- **Causa real:** SDA y SCL estaban **un pin al lado** (cable morado en IO3, amarillo en IO10). El
  propietario los pasó a IO8 e IO9 guiándose por la serigrafía del reverso, y la consola dio
  «med: T=29.5 HR=68.2» con el SHT41 de antes, que no estaba dañado.
- **Confirmación:** TC-HW-05 (`ack=0x44` solo) y JRN-01.6 en verde, 13-dic, 5:40 p. m.
  (`test-results/20261213T173509-0400-1c6d28d/`, PR #34).
- **Lección P-009:** la regla de arriba. La sonda ahora lo dice sola.
