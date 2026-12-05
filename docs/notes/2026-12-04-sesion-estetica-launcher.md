# Sesión dedicada: estética y refactorización del launcher (GOWA_cMc_OmniPort)

> Documento de traspaso para abrir una **sesión nueva** centrada en la estética y la
> refactorización del *launcher*, sin tocar lo que ya funciona.
> Estado verificado: **2026-12-04 17:12**.

---

> **Base de errores**: cualquier fallo que aparezca durante esta sesion tiene su sintoma, causa y
> solucion en docs/notes/ERRORES-Y-SOLUCIONES.md (gemelo para maquinas: docs/notes/errores.csv),
> validada con scripts/check_errors_db.py. Consultarla antes de tocar nada.

---

## 1. Alcance de la nueva sesión

**Solo**:

- estética del launcher (HOME, pestañas, chips, tipografías, fondos, iconos, música);
- refactorización **interna** del launcher (organización de `launcher.cpp` / `ui_new.inc`);
- textos e i18n del launcher (`locale/*.lang`, claves `home.*`, `opt.*`, `load.*`, `sys.*`…);
- pulido del paquete en lo que afecte a la presentación (README, capturas).

**Nunca**:

- emulación, PPU/SPU/RSX, escaladores, rendimiento, shaders del juego;
- zonas protegidas de `docs/notes/REGLAS.md` (FSR 1/3/4 + FG, XeSS, `rsx_fsr3*`,
  `rsx_d3d12_backend.c` en variables de escalador, overlay de cristal);
- `CMakeLists.txt` (salvo que se pida; ya tiene `/utf-8` aprobado) y `port/app.rc`
  (ya tiene los recursos 301/302/303 aprobados).

---

## 2. Reglas de obligado cumplimiento (de `docs/notes/REGLAS.md` y `docs/REGLAS-PUBLICACION.md`)

1. **No tocar ni romper nada que ya funcione.**
2. **Protegidos** (no modificar salvo petición explícita): FSR 1+FG, FSR 3+FG, FSR 4+FG,
   XeSS+FG (`rsx_fsr3.cpp/.h`, `fsr3_targets`, `rsx_fsr3_motion_pass`, `s_motion_units_*`,
   `up_*`/`s_up.*`/`pp_mode`/`s_up_linear`, `rsx_fsr3_fg_*`, `s_fg_mode`, `fg_frame`,
   `fg_desc`, `s_swap_wrapped`, `rsx_fsr3_swapchain_*`), overlay de cristal, puntos de
   restauración (solo archivo).
3. **Flujo por cambio**: diagnosticar → **diff exacto** → **visto bueno** → compilar →
   verificar en log y en pantalla. Un cambio por vez, en una sola zona.
4. Si algo se rompe: **revertir ese cambio concreto**, nunca restaurar el proyecto entero.
5. **`build2` limpio**: solo logs, logs de sesión, `.ini`, exe, DLLs, cachés. Nada de
   herramientas ni paquetes.
6. **`dist\` solo entregables** (ZIP y capturas). Herramientas en `C:\GOWA-Independent\_work`.
7. **Respetar la elección de idioma del usuario**: nunca escribir un valor fijo en el `.ini`.
8. Para publicar: README con las 19 secciones, aviso legal literal, `portable.txt`,
   `mods\`, sin `GOWA.elf` ni cachés, asset `GOWA_cMc_OmniPort-<versión>-Windows-x64.zip`.

---

## 3. Estado verificado al cerrar esta sesión (2026-12-04 17:12)

| Elemento | Valor |
|---|---|
| Ejecutable | `build2\GOWA-cMc.exe` · **17:12:47** · 105.934.336 bytes · `exit 0` |
| Versión | `port/version.h` → `GOWA_RELEASE_VERSION "0.1.7"` |
| Recursos incrustados | `301` música (AAC, `assets/launcher-music.m4a`, 1.434 KB), `302` portada (`assets/launcher-bg.jpg`), `303` wordmark (`assets/launcher-logo.png`) |
| Launcher | **solo moderno**: `new_ui_on()` devuelve `1` siempre; clásico compilado solo con `GOWA_CLASSIC_UI=1` (**29 bloques `#if`**, hoy `0`) |
| Idiomas | 6 `.lang` · **850 claves** · `check_locale.py` → 0 missing/extra/duplicadas |
| `.ini` actual | `mode = borderless`, `scaling = fsr4`, `ui = new`, `music = on`, `language = es` **y** `language = en` (ver §8, incidencia conocida) |
| Chequeo de versiones | activo, `[launcher] update_check = on`, caché `release_check.txt`; aviso probado y visible en HOME |

### Lo ya hecho en estética (no rehacer)

- Portada incrustada y fija (launcher **y** ventana de compilación de shaders).
- Wordmark gráfico en la HOME (recurso 303) en lugar del texto “GOWA-cMc”.
- Música del launcher en AAC incrustada: suena al abrir, se corta al jugar, conmutador
  **en la HOME** (“Música: sí/no”) + fila en ajustes.
