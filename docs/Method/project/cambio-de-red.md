# Cuando se daña o se cambia el router o el Wi-Fi (H-125)

**Estado: propuesta de diseño. Nada de esto está programado ni aprobado,** salvo la decisión del propietario del 2026-12-27: *para cambiar la red de un nodo hacen falta las dos cosas, el botón físico del nodo y la clave propia de ese nodo.*

Vale para todos los nodos (clima, agua, seguridad, tablero, piscina y sauna) y para cualquier casa, con cualquier router: no supone una marca ni que haya VLAN.

Las citas `archivo:línea` son de `main` del 2026-12-27: clima `262472c`, agua `e343165`, tablero `0a895eb`, seguridad `e9d8348`, piscina `a59d7c1`, sauna `5182b4b`. «FSD» es `docs/Functionality/FSD-nodo-<nodo>.md` de cada repo.

## 1. La idea en cinco líneas
1. **Se arregla la red, no los nodos.** Si el router nuevo lleva el mismo nombre de Wi-Fi, la misma clave y la misma subred, y la Pi conserva su dirección, no se toca ningún nodo.
2. Si hay que tocar un nodo: botón 10 s, Wi-Fi del portal con la clave propia del nodo, y formulario.
3. La red vieja no se borra hasta que la nueva llegó al broker. Abandonar a medias devuelve el nodo a la red vieja.
4. Nada se abre solo: un nodo configurado no reabre el portal por fallos de red (FR-CON-06, clima FSD:758). La protección local sigue sin red.
5. Cuando algo no conecta, el nodo dice en qué paso se quedó.

## 2. Lo que hay hoy

| Nodo | Cómo se cambia la red hoy | Problema | Cita |
|---|---|---|---|
| Clima | Borrando la NVS por USB. El botón BOOT se propuso y **no** se aceptó | Hace falta una laptop | FSD:546, FSD:1621 |
| Agua | Botón ≥ 10 s: borra Wi-Fi, MQTT, zona y sitio, y reinicia en el portal | **Borra antes de tener lo nuevo.** Si se abandona, queda sin red | FSD:1916; `main/main.c:345` |
| Tablero | BOOT 10 s: abre el portal **conservando** lo guardado | El requisito ya es el correcto; en el código solo encontré la regla de la clave vacía, no la vuelta al portal | FSD:1149, FSD:1117; `components/catalogo/include/catalogo.h:57` |
| Seguridad | Igual que el tablero, con la caja abierta | Igual que el tablero | FSD:1361, FSD:1928 |
| Piscina | Hereda el portal del tablero | Todo por escribir | FSD:1027, FSD:1181 |
| Sauna | Hereda de clima «portal solo la primera vez» | **No tiene ningún botón para esto,** ni en el FSD | FSD:605 |

Otros tres huecos:

- **El portal es un Wi-Fi abierto** (FR-POR-01, clima FSD:1287; `main/main.c:874`). La clave de la casa viaja sin cifrar, y quien esté cerca puede configurar el nodo antes que el dueño. Está escrito como riesgo aceptado, limitado a 10 min (FR-POR-08, clima FSD:1307).
- **Clima guarda antes de probar el broker.** Con solo obtener IP persiste y reinicia (T05, clima FSD:674). Con la dirección de la Pi mal escrita, el nodo queda configurado, sin broker y sin portal. El tablero sí prueba el broker antes de guardar (FR-POR-T1, tablero FSD:1345).
- **El nodo no dice por qué no conecta.** Clima y agua tratan toda caída de MQTT igual (`MQTT_EVENT_DISCONNECTED`: clima `main/main.c:507`, agua `main/main.c:550`) y el registro solo escribe `mqtt: intento <n>` (clima FSD:1547).

## 3. No borrar lo viejo hasta que lo nuevo funcione
Se guardan hasta dos configuraciones y una marca:

| Dato | Para qué |
|---|---|
| `cfg` | La vigente. El botón **no** la toca |
| `cfg_nueva` | La candidata, mientras se prueba |
| `abrir_portal` | Marca de un solo uso que pone el botón. Se borra **antes** de abrir el portal, así un corte de luz devuelve el nodo a su red |

