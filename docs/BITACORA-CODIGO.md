# Bitácora de código — GOWA_cMc_OmniPort

**Proyecto:** `God of War: Ascension [BCUS98232]`
**Árbol de desarrollo:** `work/0.2.0-full`
**Paquete de referencia:** `work/dist/GOWA_cMc_OmniPort v0.1.6.zip`
**Última actualización:** 2026-11-20
**Rama:** `i18n-launcher` · **Commit:** `b829aab` · **README GitHub main:** `281e96f`

Esta bitácora resume procesos verificables, fallos conocidos y decisiones.
No sustituye al historial de Git: lo audita para no repetir errores.

---

## 1. Reglas

- Una fila = un proceso concreto.
- No se borran filas: se añade una nueva y la anterior se marca `sustituido`.
- `verificado` = ejecutado y comprobado.
- `implementado` = código existe, sin prueba completa.
- `pendiente` = falta hardware o prueba real.
- `no-publicar` = binario o paquete que no debe entregarse.
- Nunca se anotan tokens, contraseñas ni credenciales.

Estados:

```text
base | implementado | verificado | corregido | sustituido | pendiente | no-publicar
```

---

## 2. Identidad de binarios

| Elemento | SHA-256 | Estado | Nota |
|---|---|---|---|
| build/GOWA-cMc.exe | `A6C3C22E9C7433846773B20C56F0EA47D52BA3DE85556BAE72FD4A48BEF43601` | vigente | Build actual usado por v0.1.6 |
| GOWA_cMc_OmniPort v0.1.6.zip | `6E5AE464D7ABAA2F5D311FDE0DA31174FCC0602B022BAE2B1F8EBD4F27299AD0` | vigente | Paquete auditado para publicar |
| GOWA-cMc.exe v0.1.5 | `0703FD9F28D6F697F20EB395A816C0FA5607003A98D1D9311932039AB1BB5B01` | histórico | Ejecutable bueno anterior |
| build/GOWA-cMc.exe 5FA6 | `5FA621E93304C6694A5B07C9D591DFB5CD9E790C878082DFCBA0989E95D06560` | no-publicar | Regresión conocida; no usar |

El paquete vigente es **v0.1.6**, con ejecutable exacto del build y sin
`GOWA.elf` ni caché de shaders. La ficha de RecompLauncher está publicada en:

<https://recomplauncher.com/game/gowa-cmc-omniport>

---

## 3. Procesos funcionales

