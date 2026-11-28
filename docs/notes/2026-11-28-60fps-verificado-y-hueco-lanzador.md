# Estado verificado y hueco del lanzador (2026-11-28)

## Rendimiento: 60 FPS en gameplay, verificado en captura

- Build `build2` **sin PGO** (`PORT_PPU_PGO`/`PORT_SPU_PGO` vacíos). El perfil viejo
  (`build2/pgo/gowa.profdata`) se recogió en menús y no ayudaba; con él el juego se quedaba por debajo.
- Ajustes: `vsync = on`, `frame_cap = off`, `frame_generation = off`, `render_scale = 1.5`,
  `scaling = fsr3`, `fsr_version = 3.1`, `sharpening = medium`, `cas = off`,
  `ambient_occlusion = on`, `low_latency = off`.
- Medición del propio juego: **59-61 FPS / 16,7 ms**, PPU 100 %, GPU 53 %, SPU 57 %, RSX 38 %.
- `PERF=1`: `guest` 75-84 %, `render_frame` 16-25 %, `waits for the GPU` 0 ms. El límite es la
  emulación PPU/SPU, no el backend ni la GPU.

## Lo que sigue pendiente en rendimiento

Subir de 60 a 90-120 sólo con emulación más rápida: bajar `guest` del 75-84 % hacia la mitad.
Los lifters y el runtime SPU/PPU difieren en muy pocas líneas respecto a `301eb23b`
(`libs/video` 8 ficheros, `runtime/spu` 15 con diffs pequeños, `runtime/ppu` 2), así que el
trabajo es de despacho/sincronización de hilos, no de portar ficheros.

## Hueco del lanzador frente a Ascension-R

Su `recomplauncher.json`/`ascension-r.ini` tienen secciones y ajustes que nuestro port no
ofrece; lo visible en su launcher y en su ini:

- **Ready Check**: comprobación de juego, guardados, GPU, parches, mando, pixel shaders y escalado.
- **Presets**: Smooth / Balanced / Ultra (mezclas de parches y gráficos).
- **Online/Multiplexor**: `mode = off`, `name`, `server`, `relay`, `upnp`, `relay_others`, `nodes`.
- **Gráficos**: `reflex`, `dlss_preset`, `shader_wait`, `shadow_filter`, presets de DLSS.
- **Launcher**: `style`, `effects`, `optimise` (Optimise for this PC, con build de entrenamiento PGO).
- `groups`/`actions` del launcher (botones de herramientas, verificación).

Nuestro port tiene: panel en vivo (F1), ESC con confirmación, HDR, guardados con copias,
XeSS (experimental) y precompilación de shaders; faltan las secciones anteriores.
