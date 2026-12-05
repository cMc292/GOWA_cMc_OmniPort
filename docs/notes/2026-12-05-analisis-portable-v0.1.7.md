# Análisis del portable v0.1.7 — sesión de 31 minutos

> Origen: `build2/logs/sessions/session-20261205-134644.log` (5.889 líneas) y su `.pad`
> (46.901 líneas). El portable se ejecutó desde una unidad **E:** con el juego en
> `PS3_GAME`/Update instalado en RPCS3 y el ELF descifrado. **No se modificó nada** durante el
> análisis; esto es solo lectura.
>
> Uso: cada hallazgo se corresponde con un punto del backlog **P-01…P-10** de
> [`KB-v0.1.8.md`](KB-v0.1.8.md) §9.

---

## 1. Contexto de la sesión

| Ajuste | Valor |
|---|---|
| Resolución interna | **1920×1080** (render_scale 1,5 sobre 1280×720) |
| Salida del escalador | **2560×1440** (`output_resolution` fijo) |
| Ventana | *borderless* **3840×2160** → el present **estira** 1440p a 4K |
| Escalado | **FSR 1**, nitidez media, CAS alto, deband on, AO on, aniso 16 |
| Sombras | 2× ; efectos a resolución interna |
| VSync | on ; límite de FPS **sin límite** |
| GPU / CPU | RX 6900 XT (16.337 MB) / i9-13900K, 32 hilos |
| Audio | `Speakers (Realtek(R) Audio)`, **2 canales**, 48 kHz; el juego pide **6 canales** |
| Build | `port v0.1.6-129-gfd3bbd9c-dirty` (el exe de v0.1.7 salió de un árbol sucio) |

---

## 2. Métricas globales (del `.pad`)

| Métrica | Valor |
|---|---|
| Duración | **1.851 s (30,9 min)** |
| Fotogramas presentados | **109.989** |
| Media | **59,4 fps** (vsync 60) |
| Peor minuto | 54,9 fps (minuto 27); el resto ≥ 57 |
| Intervalos **sin presentar** ≥ 80 ms | **0** |

**No hay caídas de FPS ni cuelgues de presentación.** El hueco de 53 s del `.pad` (t≈1067 s →
t≈1121 s) es un **hueco de grabación**: en ese tramo los flips avanzaron 3.159 (≈59,2 fps).

> Conclusión: lo percibido como «lento» no es el framerate, sino **trabajo a plazos** (texturas) y
> **artefactos** (abajo).

---

## 3. Hallazgos, por orden de impacto

### P-03 · Carga de texturas lenta y *pop-in* (el «lento» de verdad)

- **25 cargas** de texturas en la sesión, de **4,0 a 15,7 s** (≈**152 s**, el 8 % del tiempo),
  disparando una pasada del gestor que **mueve de 55 MB a 1,4 GB** de VRAM.
- El *pool* de texturas emulado está **lleno**: `textures 114,1 MB of their 114,2 MB`,
  `room left 0,2 MB` (en `PHI850`), con **6–63 MB en huecos** y hasta **43 trims** por carga.
- Ejemplos del log:
  - `PHI850.WAD`: 6,0 s · **1.393,8 MB movidos** · 62,7 MB de huecos.
  - `PHI850AI.WAD` +14: **13,2 s** · **1.392,1 MB** · 49,1 MB.
  - `PHIBAS.WAD` +21: **15,7 s** · 510,3 MB · 30,4 MB.
- **Causa probable**: el tamaño/evicción del pool (memoria RSX emulada) fuerza compactaciones
  continuas; no es el disco.

### P-01 · `[copy-tex]` — 60–70 por segundo

- Primer evento (línea 2357):
  `a copy to 0xC0EE73D0 (1133708 bytes) writes over a texture of a record not read yet
  (0xC0E10000 1280x720 format 0xE5, record 694, **697 waiting**): its records read first`
- El puerto fuerza «read records first» (ejecuta por delante los dibujos pendientes) **cada
  fotograma**, con ~700 registros esperando: rompe el *batching* y puede mostrar el contenido del
  fotograma anterior en esa textura → **parpadeo**.
- Es el candidato nº 1 para los parpadeos.

### P-02 · `[rt-feedback] op 983` — 60 por segundo

- `[rt-feedback] op 983 unit 3 reads its own target 0x1D90000`, con un pico inicial de
  **32.636 / 39.620 / 48.766 / 49.914** por segundo y luego estable en **60/s**.
