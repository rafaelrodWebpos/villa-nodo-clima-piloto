#!/usr/bin/env bash
# Corrida corta de confirmación en el SLOT1 (ES32-1) con el candado del banco tomado.
# Uso, desde la raíz del repo y con el banco libre:
#   scripts/regresion/corrida-corta.sh <dir de la imagen de banco (firmware_v*.bin + coldflash/)> <test> [<test>…]
# Ejemplo (F-007, 13-dic-2026): TC-HW-05 + JRN-01.6
#   scripts/regresion/corrida-corta.sh "$FW" tests/bench/test_hw.py::test_tc_hw_05_i2c_scan \
#     tests/bench/test_bench_plus.py::test_jrn_01_6_sntp_and_measures
# El candado (~/villa/banco.lock, flock) lo comparten todas las sesiones: si está tomado, sale
# sin tocar nada. TESTBENCH_URL y TESTBENCH_TOKEN salen del .env (nunca se versionan). La salida
# queda en test-results/corta-<fecha RD>/pytest.log y la evidencia de cada caso en test-results/<fecha>-<commit>/, sin MAC (scripts/sin_mac.py).
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"
[ $# -ge 2 ] || { echo "uso: $0 <dir-imagen-banco> <test>…" >&2; exit 2; }
FW=$(cd "$1" && pwd); shift
set -a; . ./.env; set +a
ZONA_HORA=${ZONA_HORA:-America/Santo_Domingo}
OUT=test-results/corta-$(TZ=$ZONA_HORA date +%Y%m%dT%H%M%S%z)
mkdir -p "$OUT"
exec 9>"$HOME/villa/banco.lock"
flock -n 9 || { echo "banco ocupado: el candado está tomado por otra sesión" >&2; exit 3; }
echo "candado tomado $(TZ=$ZONA_HORA date '+%F %T %z'); salida en $OUT"
rc=0
docker run --rm --network=host -u "$(id -u):$(id -g)" -e HOME=/tmp \
  -e TESTBENCH_URL -e TESTBENCH_TOKEN -e ZONA_HORA="$ZONA_HORA" \
  -v "$PWD:$PWD" -v "$FW:$FW" -w "$PWD" nodo-clima-piloto-dev:latest \
  /opt/bench-venv/bin/python -m pytest -rA --tb=short -p no:cacheprovider "$@" --firmware-dir "$FW" \
  > "$OUT/pytest.log" 2>&1 || rc=$?
docker run --rm -u "$(id -u):$(id -g)" -e HOME=/tmp -v "$PWD:$PWD" -w "$PWD" nodo-clima-piloto-dev:latest \
  /opt/bench-venv/bin/python scripts/sin_mac.py test-results >/dev/null || true
grep -E '^(PASSED|FAILED|ERROR|XFAIL|SKIPPED|XPASS)|passed|failed' "$OUT/pytest.log" | tail -6
echo "fin $(TZ=$ZONA_HORA date '+%F %T %z') rc=$rc"
exit $rc
