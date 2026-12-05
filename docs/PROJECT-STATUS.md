# Estado del proyecto — GOWA cMc OmniPort (BCUS98232)

Punto único de referencia. Si algo no está aquí, no es el árbol activo.

## 1. Árbol activo (lo que se edita, compila o ejecuta)

| Ruta | Papel |
|---|---|
| `port/` | Launcher + port (`launcher.cpp` incluye `ui_new.inc`, `main.cpp`, `ingsettings.cpp`, `loading_screen.cpp`, …). |
| `ps3recomp/` | Runtime, HLE, RSX/D3D12, SPU, decoders, etc. |
| `third_party/` | Dependencias enlazadas (zlib, silkscreen, fidelityfx_fsr1, fsr_api, smaa, zstd). |
| `_src/` | SDKs/vendor de apoyo (XeSS, FSR, SDL3, FFmpeg). No se edita. |
| `native/` | Código nativo de hooks SPU (`spu_*.c`); **entra en el build** (`NATIVE_SPU_SOURCES`). |
| `spu/` | Imágenes SPU levantadas (`spu/*/spu_*_recomp.c`); **entra en el build** (`SPU_DIR`). |
| `recompiled/` | Cabeceras/código recompilado del juego; **entra en el build** (`RECOMP_DIR`, `-I…/recompiled`). |
| `locale/` | Fuentes de idioma (`en.lang`, `es.lang`, …) — origen de `build2/locale/`. |
| `build2/` | Build activo (CMake + ninja) y `GOWA-cMc.exe`. **No se edita a mano.** |
| `gamedata/`, `vfs/`, `GOWA.elf` | Datos de juego y arranque. No se tocan. |
| `gowa_cmc_omniport.ini` | Config base en uso. |
| `launch_90fps_estable.bat` | Lanzador con `ST_POOL=1`, `ST_FPC=1`, etc. |
| `CMakeLists.txt` | Target `GowARecomp` → `GOWA-cMc.exe`. |
| `.github/`, `docs/` | Repo y documentación (este archivo es el resumen vigente). |
| `local.json`, `.recomp.json`, `recomplauncher.json` | Config de build/launcher; no forman el exe pero se conservan. |
| `CREDITOS*.md`, `LICENSE`, `README.md`, `CONTRIBUTING.md`, `THIRD_PARTY_NOTICES.md` | Créditos/licencias/README. |

## 2. Build

```
cmake --build build2 --config Release
```

- Target: `GowARecomp` → `build2/GOWA-cMc.exe`.
- `port/launcher.cpp` (que incluye `ui_new.inc`) entra en `CMakeFiles/GowARecomp.dir/port/launcher.cpp.obj` y en el enlace (verificado en `build2/build.ninja` y `build2/GOWA-cMc.map`).
- Para forzar recompilar el launcher: borrar `build2/CMakeFiles/GowARecomp.dir/port/launcher.cpp.obj` y repetir el comando.

## 3. Runtime (lo que necesita el exe para arrancar)

`build2/GOWA-cMc.exe` + `gowa_cmc_omniport.ini` + `gamedata/` + `vfs/` + `GOWA.elf` + `build2/locale/` + DLLs: `libxess.dll`, `amd_fidelityfx_loader_dx12.dll`, `amd_fidelityfx_upscaler_dx12.dll`, `amd_fidelityfx_framegeneration_dx12.dll`, `dxcompiler.dll`, `dxil.dll`, `SDL3.dll`.

## 4. Config base vigente (`build2\gowa_cmc_omniport.ini`)

Perfil **Equilibrado** por defecto, seguro para cualquier PC (no asume GPU de gama alta):

