# Avisos del nodo de clima — guía corta para el propietario

El nodo de clima mide temperatura y humedad de un cuarto y calcula el punto de rocío. **No controla nada**: no abre, cierra ni enciende equipos, así que un aviso suyo nunca es una emergencia. Los avisos no los manda el nodo: los saca Home Assistant de lo que el nodo publica, y todos son de **gravedad baja**. Van al **resumen de la casa**, no suenan al instante.

> Estado: las alertas A1–A7 de esta guía son el borrador `testing/borrador-alertas-ha.md` (revisión 2 del propietario, 21-nov-2026); todavía no están instaladas en Home Assistant. Cuando se instalen, esta guía describe lo que llegará.

**Lo más importante:** un aviso del clima casi siempre significa «revise en la próxima visita». Si el nodo falla, solo se pierden las lecturas de ese cuarto; la casa sigue funcionando igual.

## Avisos

| Aviso | Qué significa | Qué hacer | ¿Llamar a mantenimiento? |
|---|---|---|---|
| **nodo sin conexión (A1)** | El nodo lleva 15 minutos sin dar señal: sin luz, sin Wi-Fi o sin servidor. | Mire si hay luz en el cuarto y si otros equipos de la casa tienen red. | Si pasa de unas horas con luz y red buenas. |
| **sin medidas (A2)** | El nodo está conectado pero hace 15 minutos que no llega una temperatura. | Espere unos minutos; si sigue, mire el aviso de lecturas inválidas (A7). | Si se repite o dura. |
| **hora no válida (A3)** | Hace una hora que el nodo no tiene la hora (sin internet o sin el servidor de hora). Las medidas siguen llegando, sin la hora exacta. | Nada urgente. Suele volver sola cuando vuelve la red. | Solo si dura días. |
| **reinicio con falla (A4)** | El nodo se reinició por baja tensión de la fuente, un error o el vigilante interno. | Anote la hora. Si hubo un corte de luz, es normal. | Si se repite el mismo día. |
| **reinicio (A5)** | El nodo se reinició por cualquier motivo. Un bucle de reinicios se ve en el resumen. | Nada si fue un corte de luz o una actualización. | Si hay varios reinicios seguidos. |
| **señal Wi-Fi débil (A6)** | La señal es peor que −80 dBm durante 15 minutos. Anuncia cortes. | Si puede, acerque el router o un repetidor al cuarto. | Si los cortes se repiten. |
| **lecturas inválidas (A7)** | El sensor de temperatura y humedad dio lecturas que el nodo descartó (el contador de errores subió). | Mire con calma el conector y el cable del sensor: ¿verde o blanco en el cobre?, ¿cable flojo? **No cambie nada a ciegas.** | Sí, en la próxima visita. |

## Si el sensor «no contesta» (para quien repara)
Mantenimiento tiene su hoja de pasos en `diagnostico/historico_fallas.yaml` (códigos `PIL-I2C-01`, `PIL-I2C-02` y `PIL-SEN-01`). La regla de oro: **primero una foto del reverso de la placa y comparar cada cable con los pines del firmware** (SDA en IO8 y SCL en IO9), antes del tester y antes de cambiar el sensor.

## Si no llega ningún aviso
- Si el panel de Home Assistant no muestra el cuarto o el nodo figura «sin conexión», es probable que haya caído la red, el servidor o la corriente. Un vigilante externo avisa a su teléfono si es la casa entera la que dejó de dar señal.
- Mientras tanto, la casa funciona normal; solo faltan las lecturas de ese cuarto.

## Cuando llame a mantenimiento, dígale
1. El nombre del aviso y la hora en que llegó.
2. Si había luz y red en la casa.
3. Si es la primera vez o se repite.
