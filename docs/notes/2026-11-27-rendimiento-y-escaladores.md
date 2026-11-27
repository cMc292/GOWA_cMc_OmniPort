# Rendimiento y escaladores antes de publicar (2026-11-27)

Medido con `GOWA_FPS_LOG=1` (una línea por segundo: FPS, ms, render -> ventana, escalador y si el escalador y el
pase de objetos están activos). Cinco sesiones, mismo tramo de juego (patio con Kratos), **salida 3840x2160**
(las pruebas se hicieron en borderless; el lanzador de benchmark ya fuerza ventana 1920x1080 para la próxima).
Se descartan las muestras por encima de 300 FPS (logos y menús).

| ajuste | render -> salida | muestras | mediana | p10 | p90 | ms (mediana) | notas |
|---|---|---|---|---|---|---|---|
| Bilinear | 1280x720 -> 3840x2160 | 29 | **59,0** | 57,0 | 227 | 16,95 | referencia |
| **FSR 1** | 1280x720 -> 3840x2160 | 34 | **70,5** | 56,0 | 227 | **14,64** | el más rápido |
| FSR 3.1 | 1280x720 -> 3840x2160 | 119 | **47,0** | 43,0 | 56,1 | **21,28** | escalador activo (`fsr3+up`) |

- **FPS desbloqueados**: con `vsync = off` y `frame_cap = unlocked` hay muestras de 227-288 FPS en tramos ligeros;
  no hay tope artificial. En escena pesada a 4K la GPU manda (43-70 FPS).
- **FSR 3.1 cuesta ~4,3 ms más que bilinear** con la escena quieta (21,28 vs 16,95 ms). Su pase de objetos no estaba
  activo en esa muestra (`fsr3+up`, sin `+obj`), así que el coste es del propio FSR (preparación de movimiento +
  escalado + presentación). Falta la medida con `frame_generation_objects = off` (lanzador `bench-fsr3-sin-objetos.cmd`).
- **FSR 1 es el más rápido** y el que mejor reparte (RCAS en la salida; sin SMAA ni pases temporales).

## Calidad (capturas)

- **Bilinear**: limpio, algo blando al triplicar desde 720p.
- **Sharp bilinear**: más nítido, algo de aliasing.
- **FSR 1 / FSR 3.1**: bordes más definidos, pero en paredes planas aparece **ruido/banding** que en bilinear no se
  ve: el escalador y el RCAS amplifican el tramado del juego. Con FSR conviene **Nitidez media** y **Debanding on**.

## Recomendación para la publicación

- **Por defecto: FSR 1** (rápido, nítido, sin artefactos temporales), con **Bilinear** como respaldo y **Sharp
  bilinear** para quien quiera 1:1.
- **FSR 3.1**: opción de calidad (antialiasing temporal), con su coste y su requisito de reinicio.
- **XeSS**: **experimental** (calidad ya buena; quedan el artefacto al cambiar de modo con F11 y la estela en
  movimiento).
- En 4K: `render_scale = native` o `1.5` para calidad; `1` solo si se busca rendimiento y no importa el blando a 3x.
- Con FSR: `Nitidez` media/alta, `CAS` alto, `Debanding` on; **vSync on** si molesta el tearing al ir desbloqueado.

## Herramientas (en build2)

- `bench-bilinear.cmd`, `bench-fsr1.cmd`, `bench-fsr3.cmd`, `bench-fsr3-sin-objetos.cmd`: fijan ventana 1920x1080,
  render 1, sin vsync, FPS desbloqueados y abren el juego con el log por segundo.
- `benchmark-resumen.cmd`: media, mínimo y máximo del último log.
