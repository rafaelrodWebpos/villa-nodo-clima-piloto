"""A-34: valida diagnostico/historico_fallas.yaml (nodo-clima) contra testing/sintomas.md, el plan y el FSD.
Adaptado de villa-nodo-agua y villa-nodo-seguridad (scripts/ci/historico_check.py), no copiado: los códigos salen de la tabla de testing/sintomas.md (no hay procedimientos YAML), cada síntoma debe estar en la hoja, y el modo PIL-MF-nn debe ser una fila de la tabla de 20 modos del FSD §23.
Sale con 1 y la lista de errores si algo falla."""
import pathlib, re, sys, yaml
R = pathlib.Path(__file__).resolve().parents[2]
PFX = "PIL"
h = yaml.safe_load(open(R / "diagnostico/historico_fallas.yaml", encoding="utf-8"))
plan = {t["id"] for t in yaml.safe_load(open(R / "testing/test-plan.yaml", encoding="utf-8"))["tests"]}
fsd = (R / "docs/Functionality/FSD-nodo-clima.md").read_text(encoding="utf-8")
sint = set(re.findall(r"^\| (PIL-[A-Z0-9]+-\d+) \|", (R / "testing/sintomas.md").read_text(encoding="utf-8"), re.M))
sec = fsd.split("## 23. Modos de falla", 1)[1].split("\n### ", 1)[0].split("\n## ", 1)[0]
filas = {int(m.group(1)) for m in re.finditer(r"^\| (\d+) \|", sec, re.M)}
campos = ('codigo', 'modo_falla', 'modo_de_falla', 'senal', 've_el_propietario', 'causa_probable', 'primera_revision', 'tiempo_solucion_min', 'lado_seguro', 'pruebas_plan')
err, ids = [], []
if not sint: err.append("testing/sintomas.md: no se encontró ningún código PIL-…")
if filas != set(range(1, 21)): err.append(f"## 23. Modos de falla: se esperaban las 20 filas de la plantilla (1–20), hay {sorted(filas)}")
if h.get("version") != 2 or h.get("nodo") != "nodo-clima": err.append("la hoja debe ser version: 2 y nodo: nodo-clima")
for f in h.get("fallas", []):
    i = f.get("codigo", "?"); ids.append(i)
    for k in campos:
        if not f.get(k): err.append(f"{i}: falta {k}")
    m = re.fullmatch(PFX + r"-MF-(\d{2})", str(f.get("modo_falla", "")))
    if f.get("modo_falla") and not m: err.append(f"{i}: modo_falla debe ser {PFX}-MF-nn (nn de dos cifras)")
    elif m and int(m.group(1)) not in filas: err.append(f"{i}: {f['modo_falla']} no es una fila de la tabla de modos de falla (## 23. Modos de falla)")
    if not i.startswith(PFX + "-"): err.append(f"{i}: el código no es del prefijo {PFX}")
    if i not in sint: err.append(f"{i}: no existe en testing/sintomas.md")
    t = f.get("tiempo_solucion_min") or []
    if not (len(t) == 2 and all(isinstance(x, int) and x > 0 for x in t) and t[0] <= t[1]):
        err.append(f"{i}: tiempo_solucion_min debe ser [mín, máx] en minutos, enteros y mín ≤ máx")
    for x in f.get("pruebas_plan") or []:
        if x not in plan: err.append(f"{i}: la prueba {x} no está en el plan")

    for x in f.get("causa_probable") or []:
        if not isinstance(x, str) or not x.strip(): err.append(f"{i}: causa vacía")
    # Sin datos de la casa (esta hoja viaja al paquete): nada de MAC, IP ni F-NNN del banco.
    if re.search(r"\b(?:[0-9A-Fa-f]{2}[:-]){5}[0-9A-Fa-f]{2}\b|\b\d{1,3}(?:\.\d{1,3}){3}\b|\bF-\d{3}\b", yaml.safe_dump(f, allow_unicode=True)):
        err.append(f"{i}: parece traer una MAC, una IP o una falla F-NNN del banco")
dup = sorted({x for x in ids if ids.count(x) > 1})
if dup: err.append(f"códigos repetidos: {dup}")
for c in sorted(sint - set(ids)): err.append(f"{c} (testing/sintomas.md) no está en la hoja")
print(f"{len(ids)} fallas; {len(err)} errores")
for x in err: print("::error title=historico::" + x)
sys.exit(1 if err else 0)
