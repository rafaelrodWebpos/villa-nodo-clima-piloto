# TC-WDT-01 (24 h) del 2026-11-28 — evaluación del FAIL con la regla del hueco externo

- **Prueba:** ES32 del SLOT1 (piloto, SHT41), imagen `0.0.0-15ca457-bench`, inicio 2026-11-28 13:04 AST.
- **Resultado de la prueba: FAIL** a las 13 h 58 min (2026-11-29 ~03:03): `CommandTimeout: GET /api/serial/output … [Errno 101] Network is unreachable`. Con 3 de los 5 cortes ya hechos (broker a 2 h, Wi-Fi a 6 h, broker a 10 h); el 4.º (Wi-Fi a 14 h) no llegó a empezar.
- **Regla del propietario (2026-11-24, la misma de AGUA):** un FAIL por hueco de datos de causa externa no cuenta como fallo del nodo solo si se cumplen las 4 condiciones; en ese caso lo aprueba el propietario. El montaje no se cambia.

| # | Condición | Resultado | Evidencia |
|---|---|---|---|
| 1 | Nodo sano, sin reinicios ni task_wdt | Cumple | Uptime del nodo 51 488 s a las ~03:24 = tiempo real desde el reset inicial (~13:06): ningún reinicio. Las últimas 1000 líneas (≈ 2 h) no tienen `boot:`, `rst:`, `task_wdt` ni pánicos, y el contador nunca retrocede. En este firmware un task_wdt reinicia (NFR-WDT-01), así que el uptime continuo también descarta un task_wdt en las ~12 h anteriores, de las que no queda log. |
| 2 | El hueco coincide con un error de red registrado | Cumple | La laptop se quedó sin ruta por defecto: `2026-11-29T03:00:26 FALLA sin ruta por defecto` (y http/ping al banco e internet) hasta `03:02:27`; el FAIL es Errno 101 (error local de la laptop). |
| 3 | Dura minutos | Cumple | Entre 02:59:56 y 03:00:26 empieza; último fallo 03:02:27; a las ~03:03, desde la misma laptop, la ruta por defecto, internet y el banco (HTTP 200) ya responden: unos 3 min. El driver solo reintenta 60 s (`reintento.py`). |
| 4 | Revisor independiente | Cumple | Subagente nuevo, con solo la evidencia cruda: «el FAIL es atribuible al entorno» (condiciones 1–3 cumplen; nada apunta al nodo). |

**Propuesta para el propietario:** reclasificar este FAIL como «no es fallo del nodo». No equivale a pasar la prueba: solo se cubrieron ~14 h de 24 y 3 de 5 cortes.

Ficheros: `pytest.log` (dirección del banco y token redactados), `red-laptop.log`, `serie-slot1-ultimas-1000.log`, y el registro de la prueba en `../20261128T170427Z-43e43f4/TC-WDT-01.md`.

**Decisión del propietario (2026-11-29):** aprobada la reclasificación — este FAIL **no es fallo del nodo**. La 24 h se repite el mismo día con los reintentos de lectura (GET) ampliados a 10 min (no es cambio de montaje).
