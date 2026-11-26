# Mejoras portadas de Ascension-R 0.4.1 (2026-11-25)

Informe de la sesión: qué se trajo de Ascension-R 0.4.1 (`rigaz29/Ascension-R`, rama `main`
y su submódulo `ps3recomp` rama `gowa`), cómo se verificó y cómo se usa. El port siguió
siendo independiente: todo vive en este árbol (sin depender de la carpeta de otro proyecto).

Base del árbol: Ascension-R 0.2.0 (`port/version.h`), con `ps3recomp` vendorizado.

## 1. Mejoras portadas

### Gráficos

| ajuste | valores | qué hace | commit |
|---|---|---|---|
| `graphics.contrast` | off…max | curva en S que pasa por 0.3: conserva el brillo y no aplasta las sombras (antes oscurecía un tercio el cuadro) | `d62556f` |
| `graphics.fov` | 0.8 – 1.4 | campo de visión de la cámara de juego (0.8–0.9 acerca, 1.1–1.4 amplía); se aplica al pasar de cinemática a juego | `d62556f` |
| `graphics.deband` | off / on | suaviza las bandas de los degradados oscuros (niebla, cielos), con un grano fino | `d62556f` |
| `graphics.cas` | off…max | contraste adaptativo (método de AMD FidelityFX CAS) tras el escalado, donde el escalado no afiló | `d62556f` |
| `graphics.ambient_occlusion` | off / on / high | oclusión ambiental desde la profundidad de la escena: dos pasadas (R8 a media resolución con 8 muestras, o tamaño completo con 16) y desenfoque con peso por profundidad | `9b88a75` |
| `graphics.shadow_resolution` | 1 / 2 / 4 | mapas de sombra dibujados N× más grandes (con `rs_dims`), a cualquier resolución interna | `50b8219` |
| `graphics.effects_resolution` | game / internal | bloom, desenfoque y profundidad de campo a la resolución interna en vez de la del juego | `50b8219` |
| `display.hdr` | off / on | salida HDR10: swap chain R10G10B10A2 en espacio PQ/BT.2020, buffers SDR intermedios y `hdr_encode` antes del present | `c621b72` |
| `display.hdr_peak` | auto / 400…2000 | pico de los altos (fuego, cielo, rayos); auto = lo que informa el monitor | `c621b72` |
| `display.hdr_paper_white` | 100…300 | blancos del resto del cuadro y del HUD | `c621b72` |

### Sombras

| ajuste | valores | qué hace | commit |
|---|---|---|---|
| `graphics.shadow_filter` | game / smooth | el 2×2 bilineal del juego, o una tienda 3×3 (9 comparaciones) que suaviza el borde donde un texel de sombra cubre varios píxeles | `2b2c4dd`, `1ab5dca` |
| (sin ajuste) | — | **esquina del mapa de sombra**: cada lectura se recorta a la región de su luz o devuelve el borde del sampler RSX; antes leía el mapa de otra luz y el suelo bajo Megaera salía negro en cuadrados y triángulos | `1ab5dca` |
| `RSX_SHADOW_LOG=1` | entorno | diagnóstico: formato, filtro, función y tamaño de cada unidad de sombra | `db295fa` |
| `RSX_SHADOW_REGION=0` | entorno | vuelve al comportamiento anterior (leer más allá de la esquina), para comparar | `1ab5dca` |

### Rendimiento

| ajuste | valores | qué hace | commit |
|---|---|---|---|
| `display.frame_cap` | off / 20 / 30 / **120 / 144 / unlocked** | el parche del título `unlock_fps` deja que el mundo avance por el tiempo real de cada frame; 120, 144 y Unlocked activan el reloj (VSync sigue limitando al monitor) | `679db65`, `b01da51` |
| `patches.unlock_fps` | on / off | el parche en sí (6 ediciones PPU), aplicado en el arranque | `b01da51` |
| (sin ajuste) | — | **guardia del pool de VRAM** de 0.4.1: ventanas de carga por los `.WAD` de cada nivel, presupuesto de texturas con 16 MB de reserva, contadores del gestor y **retención del FPS a 60 durante las cargas** (lo que evitaba los cuelgues con Unlock FPS) | `b01da51` |
| `GOWA_VRAM_STATS=<s>`, `GOWA_VRAM_MANAGER_LOG=1` | entorno | estadísticas del pool y del gestor cada N segundos | `b01da51` |

Para que el parche entrara en el código hubo que **re-analizar y re-liftar**
(`gowa.py analyze` → `gowa.py lift` → `gowa.py build`), que regenera `recompiled/` con el
guard `g_gowa_patch_unlock_fps` y los hooks nuevos de VRAM.

### Mods

| cosa | qué hace | commit |
|---|---|---|
| `textures\aliases.txt` | una imagen para muchas texturas: por línea, `id` + id de otra imagen o ruta de un `.png` del mod; el primer mod gana; las rutas fuera de la carpeta se rechazan | `2405a3e` |

