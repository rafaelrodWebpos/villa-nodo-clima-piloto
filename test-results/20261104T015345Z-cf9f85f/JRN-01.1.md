# JRN-01.1 — Portal sin configuración

- slot: SLOT1; id esperado (FR-ID-01, MAC de dut.identity): `clima-xxxxxx`

- Precondiciones: AP del banco apagado (el escaneo comparte la radio)
- Reset y escaneo hasta ver clima-xxxxxx (≤ 10 s)

## Escaneos (solo SSID clima-*)

- t=3.6 s: ninguno
- t=6.2 s: [('clima-xxxxxx', 'OPEN')]

- log: `JRN-01.1-boot.log` (205 líneas)
- `clima-xxxxxx` visto a los 6.2 s (cota superior desde la petición de reset), auth OPEN
- T02 en el reloj del DUT: boot: → con: en 190 ms (límite 10000 ms)
- FR-ID-01: reinicio 2 de 3
- log: `JRN-01.1-boot2.log` (105 líneas)
- FR-ID-01: reinicio 3 de 3
- log: `JRN-01.1-boot3.log` (121 líneas)
- ids en 3 arranques: ['clima-xxxxxx', 'clima-xxxxxx', 'clima-xxxxxx']

**Resultado: PASS** — PORTAL en 6.2 s, clima-xxxxxx abierto, id estable en 3 arranques
