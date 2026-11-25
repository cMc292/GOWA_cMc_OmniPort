# 2026-11-25 — El port se ejecuta con FSR 3.1 y cinemáticas

## Qué se verificó

- **El juego se ejecuta**: BCUS98232 (disco 01.00 + update 01.12), ventana `GOWA_cMc_OmniPort`,
  Direct3D 12 a 1280x720 escalado a 1920x1080.
- **Cinemáticas**: se reproducen en la ventana (confirmado por el usuario en pantalla).
- **FSR 3.1 activo** con el SDK de AMD instalado:

  ```
  [settings] graphics.scaling = fsr3
  [fsr3] upscaler: 4.1.2
  [fsr3] camera: near 0.250 far 625.0 fov 36.2 at (-0.0 -0.0 12.5)
  [D3D12] presentation pass: 1280x720 -> 1920x1080, FSR 1, SMAA 1x
  ```

  El «FSR 1» de la última línea es correcto: FSR 3.1 solo actúa en frames con escena; el resto usa FSR 1.
- **Sesión estable** de 3-4 minutos con 500.000+ `draw_arrays` y sin errores.

## Qué se cambió en esta fecha

| cambio | dónde |
|---|---|
| Independencia de Ascension-R: identidad, updates a `cMc292/GOWA_cMc_OmniPort`, `ps3recomp` vendorizado | commits `3cf9aa2`, `bccdc7f`, `621b14a`, `40cd125` |
| El DLL del juego pasa a `gowa_cmc_omniport_game.*` (exports, CMake, kit) | `bccdc7f` |
| Ajustes: se tolera **BOM UTF-8** y se **rebasa `[paths]`** a la carpeta actual (y se guarda) | `97c76b5`, `685a604` |
| `gowa.py` escribe `gowa_cmc_omniport.ini` y migra de los nombres anteriores | `a1913aa` |
| SDK FSR instalado en `C:\GOWA-Independent\fsr-sdk\FidelityFX-SDK-2.4.0` y DLLs junto al `.exe` | build |

## Dos avisos para el futuro

1. **Compilar siempre con `python scripts/gowa.py build`** (o pasar `-DPORT_SPU_INPUTS=GOWA.elf`).
   Un `cmake` a pelo no genera `generated_spu/spu_workloads.c`, el juego descarta el SPU y se queda
   esperando para siempre.
2. **`vfs` de la raíz del proyecto está incompleta** (sin `PS3_GAME/USRDIR/ARCHIVES`): usar
   `build2\vfs`. Si se apunta a la de la raíz, el juego sale con código 3.

## Pendiente

- Medir rendimiento (`gowa.py bench`) antes/después de FSR.
- Probar `graphics.frame_generation = on` (el código avisa de un bloqueo histórico del swap chain).
- Probar guardado (`cellSaveData`) y carga de partida.
- Empaquetar una release (`gowa.py package`).
