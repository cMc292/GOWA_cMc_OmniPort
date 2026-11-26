# XeSS en el port: primer intento (2026-11-26)

XeSS (Intel) se puede usar en GPU no Intel por su camino **DP4a**, y sería el tercer escalador del port (ya
están FSR 1, FSR 3.1 y el bilinear). Este es el estado del primer intento.

## Lo que quedó hecho

- **SDK 3.0.2** descargado en `_src/xess` (76 MB de ZIP, `libxess.dll` de 78 MB) con `inc/xess`, `lib` y
  las muestras de Intel.
- **Envoltorio** `ps3recomp/libs/video/rsx_xess.cpp/.h`: carga `libxess.dll` **en tiempo de ejecución**
  desde la carpeta del exe (sin él, el port sigue y lo dice), crea el contexto D3D12, elige la calidad por
  la relación de escalado y expone `rsx_xess_frame` con color/velocidad/profundidad/salida.
- **Vectores de movimiento**: el pase propio del port (`rsx_fsr3.cpp`) ya calcula la velocidad de cámara y
  objetos en **UV**; se añadió una escala por constantes (`rsx_fsr3_set_motion_units`) para escribirla en
  **píxeles**, que es lo que XeSS toma.
- **Accesores** `rsx_fsr3_get_textures` (velocidad `R16G16_FLOAT`, profundidad `R32_FLOAT`) y el camino
  `xess_run` en el backend, gemelo del de FSR 3 (prepara los vectores, ejecuta XeSS sobre la copia sin
  HUD, gradúa y presenta).
- Selector **XeSS** en el lanzador y en el panel.

## Qué falló

Con `scaling = xess` (y ventana 1440p, render 720p) el port **arrancaba y luego se caía** al entrar en el
pase de XeSS: la pila muestra `ucrtbase` y el exe, típico de una llamada nativa con un recurso o un
parámetro que la librería no admite (no un error de compilación).

Además, se destapó un fallo de la **baja latencia** de la entrega anterior: el swap chain se crea con el
flag `FRAME_LATENCY_WAITABLE_OBJECT`, y `hdr_start` hacía `ResizeBuffers` **sin** ese flag → `E_INVALIDARG`
(0x80070057) y HDR no se activaba al arrancar. Corregido: todos los resize llevan ahora el flag.

## Estado entregado

- El camino de XeSS queda **desactivado** (`s_xess_want = 0`, con aviso en el log si se elige) y el selector
  retirado de las listas del lanzador y del panel, para que **el port siga estable**: verificado arrancando
  con bilinear, HDR encendido y la sesión viva.
- El envoltorio y el SDK se quedan en el árbol para el siguiente intento.

## Siguiente intento, con método

1. **Validar libxess en esta máquina** con la muestra de Intel (`bin/basic_sample_super_resolution_dx12.exe`)
   y un color/depth/motion de prueba: si la librería falla ahí, el problema es del entorno (versión de
   Windows, driver, tier de heaps) y no del port.
2. Integrar con **heap externo** (opcional en `xess_d3d12_init_params_t`) y estados de recurso explícitos:
   color y velocidad en `NON_PIXEL_SHADER_RESOURCE`, salida en `UNORDERED_ACCESS`, y `pDepthTexture` como
   `R32_FLOAT` en el rango que XeSS espera (0 = cerca).
3. Probar primero con una escena quieta (menú), luego gameplay con HUD, y por último HDR.
4. Solo entonces volver a exponer el ajuste en lanzador y panel.