| ID | Fecha | Módulo | Proceso | Archivos | Verificación | Estado | Commit |
|---|---|---|---|---|---|---|---|
| P-001 | 2026-11-19 | Full | Consolidar el proyecto en un solo árbol autocontenido | `work/0.2.0-full` | Full compila y llega al menú | base | `0a6637d` |
| P-002 | 2026-11-19 | Selección | Separar vfs (disco) de hdd0 (Update) al elegir juego | `port/launcher.cpp` | Prueba de runtime del full | sustituido | `130173d` |
| P-003 | 2026-11-19 | UI | Aceptar layout fusionado disco+Update en HOME | `port/launcher.cpp` | Captura HOME verde | sustituido | `db673ef` |
| P-004 | 2026-11-19 | Detección | Leer PARAM.SFO del disco y del Update y exigir 1.12 | `port/launcher.cpp` | Captura BCUS98232 1.12 | verificado | `e67e77b` |
| P-005 | 2026-11-19 | Empaquetado | Generar portable versionado con README/LEEME | `scripts/make_portable.py` | ZIP y hashes | sustituido | `8c652b8` |
| P-006 | 2026-11-19 | Publicación | Workflow de GitHub y guía de publicación | `.github/workflows/release.yml; docs/PUBLICAR-GITHUB.md` | Validación de sintaxis | implementado | `2b9f1a3` |
| P-007 | 2026-11-19 | Selección | Si se elige Update, buscar el PS3_GAME cercano | `port/launcher.cpp (find_disc_near)` | Prueba in-place sin cierre | implementado | `d5fb2c8` |
| P-008 | 2026-11-19 | UI | PLAY sin juego abre SISTEMA, no MODS | `port/launcher.cpp` | Captura de ENTER/PLAY en SISTEMA | verificado | `e64b91e` |
| P-009 | 2026-11-19 | UI | Bloquear PLAY sin juego detectado | `port/launcher.cpp` | Prueba de UI | sustituido | `d93157f` |
| P-010 | 2026-11-19 | Empaquetado | Crear estructura vacía vfs y gamedata | `scripts/make_portable.py` | ZIP generado | implementado | `e0a1653` |
| P-011 | 2026-11-19 | UI | Permitir PLAY si hay rutas y enlaces configurados | `port/launcher.cpp` | Prueba con enlaces temporales | implementado | `0a2b685` |
| P-012 | 2026-11-19 | Selección | Resolver PS3_GAME o su carpeta padre con game_locate | `port/launcher.cpp` | Código compilado; falta prueba visual | implementado | `2a93c3c` |
| P-013 | 2026-11-19 | Empaquetado | Fijar ejecutable bueno por hash y validarlo | `scripts/make_portable.py; scripts/release-exe.json` | Paquete automático con 0703 | sustituido | `9ccfc05` |
| P-014 | 2026-11-19 | Empaquetado | Hardlink del ejecutable bueno dentro de build | `build/GOWA-cMc.known-good.exe` | Hash y ZIP | sustituido | `035dd22` |
| P-015 | 2026-11-19 | UI cMc | Launcher de 11 páginas, HOME, SISTEMA, MODS, TROFEOS | `port/ui_new.inc; port/launcher.cpp` | Capturas HOME/SISTEMA | verificado | `base` |
| P-016 | 2026-11-19 | Carga | Pantalla de precarga moderna y música original | `port/loading_screen.cpp; port/loading_screen_modern.inc` | Uso en ejecución | verificado | `base` |
| P-017 | 2026-11-19 | Shaders | Precompilación de pixel shaders con DXC | `ps3recomp/libs/video/rsx_d3d12_backend.c; port/precompile.cpp` | 49996 encontrados, 39597 compilados, 0 fallos | verificado | `base` |
| P-018 | 2026-11-19 | Rendimiento | Panel GC y F10 para mostrar/ocultar | `ps3recomp/libs/video/rsx_d3d12_backend.c` | Confirmado por el usuario | verificado | `base` |
| P-019 | 2026-11-19 | Imagen | Vibrance y contraste al final del pase | `ps3recomp/libs/video/rsx_d3d12_backend.c` | Confirmado por el usuario | verificado | `base` |
| P-020 | 2026-11-19 | Mandos | SDL3 para PS4/PS5 además de XInput | `port/input; SDL3.dll` | Confirmado por el usuario | verificado | `base` |
| P-021 | 2026-11-19 | Guardados | Copias de seguridad de partidas | `port/saves.cpp` | Uso en pruebas | implementado | `base` |
| P-022 | 2026-11-19 | Mods | Carga de mods por carpeta y .zip | `port/mods.cpp` | Prueba de mods | verificado | `base` |
| P-023 | 2026-11-19 | Pantalla | Ultrawide con HUD/menús a 16:9 | `ps3recomp/libs/video/rsx_d3d12_backend.c` | Implementado; sin monitor ultrawide | pendiente | `base` |
| P-024 | 2026-11-19 | Publicación | README/LEEME generados con versión y hash | `scripts/README-portable.template.md; scripts/LEEME-portable.template.txt` | Revisión del paquete | sustituido | `035dd22` |
| P-025 | 2026-11-19 | QA | Sesión larga de juego | `v0.1.6` | Confirmado por el usuario: partida larga sin problemas | verificado | `a6cff48` |
| P-026 | 2026-11-20 | QA | Probar la release desde una ruta corta | `GOWA_cMc_OmniPort v0.1.6` | En el Escritorio funciona; desde work/dist se bloquea | verificado | `a4424e7` |
| P-027 | 2026-11-20 | Idiomas | Launcher en 6 idiomas y cambio en caliente al guardar | `port/i18n.cpp; locale/*.lang` | 6 archivos, mismas claves, cambio en caliente | verificado | `b9d353b` |
| P-028 | 2026-11-20 | Selección | BCUS98232 como disco y búsqueda de Update cercano | `port/game_title.h; port/game_find.cpp; port/launcher.cpp` | GOWA.elf generado desde Update con RPCS3 | verificado | `3aef3ca` |
| P-029 | 2026-11-20 | Publicación | Aviso legal obligatorio y validado por el empaquetador | `scripts/AVISO-LEGAL.txt; README; LEEME; make_portable.py` | Texto exacto en los 3 documentos | verificado | `d03a92f` |
| P-030 | 2026-11-20 | Empaquetado | v0.1.6 con ejecutable exacto del build, portable.txt y mods | `scripts/make_portable.py; scripts/release-exe.json` | ZIP 6E5A..., exe A6C3..., sin ELF ni caché | verificado | `98961bb` |
| P-031 | 2026-11-20 | Mods | Convertir skip-intro y empaquetar mods en el portable | `build/mods/skip-intro; scripts/modpack.py` | TPPS6 con 2 entries; kit Python incluido | verificado | `807ec12` |
| P-032 | 2026-11-20 | RecompLauncher | Manifest propio y ficha pública | `recomplauncher.json` | HTTP 200 en la ficha; manifiesto sin BOM | verificado | `b829aab` |
| P-033 | 2026-11-20 | Documentación | README con estructura fija, créditos y enlace RecompLauncher | `README.md; scripts/README-portable.template.md; CREDITOS.md` | Publicado en GitHub main | verificado | `281e96f` |
| P-034 | 2026-11-20 | Publicación | Auditoría final de v0.1.6 para publicar | `work/dist/GOWA_cMc_OmniPort v0.1.6.zip` | SHA-256, legal, portable, mods, sin ELF/caché | verificado | `b829aab` |

