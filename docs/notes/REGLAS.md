# REGLAS ESTRICTAS DEL PROYECTO — GOWA_cMc_OmniPort

> Registradas a petición expresa del usuario el **2026-12-03 11:20**.
> Son de obligado cumplimiento en toda sesión de trabajo sobre este port.

## 1. No tocar lo que funciona

Trabajar con cuidado. **NO tocar ni romper nada que ya esté funcionando.**

## 2. Escaladores protegidos (no modificar salvo petición explícita)

No tocar ni modificar, en ningún caso, salvo que el usuario lo pida de forma explícita:

- **FSR 1 + FG**
- **FSR 3 + FG**
- **FSR 4 + FG**
- **XeSS + FG**

Dentro de esto quedan, como mínimo:

| Zona | Archivos / funciones |
|---|---|
| Módulo FSR 3.1 / FSR 4.1 y FG | `ps3recomp/libs/video/rsx_fsr3.cpp`, `rsx_fsr3.h` |
| Pases de motion/depth compartidos | `fsr3_targets`, `rsx_fsr3_motion_pass`, `s_motion_units_*` |
| Selección y creación del escalador | `rsx_d3d12_backend.c`: `up_*`, `s_up.*`, `pp_mode`, `s_up_linear`, `render_scale`/`fit`, `upscaler on`, `s_fsr3_refused` |
| Frame generation FSR | `rsx_fsr3_fg_*`, `s_fg_mode`, `fg_frame`, `fg_desc` |
| Swapchain de FSR | `s_swap_wrapped`, `rsx_fsr3_swapchain_*` |

## 3. No tocar el archivo de proyecto salvo petición explícita

No modificar `CMakeLists.txt`, `.vcxproj`, launchers ni nada de la estructura del proyecto
salvo petición directa del usuario.

## 4. Estado verificado como BUENO (referencia)

- **Compilación de referencia:** `03/12/2026 11:01:20` — `exit 0`.
- Verificado en log: `[fsr3] swapchain: 3.1.7`, `frame generation: 3.1.6`,
  `upscaler: 4.1.2`, `upscaler on: 2560x1440 from 1920x1080`.
- Configuración de referencia (`build2\gowa_cmc_omniport.ini`):
  `mode = borderless`, `scaling = fsr3` (o `fsr4`), `render_scale = 1.5`,
  `output_resolution = 2560x1440`, `cas = off`, `frame_generation = on`.
- XeSS / XeSS-FG: **no tocar** (`rsx_xess.cpp`, `rsx_xess_fg.cpp/.h`).
- Overlay nuevo (panel de cristal): **no tocar**.
- Puntos de restauración históricos: solo como archivo, **no usar para “arreglar”**.

## 5. Cómo trabajar a partir de ahora

1. Ante un problema: **diagnosticar primero** (leer log/código), sin cambiar nada.
2. Presentar el **diff exacto** y esperar el visto bueno antes de compilar.
3. Cambios mínimos, en una sola zona, sin tocar nada de la lista protegida.
4. Verificar siempre en **log** y, cuando aplique, en pantalla.
5. Si un cambio rompe algo que funcionaba: **revertir ese cambio concreto**, nunca
   restaurar el proyecto entero desde un backup.