Pasos:
1. Botón ≥ 10 s, evaluado al soltar → marca, reinicio y portal. Es la forma del tablero (EE15, tablero FSD:1117).
2. El formulario sale con los valores guardados. Las claves nunca se muestran. Si cambia el broker, su puerto o su usuario, la clave de MQTT se escribe de nuevo: la guardada nunca se manda a un broker nuevo (tablero FSD:1149).
3. Envío → el nodo prueba la red nueva, obtiene IP **y entra al broker**.
4. Si todo pasa, `cfg_nueva` pasa a ser `cfg` en una sola escritura. Si falla, la candidata se descarta y el portal dice en qué paso falló.
5. A los 10 min sin éxito, un nodo **que ya tenía configuración** cierra el portal y vuelve solo a su red. No se queda en ESPERA; ESPERA sigue solo para el nodo sin configuración (T24).

**La Pi todavía no está lista** (se cambió todo a la vez): el formulario ofrece la casilla «guardar aunque la Pi no conteste», apagada de fábrica. Si se marca, el nodo guarda la red nueva y conserva la anterior como respaldo hasta entrar una vez al broker; después la borra. Si a la hora no ha entrado, prueba la anterior, y las alterna sin abrir el portal. Los tiempos se fijan midiendo, con margen (peor caso × 3).

**Protección local:** no cambia en ningún paso. Agua, piscina, seguridad y tablero siguen vigilando en el portal (agua FSD:1998; seguridad FSD:404; piscina FSD:199). En la **sauna** el portal solo se abre en `reposo` o `bloqueada` y con el relé abierto, y **nunca** con S18, que es el botón de encender: se usa el BOOT de la placa.

## 4. Clave propia de cada nodo (decidido: botón **y** clave)
El Wi-Fi del portal pasa de abierto a **WPA2 con la clave del nodo**. Sin el botón no hay Wi-Fi de portal; sin la clave no se entra. El tráfico del formulario va cifrado por ese Wi-Fi.

| Pregunta | Propuesta | Por qué |
|---|---|---|
| ¿Cómo se genera? | Al azar en la laptop, con el generador criptográfico del sistema, al grabar el nodo por USB. 12 caracteres de un alfabeto de 32 sin letras confundibles (60 bits) | Quien grabe la conexión puede probar claves en su casa: tiene que ser larga y al azar. **Nunca** sale de la MAC: parte de ella se ve en el nombre del Wi-Fi (SEC-14, clima FSD, §19.3) |
| ¿Dónde la guarda el nodo? | En una partición propia de solo lectura para la aplicación (`fab`), fuera de `nvs` | El arranque borra `nvs` entera si está dañada (clima `main/main.c:1096`), y con ella se perdería la clave |
| ¿Dónde la guarda el dueño? | En su gestor de contraseñas y en una hoja impresa guardada fuera del cuarto del nodo, con su QR de Wi-Fi | **No se pega en el nodo.** Con la clave en la caja, quien llega al botón tiene las dos cosas y la decisión se queda en una sola |
| ¿Quién más la ve? | Nadie: ni el repo, ni el chat, ni MQTT, ni los registros, ni la imagen OTA | La imagen es la misma para todos los nodos |

**Costo:** la partición nueva no llega por OTA; hay que grabar por USB. Conviene hacerlo **antes de instalar**. Hay sitio libre en las tablas de clima, agua y tablero entre el final de `phy_init` (o de `casa`) y `0x20000`.

**Si se pierde la clave.** El nodo sigue trabajando con su red; solo no se le puede cambiar. Se abre la caja y se graba una clave nueva por USB, sin borrar `nvs` ni los parámetros. No hay clave maestra ni «olvidé mi clave» por red: sería la puerta de atrás de todos los nodos.

**Si alguien la copia:** no le sirve sin llegar al botón. Se cambia igual, por USB.

**Si la partición `fab` no se lee:** el nodo **no** abre un portal sin clave. Sigue con su red, avisa y se arregla por USB.

**Lo que no resuelve:** quien abre la caja y conecta un USB lee todo, porque la flash no está cifrada (SEC-03, riesgo aceptado, clima FSD:1659).

## 5. Cambio planificado
**Camino recomendado: preparar el router nuevo, no los nodos.**
1. Copiar en el router nuevo el nombre del Wi-Fi, la clave (WPA2 como mínimo, FR-CON-07, clima FSD:761), la subred y las reservas. Los valores se guardan fuera del repo público y fuera del router.
2. Apagar el viejo y encender el nuevo.
3. Comprobar en el panel que todos los nodos volvieron.
4. **Vuelta atrás:** encender el router viejo. Ningún nodo cambió.

