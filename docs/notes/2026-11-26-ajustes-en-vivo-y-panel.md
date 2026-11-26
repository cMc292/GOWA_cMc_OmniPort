# Ajustes gráficos en vivo y panel dentro del juego (2026-11-26)

El panel que abre **F1** (o mantener **SELECT** en el mando) ya no es solo un formulario: casi todo lo que
muestra se aplica **sin salir del juego**. Esto es lo que se hizo, cómo se comprobó y lo que queda.

## El panel

- Ventana propia sobre el juego, con el estilo del lanzador: banda roja, «AJUSTES» en dorado, grupos
  (Pantalla, Escalado, Fotogramas, Imagen), filas con valor y distintivo **EN VIVO** / **AL REINICIAR**.
- Se abre y cierra con F1 (lectura del estado físico de la tecla, una sola vez por pulsación) y con SELECT
  mantenido 500 ms; el mando navega (D-pad, A, L1/R1, B) y **mientras está abierto el juego lee el mando en
  reposo** (hook en `cellPad`), para que las pulsaciones no lleguen al juego.
- Fondo: se captura la imagen del juego, se difumina y se pinta el panel sobre ella, solo dentro del panel.
- Doble buffer y fuentes/pinceles en caché: navegar no parpadea.
- F11 dentro del panel llama al cambio de pantalla completa del juego y cierra el panel; Alt+F4 cierra el
  juego (el panel tiene el foco y la tecla no le llega sola). Si la ventana del juego desaparece, el panel se
  cierra.

## Los ajustes que pasan a EN VIVO

| fase | ajuste | cómo |
|---|---|---|
| 1 | Oclusión ambiental | el backend relee el ajuste cada fotograma; su objetivo se hace o se tira solo |
| 2 | Resolución de sombras | se tiran **solo** los objetivos de sombra hechos con el factor viejo y se rehacen |
| 3 | Nitidez FSR, debanding, CAS | EASU/RCAS se crean siempre; el último pase toma sus constantes cada fotograma |
| 4 | Filtro anisotrópico | el nivel se lee al crear cada sampler; al cambiar, la caché de samplers se rehace |
| 5 | Filtro de sombras, contraste, vibrance | el shader que muestrea la sombra y el grade van compilados: se vacía la caché de programas del juego y se rehacen los del pase de presentación |
| — | Contador de FPS | se lee cada fotograma (antes: una vez al arrancar) |
| — | HDR | el swap chain se rehace al otro formato con sus buffers, vistas y espacio de color |
| — | Resolución interna | se tiran y rehacen los objetivos hechos a ese tamaño (pantalla y fracciones del post) |
| — | Escalado bilinear / sharp / FSR 1 | se rehacen los shaders del pase de presentación |

`live_settings()`, al principio de `render_frame()`, es el punto único que relee todo esto.

## Verificaciones (medidas, no impresiones)

- **Contraste**: antes del arreglo, dos capturas con contraste 0,15 y 0,65 daban **diferencia 0,00**; tras el
  arreglo (rehacer también el pase bilinear, que es el que aplica el grade a 1:1) la media y la desviación
  cambian (69,6/73,5 → 68,7/72,2).
- **Oclusión ambiental** on vs high: brillo medio 38,85 → 38,91 (sutil por diseño).
- **Resolución interna** 2x → 3x: `[D3D12] internal resolution: 3840x2160 (3x 1280x720)` y 17 objetivos
  rehechos; la imagen sigue (33,5 → 32,9 de brillo).
- **HDR** on/off: `HDR: on, HDR10, peak 417 nits (live)` y `HDR: off (live)`.
- **Contador de FPS**: con `show_fps = overlay` el panel neón aparece; cambiarlo desde el panel lo enciende
  y apaga al momento.
- **Temblor de menús**: era el jitter subpíxel de FSR a resolución nativa (1:1). Medido: 1,82% de píxeles
  cambiados entre fotogramas → 0,03% tras no crear el escalador cuando render y pantalla coinciden.

## El cuelgue del 2026-11-26 08:00

Con **escalado FSR 3** y resolución reducida, cambiar HDR llamaba a `ResizeBuffers` sobre una cadena que
FSR 3 está usando: `0x887A0005` = `DXGI_ERROR_DEVICE_REMOVED`, repetido cada fotograma. Ahora, con FSR 3 en
uso, HDR y resolución interna **se plantan** (una línea de log, el ajuste vuelve a su valor y el panel lo
marca **AL REINICIAR**); el juego no se cuelga. Comprobado con `scaling=fsr3` + `render_scale=1.5`: los dos
cambios se rechazan limpiamente y la partida sigue.

## Lo que queda

- **FSR 3 / frame generation en vivo**: su cadena de swap es de AMD; cambiarla en caliente es un trabajo
  aparte y arriesgado.
- **SELECT del mando**: implementado y con la cadena verificada por log; falta la prueba con el mando físico
  del usuario.
- **Anisotropía y filtro de sombras**: al cambiarlos hay un tirón corto (rehacer samplers / recompilar los
  programas). Es esperado.

## Commits

```
f394590  fase 1: oclusión ambiental
c92f7ef  fase 2: resolución de sombras
ec136c6  fase 3: nitidez FSR, debanding, CAS
a273aa2  fase 4: filtro anisotrópico
0c0aec7  fase 5: filtro de sombras, contraste, vibrance
01f9401  el grade se aplica a 1:1 (pase bilinear rehecho)
5d4d4f3  HDR en vivo
f66e5db  resolución interna y escalado en vivo
85e5cc3  distintivos EN VIVO / AL REINICIAR / SIN EFECTO / UI TEMBLA
47b1dd1  guarda de FSR 3 (cuelgue de HDR/resolución)
18f87ea  aviso en el panel al elegir FSR 3
```
