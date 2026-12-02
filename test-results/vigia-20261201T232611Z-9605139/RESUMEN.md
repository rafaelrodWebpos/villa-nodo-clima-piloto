# Regresión corta del vigía FR-CON-08/09 (main 9605139, variante bench, run CI 46769242295)

Orden del PM (2026-12-01): TC-CON-19 y la regresión corta con el vigía nuevo; la 24 h queda para antes de instalar.
ES32 del SLOT1 (piloto, la del sensor SHT41). Candado del banco tomado y soltado en cada corrida.

## 1.ª corrida — 2026-12-01 23:26 a 2026-12-02 01:07 UTC (evidencia: test-results/20261201T232615Z-9605139/)

14 en verde: JRN-01.0–01.4, TC-CON-03, TC-CON-06, TC-CON-07, TC-CON-08, TC-CON-09, TC-MQTT-03, TC-CON-15,
TC-MED-02, TC-MED-06.

2 en rojo:
- TC-CON-19: defecto de la prueba (no leía la consola durante los 25 min y se perdió la línea T15 por el límite
  de 500 líneas por petición). Lo visible cumplía. Arreglada la prueba.
- TC-CON-10: un intento de unión al AP recién levantado falló en el saludo WPA2 a los 3 s (sin línea del
  vigía); con el backoff de 60 s, la medida llegó a 96,7 s del AP (límite 90 s).

## 2.ª corrida — 2026-12-02 01:08 a 01:37 UTC (evidencia: test-results/20261202T010817Z-9605139/)

TC-CON-19 PASS (T27 a 603,45 y 603,38 s, wifi_up a 2,1 s, medida a 14,5 s) y TC-CON-10 PASS (medida a 31,3 s).
El rojo de TC-CON-10 queda como intermitente del saludo WPA2 con el AP recién levantado, no del vigía
(una sola vez en esta corrida).

No corrido: TC-CON-11/12 (cortes de 60 min, tanda E), TC-CON-17 (bloqueado por CR-TB-24), TC-WDT-01 (24 h,
antes de instalar).