Los nodos por cable ni siquiera dependen del Wi-Fi: solo de la subred y de la dirección de la Pi.

**¿Y mandar la red nueva desde el panel?** Tal como se propuso (una orden que cada nodo aplica) **choca con la decisión «botón y clave»**, y con MQTT sin TLS (clima FSD:543) la clave del Wi-Fi viajaría legible. Si hace falta, solo así:

| Parte | Cómo |
|---|---|
| Enviar | El panel manda la red nueva **cifrada y autenticada** (AES-256-GCM) con una llave derivada de la clave de ese nodo. El dueño escribe la clave cada vez; HA no la guarda |
| Contra copias | Cada nodo publica un número al azar de un solo uso y el mensaje debe traerlo; caduca. Se rechaza un mensaje retenido |
| Aplicar | El nodo solo **guarda** la candidata. **Se aplica con el botón físico**, y se prueba como en §3 |
| Vuelta atrás | La de §3: si no llega al broker, regresa a la anterior |
| Permisos | Solo el usuario del panel puede publicar en ese tópico (ACL) |

Ahorra escribir el formulario en cada nodo, pero no ahorra la visita. **Recomiendo no construirlo ahora:** el camino de arriba cubre el caso normal sin código.

## 6. Encontrar la Pi y saber que es ella
**Se mantiene la dirección IPv4 fija** (C-INS-02: agua FSD:2683, tablero FSD:1580, seguridad FSD:2217, piscina FSD:1405). La dirección se fija en **dos** sitios: en la propia Pi y como reserva en el router, iguales, y de modo que el router no se la dé a otro equipo.

Buscar la Pi por nombre como respaldo: **no lo recomiendo ahora.**
- **mDNS** (`nombre.local`) normalmente no cruza entre VLAN sin un repetidor. En una red sencilla sí funciona, pero contesta cualquiera que diga tener ese nombre.
- **El DNS del router** depende de que el router sepa dar nombres locales; muchos de proveedor no lo hacen, y se pierde con el router.
- El nodo manda usuario y clave de MQTT en el primer mensaje, en claro. Conectarse a quien conteste es entregarlos.

**Cómo comprobaría el nodo que es la Pi:**

| Opción | ¿Protege la clave de MQTT? | Costo |
|---|---|---|
| A. Dirección fija, como hoy | No. Otro equipo puede tomar esa dirección. Lo limita la red aislada (C-INS-05) y un usuario por nodo con permisos mínimos (C-INS-04) | Ninguno |
| B. Reto firmado: la Pi contesta un número al azar con una llave propia de ese nodo | A medias. Prueba que la Pi está ahí, no que la conexión siguiente vaya a ella: un intermediario puede pasar el reto | Código en nodo y Pi |
| C. TLS, con el certificado de la casa grabado en el nodo | **Sí:** el nodo comprueba a la Pi antes de enviar nada | Memoria, caducidad del certificado y hora válida al arrancar. El propietario lo rechazó (clima FSD:543) |

La búsqueda por nombre solo sería aceptable con C. Con A, si la Pi cambia de dirección se le devuelve la suya: un arreglo en un solo sitio, en vez de uno por nodo.

**Entre VLAN,** si las hay: el router debe permitir de la red de los nodos a la Pi, solo por IP y puerto (seguridad FSD:2237). **Sin VLAN:** ver §7.

## 7. Reglas por dirección y casas con router sencillo
El 27-dic, en el banco, el broker solo aceptaba **una** dirección de laptop; al cambiar esa dirección la rechazó sin decir la causa. (Lo informó otra sesión de trabajo; no lo comprobé yo.) En producción:

| Regla por dirección | Cómo debe quedar |
|---|---|
| Quién entra al broker | Por **red** (la de los nodos) más usuario, clave y ACL de cada nodo. **Nunca una lista de direcciones sueltas** de equipos que las reciben del router |
| La Pi | Dirección fija en la Pi y reserva en el router |
| Los nodos | Reserva por comodidad. Ninguna regla de seguridad depende solo de ella |
| Equipo de mantenimiento | Entra con llave o VPN, no por su dirección |
| OTA y hora | Hoy la hora sale de `mqtt_host` si `sntp_host` está vacío (clima `components/hora/hora.c:54`): si cambia la Pi, cambian las dos |

