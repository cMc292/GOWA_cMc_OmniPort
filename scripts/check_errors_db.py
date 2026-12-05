#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Valida la base de datos de errores (docs/notes/ERRORES-Y-SOLUCIONES.md + errores.csv).

1) Los dos archivos existen y se corresponden (mismos IDs, sin duplicados ni huÃ©rfanos).
2) El CSV tiene 9 columnas y estados vÃ¡lidos.
3) Cada ancla simbÃ³lica citada sigue existiendo en el Ã¡rbol (archivo + texto).
   Las entradas PENDIENTE solo avisan (describen trabajo futuro).

Uso: python scripts/check_errors_db.py   (exit 0 = todo bien)
"""
import csv
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parents[1]
MD = ROOT / "docs" / "notes" / "ERRORES-Y-SOLUCIONES.md"
CSV = ROOT / "docs" / "notes" / "errores.csv"

STATES = {"RESUELTO", "PENDIENTE", "LECCION"}
COLS = 9

# Anclas simbÃ³licas: (ruta relativa a la raÃ­z del proyecto o a su carpeta padre, texto que debe existir)
ANCHORS = {
    "E01": [("ps3recomp/libs/video/rsx_xess.cpp", "xess"),
            ("ps3recomp/libs/video/rsx_d3d12_backend.c", "xess")],
    "E02": [("port/ingsettings.cpp", "k_cats[] =")],
    "E03": [("ps3recomp/libs/video/rsx_d3d12_backend.c", "WideCharToMultiByte(CP_UTF8")],
    "E04": [("port/launcher.cpp", "H_NEW_LANG")],
    "E05": [("port/loading_screen.cpp", "i18n_init(lang)")],
    "E06": [("port/launcher.cpp", "save_all")],
    "E07": [("port/ui_new.inc", "static int new_ui_on"),
            ("port/launcher.cpp", "GOWA_CLASSIC_UI")],
    "E08": [("port/ui_new.inc", "update_notice()")],
    "E09": [("port/app.rc", "301 RCDATA"), ("port/launcher.cpp", "music_start")],
    "E10": [("port/ui_new.inc", "H_NEW_MUSIC"), ("port/launcher.cpp", "H_NEW_MUSIC")],
    "E11": [("port/app.rc", "302 RCDATA"), ("port/launcher.cpp", "d2d_bitmap_from_res")],
    "E12": [("port/app.rc", "303 RCDATA"), ("port/ui_new.inc", "new_logo_load")],
    "E13": [("CMakeLists.txt", "/utf-8")],
    "E14": [("port/launcher.cpp", "MAKEINTRESOURCEW(10)")],
    "E15": [("port/loading_screen_modern.inc", "i18n_tr")],
    "E16": [("port/loading_screen_modern.inc", "ls_bg_draw")],
    "E17": [("port/loading_screen.cpp", "const int borderless = 0")],
    "E18": [("port/main.cpp", "!precompile && !prebuild")],
    "E19": [("port/loading_screen.cpp", "ShaderGateLock")],
    "E20": [("port/loading_screen.cpp", "ShaderGateEvent"), ("port/main.cpp", "GATE_EVENT")],
    "E21": [("port/loading_screen.cpp", "s_user_closed")],
    "E22": [("locale/es.lang", "load.found="), ("locale/es.lang", "load.noun_fragment=")],
    "E23": [("_work/lang-tools/build_pkg.py", "amd_fidelityfx_upscaler_fsr4_dx12.dll")],
    "E24": [("dist", None)],
    "E25": [("dist", None)],
    "E26": [("README.md", "InformaciÃ³n de la build")],
    "E27": [("port/loading_screen.cpp", "ls_bg_draw")],
    "E28": [("port/launcher.cpp", "w_row")],
    "E29": [("docs/notes/ERRORES-Y-SOLUCIONES.md", None)],
    "E30": [("docs/notes/ERRORES-Y-SOLUCIONES.md", None)],
    "E31": [("port/launcher.cpp", "fflush(stdout)")],
    "E32": [("scripts/check_locale.py", "missing")],
    "E33": [("port/loading_screen.cpp", "CreateMutexW")],
    "E34": [("port/ui_new.inc", "adv.credit.base")],
    "E35": [("port/launcher.cpp", "void disc(")],
    "E36": [("port/launcher.cpp", "RoundedRect(")],
    "E37": [("port/ui_new.inc", "about_para")],
    "E38": [("port/ui_new.inc", "GOWA_UI_SCROLL9")],
    "E39": [("port/ui_new.inc", "adv.credit.base")],
    "E40": [("port/ingsettings.cpp", "opt.%hs.%hs.label")],
    "E41": [("port/ingsettings.cpp", "i18n_init(ps3_settings_str")],
    "E42": [("ps3recomp/libs/video/rsx_d3d12_backend.c", "#define OVD_H  960")],
    "E43": [("ps3recomp/libs/video/rsx_d3d12_backend.c", "gowa_ui_xbox_icons")],
    "E44": [("ps3recomp/libs/video/rsx_d3d12_backend.c", "toast.borderless")],
    "E45": [("ps3recomp/libs/video/rsx_d3d12_backend.c", "ExtTextOutW")],
    "E46": [("ps3recomp/libs/video/rsx_d3d12_backend.c", "s_ovs_mode_img")],
    "E47": [("ps3recomp/libs/video/rsx_d3d12_backend.c", "s_ovn_size")],
    "E48": [("docs/notes/2026-12-05-analisis-portable-v0.1.7.md", None)],
    "E49": [("docs/notes/2026-12-05-analisis-portable-v0.1.7.md", None)],
    "E50": [("docs/notes/2026-12-05-analisis-portable-v0.1.7.md", None)],
    "E51": [("docs/notes/2026-12-05-analisis-portable-v0.1.7.md", None)],
    "E52": [("docs/notes/2026-12-05-analisis-portable-v0.1.7.md", None)],
    "E53": [("docs/notes/2026-12-05-analisis-portable-v0.1.7.md", None)],
    "E54": [("docs/notes/2026-12-05-analisis-portable-v0.1.7.md", None)],
    "E55": [("docs/notes/2026-12-05-analisis-portable-v0.1.7.md", None)],
    "E56": [("docs/notes/2026-12-05-analisis-portable-v0.1.7.md", None)],
    "E57": [("docs/notes/2026-12-05-analisis-portable-v0.1.7.md", None)],
}

errors, warns = [], []

if not MD.is_file():
    errors.append("falta %s" % MD)
if not CSV.is_file():
    errors.append("falta %s" % CSV)

md_text = MD.read_text(encoding="utf-8") if MD.is_file() else ""
md_ids = sorted({m.group(1) for m in
                 (re.match(r"##\s+(E\d{2})\b", ln) for ln in md_text.splitlines())
                 if m})

rows = []
if CSV.is_file():
    with CSV.open(encoding="utf-8", newline="") as fh:
        rdr = csv.reader(fh, delimiter=";")
        header = next(rdr, None)
        if not header or len(header) != COLS:
            errors.append("cabecera CSV con %s columnas (se esperaban %d)" % (len(header or []), COLS))
        for n, row in enumerate(rdr, start=2):
            if not row or not row[0].strip():
                continue
            if len(row) != COLS:
                errors.append("CSV lÃ­nea %d: %d columnas" % (n, len(row)))
                continue
            rows.append(row)
            if row[8].strip() not in STATES:
                errors.append("CSV lÃ­nea %d: estado '%s' no vÃ¡lido" % (n, row[8].strip()))

csv_ids = [r[0].strip() for r in rows]
dups = {i for i in csv_ids if csv_ids.count(i) > 1}
if dups:
    errors.append("IDs duplicados en CSV: " + ", ".join(sorted(dups)))

only_md = sorted(set(md_ids) - set(csv_ids))
only_csv = sorted(set(csv_ids) - set(md_ids))
if only_md:
    errors.append("en el MD y no en CSV: " + ", ".join(only_md))
if only_csv:
    errors.append("en el CSV y no en el MD: " + ", ".join(only_csv))


def resolve(rel):
    for base in (ROOT, ROOT.parent):
        p = base / rel
        if p.exists():
            return p
    return None


for eid, checks in sorted(ANCHORS.items()):
    if eid not in csv_ids:
        warns.append("%s: ancla definida pero sin entrada en CSV" % eid)
        continue
    pending = any(r[0].strip() == eid and r[8].strip() == "PENDIENTE" for r in rows)
    for rel, needle in checks:
        p = resolve(rel)
        if p is None:
            errors.append("%s: falta el archivo %s" % (eid, rel))
            continue
        if needle is None:
            continue
        try:
            found = needle in p.read_text(encoding="utf-8", errors="replace")
        except OSError as exc:
            errors.append("%s: no se pudo leer %s (%s)" % (eid, rel, exc))
            continue
        if not found:
            msg = "%s: '%s' ya no aparece en %s" % (eid, needle, rel)
            (warns if pending else errors).append(msg)

print("MD: %d entradas Â· CSV: %d filas Â· estados: %s" % (
    len(md_ids), len(rows), ", ".join(sorted({r[8] for r in rows}))))
for w in warns:
    print("  aviso:", w)
if errors:
    print("FALLOS:")
    for e in errors:
        print("  -", e)
    sys.exit(1)
print("OK: base de datos coherente y anclas presentes")
sys.exit(0)

