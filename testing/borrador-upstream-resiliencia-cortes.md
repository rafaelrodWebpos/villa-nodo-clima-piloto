# Borrador para el upstream — prueba de resiliencia ante cortes

**Estado: BORRADOR, NO PUBLICAR.** Lo revisan el PM y el propietario antes de abrirlo en
`SensorsIot/Embedded-AI-Harness`. El texto en inglés es el que se publicaría; no lleva nombre
del proyecto, dirección, IPs del banco, MACs, tokens ni datos de la casa.

Resumen en español:
- Propone una **capacidad de resiliencia** del banco: una prueba larga que encadena cortes
  del broker, del Wi-Fi (equivale al reinicio del router), de internet y, si el banco lo
  permite, de la alimentación del DUT, y mide cuánto tarda el DUT en volver a publicar.
- Aporta lo aprendido en nuestras dos corridas de 24 h (1.ª: falló por un corte de ~3 min de
  la red de la laptop, no del nodo; 2.ª: PASS, 5 cortes, 0 reinicios).
- Enlaza con issues ya abiertos (#24, #68, #69, #89) en vez de repetirlos.
- Lo único nuevo que se pide al banco es un **corte de alimentación por slot**; lo demás ya
  existe o ya está pedido.

---

## Capability request: outage-resilience soak (power, internet, router reboot)

### Problem

Field devices see three kinds of outage that a bench test rarely exercises together:

1. **Power cut** — the whole site (router, broker, device) loses power and comes back in an
   arbitrary order.
2. **Internet loss** — the LAN stays up, the uplink does not (SNTP, cloud endpoints and OTA
   servers become unreachable, the local broker does not).
3. **Router reboot** — the AP disappears for 1–3 minutes, then returns; DHCP leases may or
   may not survive.

Today a project can script parts of this with existing endpoints (`/api/mqtt/stop|start`,
`/api/wifi/ap_stop|ap_start`), but there is no documented pattern, no way to cut the DUT's
power, and the long runs are fragile on the *test-host* side, not only on the DUT side.

### What we did (for reference)

A 24 h soak against an ESP32-S3 sensor node (ESP-IDF 6.0.3), with five 5-minute cuts:
broker at 2 h, Wi-Fi (AP down) at 6 h, broker at 10 h, Wi-Fi at 14 h, broker at 18 h. The DUT
was joined to a disposable AP started by the bench; recovery was judged from **live** status
messages (not retained ones). Pass criteria: no reboot (uptime monotonic, reset reason
unchanged), no task watchdog, reading counter grows by the expected amount ±2.

Results: the first run failed at ~14 h because the **test host** lost its default route for
~3 minutes (`Errno 101 Network is unreachable` on `GET /api/serial/output`); the DUT never
rebooted. After making the host driver retry read-only `GET`s for up to 10 minutes (other
methods unchanged), the second run passed: 24.0 h, 5 cuts, 0 reboots; the first live status
came back ~3.4 s after the broker returned and ~26 s after the AP returned.

### Proposal

**A. Document a resilience-soak pattern** (skill `testbench-test-handling` or a new section):
- an outage schedule (type, start offset, duration) run by the test, with each cut and its
  restore logged to the activity log;
- recovery measured as "first live publish after restore", never from a retained value
  (already explained in `testbench-mqtt`, worth linking);
- a host-side retry policy for read-only calls, so a short laptop/Wi-Fi hiccup on the test
  host is not reported as a DUT failure; plus a host network logger (default route, bench
  reachability) so an external gap can be told apart from a DUT fault;
- dropping replayed/stale serial lines when counting reboots (see #89).

**B. Bench capability `dut-power-cut`** (new): switch a slot's USB power off and on
(e.g. `uhubctl` on a hub with per-port power switching, or a relay), with
`POST /api/slot/<n>/power {"on": false, "duration_s": N}`. This is the only piece of a
site-wide power cut that cannot be simulated today. Hubs without per-port switching would
report the capability as unavailable.

**C. Reuse what is already requested** rather than duplicating it:
- per-client MQTT interruption — #24;
- internet access for the bench AP network (needed to cut "internet only") — #68;
- blocking SNTP on demand — #69.

**D. "Router reboot" = AP down + optional lease loss.** `ap_stop`/`ap_start` already covers
the radio part; an option to restart the AP's DHCP server with an empty lease table would
cover the case where the router forgets leases on reboot.

### Questions for the maintainer

1. Would `dut-power-cut` fit the slot model, or should it live outside the slot API?
2. Is a documented pattern (A) welcome in the skills, or do you prefer it in the FSD?
3. Should the host-side retry for read-only `GET`s go into the shared Python driver?

We can contribute the pattern text and the host-side retry as a PR if useful.
