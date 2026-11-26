# XeSS en el port (2026-11-26): funcionando

## Resultado

`graphics.scaling = xess` escala la escena con **Intel XeSS** (camino DP4a, funciona en GPU no Intel) y se
presenta por el mismo pase que FSR 3. Verificado en la RX 6900 XT: 1280x720 -> 2560x1440, **63 FPS** en
gameplay, imagen nítida, sin caídas ni pérdida del dispositivo.

## Las dos piezas que lo resolvieron

1. **Los vectores de movimiento son propios**, no los de FSR:
   - `rsx_fsr3_motion_pass(...)` calcula la reproyección (cámara de este frame y del anterior, con corte al
     cambiar de escena) y ejecuta el compute de profundidad + velocidad.
   - `rsx_fsr3_motion_targets(...)` crea esos objetivos y el pase sin el contexto de FSR.
   - La velocidad se escribe en **píxeles** (`rsx_fsr3_set_motion_units`), que es lo que XeSS toma.
2. **`hud_out` con `ALLOW_UNORDERED_ACCESS` y sus SRV cuando hay XeSS** (antes sólo con FSR 3): sin el
   flag, XeSS escribía como UAV en una textura que no lo permitía y Windows **perdía el dispositivo**
   (`0x887A0005 DXGI_ERROR_DEVICE_REMOVED`). Ese era el "sólo se oye audio": el juego seguía, la imagen no.
   Ese bloque de `fg_targets` ahora crea flag UAV, UAV de gradación y SRV de `PP_SLOT_UP` con
   `s_up.want || s_xess_want`.

## Herramientas que quedan

- `tests/xess_harness.cpp`: banco de pruebas del envoltorio fuera del juego (PASS en esta máquina).
- `GOWA_XESS_DUMP=1`: vuelca a PNG la imagen que recibe XeSS y la que devuelve (útil si vuelve a haber negro).

## Pendiente para publicar

- **Sonda de compatibilidad**: si la GPU no puede (SM 6.4/DP4a, heap tier), no ofrecer XeSS y caer a FSR 1.
- **Paquete**: `libxess.dll` (78 MB) como extra opcional; sin ella el port avisa y sigue.
- **Licencia de Intel** en `licenses/` y en `THIRD_PARTY_NOTICES.md`.
- Probar con la DLL **borrada** (respaldo) y en cinemática, menú y gameplay con la imagen ya buena.
- Ajuste fino: jitter temporal (ahora 0) y calidad por la relación de escalado.
