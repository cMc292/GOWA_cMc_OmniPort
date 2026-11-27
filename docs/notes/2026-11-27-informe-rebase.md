# Informe de rebase del runtime (2026-11-27)

## Resumen

Nuestro port no corre sobre el runtime actual: es un fork que, por contenido, corresponde a
**ps3recomp v0.18.0**. El upstream ([sp00nznet/ps3recomp](https://github.com/sp00nznet/ps3recomp), MIT) está en
**v0.20.0 (2026-11-22)** y, entre v0.19 y v0.20, trae precisamente la arquitectura de subida y de espera de GPU
que a nosotros nos falta. Rebasar no es cosmético: es la vía directa al rendimiento de Ascension-R.

## Evidencia de la base

Comparando `ps3recomp/libs` + `ps3recomp/runtime` (sin tests) con cada tag del upstream:

| tag | ficheros suyos | solo nuestros | solo suyos | distintos | iguales |
|---|---|---|---|---|---|
| v0.16.0 | 324 | 30 | 0 | 113 | 211 |
| v0.17.0 | 324 | 30 | 0 | 99 | 225 |
| **v0.18.0** | 330 | **24** | **0** | **67** | **263** |
| v0.19.0 | 336 | 24 | 6 | 103 | 227 |
| v0.20.0 | 353 | 24 | 23 | 123 | 207 |

**v0.18.0 es la base**: no hay ni un fichero suyo que nos falte y el número de ficheros compartidos modificados es
el mínimo. Los 24 ficheros «solo nuestros» son nuestra capa (más abajo) y los 67 modificados son cambios que el fork
arrastra sobre esa base.

## Qué trae el upstream que a nosotros nos falta

Del código de v0.20.0 (comentarios e identificadores):

- **Doble buffer por paridad de fotograma de los flujos de subida por dibujo** (`vp_vb` vértices, `vp_cb`
  constantes, `vp_fpcb` texscales): «records for frame N+1 are written while frame N's GPU work may still be
  reading; writes go to the other half».
- **Anillo de subida de texturas** (`TEX_RING`, `tex_ring_used[FRAME_COUNT]`, puntero persistente mapeado).
- Módulos nuevos de espera/presentación: `video/rsx_gpu_wait.h`, `video/rsx_fence_wait.h`,
  `video/rsx_present_thread.h`, `video/rsx_d3d12_device.h`, `video/rsx_tiling.c/.h`, `video/rsx_vk_thread.h`.
- Además: `memory/vm_watch`, `platform/ps3_dev_flash`, `misc/osk_native`, `audio/audio_pace`,
  `spu/spu_task_pool.h`.

Esto encaja exactamente con lo medido en nuestro port:

```
[PERF] waits for the GPU: 288 ms / 20 lotes  (FSR 3)   -> ~14 ms por frame
[PERF] waits for the GPU: 186 ms / 20 lotes  (bilinear) -> ~9 ms por frame
```

Nuestro drenaje por lote (hoy en `libs/video/rsx_d3d12_backend.c`, línea 16853) desaparece con esa arquitectura;
es lo que hace que Ascension-R vaya a 60 con la GPU al 46 % mientras nosotros nos quedamos en 30-47.

## Inventario de lo nuestro (a reaplicar)

**24 ficheros solo nuestros** (aditivos): `ps3_settings`, `sys_dialog` (pregunta de ESC), `trophy_set`,
`spu_jobcap`, `vfs_mods`, `rsx_dxc`, `rsx_fsr1`, `rsx_fsr3`, `rsx_smaa`, `rsx_tex_replace`, `rsx_index_copy`,
`rsx_kept`, `rsx_xess`, `missed_code`, `audio_mix.h`.

**67 ficheros compartidos modificados sobre v0.18.0** (a fusionar en tres vías), por área:

- `spu/` (19): coherencia, lockstep, interp, workload, lifts…
- `video/` (13): `rsx_d3d12_backend.c/.h`, `rsx_commands`, decompilador FP, vertex fetch, texturas, `cellGcmSys`.
- `ppu/` (8): contexto, FS, HLE, loader, sysprx, VMX.
- `system/` (7): `cellSaveData` (copias), `cellSysutil`, `cellGame`.
- `syscalls/` (4), `spurs/` (2), `input/` (2: ganchos de mando), `audio/` (2), `filesystem/` (2), `network/` (2),
  `misc/`, `sync/`.

La capa de port (`port/`: lanzador, panel, main, ui_new, inyecciones) **no se toca**: sólo depende de la API
pública del runtime.

## Plan de rebase (por fases, con criterio de aceptación)

**Fase 0 — Congelar y preparar (0,5 sesión)**
- `git tag pre-rebase-0.18` y rama `rebase-v0.20`.
- Copiar v0.20.0 sobre `ps3recomp/{libs,runtime,include}` (sin tocar `port/` ni `scripts/`).
- Compilar y arreglar CMake (nuestros `rsx_fsr3.cpp`, `rsx_xess.cpp`, SDK de XeSS, `ps3_settings`).

**Fase 1 — Reaplicar lo aditivo (1 sesión)**
- Los 24 ficheros nuestros; comprobar que sus includes y firmas siguen valiendo contra v0.20.
- `ps3_settings.c` es clave para todo el port: verificar API (`ps3_settings_str/set/save/default/bool`).

**Fase 2 — Fusionar lo compartido (2 sesiones)**
- Empezar por `video/rsx_d3d12_backend.c/.h`: nuestra capa de hooks (panel, HDR, vivo, XeSS, ESC, baja
  latencia, capturas, `camera_register`) sobre el backend nuevo, cuyos flujos de subida ya no son los mismos.
- Después `input/cellPad` (ganchos), `system/cellSaveData` (copias + pregunta), `system/cellSysutil`,
  `system/cellGame`, `network/sceNpTrophy`.
- `spu/` y `ppu/`: preferir **upstream v0.20** salvo que el cambio sea claramente nuestro; si no, fusionar.

**Fase 3 — Rendimiento y calidad (1 sesión)**
- Medir con `GOWA_FPS_LOG=1` y `PERF=1`: los `waits for the GPU` deben caer a casi cero.
- Objetivo: **FSR 3 a 1080p→1440p y 1080p→4K a 60 FPS** (vsync) y **>100 FPS desbloqueado** en escenas ligeras.
- Comparar capturas de menú (texto) con Ascension-R; el HUD se compone tras el escalador (`hud ok`).

**Fase 4 — Pruebas y cierre (0,5 sesión)**
- Humo completo: arranque, menú, gameplay, ESC, F1, F2, F10, F12, guardado con copias, F11.
- Re-medir los cuatro escaladores; actualizar notas y versión.

## Riesgos y mitigación

| riesgo | mitigación |
|---|---|
| El merge de `rsx_d3d12_backend.c` es grande (18k líneas, muy cambiado en v0.20) | fusionar por bloques (hooks del panel/HDR/vivo primero, capturas y FSR/XeSS después), compilando y probando cada bloque |
| Cambios de API en `ps3_settings`/`sys_dialog`/`cellPad` | mantener nuestras firmas y adaptar el llamador; son pocas y localizadas |
| Regresiones de los 67 ficheros | preferir upstream cuando el cambio no sea inequívocamente nuestro; el tag congelado permite volver |
| Pérdida de mejoras nuestras en `spu/ppu` | inventariarlas antes de descartar (diff de tres vías con v0.18) |

## Decisión propuesta

Rebasar sobre **v0.20.0** conservando la capa de port. Es la única vía que ataca de raíz el hueco de rendimiento
(anillo y doble buffer de subidas, presentación y espera de GPU nuevas) en lugar de reimplementarlas a mano.

Esfuerzo estimado: **4-5 sesiones de trabajo** con las pruebas de cada fase; la Fase 3 es donde se ve el resultado.
