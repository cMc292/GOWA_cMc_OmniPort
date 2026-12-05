# SPURS_PRIO / SPURS_PRIO_SCHED: tabla de prioridad host (2026-11-28)

Mecanismo acotado en `ps3recomp/libs/spurs/cellSpurs.c`, tras P1a y P1d. Portado de **`bc160201983/GoW-Ascension-Recomp` v0.2.0** (BilalReloaded, MIT), `ps3kit/libs/spurs/cellSpurs.c` (`wkl_prio` / `s_prio_over` / `spurs_prio_env`).

## Cambio

- `spurs_prio_env()` / `spurs_prio_override()`: leen `SPURS_PRIO=<wid>=<p>[,...]` (p 1-15) y `SPURS_PRIO_SCHED` (default **0**); tabla estática, parseo una vez bajo `s_prio_lock`.
- `spurs_claim()` usa `spurs_prio_override(wid, prio_guest)` **solo** en la clave de selección; el EA del guest y `cellSpursSetPriorities` no se tocan. Una lane con prioridad guest 0 sigue apagada. `spurs_pick` y `spurs_kernel_poll` usan `spurs_claim`, así que heredan la tabla.
- `SPURS_PRIO_SCHED=0` = comportamiento anterior (prioridades del guest); `SPURS_PRIO` ignorado. `=1` aplica la tabla y deja en stderr `[spurs-prio] SPURS_PRIO_SCHED=1 host table: ...`.
- Sin cambios en `gowa_cmc_omniport.ini` ni en CMake.

## A/B en R_MEGAERA03 (T1c + `render_scale=1` + `fsr1` + AA off, `ST_POOL=1`, `ST_API_SPIN=0`, 60 s)

| Pasada | FPS medio (6 ventanas) | mín | `[PERF]` medio | `[perf]` | `ppu main` | `spurs pm` | `spu job` | `rsx render` |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| A `SPURS_PRIO_SCHED=0` | **88,26** | 76,74 | **90,80** | 89,82 fps / 11,25 ms | 97,4 % | 446,9 % | 49,9 % | 30,9 % |
| B `SPURS_PRIO_SCHED=1` + `SPURS_PRIO=8=7,14=7,15=7,16=7,17=7` | **85,50** | 76,44 | **85,49** | 84,66 fps / 11,90 ms | 98,6 % | 428,7 % | 47,7 % | 27,6 % |

**B es peor:** -3,1 % en ventanas, -5,8 % en `[PERF]`, +0,65 ms. El `spurs pm` baja (446,9 -> 428,7) y el `spu job` también (49,9 -> 47,7), pero el `ppu main` sube (97,4 -> 98,6) y el `rsx render` cae (30,9 -> 27,6): la tabla EDGE-first da las SPUs al EDGE, el main espera más y el RSX se queda atrás. El `spurs pm` bajo otra vez no es el frame.

**Matiz de la tabla:** `8=7` sube el EDGE1 (guest 8 -> 7), pero `17=7` **baja** el w17 (guest 1 -> 7) y `14-16=7` baja la fase en que el guest ya los tenía en 3. El resultado neto es negativo; la tabla "EDGE-first" no es uniforme con las prioridades reales de BCUS98232 (P1a).

**Estabilidad:** ambas pasadas completan los 60 s, sin cuelgues ni crash. `[cellAudio]` normal (sin underruns en el log). Los `[fs] open FAIL ... *.TS.PATCH` aparecen igual en A y B: son del `vfs` temporal (faltan los .PATCH), no del cambio. El `rsx render` baja en B pero sin errores de render. No se verificó el EDGE/audio audible, solo el log.

Logs exactos:

- A: `C:\Users\Carlos\AppData\Local\Temp\gowa-clean\p0\logs\sessions\session-20261128-183341.log` (`pass_PRIO_A_sched0.log`)
- B: `C:\Users\Carlos\AppData\Local\Temp\gowa-clean\p0\logs\sessions\session-20261128-183634.log` (`pass_PRIO_B_sched1.log`)
- El `[spurs-prio] SPURS_PRIO_SCHED=1 host table: 8=7 14=7 15=7 16=7 17=7` está en el log B.

## Conclusión

El mecanismo funciona y es reversible, pero la tabla EDGE-first **no mejora** este checkpoint: el camino crítico vuelve a ser la cadena del main (RenJobSet/CollisL), no el EDGE. `SPURS_PRIO_SCHED=0` queda por defecto; la tabla no se adopta. Si se retoma, el experimento coherente es el opuesto (RenJobSet 9-12 = 7, como bc en su BCES01741), con A/B en ventanas alternas para separar la fase de la escena; no el EDGE-first.

## Crédito

`SPURS_PRIO` / `SPURS_PRIO_SCHED` y su aplicación en la clave de claim vienen de **bc160201983/GoW-Ascension-Recomp v0.2.0** (BilalReloaded, MIT), `ps3kit/libs/spurs/cellSpurs.c`; la adaptación (tabla estática con lock, solo selección, sin EA) es de este port. La cabecera de la función en `cellSpurs.c` conserva la atribución.
