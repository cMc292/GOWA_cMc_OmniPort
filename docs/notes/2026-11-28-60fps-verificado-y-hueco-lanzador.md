# Estado verificado y hueco del lanzador (2026-11-28)

## Rendimiento: 60 FPS en gameplay, verificado en captura

- Build `build2` **sin PGO** (`PORT_PPU_PGO`/`PORT_SPU_PGO` vacíos). El perfil viejo
  (`build2/pgo/gowa.profdata`) se recogió en menús y estorbaba.
- Ajustes: `vsync = on`, `frame_cap = off`, `frame_generation = off`, `render_scale = 1.5`,
  `scaling = fsr3`, `fsr_version = 3.1`, `sharpening = medium`, `cas = off`,
  `ambient_occlusion = on`, `low_latency = off`.
- Medición del juego: **59-61 FPS / 16,7 ms**, PPU 100 %, GPU 53 %, SPU 57 %, RSX 38 %.
- `PERF=1`: `guest` 75-84 %, `render_frame` 16-25 %, `waits for the GPU` 0 ms. El límite es la
  emulación PPU/SPU, no el backend ni la GPU.

## Lo que sigue pendiente en rendimiento

Subir de 60 a 90-120 exige emulación más rápida (`guest` 75-84 %). Los lifters y el runtime
SPU/PPU difieren en muy pocas líneas respecto a `301eb23b`, así que el trabajo es de
despacho/sincronización de hilos, no de portar ficheros.

## Lanzador propio (v0.4.0): lo que ya hay

- **Game Status / Ready Check**: juego, guardados, GPU, mando, parches, pixel shaders.
- **Presets Smooth / Balanced / Ultra**.
- Pestañas: Home, Graphics, Display, Controls, Patches, Cheats, Mods, System, Advanced, Log,
  Trophies.
- Ajustes propios que su launcher no tiene: XeSS (experimental), HDR, ESC con confirmación,
  guardados con copias, panel en vivo F1.

## Hueco real frente a Ascension-R

- **Online / Multiplexor**: `mode`, `name`, `server`, `relay`, `relay_others`, `upnp`, `nodes`.
- **Reflex**, `dlss_preset`, `shader_wait`, `shadow_filter` (ajustes que su ini expone).
- **Optimise for this PC**: build de entrenamiento PGO con su flujo desde el launcher (nuestras
  opciones `PORT_PPU_PGO`/`PORT_SPU_PGO` existen, pero sin UI ni entrenamiento guiado).
- Su `recomplauncher.json` trae `groups`/`actions` (herramientas y verificaciones extra).

## Corrección

Una versión anterior de esta nota decía que faltaban Ready Check y presets: **era falso**,
nuestro launcher v0.4.0 ya los tiene; la conclusión se había sacado de las claves del `.ini`
en vez de la interfaz.