- Ventana de shaders: ventana normal 1280×720 (nunca pantalla completa), traducida,
  con la portada de fondo y la tarjeta con los textos del idioma elegido.
- Aviso de nueva versión en la HOME (chip dorado `vX.Y.Z disponible ›`, 6 idiomas).
- Título de la ventana y badge con `v0.1.7`; “0.4.0” es solo el número de actualización
  de Ascension-R.

---

## 4. Archivos que importan (y anclas)

| Archivo | Papel |
|---|---|
| `port\launcher.cpp` | launcher completo: ajustes (`s_opt`), acciones (`act`), dibujado moderno (delega en `ui_new.inc`), búsqueda del juego, informe, versiones, música |
| `port\ui_new.inc` | **toda** la UI moderna: HOME, páginas, chips, hero, listas, tarjeta de backups |
| `port\loading_screen.cpp` | ventana de compilación de shaders (GDI): `ls_bg_load`/`ls_bg_draw`, `ls_draw_modern`, textos i18n |
| `port\loading_screen_modern.inc` | tarjeta de progreso de esa ventana (textos `load.*`) |
| `port\i18n.cpp/.h` | carga de `locale\*.lang`; `i18n_init`, `i18n_tr`, `gowa_i18n_tr` (para C) |
| `port\app.rc` | recursos 301/302/303 (aprobados), iconos, fuentes |
| `port\version.h` | `AR_VERSION` (0.4.0, actualización de Ascension-R) y `GOWA_RELEASE_VERSION` (0.1.7) |
| `locale\*.lang` | 6 idiomas; `scripts\check_locale.py` valida |
| `scripts\make_portable.py`, `_work\lang-tools\build_pkg.py` | empaquetado (el segundo es el que usa esta máquina) |

---

## 5. Comandos (Windows, esta máquina)

**Compilar** (parar antes el proceso):
```powershell
Get-Process GOWA-cMc -ErrorAction SilentlyContinue | Stop-Process -Force
cmd /c "call ""C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat"" >nul && ""C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"" --build build2 --config Release"
```

**Validar idiomas**:
```powershell
& "C:\Users\Carlos\.dsh\dsh-runtimes\dsh-primary-runtime\dependencies\python\python.exe" "C:\GOWA-Independent\GOWA_cMc_OmniPort\scripts\check_locale.py"
```

**Probar el launcher con log**:
```powershell
$b = "C:\GOWA-Independent\GOWA_cMc_OmniPort\build2"
Start-Process "$b\GOWA-cMc.exe" -WorkingDirectory $b -RedirectStandardOutput "$env:TEMP\lc.out" -RedirectStandardError "$env:TEMP\lc.err"
# esperar, luego leer $env:TEMP\lc.out ; parar con Stop-Process
```

**Forzar la ventana de shaders** (renombrar el caché y capturar):
```powershell
Get-ChildItem build2 -Filter "d3d12_shader_cache*" | Rename-Item -NewName { $_.Name + ".t" }
# arrancar, capturar, y deshacer el renombrado
```

**Empaquetar** (cuando se pida):
```powershell
& "...\python.exe" "C:\GOWA-Independent\_work\lang-tools\build_pkg.py"
```

---

## 6. Protocolo de verificación por cambio

1. **Antes**: `build2\GOWA-cMc.exe` fecha/hora y `check_locale` (línea base).
2. **Cambio mínimo** (un archivo, una zona) + diff enseñado y aprobado.
3. **Compilar**: exigir `exit 0` y comprobar la nueva hora del exe.
4. **Ejecutar**: ventana, título, log `[music]`/`[art]`/`[loading]`, sin errores en stderr.
5. **Captura** de pantalla de la zona tocada (`C:\GOWA-Independent\_work\*.png`).
6. **Revertir** si algo más deja de verse o de responder.

> Aviso: en esta máquina, `PrintWindow`/`MainWindowHandle` a veces devuelven una imagen
> **congelada** o bloquean; usar copia de pantalla (`CopyFromScreen`) o cerrar antes la app.

---

## 7. Backlog propuesto (orden seguro)

| # | Tarea | Riesgo |
|---|---|---|
| 1 | Investigar el `.ini` con **dos `language`** (ver §8) y dejar el guardado con una sola | bajo |
| 2 | Quitar las trazas de diagnóstico `[save] launcher.language`, `[loading] launcher.language`, `[loading] background` si ya no se quieren | bajo |
| 3 | Traducir el último literal fijo de la ventana de shaders (`"Enter or Start: play now…"`) | bajo |
| 4 | Refactor **interno**: separar `ui_new.inc` por páginas (HOME / GRAFICOS / PANTALLA / CONTROLES / PARCHES / CHEATS / MODS / SISTEMA) en `port\ui\*.inc`, sin cambiar comportamiento | medio |
| 5 | Refactor: sacar de `launcher.cpp` la búsqueda/preparación del juego y el informe a `port\game_find_panel.cpp` / `port\report_panel.cpp` | medio |
| 6 | Eliminar del árbol el código clásico ya envuelto (`#if GOWA_CLASSIC_UI`) cuando se decida | medio |
| 7 | Empaquetado final v0.1.7 con “Información de la build” en el README | bajo |