Toda regla que rechaza deja una línea en la Pi con la hora, el origen y la regla, y el panel de diagnóstico la enseña. Dentro de la red de los nodos, el cortafuegos responde «rechazado» en vez de callar: así el nodo distingue un filtro de una Pi apagada.

**Casa con router de proveedor o mesh sencillo.** Tres cosas pueden faltar: elegir la subred, hacer reservas y separar una red para los nodos. La red de invitados **no** sirve como red de nodos sin comprobarlo: suele impedir que los equipos se vean, y el nodo no llegaría a la Pi. Antes de instalar se revisa:

- [ ] ¿Deja elegir la subred y el rango que reparte?
- [ ] ¿Deja reservar direcciones, y se conservan al cambiar el equipo principal?
- [ ] ¿Deja una red separada desde la que sí se llegue a la Pi?
- [ ] ¿Se puede guardar su configuración fuera de él?

Si alguna respuesta es «no», C-INS-02 o C-INS-05 no se cumplen en esa casa (pregunta 1).

## 8. Que el nodo diga la causa
Un nodo sin broker no puede avisar por MQTT, así que lo dice por tres caminos: en el sitio (LED, donde haya), en la consola, y en `status` **al volver**, con la última causa y su duración. El aviso externo por falta de latido cubre el resto (FR-VIG-01, agua FSD:2688).

| Causa | Cómo la distingue | Qué hacer |
|---|---|---|
| `wifi_no_encontrado` / `sin_enlace` | No aparece la red, o no hay cable | Router o cable |
| `wifi_clave` | La red rechaza la clave | Se cambió la clave del Wi-Fi |
| `sin_ip` | Asociado, sin dirección (E15, clima FSD:1556) | El router no reparte direcciones |
| `otra_subred` | La dirección del nodo y la de la Pi son de redes distintas. Es una pista, no una falla: con VLAN es normal | Router nuevo con otra subred |
| `pi_no_contesta` | Se agota el tiempo al conectar | Pi apagada, con otra dirección, o filtro que calla |
| `pi_rechaza` | Conexión rechazada | Broker parado o filtro que contesta |
| `credencial` | El broker responde «no autorizado» | Usuario, clave o ACL |

La causa nunca incluye claves ni el nombre de la red.

## 9. Modos de falla
Los que tocan este cambio; los demás de la plantilla no cambian y siguen en cada FSD.

| # | Modo | Qué hace solo | Aviso | Recuperación |
|---|---|---|---|---|
| 1, 2 | Corte de luz con el portal abierto o a mitad de la prueba | La marca ya se gastó: arranca con `cfg` | Ninguno | Repetir el botón |
| 3, 7 | La Pi cae durante la prueba | No guarda, o guarda con respaldo si se marcó la casilla | «No llegó a la Pi» en el portal | §3 |
| 5 | Router dañado | Protección local; reintenta sin límite (FR-CON-02) | Falta de latido | §5 |
| 6 | El broker rechaza por dirección o por clave | Reintenta; anota la causa | Línea en la Pi; `status` al volver | §7 y §8 |
| 8 | Sin internet | Nada cambia: el portal y la Pi son locales | Falta de latido | Al volver internet |
| 9 | Sin hora | Nada aquí la necesita. Con TLS (§6, C) sí haría falta | — | — |
| 10 | `cfg_nueva` corrupta | Se descarta; sigue `cfg` | Consola | Repetir |
| 10 | `nvs` corrupta | Sin configuración: portal **con clave** | Falta de latido | Formulario |
| 10 | `fab` ilegible | No abre portal; sigue con `cfg` | `status` y consola | USB |
| 11 | Reinicio a mitad de escritura | Una sola escritura: queda la vieja o la nueva, nunca media | — | — |
| 12 | Botón pegado o con ruido | Solo cuenta al soltar; un botón pegado nunca abre | Consola | Cambiar el botón |
| 15 | Orden de red repetida o vieja (solo si se hace §5) | La rechaza el número de un solo uso; sin botón no se aplica | `status` | — |
| 18 | OTA hacia una versión anterior a este diseño | Debe seguir leyendo `cfg`: no cambia de forma. La versión vieja abre el portal sin clave | — | Dejarlo escrito en la nota de versión |
| 20 | Casa cerrada y router dañado | Protección local, días enteros | Falta de latido, con el texto de qué hacer | Visita |

No aplican: 4, 13, 14, 16, 17 y 19 (no hay batería, actuadores, alarmas ni sensores en este cambio).