### Lanzador

| cosa | qué hace | commit |
|---|---|---|
| Español completo | todo el texto dibujado pasa por el idioma elegido (`tr_any` en `text()`/`text_w()`); `locale\es.lang` fusionado con las cadenas de 0.4.1; `gowa.py build` copia `locale\*.lang` junto al exe | `1af75b1` |
| Presets unificados | los botones **Fluido / Equilibrado / Ultra** aplican los presets del lote A (render scale, FSR, SMAA, anisotropía, sombras, deband, CAS) | `9f04a35` |
| `launcher.style` | Clean / Retro (retro = retícula de píxeles, scanlines y biseles; sincroniza con Retro effects) | `9f04a35` |

## 2. Arreglos por el camino

| problema | arreglo | commit |
|---|---|---|
| `gowa.py build` reescribía `paths.vfs` a `ROOT/vfs` (copia de disco sin `ARCHIVES`) y el juego salía con código 3 | `gowa.py` conserva `elf`/`vfs`/`hdd0` existentes | `17c4841` |
| Borrar `GOWA.elf` ya no lo recreaba: una copia en la carpeta del juego hacía que el lanzador creyera el juego listo | se quitó esa copia; `doctor` comprueba el ELF del port; el lanzador vuelve a descifrar a `build2\GOWA.elf` | `fdc41ef` |
| `doctor` marcaba `[!!]` cmake/ninja y `gowa.py build` solo funcionaba desde un shell de vcvars | cmake/ninja se buscan en el Build Tools y `run()` resuelve la herramienta por el PATH del entorno | `68d7015` |
| No se copiaba `vcruntime140_1.dll` (este `vcvars` no define `VCToolsRedistDir`) | búsqueda alternativa en las rutas del redistribuidor | `920d887` |
| Dependencias fuera del proyecto (`C:\deepseek harness\…`) | `local.json` apunta a `_src\ffmpeg`, `_src\sdl3`, `_src\dxc`, `_src\fsr-sdk`; `game_dir` a la copia instalada | — (`local.json`, por máquina) |

## 3. Verificación (logs reales)

```
[D3D12] display: HDR on in Windows, 417 nits at most as it reports
[D3D12] HDR: on, HDR10, peak 417 nits, paper white 200 nits
[D3D12] ambient occlusion: on, 640x360
[D3D12] shadow maps: 2x their size
[D3D12] shadow map 0x01550000 1376x1080 drawn at 2752x2160
[D3D12] colour grade: vibrance 0.00, contrast 0.30
[D3D12] last pass: deband on, CAS medium
[patches] Unlock FPS (experimental): on (6 PPU and 0 SPU instruction edits, 8 data bytes)
[gowa] unlock fps: a flip no sooner than 8.33 ms after the last (120 fps)
[vram] load of HECABAS.WAD and 14 more, 12.2 s, 721 frames: … 69.4 MB in 920 blocks, 11.3 MB of holes …
[settings] graphics.shadow_filter = smooth (file)
```

Capturas en `work/`: `shot-loteA.png`, `shot-ao.png`, `shot-hdr.png`, `shot-shadow-region.png`,
`shot-shadow-smooth2.png`, `shot-res.png`, `shot-unlock2.png`, `shot-launcher-es3.png`,
`shot-launcher-final.png`.

## 4. Cómo se usa

Pestañas del lanzador:

- **Gráficos**: Presets (Fluido / Equilibrado / Ultra), Ambient occlusion, Shadow resolution,
  Effects resolution, Shadow filter, Debanding, CAS sharpening, Field of view, Anisotropic
  filtering, escalado y anti-aliasing.
- **Pantalla**: HDR + brillo máximo + papel, Frame rate cap (incluye 120/144/Unlocked),
  Window style (Clean/Retro), ancho de pantalla, modo de ventana.
- **Sistema**: Launcher language (Español).

Todo se guarda en `build2\gowa_cmc_omniport.ini`, y el juego lo lee al arrancar; HDR,
resolución de sombras/efectos y FOV se aplican **al siguiente inicio**.

## 5. Pendiente y por qué

| mejora | por qué no |
|---|---|
| DLSS / DLSS FG / Reflex | DLSS y FG solo tienen sentido en RTX (este equipo es AMD); Reflex sí serviría, pero exige integrar NVIDIA Streamline (DLLs firmadas, otra dependencia externa) |
| Multijugador online | subsistema completo (nodo DHT de BitTorrent, Python, web, privacidad); otro proyecto por tamaño y mantenimiento |
| Proporciones + hero skeleton job | necesitan hooks nativos en los jobs SPU (`spu_native_hooks.json`), otro lift con captura de módulos, y un mod de prueba con `proportions\` |