- `[display]`: `mode = borderless`, `window_size = 1920x1080`, `vsync = on`, `frame_cap = off`, `show_fps = overlay`.
- `[graphics]`: `scaling = fsr3` (con *fallback* limpio a FSR1/bilineal si el hardware no lo soporta), `render_scale = 1` (720p interno; FSR 3.1 escala a 1080p), `cas = off`, `sharpening = medium`, `antialiasing = smaa`, `anisotropy = 16`, `deband = on`, `ambient_occlusion = on`, `effects_resolution = game`, `shadow_resolution = 1`, `shadow_filter = game`, `frame_generation = off`.
- `[patches]`: `unlock_fps = off`, `disable_mlaa = on`, `disable_motion_blur = on`, `disable_depth_of_field = off`, `disable_mesh_trimming = off`, `disable_shadows = off`.
- `[mods]`: `order = Skip intro|Xbox button icons`, `off = ` (vacío, sin duplicado).
- Copias: están en `C:\GOWA-Independent\backups\` (`gowa_cmc_omniport.ini.bak-clean`, `.bak-pre-90fps-20261128`). No editar las copias.

### 4.1 Presets del launcher (`port\launcher.cpp`, `k_presets`)

| Preset | Resolución interna | Escalado | Nitidez | Oclusión ambiental | Sombras | Otros |
|---|---|---|---|---|---|---|
| **Fluido** (Smooth) | `render_scale = 1` (720p) | `fsr1` | `high` | `off` | `1` | sin sombras dinámicas, `deband = off` |
| **Equilibrado** (Balanced, por defecto) | `render_scale = 1.5` (1080p) | `fsr3` (FSR 3.1) | `medium` | `on` | `2` | sombras dinámicas, `deband = on` |
| **Ultra** (faithful) | `render_scale = native` (ventana) | `bilinear` | `high` | `high` | `4` | `deband = on`, sin recorte de malla |

Común a los tres: `cas = off`, `antialiasing = smaa`, `anisotropy = 16`, `frame_generation = off`.

Progresión **720p → 1080p → 4K** (base de render): Fluido es el más ligero (720p + FSR 1, sin SSAO); Equilibrado renderiza a 1080p (más trabajo de GPU, menos cuello de botella de CPU que a 720p) y escala con FSR 3.1; Ultra renderiza nativo a la ventana con bilineal y AO completo.

**Sombras (`shadow_resolution`)**: a `1` (tamaño del juego) los texels del *shadow map* quedan visibles como celdas en superficies curvas (muslo/rostro); `2` los elimina con un coste moderado de GPU/VRAM (no toca el trabajo base de CPU), `4` cuesta más. Por eso Fluido mantiene `1`, Equilibrado usa `2` y Ultra usa `4`.

**Primer arranque** (sin `.ini`): `gowa_first_run_defaults()` (`port\launcher.cpp`) detecta núcleos + VRAM + vendor DXGI y escribe el perfil Equilibrado. En una GPU AMD/NVIDIA discreta con ≥8 GB y ≥8 núcleos usa `render_scale = 1.5` (1080p nativo) y `shadow_resolution = 2`; en hardware modesto, `render_scale = 1` y `shadow_resolution = 1`. Nunca sobrescribe un `.ini` ya existente.

## 5. Cambios activos de esta etapa

- `ps3recomp/libs/video/rsx_fsr3.cpp`: escena quieta (`fsr3_still`/`s_still`) → jitter 0 y reset limpio en menús/carga/pausa.
- `ps3recomp/libs/video/rsx_d3d12_backend.c`: `s_xess_reset = 1` en resize/modo; `mv = -1` por defecto en XeSS; revertido el `s_xess_want` en el clamp del backbuffer.
- `port/ui_new.inc` (`new_home_ready`): línea **`Escalado:` / `Upscaling:`** justo debajo de `Gráfica:` / `GPU:` en ESTADO DE LA PARTIDA / GAME STATUS (calcula `graphics.scaling`, `display.window_size`, `graphics.render_scale`).
- `locale/en.lang` + `locale/es.lang`: claves `home.upscaling*`.
- `ps3recomp/runtime/spu/` + `launch_90fps_estable.bat`: `ST_POOL`/`ST_FPC`/`ST_API_SPIN`/`SPURS_PRIO`.
- `.ini`: `cas=off`, `[mods]` sin duplicado, política FPS documentada.
- **Área 1 — hilos SPURS/ST_POOL según núcleos:** `ps3recomp/libs/spurs/cellSpurs.c`: `si->nbase = min(nspus, clamp(nproc/2, 3, 6))` limita los workers SPU del *host* (mínimo 3 por las listas EDGE), manteniendo `si->nspus` (6) como lo ve el guest y el *lane* de audio (`SPURS_LANE`, SPU 5) intactos; log `"N of 6 SPU workers on this CPU"` cuando recorta. `ps3recomp/runtime/spu/spu_stask.inc`: `ST_POOL_MAX` por defecto `clamp(nproc, 4, 64)` (antes 64 fijo); `ST_POOL_MAX=<n>` explícito gana.
- **Área 2 — caché D3D12/PSO + ST_FPC:** `ps3recomp/libs/video/rsx_d3d12_backend.c`: `s_psoc_max` escala por VRAM dedicada detectada (`<2 GB→1024, 2–4 GB→2048, 4–8 GB→4096, ≥8 GB→8192`), con `D3D12_PSO_CACHE_MAX` ganando; `pipeline_wait` registra un aviso claro si se superan los 30 s (shaders se compilan en vivo y puede haber stutter). `spu_stask.inc`: `STF_MAX_BYTES` (caché de fingerprints) escala por RAM (`<8 GB→24 MB, sino 48 MB`).
- **Sombras dinámicas:** `shadow_resolution` admite ahora `0.5` (mitad), `1`, `2` y `4` en `rs_dims()`/launcher/ingsettings. `disable_shadows` alivia carga de **CPU** (PPU/walk thread); `shadow_resolution` y `ambient_occlusion` afectan principalmente a **GPU/VRAM**.
- **Auditoría UI↔motor:** `launcher.cpp` `scaler_line()` (UI clásica) usa ahora `720p×render_scale` y la resolución física del monitor en `borderless`; `frame_cap = 120/144/unlocked` activa automáticamente el parche `unlock_fps` (`opt_set`). `display.fps_limit`/`GOWA_FPS_LIMIT` queda como *override* de diagnóstico (no expuesto en la UI).
- **Área 3 — borderless + iconos:** `mode = borderless` priorizado (primer arranque, `.ini`, docs); `ui_new.inc` muestra la resolución real del monitor en borderless; opción `input.button_icons` (Auto/Xbox/PlayStation) expuesta en Controles; iconos Xbox redibujados a 64×64/64×32 más nítidos.
- **Presets — progresión 720p→1080p→4K:** `k_presets` ahora fija `ambient_occlusion` (`off`/`on`/`high`) y Equilibrado sube a `render_scale = 1.5` (1080p, FSR 3.1). Fluido queda 720p + FSR 1 sin SSAO; Ultra, nativo + bilineal + AO `high`. Descripción de Equilibrado actualizada en `launcher.cpp` y `locale/es.lang`.
- **Locales:** barrido de `tr_any` en `locale/es.lang`: eliminadas 129 claves obsoletas (DLSS, multijugador/relay, PGO, idiomas retirados, mensajes antiguos de shaders); corregida `Retro: pixel font` → `pixel grid`. Sincronizado a `build2/locale/` con `Copy-Item locale\*.lang build2\locale\ -Force`.

## 6. Referencia / externo (no se edita, no se compila)

| Ruta | Qué es |
|---|---|
| `C:\GOWA-Independent\reference\old-builds\build-kit` | Build antiguo del kit (movido aquí). |
| `C:\GOWA-Independent\reference\old-builds\build-train` | Build antiguo de entrenamiento (movido aquí). |
| `C:\GOWA-Independent\reference\kit` | Kit antiguo (`gowa_cmc_omniport_game.dll`); movido aquí. |
| `C:\GOWA-Independent\reference\analysis` | Análisis antiguos (movido aquí). |
| `C:\GOWA-Independent\reference\repo-extras\` | `scripts/`, `site/`, `tests/`, `tools/`, `packaging/` (no entran en `build2`). |
| `C:\GOWA-Independent\reference\investigación\Ascension-R-main` | Clon de referencia Ascension-R. |
| `C:\GOWA-Independent\reference\PORT-LIMPIO` | Copia antigua del port. |
| `C:\GOWA-Independent\reference\fsr-sdk` | Copia suelta del SDK FSR (el build usa `_src/fsr-sdk`). |
| `C:\GOWA-Independent\work` | Referencias/experimentos externos. **No tocar.** |
| `C:\GOWA-Independent\backups` | `build2-c23.7z` y copias del `.ini` (movidos aquí). |
| `C:\GOWA-Independent\cache`, `game` | Externos al build; se dejan como están. |
| `docs/notes/` | Bitácora histórica; no es documentación vigente (usar este archivo). |

## 7. Sincronizar `locale/` con `build2/locale/`

El runtime lee los idiomas de `build2\locale\<lang>.lang` (`i18n_init` → `exe_dir()\locale\`). Los fuentes se editan en `locale\` (raíz del proyecto):

```powershell
Copy-Item locale\*.lang build2\locale\ -Force
```

- `en.lang` es el fallback de todo lo que falte; `es.lang` el español.
- Tras cambiar una clave `home.*` (p. ej. `home.upscaling=Upscaling: %ls · %ux%u -> %ux%u` / `Escalado: %ls · %ux%u -> %ux%u`, y `.off`/`.native`/`.unknown`), copia `locale\*.lang` a `build2\locale\` y reinicia el launcher: **el build no copia la carpeta por sí solo**.
- El `.exe` no se recompila al cambiar un `.lang`; solo el launcher abierto debe reiniciarse.

## 8. Verificar que compila y arranca

1. `cmake --build build2 --config Release` → `ninja: no work to do` o enlace sin errores; `build2/GOWA-cMc.exe` actualizado.
2. Ejecutar `build2/GOWA-cMc.exe`: en ESTADO DE LA PARTIDA / GAME STATUS, bajo `Gráfica:` / `GPU:` debe aparecer la línea `Escalado:` / `Upscaling:` con el escalador configurado (en la pestaña Gráficos: **Escalado** `FSR 3.1`, **Resolución interna** `720p`).
3. PLAY → cargar partida; sin errores en el log (`[settings]`, `[D3D12]`, `[xess]`/`[fsr3]`).
4. Si se cambia el `.ini` o un `.lang`: reiniciar el launcher (el proceso abierto mantiene el binario y textos antiguos en memoria).