Cada uno: diff → aprobación → compilar → verificar.

---

## 8. Incidencias conocidas

- **`language` duplicado en el `.ini`** (dos líneas, `es` y `en`). Aparece tras guardar
  desde el launcher. Hay que decidir una única fuente y limpiar al guardar
  (`save_all` escribe filas; el chip de idioma también). Traza disponible:
  `[save] launcher.language row=… in-memory=…`.
- La UI moderna usa `WIN_W=1120, WIN_H=720`; a tamaños de ventana distintos hay recortes
  de chips/wordmark (comportamiento previo, no introducido por esta sesión).
- Los `.lang` deben existir **también** en `build2\locale` (el exe los lee de ahí); al
  tocar `locale\`, copiar a `build2\locale`.

---

## 9. Prompt listo para pegar en la sesión nueva

```text
Sesión dedicada SOLO a estética y refactorización del launcher de GOWA_cMc_OmniPort.

- Proyecto: C:\GOWA-Independent\GOWA_cMc_OmniPort   (build: build2, exe GOWA-cMc.exe)
- Paquetes: C:\GOWA-Independent\dist   ·   herramientas: C:\GOWA-Independent\_work\lang-tools
- Lee primero: docs\notes\REGLAS.md, docs\REGLAS-PUBLICACION.md,
  docs\notes\2026-12-04-sesion-estetica-launcher.md (traspaso, estado y backlog) y
  docs\notes\AUDITORIA-PORT-vs-REFERENCIA.md (créditos y licencias: NO reescribir créditos sin leerlo).

Reglas que debes cumplir al pie de la letra:
1) No tocar nada que funcione; no tocar emulación, escaladores (FSR/XeSS), shaders del
   juego ni las zonas protegidas de REGLAS.md.
2) Diagnóstico primero; diff exacto; esperar mi "ok"; compilar; verificar en log y
   pantalla. Un cambio por vez.
3) No restaurar backups completos; revertir solo el cambio concreto.
4) build2 solo con logs/INI/exe/DLLs/cachés; dist solo con paquetes; herramientas en _work.
5) Respetar el idioma elegido por mí; nunca escribir un valor fijo en el .ini.
6) Al tocar locale\, copiar también a build2\locale y pasar scripts\check_locale.py.

Empieza leyendo el traspaso y dime el estado que ves (exe, versión, recursos, claves de
idioma) y qué propones como primer cambio del backlog, con su diff, sin tocar nada aún.
```

---

## 10. Créditos y licencias (auditoría del 2026-12-04)

La auditoría `docs/notes/AUDITORIA-PORT-vs-REFERENCIA.md` fija qué crédito es obligatorio y cuál
es cortesía. Resumen para esta sesión:

| Titular | Qué aporta | Crédito |
|---|---|---|
| ps3recomp (Ned Heller / sp00nznet) | motor y runtime, vendorizado | una línea MIT |
| Ascension-R (Ryan Bagas) | código base de `port\`, adaptado | una línea MIT |
| cMc-OmniPort | port, launcher, traducciones y correcciones | una línea, sin licencia de terceros |

### Créditos aplicados en la página ACERCA DE

Cuatro líneas, iguales en los 6 idiomas:

1. `adv.credit.engine` — Motor y runtime: ps3recomp — © 2026 Ned Heller / sp00nznet (MIT).
2. `adv.credit.base` — Parte del código procede de Ascension-R — © 2026 Ryan Bagas (MIT).
3. `adv.credit.port` — Port a BCUS98232, launcher, traducciones y correcciones: cMc-OmniPort.
4. `adv.credit.licenses` — Texto íntegro de licencias: LICENSES/.

Eliminadas de la UI: `adv.credit.toolkit`, `adv.credit.port_changes`, `adv.credit.libs` y
`adv.credit.no_game`. El agradecimiento y los enlaces viven en `CREDITOS.md`.

### Otros cambios legales ya aplicados

- `LICENSE`: línea propia de copyright, sin tocar el texto MIT de Ryan Bagas.
- `LICENSES\`: 14 textos por componente; `THIRD-PARTY.txt` y `SOURCE_OFFER.txt` creados.
- `README.md`: “código base heredado (Ryan Bagas, MIT)”, badge v0.1.7 y referencia a `LICENSES/`.
- `build_pkg.py` copia `LICENSES\` al paquete.

### Reglas

- Los créditos son texto legal: no reescribirlos por estética; una línea por titular en la UI.
- No reintroducir secciones retiradas: RUTAS, HERRAMIENTAS DEL PAQUETE ni “Sobre Ascension-R…”.
- No tocar `LICENSE`, `LICENSES\`, `THIRD-PARTY.txt` ni `SOURCE_OFFER.txt`, salvo la línea de
  copyright propia.
- Al tocar `locale\*.lang`: los 6 idiomas a la vez, copiar a `build2\locale` y
  `scripts\check_locale.py` = 0.
- La página ACERCA DE queda con dos bloques: VERSIÓN (port y juego) y CRÉDITOS (cuatro líneas).