## 10. Prueba de aceptación
**Nivel de riesgo:** CRÍTICO en agua, seguridad y sauna; CONFORT en clima. **Regla que lo permite:** 4.1. La lógica de §3 y §8 se prueba a fondo en la CI; el banco, una vez por componente compartido.

| # | Prueba | Debe pasar | No debe pasar |
|---|---|---|---|
| 1 | Router nuevo con los mismos datos | Todos vuelven solos | Tocar un nodo |
| 2 | Router nuevo con otra subred, 1 h | Protección local igual; aviso por falta de latido; causa correcta | Portal abierto; reinicios |
| 3 | Botón y clave; formulario bueno | Entra al broker y conserva parámetros, bloqueos y totales | Perder un parámetro |
| 4 | Botón y abandonar | Vuelve solo a la red vieja en ≤ 10 min + reconexión | Quedar sin red |
| 5 | Dirección de la Pi mala; clave de MQTT mala | Dice el paso que falló y no guarda | Guardar |
| 6 | Corte de luz en cada paso | Arranca con la vieja o con la nueva completa | Configuración a medias |
| 7 | Entrar al portal sin la clave; botón a 9 s | No entra; no abre | Portal abierto |
| 8 | Interferir el Wi-Fi 30 min | Sigue sin portal | Abrir el portal |
| 9 | Volver al router original | Todos vuelven | — |
| 10 | Perder la clave y regrabar por USB | Clave nueva; parámetros intactos | Borrar `nvs` |

## 11. Qué cambia en cada FSD
Los identificadores nuevos los pone cada FSD en su ronda. Una sola versión por ronda.

| FSD | Cambia | Se conserva |
|---|---|---|
| **Clima** (origen) | FR-POR-01 (WPA2 con clave); T05/T06 y FR-POR-05/06 (probar el broker, candidata y respaldo); T24 (volver a la red si había una); C-CFG y tabla de particiones (`fab`); fila «Botón BOOT» de §4.3, que pasa a aceptada; §19.1, riesgo (c), que baja. Nuevos: botón, causa de desconexión | FR-CON-01…06, FR-POR-07…10 |
| **Agua** | FR-LOC-06: el botón ya no borra; reinicia al portal con lo guardado. C-INS-02: además, dirección fija en la Pi | Lo que FR-LOC-06 ya conserva; ignorar el botón con la válvula en marcha |
| **Tablero** | FR-POR-T1 (clave del portal); la vuelta automática a los 10 min; tabla de particiones | FR-ETH-T6 y FR-POR-T3 ya van en esta línea |
| **Seguridad** | Lo del tablero, heredado; FR-ETH-S1 no cambia de forma | Abrir la caja dispara el tamper (FR-TAM-S1) |
| **Piscina** | §15: heredar esto desde el principio | — |
| **Sauna** | §14: añadir el botón (BOOT, nunca S18), solo en `reposo` o `bloqueada` | FR-OTA-01, D1 |

Orden: clima primero, porque los demás lo heredan; después agua, que es donde hoy se pierde la red. La partición `fab` se graba antes de instalar cada nodo.

## 12. Sin comprobar
- Que el BOOT de la placa de clima se pueda leer 10 s en marcha como en el tablero (es la misma familia de placa; falta probarlo).
- Que un iPhone abra solo el portal con WPA2 igual que con el abierto. Va en la prueba 3.
- El hueco libre de flash en seguridad, piscina y sauna: solo leí las tablas de clima, agua y tablero.
- El router de cada casa.

## 13. Lo que debe decidir el propietario
1. **¿Router propio en cada casa?** (1) **Recomendada:** sí, un router nuestro detrás del equipo del proveedor, con la misma subred y una red separada para los nodos; cuesta un equipo por casa, y cambiar de proveedor ya no toca nada. (2) Usar el que haya si pasa la lista de §7, y si no, comprarlo. (3) Usar siempre el que haya y aceptar por escrito que no habrá red separada.
2. **¿Mandar la red nueva desde el panel?** (1) **Recomendada:** no por ahora; se copian los datos al router nuevo. (2) Sí, cifrada con la clave de cada nodo y aplicada con el botón.
3. **¿Se vuelve a mirar TLS entre los nodos y la Pi?** (1) **Recomendada:** solo si alguna casa queda sin red separada. (2) Sí, para todos antes de instalar. (3) No; sigue el riesgo aceptado.
