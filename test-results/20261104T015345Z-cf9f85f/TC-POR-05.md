# TC-POR-05 — Envío inválido por el portal

- Precondiciones: reset; el DUT debe arrancar en PORTAL
- DUT en PORTAL: `clima-xxxxxx`, fw `0.0.0-bench`
- El banco se une al AP abierto clima-xxxxxx
- POST / con zona con mayúscula y #

**Resultado: FAIL** — CommandError: http: HTTP request failed: timed out