---

## 4. Fallos conocidos

| ID | Síntoma | Causa | Corrección | Estado |
|---|---|---|---|---|
| F-001 | Full/proyecto con 36 GB duplicados | build/gamedata era una copia del juego | Se sustituyó por enlace al Update; no volver a copiar datos del juego | corregido |
| F-002 | Cierre tras compilar shaders | vfs apuntaba al Update, que no tiene ARCHIVES | find_disc_near y pin del ejecutable bueno | corregido |
| F-003 | PLAY abría MODS | La UI nueva usa 7 para SISTEMA; el código usaba 6 | s_new_page = 7 | corregido |
| F-004 | PLAY arrancaba sin juego y usaba GOWA.elf como VFS | Solo se comprobaba el ELF, no las rutas | Guard de PLAY con vfs, hdd0 y enlaces | corregido |
| F-005 | El empaquetador automático producía un portable que no funcionaba | Copiaba build/GOWA-cMc.exe con la regresión 5FA6 | Pin 0703 en release-exe.json y hardlink | sustituido |
| F-006 | Se creía que el paquete automático perdía archivos | El 0.2.0-portable funcional tenía caché y enlaces de una ejecución previa | El caché es estado de ejecución, no payload | aclarado |
| F-007 | El ejecutable nuevo no se comportaba como el bueno | Cambios posteriores al 0703 | Se validó el build actual A6C3 y se usa el ejecutable exacto | corregido |
| F-008 | La release se quedaba cargando la primera cinemática | Se ejecutó desde work/dist; la ruta profunda supera el límite práctico de Windows/juego | Extraer a una ruta corta (Escritorio o C:\GOWA); no ejecutar desde work/dist | corregido por procedimiento |
| F-009 | El paquete no mostraba la primera cinemática | Faltaban avformat, avfilter, swscale y avdevice; solo iban avcodec, avutil y swresample | Empaquetar el runtime FFmpeg completo | corregido |
| F-010 | El mod no se aplicaba en el paquete | El paquete no incluía kit\python ni kit\scripts\modpack.py | Incluir el empaquetador portable; probado con TPPS6 de 2 entries | corregido |
| F-011 | El manifiesto de RecompLauncher no era legible | Se guardó con BOM UTF-8 | Reescribir sin BOM y validar el JSON | corregido |

---

## 5. Comandos reproducibles

### Compilar el full

```powershell
Push-Location "work\0.2.0-full"
$env:GOWA_ELF = "$PWD\GOWA.elf"
tools\python\python.exe scripts\gowa.py build --jobs 8
Pop-Location
```

### Generar v0.1.6

```powershell
Push-Location "work\0.2.0-full"
tools\python\python.exe scripts\make_portable.py --version v0.1.6
Pop-Location
```

### Verificar el paquete

```powershell
Get-FileHash "work\dist\GOWA_cMc_OmniPort v0.1.6.zip" -Algorithm SHA256
```

Debe dar:

```text
6E5AE464D7ABAA2F5D311FDE0DA31174FCC0602B022BAE2B1F8EBD4F27299AD0
```

### Verificar el ejecutable del paquete

```text
A6C3C22E9C7433846773B20C56F0EA47D52BA3DE85556BAE72FD4A48BEF43601
```

### Probar sin crear copias

Extraer el ZIP a una ruta corta, ejecutar el flujo hasta el menú y no usar
`work\dist` como carpeta de ejecución.

---

## 6. Invariantes

1. El full se compila desde `work/0.2.0-full`.
2. El paquete publicado no contiene el juego, `GOWA.elf` ni caché de shaders.
3. El paquete incluye `portable.txt`, `mods` funcional y `AVISO-LEGAL.txt`.
4. El ejecutable publicado es el exacto del build vigente (`A6C3C22E…`).
5. `vfs` apunta al disco (`PS3_GAME`), no al Update.
6. `hdd0` apunta al Update.
7. No se borran ni mueven datos del juego.
8. No se declara “funciona” sin ejecutar el flujo hasta el menú.
9. La documentación pública no menciona rutas internas como `work\dist`.
10. El README conserva su estructura; solo se agregan funciones y mejoras.

---

## 7. Pendientes reales

- Probar la instalación completa desde RecompLauncher, no solo la ficha.
- Probar el flujo completo de v0.1.6 desde una extracción limpia: ELF, shaders,
  menú, cinemática, guardado y reapertura.
- Probar ultrawide en monitor real.
- Reemplazar el asset v0.1.6 antiguo en GitHub por este paquete.
- Publicar v0.1.5 no: no cumple las reglas nuevas.

---

## 8. Base de datos

- `bitacora-codigo.csv`: mismas filas, para Excel/LibreOffice.
- `bitacora-codigo.schema.sql`: esquema SQL.
- `bitacora-codigo.sqlite`: base consultable, reconstruida desde el CSV.

Columnas:

```text
id, fecha, modulo, proceso, archivos, verificacion, estado, commit_hash
```