- Un dibujo muestrea el render target en el que está dibujando; el puerto copia el RT (1,1 MB,
  1280×720) para que lea el contenido previo (`fb_copy`). El efecto lee **una copia** → parpadeo o
  estela.
- Candidato nº 2 (y posiblemente el mismo efecto que P-01: el RT de 1280×720 format 0xE5).

### P-05 · Cadena de escalado en tres pasos

- `[D3D12] scaler output: 2560x1440 into a 3840x2160 window (stretched at present)`
- `1280×720 → 1920×1080 (render_scale 1,5) → FSR 1 → 2560×1440 → stretch → 3840×2160`.
- No es un error de código: es `output_resolution=2560x1440` con ventana *borderless* 4K. Explica
  parte de la falta de nitidez/estabilidad.

### P-04 · Audio

- El puerto abre **2 canales** y el juego configura **6** (`AudioOutConfigure(..., 6 channels, ...)`)
  y abre un puerto de 8 → **downmix**.
- Búfer de **2.880 frames = 60 ms**, cola ~30 ms, bloque cada 5,33 ms, `steady_audio = on`.
- **No hay ningún error de audio en el log** (ni xrun ni underrun): la telemetría no cubre el audio.
- Lo que sí hay: **24 bloques SPU ejecutados por intérprete** (`logs/missed_code.txt`), con hasta
  **28,9 M llamadas** (dos filas con `ea=00000000 size=0`, sospechosas) y **1,7–1,9 M** en funciones
  reales; más **80 líneas `[mfc-list]` con 32 STALL** y 7 `[spu-int] TAKEN`.
- **Hipótesis**: mezclador en la SPU ejecutado por intérprete + inanición durante las ventanas de
  carga/descompactación de 4–16 s → cortes, agravados por el downmix y `steady_audio`.

### P-06 · Repack de la caché de shaders

- `shader cache packed (the journal has grown): 10809 programs, 4885 pipelines, 131,9 MB in 18,0 MB,
  **22,4 s**` — en hilo aparte (los FPS no cayeron), pero es un pico de CPU de 22 s.

### P-07 · Anillo de vértices

- `[vtx-kept]`: **27 reinicios** del anillo residente (224 MB de vértices + ~100 MB de índices),
  32.768 *fills*, 61,4 M dibujos servidos; **906 lotes** a conversión por CPU (`index buffer full`).
- Los reinicios no bloquean («nothing waits»), pero fuerzan resubidas.

### P-08 · Proyección sustituida

- `[VPFB] fallback proj on draw slot … (c00≈-0,196)` en **6 dibujos**: el puerto sustituye la matriz
  de proyección. Confirmar que no deforma.

### P-09 · Guardado

- `[cellSaveData] stat callback returned error -4` ×3, 403 líneas de save data (autoguardado de perfil).

### P-10 · Arranque del launcher

- **9** `[i18n] selected=…` seguidos (en→es→pt-BR→fr→de→it→auto×3). Puede ser cambio de idioma
  manual; si no, hay algo que recorre todos los idiomas al arrancar.

### Menores

- `[fs] open FAIL` ×180: sondas de `.PATCH` que no existen (normal, se silencian).
- `[missed] recording … 25 rows so far` al inicio: el fichero acumula sesiones anteriores.
- La sesión terminó bien: ESC → «Sí, cerrar» → `[rsx] window closed, exiting`.

---

## 4. Lo que el log no puede responder

1. **Audio**: no hay telemetría de xruns/underruns; todo es inferencia.
2. **Correlación fina**: las líneas no llevan marca de tiempo (salvo `[WAIT]`), así que no se puede
   alinear un parpadeo concreto del vídeo con su línea del log.

---

## 5. Qué haría primero en v0.1.8 (experimentos, sin cambiar aún)

1. Reproducir un mismo tramo con `output_resolution` alineado con la ventana (3840×2160 o `auto`)
   para separar la pérdida de nitidez del resto (P-05).
2. Medir el coste del SPU interpretado con `SPU_INTERP_STATS` y verificar si los 28,9 M de llamadas
   son reales (P-04).
3. Instrumentar `[copy-tex]` para saber **qué** textura/registro y si el parpadeo coincide con sus
   eventos (P-01), y aislar el `op 983` con `RT_FEEDBACK` (P-02).
4. Reproducir `PHI850AI` y cronometrar si el fallo de audio cae en su ventana de 13 s (P-03/P-04).
5. Añadir contadores de xrun al audio (cambio de código, cuando se autorice).
