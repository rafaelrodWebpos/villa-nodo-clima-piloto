# Condiciones para instalar: nodo clima

Lista única de lo que debe cumplirse antes de grabar el nodo, instalar su software y ponerlo en marcha (plantilla de
`villa-nodo-agua`, H-59; tarea H-122). El detalle y el texto que manda siguen en el documento de origen de cada fila. No cambia el
FSD, el plan ni las puertas.

Nodo: clima · Fecha: 27-dic-2026 · `main`: `d7b8944` · FSD: 0.9.14 · Última versión publicada: `v0.0.2` (no trae FR-CON-08/09 ni
la ronda 0.9.14) · Nivel de riesgo: **CONFORT** (regla 4.1: solo CI; el banco no se usa salvo decisión nueva).
**Este documento no dice que algo esté instalado.** «Unido» no es «instalado».

**Columnas y estados:** como en la plantilla (`sin hacer`, `en laptop`, `en banco`, `cumplida`, `no aplica`). «En banco» vale para
el commit que dice su evidencia, no para `main` de hoy. «por medir» = no hay dato; no se inventa.

## 1. Antes de grabar el nodo

| # | Condición (origen) | Quién la cumple | Evidencia | Bloquea | Estado | Decide el propietario |
|---|---|---|---|---|---|---|
| F1 | Cada actuador aguanta el peor ciclo | — | El nodo solo mide; no tiene actuadores (FSD §1) | no | no aplica | no |
| F2 | Se recupera solo de un cuelgue y de un reinicio | sesión del nodo, banco | filas TC-WDT y de conectividad del plan | sí | en banco (commits anteriores a `main` de hoy) | no |
| F3 | Firmware de `main` con versión publicada y vuelta atrás | sesión del nodo + propietario (tag) | `v0.0.2` es anterior a los cambios de `main`; rollback de app: C-BLD-04 | sí | sin hacer (falta versión nueva) | sí (el tag) |
| F4 | Arranque sin configuración o con la NVS dañada: estado seguro y aviso | sesión del nodo | filas TC-POR y TC-CFG del plan | sí | en banco (commits anteriores) | no |
| F5 | Sensor SHT41 probado con el equipo real (regla 4.10) | sesión del nodo, banco | TC-HW-05 y JRN-01.6 en verde el 13-dic tras corregir los pines (F-007; `test-results/20261213T173509-0400-1c6d28d/` para JRN-01.6, imagen `0.0.0-8cd0429`). `sht41-wiring` está en `available: yes`: ninguna prueba queda en xfail por el sensor. El cableado definitivo se prueba en la casa (C2) | no | en banco (13-dic; antes de los cambios posteriores de `main`) | no |
| F6 | Puertas del nodo abiertas | sesión del nodo + revisor | `gate_verdicts` del plan: 01 y 02 `OPEN` (6-nov, sobre FSD 0.9.6). La puerta S1 (FSD §3.5) tiene `testing/puerta-s1.md` | sí | sin hacer (03 a 05 sin veredicto en `gate_verdicts`; 01 y 02 son de una versión anterior) | no |
| F7 | 24 h (TC-WDT-01) sobre la primera versión completa; se repite tras un cambio grande | sesión del nodo, banco | `successful` en `d212ffa` (9-nov). No se repitió con ESP-IDF 6.0.3 (decisión del 20-nov, `testing/regresion-6.0.3.md`). El `when` de TC-WDT-01 aún la pide antes de instalar; 4.1 dice que CONFORT va solo con CI | por decidir | por decidir | **sí: ¿se corre antes de instalar?** |
| F8 | Auditoría de seguridad de la fase | auditor independiente | `testing/auditoria-seguridad-fase-2.md` y su verificación; auditoría H-91 de la Fase 3: A3-02 y A3-03 hechos en `96a7bf7` (`testing/plan-fase-3.md`). Los cambios posteriores (G2, G6) no tienen auditoría de fase | sí | en laptop | no |
| F9 | OTA: rechazos decididos y probados | sesión del nodo | filas TC-OTA del plan; FSD §7 | sí | en banco (commits anteriores) | no |
| F10 | Secure Boot y cifrado de flash | — | FSD §4: rechazados, riesgo aceptado (SEC-03) | no | no aplica | ya decidido |
| F11 | Señal que va y viene: reintento del SHT41 | sesión del nodo | `fsd_pending` `RES-SHT41-ESPERA` y `RES-SHT41-REINTENTO` | no | sin hacer | no |

## 2. Antes de instalar software en la Pi

| # | Condición (origen) | Quién la cumple | Evidencia | Bloquea | Estado | Decide el propietario |
|---|---|---|---|---|---|---|
| H1 | Lo que Home Assistant lee del nodo está probado (discovery y entidades) | sesión del nodo | FSD §10; TC-HA-01 | sí | por medir contra el HA de la casa | no |
| H2 | Alertas del nodo (A1–A7): instaladas y probadas; un aviso que no sale se reintenta | sesión del tablero | `testing/borrador-alertas-ha.md` (borrador, sin instalar ni probar) y `docs/UserDocumentation/Guia-avisos-clima.md` | no (se puede medir sin alertas) | sin hacer | no |
| H4 | El broker guarda los retenidos y cada tópico lo publica solo quien debe (ACL) | sesión del tablero / seguridad | configuración del broker | sí | por medir | no |

## 3. En la puesta en marcha (casa)

| # | Condición (origen) | Quién la cumple | Evidencia | Bloquea | Estado | Decide el propietario |
|---|---|---|---|---|---|---|
| C1 | El nodo se aprovisiona por su portal y publica en el broker de la casa | propietario + sesión del nodo | `docs/manual-instalacion.md`, Manual de usuario | sí | sin hacer | no |
| C2 | Lectura de temperatura y humedad creíble contra un termómetro aparte, en su sitio definitivo | propietario | anotación de la visita; tolerancia: por fijar | sí | sin hacer | no |
| C3 | Pruebas `field` del plan (TC-TIME-12) y lista de instalación | propietario | `test-results/` | según la fila | sin hacer | no |
| C4 | Cableado definitivo con borneras o conector con traba | electricista + propietario | foto | sí | sin hacer | no |
| C5 | 4 h en caja cerrada, con el nodo trabajando y la temperatura registrada (TC-TERM-01, H-122) | propietario + sesión del nodo | registro de la prueba; temperatura máxima: por medir | sí | sin hacer | no |
| C6 | Sin luz: al volver, el nodo arranca y publica solo | propietario | prueba en la casa | no | sin hacer | no |
| C7 | El vigilante externo avisa cuando el nodo, la Pi, la red o internet caen (FR-VIG-01 del hub), con su plazo anotado | sesión del tablero | prueba | no | sin hacer | no |

## Después de instalar

Mes de ajuste (26-dic): mínimo 30 días y 4 ciclos de casa ocupada y vacía; no se cambian red, alimentación ni pines salvo falla de
seguridad.

## Ya resuelto

- 2026-11-20: TC-WDT-01 no se repitió en la regresión de ESP-IDF 6.0.3.
- 2026-12-13: el SHT41 del banco se aparcó (regla 4.11) y se desaparcó el mismo día: eran dos pines corridos (F-007).
- FSD §4: sin Secure Boot, sin firma y sin cifrado de flash (riesgo aceptado).
