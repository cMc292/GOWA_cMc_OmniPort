# Base de datos de errores y soluciones — GOWA_cMc_OmniPort

> **Propósito**: que cualquier sesión (humana o agente) pueda identificar un fallo por su síntoma,
> encontrar la causa raíz y aplicar **la** solución ya probada, sin volver a romper el proyecto.
>
> **Regla de oro**: no se borra ninguna entrada. Si una solución cambia, se añade una nota
> `→ revisado AAAA-MM-DD: …` y se actualiza el estado. Los IDs no se reutilizan.
>
> Versión del proyecto a la que corresponde: **v0.1.7** (`GOWA_RELEASE_VERSION`), ejecutable
> `build2\GOWA-cMc.exe` del **2026-12-04 17:50:05**. Versión interna de actualización:
> `AR_VERSION 0.4.0`.

---

## Índice

| ID | Área | Síntoma (resumen) | Estado |
|---|---|---|---|
| [E01](#e01) | RSX/GPU | `[xess] begin: texture failed`; XeSS no arranca | ✅ |
| [E02](#e02) | Launcher | Panel F1: cierre con `APPCRASH … ucrtbase.dll 0xc0000005` | ✅ |
| [E03](#e03) | RSX/Diálogos | Acentos como `�` en el diálogo de Esc | ✅ |
| [E04](#e04) | Launcher | El chip de idioma no se guarda con GUARDAR | ✅ |
| [E05](#e05) | Launcher | El idioma “auto” cae siempre en español | ✅ |
| [E06](#e06) | Launcher/INI | `language` duplicado en `gowa_cmc_omniport.ini` | ⏳ |
| [E07](#e07) | Launcher | El launcher clásico seguía accesible | ✅ |
| [E08](#e08) | Launcher | Aviso de nueva versión solo en la UI clásica | ✅ |
| [E09](#e09) | Launcher/Música | Música del launcher muda en el paquete | ✅ |
| [E10](#e10) | Launcher/Música | Sin conmutador de música en la HOME | ✅ |
| [E11](#e11) | Launcher/Estética | La portada no era fija en el paquete | ✅ |
| [E12](#e12) | Launcher/Estética | Wordmark de texto, no la imagen | ✅ |
| [E13](#e13) | Compilación | Mojibake y `snprintf("%ls")` sin `/utf-8` | ✅ |
| [E14](#e14) | Compilación | `RT_RCDATA` no declarado en `FindResourceW` | ✅ |
| [E15](#e15) | Shaders | La tarjeta de compilación siempre en español | ✅ |
| [E16](#e16) | Shaders | La foto de fondo no se veía | ✅ |
| [E17](#e17) | Shaders | La ventana de shaders salía en pantalla completa | ✅ |
| [E18](#e18) | Shaders | Recursión: los constructores abrían el gate | ✅ |
| [E19](#e19) | Shaders | Dos instancias compilando a la vez | ✅ |
| [E20](#e20) | Shaders | El watchdog de arranque relanzaba el juego al compilar | ✅ |
| [E21](#e21) | Shaders | Ventana a 0 % “sin proceso” | ✅ (por E18–E20) |
| [E22](#e22) | Shaders/i18n | “49996 de fragmentos programas encontrados” | ✅ |
| [E23](#e23) | Paquete | Paquete incompleto (DLLs, mods, `.ini`) | ✅ |
| [E24](#e24) | Proceso | Herramientas dejadas en `dist\` | ✅ |
| [E25](#e25) | Paquete | ZIP con ejecutable viejo tras corregir | ⏳ |
| [E26](#e26) | Paquete | Falta “Información de la build” en el README | ⏳ |
| [E27](#e27) | Proceso | Scripts de texto corrompieron `loading_screen.cpp` | ✅ |
| [E28](#e28) | Proceso | Envolver código clásico por partes rompía la compilación | ✅ |
| [E29](#e29) | Proceso | Capturas automáticas congeladas o bloqueadas | 📝 |
| [E30](#e30) | Proceso | `Start-Process` sin redirección bloquea al agente | 📝 |
| [E31](#e31) | Proceso | `printf` sin `fflush` no llega al log | 📝 |
| [E32](#e32) | i18n | Desajuste de claves entre `.lang` | ✅ |
| [E33](#e33) | Proceso | Namespace `Global\` en mutex sin privilegio | ✅ |
| [E34](#e34) | Compilación | Escape hex greedy en un literal | ✅ |
| [E35](#e35) | Launcher/UI | Discos descolocados por doble escala DPI | ✅ |
| [E36](#e36) | Launcher/UI | `D2D1::RoundedRect` no existe con 6 argumentos | ✅ |
| [E37](#e37) | Launcher/ACERCA DE | SHA-256 truncado en la columna de datos | ✅ |
| [E38](#e38) | Launcher/ACERCA DE | Scroll con rueda no llega al final | ✅ |
| [E39](#e39) | i18n | Créditos a símbolos al cambiar de idioma | ✅ |
| [E40](#e40) | Launcher/F1 | Panel F1 sin identidad ni traducción | ✅ |
| [E41](#e41) | Launcher/F1 | Panel F1 sin idioma con `--no-launcher` | ✅ |
| [E42](#e42) | Overlay/Escape | Aviso de Escape borroso | ✅ |
| [E43](#e43) | Overlay/Escape | Glifos de mando fijos en estilo PlayStation | ✅ |
| [E44](#e44) | Overlay/Avisos | Avisos en inglés fijo y estilo viejo | ✅ |
| [E45](#e45) | Overlay/Panel GC | Título del panel GC con mojibake | ✅ |
| [E46](#e46) | Overlay/Panel GC | Imagen vieja al volver del panel oculto | ✅ |
| [E47](#e47) | Overlay/Panel GC | Panel GC grande y sin tamaños | ✅ |
| [E48](#e48) | Render/Texturas | copy-tex: vaciado del lote cada frame | ⏳ |
| [E49](#e49) | Render/RT | rt-feedback: dibujo lee su propio target | ⏳ |
| [E50](#e50) | VRAM/Texturas | Cargas de texturas de 4–16 s | ⏳ |
| [E51](#e51) | Audio/SPU | Fallos de audio (SPU interpretado / downmix) | ⏳ |
| [E52](#e52) | Render/Escalado | 1440p estirado a 4K (nitidez) | ⏳ |
| [E53](#e53) | Shaders | Repack de caché de 22,4 s | ⏳ |
| [E54](#e54) | Vértices | Anillo de vértices: 27 reinicios | ⏳ |
| [E55](#e55) | Render/Vértices | VPFB: proyección sustituida | ⏳ |
| [E56](#e56) | Guardado | cellSaveData error -4 | ⏳ |
| [E57](#e57) | Launcher/Arranque | 9 i18n_init al arrancar | ⏳ |

Estados: ✅ resuelto y verificado · ⏳ pendiente · 📝 lección de proceso (no es fallo del producto).

---

<a id="e01"></a>
## E01 · XeSS no arranca: `[xess] begin: texture failed`

- **Área**: `ps3recomp\libs\video` (RSX/D3D12).
- **Síntoma**: en el log `[xess] begin: texture failed`; XeSS no se activa y el juego sigue con otro escalador.
- **Causa raíz**: los recursos de profundidad y vectores de movimiento se creaban como texturas **RTV**
  (render-target), pero el formato `R32`/`R16G16` no admite ese uso en D3D12; XeSS los necesita como **UAV**.
- **Solución aplicada**: crear profundidad y motion vectors como **UAV** y limpiarlos con *UAV clears*;
  migración de la opción `xess` a `fsr4`/`fsr3` en el `.ini` y rama de XeSS‑FG reducida a un aviso.
  XeSS queda desactivado por decisión de producto (aprobado por el usuario).
- **Archivos**: `ps3recomp\libs\video\rsx_xess.cpp`, `ps3recomp\libs\video\rsx_d3d12_backend.c`,
  `port\launcher.cpp` (migración de `graphics.scaling`).
- **Verificación**: compilar; arrancar; el log no debe contener `[xess] begin: texture failed`; el `.ini`
  no debe contener `scaling = xess`.
- **Lección**: en D3D12, comprobar `D3D12_FORMAT_SUPPORT1_RENDER_TARGET`/`_UNORDERED_ACCESS` **antes** de crear
  la vista; R32/R16G16 no son RTV.

---

<a id="e02"></a>
## E02 · Cierre del panel F1 con access violation

- **Área**: launcher (panel F1, `port\ingsettings.cpp`).
- **Síntoma**: `APPCRASH … ucrtbase.dll 0xc0000005` al abrir/cerrar el panel de ajustes con F1.
- **Causa raíz**: las categorías (`k_cats`) sumaban **18** filas mientras la tabla `k_rows` tenía **17**;
  al recorrer categorías se leía una fila fuera de rango.
- **Solución aplicada**: rangos exactos `{Pantalla,0,3}`, `{Escalado,3,3}`, `{Fotogramas,6,4}`, `{Imagen,10,7}`
  → 17 filas en total. Ancla: `port\ingsettings.cpp` → `k_cats[]`.
- **Verificación**: con `SendInput` real (no teclas sintéticas por `keybd_event`), abrir/cerrar F1 en cada
  categoría ≥ 10 ciclos sin nuevo `APPCRASH` en el Visor de eventos.
- **Lección**: cualquier tabla indexada por categoría debe tener una comprobación estática
  (`static_assert` o suma calculada) contra el número de filas.

---

<a id="e03"></a>
## E03 · Acentos rotos (`�`) en el diálogo de Esc

- **Área**: `ps3recomp\libs\video\rsx_d3d12_backend.c`, función `dlg_tr()`.
- **Síntoma**: el aviso de “¿seguro que quieres salir?” mostraba `�` donde iban `á`, `é`, `í`.
- **Causa raíz**: el texto traducido se formateaba con `snprintf("%ls")`, que usa la configuración regional
  “C” (ASCII) y degrada los caracteres no ASCII.
- **Solución aplicada**: convertir el texto ancho a UTF‑8 con
  `WideCharToMultiByte(CP_UTF8, 0, t, -1, dst, n, NULL, NULL)` dentro de `dlg_tr()`.
  Ancla verificada: `rsx_d3d12_backend.c` (~línea 3851–3857).
- **Verificación**: abrir el diálogo con Esc y comprobar “No”/“Sí” y tildes correctas en los 6 idiomas.
- **Lección**: en este proyecto, todo texto ancho que vaya a `printf`/`snprintf` pasa por `WideCharToMultiByte`.

---

<a id="e04"></a>
## E04 · El chip de idioma de la HOME no se guarda

- **Área**: `port\launcher.cpp` (gestor `H_NEW_LANG`) + `port\ui_new.inc` (chip).
- **Síntoma**: se cambia el idioma con el chip, se pulsa GUARDAR y vuelve al idioma anterior.
- **Causa raíz**: el chip escribía en `ps3_settings` pero **no** en la fila de la tabla de ajustes
  (`s_opt`), y `save_all()` reescribe **todas** las filas con su valor `cur` → el cambio se perdía.
- **Solución aplicada**: tras `ps3_settings_set`, sincronizar la fila:
  `if (Opt* o = opt_find("launcher", "language")) snprintf(o->cur, sizeof o->cur, "%s", valor);`
  y después `ps3_settings_save(NULL)` + `apply_launcher_language()`.
- **Verificación**: cambiar idioma con el chip, GUARDAR, cerrar y reabrir: se mantiene; el `.ini` tiene una
  sola clave `language` con el valor elegido.
- **Lección**: **toda** escritura de un ajuste desde la UI debe sincronizar su fila `s_opt` o `save_all()`
  la revierte.

---

<a id="e05"></a>
## E05 · “auto” caía siempre en español

- **Área**: `port\loading_screen.cpp` (idioma de la ventana de shaders) y `port\i18n.cpp`.
- **Síntoma**: aun eligiendo inglés, la ventana de compilación seguía en español.
- **Causa raíz**: doble: (a) un script de deduplicación del `.ini` escribía `language = es` fijo;
  (b) `auto` se resolvía al idioma de Windows (español en este equipo).
- **Solución aplicada**: no escribir nunca un valor fijo; si la clave falta o vale `auto`, la ventana usa
  **inglés** (`if (!lang || !*lang || !_stricmp(lang,"auto")) lang = "en";` → `i18n_init(lang)`).
  Ancla verificada: `loading_screen.cpp` (~1136–1138).
- **Verificación**: log `[i18n] selected=… -> …` y `[loading] launcher.language=… -> …`.
- **Lección**: el idioma es **dato del usuario**; nunca se escribe por defecto en el `.ini`.

---

<a id="e06"></a>
## E06 · `language` duplicado en el `.ini` — **PENDIENTE**

- **Área**: `port\launcher.cpp` (`save_all`, chips) / `ps3_settings`.
- **Síntoma**: `gowa_cmc_omniport.ini` acaba con dos líneas `language = …` (p. ej. `es` y `en`) en `[launcher]`.
- **Causa probable**: dos rutas escriben el ajuste (chip de idioma y `save_all`) sin una única fuente que
  deduplique antes de guardar; `ps3_settings_save` añade la clave si no la encuentra en el orden esperado.
- **Solución propuesta**: centralizar en `save_all()` un `ps3_settings_set` único por clave y que el chip
  **no** llame a `ps3_settings_save` (que marque “sucio” y guarde el flujo normal), o deduplicar en
  `ps3_settings_save`.
- **Verificación**: cambiar idioma 3 veces, GUARDAR, reabrir; `Select-String '^language'` debe devolver **una** línea.
- **Estado**: pendiente (documentado en el traspaso de sesión).

---

<a id="e07"></a>
## E07 · El launcher clásico seguía accesible

- **Área**: `port\ui_new.inc` (`new_ui_on`) + `port\launcher.cpp` (código clásico).
- **Síntoma**: con `[launcher] ui = classic` o `GOWA_UI_CLASSIC` volvía la interfaz vieja.
- **Solución aplicada** (dos pasos):
  1. `new_ui_on()` devuelve **1 siempre** (deja de leer `.ini` y entorno).
  2. El renderizador clásico y su entrada quedan bajo `#if GOWA_CLASSIC_UI`, con `GOWA_CLASSIC_UI 0`
     por defecto (`port\launcher.cpp`, ancla `GOWA_CLASSIC_UI`): 29 bloques, funciones `draw_sidebar`,
     `draw_play`, `draw_settings`, `draw_footer`, `draw_dropdown`, `kb_draw`, la capa de widgets
     (`w_choice`…`w_row`), `draw_game_row`, ramas de `act()` y la entrada de ventana.
- **Verificación**: `.ini` con `ui = classic` y `GOWA_UI_CLASSIC=1` → arranca igual (moderna); el exe baja
  de tamaño; `check` de arranque sin errores.
- **Lección**: para retirar una UI, primero se le quita la **selección** (low risk) y después se compila fuera
  por bandera; nunca se borra a ciegas.

---

<a id="e08"></a>
## E08 · Aviso de nueva versión ausente en la HOME moderna

- **Área**: `port\ui_new.inc` (cabecera de la HOME) + `release_check.cpp`.
- **Síntoma**: cuando hay release nueva solo se veía en la UI clásica.
- **Solución aplicada**: chip dorado con `update_notice()` / `update_ver()` y `hit(..., H_UPDATE_OPEN)`
  (ancla `update_notice()`), textos `update.available` en 6 idiomas.
- **Verificación**: compilación temporal con `GOWA_RELEASE_VERSION "0.1.5"` → GitHub devuelve `v0.1.6`
  → chip “0.1.6 disponible ›”; revertir a `0.1.7` y borrar `release_check.txt` para que vuelva a consultar.
- **Lección**: toda función de la UI clásica que informe al usuario debe replicarse en la moderna.

---

<a id="e09"></a>
## E09 · La música del launcher no sonaba en el paquete

- **Área**: `port\launcher.cpp` (`music_start`), `port\app.rc`, `port\assets\launcher-music.m4a`.
- **Síntoma**: en el paquete no había música; el `.wav` se generaba al arrancar desde `SND0.AT3` con
  `paths.ffmpeg` (que el paquete no trae o no está configurado).
- **Causa raíz**: dependencia de un archivo generado en tiempo de ejecución.
- **Solución aplicada**: convertir a **AAC** (`launcher-music.m4a`, 112 kbps) e **incrustarlo** como
  `301 RCDATA`; al arrancar se decodifica con Media Foundation a PCM y se reproduce con
  `PlaySoundW(SND_MEMORY|SND_ASYNC|SND_LOOP|SND_NODEFAULT)`; el camino de disco queda como respaldo.
- **Verificación**: log `[music] launcher theme decoded from the exe: … KB of PCM` y `… playing`; sin `assets\`
  al lado del exe.
- **Lección**: lo que deba existir siempre va **dentro** del ejecutable (RCDATA), no al lado.

---

<a id="e10"></a>
## E10 · Sin conmutador de música en la HOME

- **Área**: `port\ui_new.inc` (chip) + `port\launcher.cpp` (`H_NEW_MUSIC`).
- **Solución aplicada**: chip “Música: sí/no” al lado de la versión; al pulsarlo cambia `[launcher] music`,
  **sincroniza la fila** `s_opt` (lección de E04), guarda y llama a `music_start()`/`music_stop()`.
- **Verificación**: alternar; la música se corta/vuelve al instante; cerrar y reabrir mantiene el estado.
- **Lección**: cualquier ajuste nuevo de la HOME necesita chip + sincronización de fila + guardado.

---

<a id="e11"></a>
## E11 · La portada del launcher no era fija en el paquete

- **Área**: `port\app.rc` (`302`), `port\launcher.cpp` (`d2d_bitmap_from_res`), `port\ui_new.inc`
  (`new_art_load`), `port\launcher.cpp` (`bg_art_load`).
- **Síntoma**: la portada se leía de `assets\launcher-bg.jpg` o, si faltaba, de `PIC1.PNG` del disco: el
  paquete podía no llevarla.
- **Solución aplicada**: imagen incrustada como `302 RCDATA`; helper `d2d_bitmap_from_res(302)` que decodifica
  con WIC desde memoria (`IStream` + `CreateDIBSection`‑equivalente D2D) y se usa **primero** en las dos
  rutas (UI moderna y clásica), con los archivos sueltos y el disco como respaldo.
- **Verificación**: sin `assets\` junto al exe, el launcher sigue mostrando la portada; log
  `[art] launcher's background: the exe's own cover`.
- **Lección**: los recursos visuales obligatorios van incrustados.

---

<a id="e12"></a>
## E12 · Wordmark: texto “GOWA-cMc” en vez de la imagen

- **Área**: `port\app.rc` (`303`), `port\assets\launcher-logo.png`, `port\ui_new.inc` (`new_logo_load`).
- **Solución aplicada**: PNG recortado a su caja (1182×195, RGBA) incrustado como `303 RCDATA`;
  `new_logo_load()` lo intenta desde el recurso antes del archivo suelto; `new_hero()` ya lo dibuja a 430 px
  de ancho con alto proporcional; si faltara, cae al texto.
- **Verificación**: HOME con el wordmark dorado; sin `assets\`.
- **Lección**: si el arte debe ser idéntico en todas las máquinas, recurso incrustado + respaldo textual.

---

<a id="e13"></a>
## E13 · Mojibake y pérdida de acentos en fuentes

- **Área**: `CMakeLists.txt`, fuentes con texto español (`launcher.cpp`, `ui_new.inc`, `rsx_xess.cpp`).
- **Síntoma**: literales con bytes corruptos; tildes como `Ã¡`.
- **Causa raíz**: archivos guardados en UTF‑8 sin `/utf-8` en el compilador (MSVC/clang‑cl asumen la página
  de códigos local).
- **Solución aplicada** (aprobada por el usuario): reparar los bytes de las fuentes y añadir `/utf-8` a los
  targets C y C++ del proyecto; verificación con `strings` del binario.
- **Verificación**: `strings GOWA-cMc.exe | findstr "Música"` muestra el texto correcto.
- **Lección**: `/utf-8` es requisito del proyecto; no tocar sin motivo.

---

<a id="e14"></a>
## E14 · `RT_RCDATA` no compila

- **Área**: `port\launcher.cpp` / `port\loading_screen.cpp`.
- **Síntoma**: error de compilación “`RT_RCDATA` no declarado” al cargar un recurso.
- **Causa raíz**: `RT_RCDATA` no está expuesto como macro en todos los SDK/versiones.
- **Solución aplicada**: usar el entero directo: `FindResourceW(NULL, MAKEINTRESOURCEW(id), MAKEINTRESOURCEW(10))`.
- **Verificación**: compila y el recurso se carga.

---

<a id="e15"></a>
## E15 · La tarjeta de compilación siempre en español

- **Área**: `port\loading_screen_modern.inc`.
- **Causa raíz**: los textos de la tarjeta estaban **fijos en español** (“LEYENDO LOS ARCHIVOS DEL JUEGO”,
  “Archivo %u de %u”, …); las traducciones de `loading_screen.cpp` solo afectaban al renderizador antiguo.
- **Solución aplicada**: todos los textos por `i18n_tr` con claves `load.*`; cuatro claves nuevas
  (`load.hint_start`, `load.hint_build`, `load.hint_done`, `load.archive_short`) en los 6 idiomas.
- **Verificación**: log `[loading] launcher.language=en -> en` y tarjeta en inglés; cambiar idioma y ver la
  tarjeta seguirlo.
- **Lección**: en este proyecto hay **dos** renderizadores de la ventana de shaders; los dos deben usar i18n.

---

<a id="e16"></a>
## E16 · La foto de fondo de shaders no se veía

- **Área**: `port\loading_screen_modern.inc` (`ls_draw_modern`).
- **Causa raíz**: después de dibujar la portada, la pantalla moderna pintaba **su propio fondo**
  (`ls_bg_build` + `BitBlt`) por encima, tapándola.
- **Solución aplicada**: retirar ese repintado; el fondo lo pinta solo `ls_bg_draw` (portada del recurso 302
  o negro si faltara).
- **Verificación**: forzar compilación (borrar `d3d12_shader_cache*`) y comprobar la portada detrás de la tarjeta.
- **Lección**: en un render GDI por capas, el orden de pintado es la causa nº1 de “no se ve el fondo”.

---

<a id="e17"></a>
## E17 · La ventana de shaders salía en pantalla completa

- **Área**: `port\loading_screen.cpp`.
- **Solución aplicada**: `const int borderless = 0;` — la ventana es **siempre** 1280×720 normal y centrada,
  aunque el juego esté en `display.mode = borderless`.
- **Verificación**: con el `.ini` en borderless, la compilación se ve en ventana con barra de título.
- **Lección**: la pantalla de progreso nunca debe heredar el modo de pantalla del juego.

---

<a id="e18"></a>
## E18 · Recursión del gate: los constructores abrían la pantalla

- **Área**: `port\main.cpp` (~2106).
- **Síntoma**: al compilar píxeles aparecía otra vez la pantalla y se lanzaban más procesos.
- **Causa raíz**: `main` llamaba a `gowa_precompile_gate()` **también** en los procesos lanzados para
  construir (`--precompile-shaders`, `--prebuild-pixel-shaders`); esos procesos volvían a entrar en el gate.
- **Solución aplicada**: `if (!precompile && !prebuild) gowa_precompile_gate();`.
- **Verificación**: log con **una** línea `[precompile] the pixel shaders are not built …` por ejecución.
- **Lección**: cualquier proceso auxiliar que comparta `main` debe tener una guarda explícita antes de las
  pantallas interactivas.

---

<a id="e19"></a>
## E19 · Dos instancias compilando a la vez

- **Área**: `port\loading_screen.cpp` (`ShaderGateLock`).
- **Síntoma**: dos `--prebuild-pixel-shaders` simultáneos, escribiendo el mismo `.prebuilt`; la segunda
  pantalla a 0 % y, al cerrarla, “ventana sin proceso”.
- **Solución aplicada**: mutex con nombre (`GOWA_cMc_OmniPort_shader_gate`) al entrar en el gate; el segundo
  proceso espera, y al entrar ya encuentra los shaders hechos. **Sin prefijo `Global\`** (ver E33).
- **Verificación**: con dos instancias del juego, en el Administrador de tareas solo **un**
  `--prebuild-pixel-shaders` a la vez.
- **Lección**: el estado compartido entre procesos se protege con un objeto con nombre, y tras adquirirlo
  **se re-comprueba** el trabajo pendiente (ya puede estar hecho).

---

<a id="e20"></a>
## E20 · El watchdog de arranque relanzaba el juego durante la compilación

- **Área**: `port\main.cpp` (`boot_watchdog`, `GATE_EVENT`), `port\loading_screen.cpp` (`ShaderGateEvent`).
- **Síntoma**: pasados ~120 s de compilación aparecía **otra** instancia del juego (`--no-launcher`,
  `GOWA_BOOT_RETRY=1`) y volvía a compilar; el bucle de E19/E21.
- **Causa raíz**: el watchdog exceptúa las compilaciones largas solo si existe y está señalado el evento
  `Local\gowa_shader_gate_active`… y **nadie lo creaba**.
- **Solución aplicada**: `ShaderGateEvent`: `CreateEventW(NULL, TRUE, FALSE, L"Local\\gowa_shader_gate_active")`
  + `SetEvent` al entrar en el gate y `ResetEvent`/`CloseHandle` al salir (RAII, cubre todas las salidas).
- **Verificación**: compilación de píxeles de **198 s** (> 120 s) sin `[watchdog] the boot hung` y sin segunda
  instancia; después `[boot] dispatching entry OPD …`.
- **Lección**: cuando un vigilante depende de un evento, hay que **crearlo** en el productor y cubrir todas
  sus salidas; y probar con un tiempo de compilación mayor que el umbral del vigilante.

---

<a id="e21"></a>
## E21 · Ventana a 0 % “sin proceso”

- **Área**: ventana de shaders (consecuencia de E18–E20).
- **Síntoma**: tarjeta “COMPILANDO SHADERS DE PÍXELES 0 %” con `49996 … encontrados`, sin proceso que
  avanzase; al cerrar, el juego no arrancaba.
- **Causa raíz**: la ventana visible era la de una **segunda instancia**; el constructor real era otro proceso.
  Al cerrar la visible, `run_build` hacía `TerminateProcess(GetCurrentProcess(), 0)` (“the window was closed
  while it built: quitting”).
- **Solución**: E18 (no recursión) + E19 (una sola instancia) + E20 (el watchdog no relanza).
- **Verificación**: ver E20; además, en la captura la tarjeta debe avanzar de 0 % a 100 % y cerrarse sola.
- **Lección**: cuando una ventana de progreso “no tiene proceso”, sospechar de una **segunda instancia**;
  comprobar con `Get-CimInstance Win32_Process` la cadena de `ppid`.

---

<a id="e22"></a>
## E22 · “49996 de fragmentos programas encontrados”

- **Área**: `locale\*.lang` (`load.found`, `load.noun_fragment`, `load.noun_vertex`).
- **Causa raíz**: la plantilla `%u %s programas encontrados` + sustantivo “de fragmentos” producía un orden
  incorrecto.
- **Solución aplicada**: es/fr/it/pt‑BR → `load.found = %u %s encontrados` (trouvés/trovati), con
  “programas de fragmentos” / “programas de vértice”.
- **Verificación**: `check_locale.py` = 0 y la tarjeta muestra “49996 programas de fragmentos encontrados”.

---

<a id="e23"></a>
## E23 · Paquete incompleto

- **Área**: empaquetado (`scripts\make_portable.py`, `_work\lang-tools\build_pkg.py`).
- **Síntoma**: faltaban decodificadores de vídeo, los mods no funcionaban, se incluía `gowa_cmc_omniport.ini`
  y solo 3 de los 4 DLLs AMD de FSR.
- **Causa raíz**: el ZIP se armaba a mano, no desde el manifiesto.
- **Solución aplicada**: reconstruir desde el manifiesto de `make_portable.py`: **7** DLLs de FFmpeg
  (`avcodec-62`, `avutil-60`, `swresample-6`, `avformat-62`, `avfilter-11`, `swscale-9`, `avdevice-62`),
  **4** DLLs AMD (incluida `amd_fidelityfx_upscaler_fsr4_dx12.dll`), `kit\python` + `kit\scripts`,
  `mods\skip-intro` + LEEME, `modules\pgo\…`, `locale\` (6), `portable.txt`, `recomplauncher.json`,
  README/LEEME/AVISO/BUILD‑INFO. **Sin** `.ini`, sin `GOWA.elf`, sin cachés.
- **Verificación**: `check_locale.py`; listar el ZIP y comparar contra el manifiesto; arrancar el launcher
  desde una carpeta limpia (crea el `.ini` en el primer arranque).
- **Lección**: el paquete se genera **siempre** desde el manifiesto, nunca a mano.

---

<a id="e24"></a>
## E24 · Herramientas dejadas en `dist\`

- **Síntoma**: el usuario encontró scripts en la carpeta de entregables.
- **Solución aplicada**: mover todo a `C:\GOWA-Independent\_work\lang-tools\`; `dist\` solo ZIP y capturas.
- **Lección**: `dist\` = entregables; `_work\` = herramientas.

---

<a id="e25"></a>
## E25 · ZIP con ejecutable viejo — **PENDIENTE**

- **Síntoma**: el ZIP actual de `dist\` (`GOWA_cMc_OmniPort-v0.1.7-Windows-x64.zip`, 15:30:36) contiene un
  exe anterior a las correcciones de idioma, portada, wordmark, música, F1 y shaders.
- **Solución**: regenerar con `build_pkg.py` usando el exe actual (17:50:05), verificar SHA‑256 y tamaño, y
  actualizar la sección de build del README (E26).
- **Verificación**: comparar el SHA‑256 del exe dentro del ZIP con el de `build2\GOWA-cMc.exe`.

---

<a id="e26"></a>
## E26 · Falta “Información de la build” en el README — **PENDIENTE**

- **Síntoma**: `REGLAS-PUBLICACION.md` exige una sección `## Información de la build` con versión, SHA‑256
  del exe y fecha; el README actual no la trae rellena.
- **Solución**: generarla al empaquetar (plantilla en `build_pkg.py`) con los datos del exe final.

---

<a id="e27"></a>
## E27 · Un script de texto corrompió `loading_screen.cpp`

- **Síntoma**: tras mover un bloque con un script, el archivo quedó con comentarios sin abrir, funciones
  partidas y errores de compilación en cadena.
- **Causa raíz**: los scripts de corte por texto no respetan llaves ni comentarios multilínea.
- **Solución aplicada**: **restaurar `port\loading_screen.cpp` desde `git`** (`git show HEAD:port/loading_screen.cpp`)
  y **reaplicar** los cambios con un script verificado (includes, `trfmt`, textos `load.*`, idioma, ventana,
  fondo), compilando después.
- **Verificación**: `exit 0`; log con `[loading] launcher.language=…`; fondo y tarjeta correctos.
- **Lección**: para insertar/envolver código se usa **emparejamiento de llaves** (`brace_end`), no búsquedas
  de texto; y siempre `git show HEAD:archivo` antes de manipular.

---

<a id="e28"></a>
## E28 · Envolver el código clásico rompía la compilación

- **Síntoma**: al ir poniendo `#if GOWA_CLASSIC_UI` por partes fallaban `w_button`, `B_PLAIN`, `w_dropdown`.
- **Causa raíz**: la capa de widgets clásica es una cadena de dependencias; envolver una función dejaba
  llamadores sin definir.
- **Solución aplicada**: envolver **por bloques cerrados**: funciones por emparejamiento de llaves, después
  la capa de widgets completa (`w_choice`…`w_row`), `draw_game_row`, y por último los puntos de llamada
  exactos (act, WndProc, bucle de mensajes, shot_state).
- **Lección**: retirar código por bandera = de abajo arriba (hojas → llamadores), compilando tras cada paso.

---

<a id="e29"></a>
## E29 · Capturas automáticas congeladas o bloqueadas — **lección**

- **Síntoma**: `PrintWindow`/`MainWindowHandle` devolvían una imagen antigua o bloqueaban el proceso; capturas
  con el mismo SHA que una anterior.
- **Solución**: usar `CopyFromScreen` sobre el rectángulo de la ventana, cerrar antes la app, y **no** fiarse
  de `PrintWindow` en ventanas que pintan por bucle (la de shaders se colgó).
- **Lección**: la verificación visual final la hace el usuario; las capturas automáticas son apoyo.

---

<a id="e30"></a>
## E30 · `Start-Process` sin redirección bloquea al agente — **lección**

- **Síntoma**: el lanzamiento del exe colgaba la llamada del agente.
- **Solución**: **siempre** `-RedirectStandardOutput` y `-RedirectStandardError` a archivos, y leer después.

---

<a id="e31"></a>
## E31 · `printf` sin `fflush` no llega al log — **lección**

- **Síntoma**: líneas escritas desde el launcher no aparecían al leer el archivo.
- **Solución**: `fflush(stdout)` tras los `printf` de diagnóstico, o leer el archivo tras cierre ordenado.

---

<a id="e32"></a>
## E32 · Desajuste de claves entre idiomas

- **Síntoma**: faltaban/sobraban claves en algún `.lang`.
- **Solución**: `scripts\check_locale.py` debe dar **0 missing / 0 extra / 0 duplicadas** en los 6 idiomas
  (hoy: 850 claves). Al tocar `locale\`, copiar a `build2\locale`.
- **Lección**: ninguna clave nueva entra sin actualizar los 6 archivos y pasar el validador.

---

<a id="e33"></a>
## E33 · Mutex en `Global\` sin privilegio

- **Síntoma**: `CreateMutexW` con `Global\` puede fallar con acceso denegado en cuentas sin
  `SeCreateGlobalPrivilege`, dejando el candado como no-op.
- **Solución aplicada**: nombre **sin prefijo** (`GOWA_cMc_OmniPort_shader_gate`), que es por sesión; y el
  código tolera `h == NULL` (no bloquea si no se pudo crear).
- **Lección**: para sincronización entre procesos del mismo usuario, `Local\` o sin prefijo.

---

## Cómo mantener esta base

1. **ID nuevo** = siguiente número; nunca reutilizar.
2. Cada entrada: síntoma → causa raíz → solución exacta (archivo + ancla) → verificación → lección.
3. Anclas **simbólicas** (nombre de función/clave), no números de línea, para que no envejezcan.
4. Validar con `scripts\check_errors_db.py` (comprueba que los archivos y anclas citadas existen).
5. Si una solución se revisa: añadir `→ revisado AAAA-MM-DD:` y ajustar el estado, sin borrar el texto previo.
6. Gemelo para máquinas: `docs\notes\errores.csv` (mismos IDs).

## Comprobación rápida del estado sano

```powershell
# compila
cmd /c "call ""...\vcvars64.bat"" >nul && ""...\cmake.exe"" --build build2 --config Release"
# idiomas
& "...\python.exe" scripts\check_locale.py            # 0 missing/extra/duplicadas
# launcher: portada, wordmark, música
Select-String "$env:TEMP\lc.out" -Pattern '\[art\]|\[music\]'
# shaders: una sola compilación y arranque
Select-String build2\logs\sessions\*.log -Pattern '\[precompile\]'   # una vez 'built (N s)'
```

<a id="e34"></a>
## E34 · Carácter extraño en un texto: `código` salía como `c༽igo`

- **Área**: `port\ui_new.inc` (créditos) y cualquier literal con `\x00XX`.
- **Síntoma**: la línea de créditos mostraba `Parte del c༽igo procede…` en lugar de `código`.
- **Causa raíz**: en C/C++ las secuencias `\x` son **greedy**: `\x00F3` seguido de `d` se lee como
  `\x00F3d` (U+0F3D `༽`), no como `ó` + `d`.
- **Solución aplicada**: escribir el carácter **directo** (`ó`, archivo en UTF-8 con `/utf-8`) o cerrar
  la cadena (`L"…c\x00F3" L"digo…"`).
- **Verificación**: leer el texto ancho del exe y buscar la cadena correcta:
  `Parte del código procede de Ascension-R`.
- **Lección**: nunca poner `\x00XX` justo antes de un dígito hexadecimal (`0-9a-f`); y al traducir,
  usar el carácter literal.

<a id="e35"></a>
## E35 · Discos y anillos descolocados por doble escala DPI

- **Área**: Launcher/UI.
- **Síntoma**: Círculos y anillos «fantasma» en posiciones erróneas por las páginas.
- **Causa raíz**: `disc`/`ring` multiplicaban la posición por `s_px` y el render target de D2D ya aplica el DPI: doble escala.
- **Solución aplicada**: Usar DIPs crudos en `disc`/`ring` (sin `s_px`).
- **Archivos**: port/launcher.cpp.
- **Verificación**: Capturas de todas las páginas sin círculos sueltos.
- **Lección**: El render target D2D aplica la escala DPI; multiplicarla otra vez descoloca la geometría.

<a id="e36"></a>
## E36 · No compila: `D2D1::RoundedRect` con seis argumentos

- **Área**: Launcher/UI.
- **Síntoma**: Error de compilación al construir un rectángulo redondeado.
- **Causa raíz**: La sobrecarga `D2D1::RoundedRect(l,t,r,b,rx,ry)` no existe en la API de D2D1.
- **Solución aplicada**: Construir `D2D1::RectF` y llamar `RoundedRect(rect, rr, rr)`; encapsulado en `round_fill`/`round_frame`.
- **Archivos**: port/launcher.cpp.
- **Verificación**: Compilación exit 0 y bordes redondeados correctos en pantalla.
- **Lección**: Usar siempre los helpers del launcher en vez de la API cruda.

<a id="e37"></a>
## E37 · El SHA-256 del ejecutable se cortaba

- **Área**: Launcher/ACERCA DE.
- **Síntoma**: El hash de 64 caracteres aparecía truncado en ACERCA DE.
- **Causa raíz**: La columna de valores era demasiado estrecha para un SHA-256.
- **Solución aplicada**: El hash en su propia etiqueta y un párrafo a todo el ancho (`about_para`); el resto de datos en pares etiqueta/valor.
- **Archivos**: port/ui_new.inc (`about_extra`).
- **Verificación**: Captura con las 64 cifras visibles, comparadas con `Get-FileHash`.
- **Lección**: Los datos largos necesitan su propio renglón; no forzarlos en una columna.

<a id="e38"></a>
## E38 · El scroll no llegaba al final (capturas)

- **Área**: Launcher/ACERCA DE.
- **Síntoma**: Con la rueda no se alcanzaba el pie de ACERCA DE para revisarlo.
- **Causa raíz**: La captura moviendo la rueda es poco fiable (aceleración del ratón).
- **Solución aplicada**: Hook `GOWA_UI_SCROLL9=1`: arranca la página desplazada al final, solo para capturas.
- **Archivos**: port/ui_new.inc.
- **Verificación**: Captura final con licencia y créditos visibles.
- **Lección**: Para capturas, dejar un hook determinista en vez de depender del ratón.

<a id="e39"></a>
## E39 · Los créditos pasaban a símbolos al cambiar de idioma

- **Área**: i18n.
- **Síntoma**: Al cambiar de idioma, las cuatro líneas de créditos mostraban símbolos, en todos los idiomas.
- **Causa raíz**: El array de créditos era `static` y guardaba punteros de `i18n_tr`, que apuntan dentro de `g_text`; `i18n_init` vacía el mapa y los punteros quedaban colgando.
- **Solución aplicada**: Quitar `static`: las cuatro líneas se resuelven en cada dibujo.
- **Archivos**: port/ui_new.inc (créditos), port/i18n.cpp.
- **Verificación**: Siete cambios de idioma seguidos por el chip real (en→es→pt-BR→fr→de→it→auto→en) sin símbolos.
- **Lección**: `i18n_tr` no devuelve copias: nunca cachear sus punteros entre llamadas.

<a id="e40"></a>
## E40 · El panel F1 no seguía la identidad ni los idiomas

- **Área**: Launcher/F1.
- **Síntoma**: Georgia en el título, textos fijos en español, valores crudos (`on`/`off`) y descripción cortada.
- **Causa raíz**: El panel se escribió antes de la identidad del launcher y sin i18n.
- **Solución aplicada**: Cinzel incrustada (RCDATA 103), paleta del launcher, rótulos/descripciones desde `opt.*`, valores con nombre (`panel.val.*`), claves `panel.*` propias y descripción con `text_wrap`.
- **Archivos**: port/ingsettings.cpp, locale/*.lang.
- **Verificación**: En juego; capturas del panel en es, en, de y fr.
- **Lección**: Reutilizar las claves `opt.*` del launcher evita traducir dos veces lo mismo.

<a id="e41"></a>
## E41 · El panel F1 salía sin traducir con `--no-launcher`

- **Área**: Launcher/F1.
- **Síntoma**: Arrancando el juego sin el launcher, el panel F1 y los avisos caían a los respaldos.
- **Causa raíz**: Con `--no-launcher` nadie llama a `i18n_init`.
- **Solución aplicada**: `i18n_init(ps3_settings_str("launcher","language",…))` al abrir el panel; en el backend, `gowa_i18n_init` perezoso para avisos e indicador.
- **Archivos**: port/ingsettings.cpp, port/i18n.cpp (`gowa_i18n_init`), backend.
- **Verificación**: En juego sin launcher y con `GOWA_LAUNCHER_LANGUAGE=es`.
- **Lección**: Todo subsistema que pinte texto debe asegurar i18n, no asumirlo.

<a id="e42"></a>
## E42 · El aviso de Escape salía borroso

- **Área**: Overlay/Escape.
- **Síntoma**: Texto poco nítido y aviso pequeño en 4K.
- **Causa raíz**: El aviso se dibujaba en el lienzo del overlay de 640×480 con unidad `0,75·font_px` (tope 30) y se estiraba al presentar.
- **Solución aplicada**: Lienzo del overlay a 1280×960 (`OV_W`/`OVD_H`) y unidad `1,2·font_px` (tope 46): el aviso llega a 1242 px y el texto se pinta a ~44 px, 1:1.
- **Archivos**: ps3recomp/libs/video/rsx_d3d12_backend.c (`OV_W`, `OVD_H`, `ovd_render`).
- **Verificación**: En juego; detalle ampliado del aviso con el texto nítido.
- **Lección**: La nitidez del overlay depende de la resolución del lienzo, no del tamaño de la fuente.

<a id="e43"></a>
## E43 · Glifos PlayStation con mando Xbox

- **Área**: Overlay/Escape.
- **Síntoma**: El pie mostraba ✕/○ aunque el mando conectado fuera de Xbox.
- **Causa raíz**: Los glifos estaban fijos en estilo PlayStation.
- **Solución aplicada**: Familia del mando por la regla del juego (`gowa_textures_xbox_icons` vía puente C `gowa_ui_xbox_icons`): con Xbox, discos **A** verde y **B** rojo con la letra dentro; con PlayStation, ✕/○.
- **Archivos**: ps3recomp/libs/video/rsx_d3d12_backend.c (`ovd_glyph`), port/launcher.cpp.
- **Verificación**: En juego con mando Xbox (A/B); la rama PlayStation validada por el usuario.
- **Lección**: Todo glifo de botón debe seguir la familia del mando conectado.

<a id="e44"></a>
## E44 · Los avisos estaban en inglés fijo y con el estilo viejo

- **Área**: Overlay/Avisos.
- **Síntoma**: «Borderless fullscreen», «Compiling shaders»… en inglés y con caja negra cuadrada.
- **Causa raíz**: Los textos eran literales del código.
- **Solución aplicada**: Claves `toast.*` (8) e `ind.*` (2) en 6 idiomas; caja redondeada de carbón con filete oro y texto crema; i18n perezoso y copia a buffer propio.
- **Archivos**: ps3recomp/libs/video/rsx_d3d12_backend.c (`ov_render`, `ovl_i18n_once`).
- **Verificación**: En juego: F10 con el launcher en es y en en.
- **Lección**: El texto del overlay también es UI y se traduce.

<a id="e45"></a>
## E45 · El panel GC mostraba «GC Â· RENDIMIENTO»

- **Área**: Overlay/Panel GC.
- **Síntoma**: El separador «·» y las tildes salían como `Â·` / `Ã©`.
- **Causa raíz**: El texto es UTF-8 y se pintaba con `ExtTextOutA` (ANSI).
- **Solución aplicada**: `ovs_put`/`ovs_width` convierten a wide (`MultiByteToWideChar`) y usan `ExtTextOutW`.
- **Archivos**: ps3recomp/libs/video/rsx_d3d12_backend.c (`ovs_put`, `ovs_width`).
- **Verificación**: En juego: «GC · RENDIMIENTO» correcto.
- **Lección**: En el backend, pintar texto siempre en wide; ANSI rompe acentos y «·».

<a id="e46"></a>
## E46 · Al volver del oculto se pintaba el tamaño anterior

- **Área**: Overlay/Panel GC.
- **Síntoma**: Al pasar de oculto a mínimo se veía un instante el panel grande antes del nuevo.
- **Causa raíz**: La imagen del panel queda en memoria y el presentador la pintaba antes de que el hilo del panel rehiciera la nueva.
- **Solución aplicada**: Etiquetar la imagen con su modo (`s_ovs_mode_img`) y no pintarla si no coincide con el tamaño actual.
- **Archivos**: ps3recomp/libs/video/rsx_d3d12_backend.c (`ovs_copy`, `ov_render_panel`).
- **Verificación**: Ráfaga de 6 capturas en la transición oculto→mínimo: ninguna muestra el panel viejo.
- **Lección**: Con doble búfer entre hilos, la imagen debe viajar con su estado.

<a id="e47"></a>
## E47 · El panel GC ocupaba demasiado y no tenía tamaños

- **Área**: Overlay/Panel GC.
- **Síntoma**: Un único tamaño grande en pantalla, sin opción de mostrar solo el rendimiento.
- **Causa raíz**: El tamaño derivaba solo de `font_px`.
- **Solución aplicada**: Cuatro tamaños (**mínimo** = solo lecturas + gráfico, compacto, normal, grande) y **ocultar** en el mismo ciclo de F10; escalas 0,62/0,72/0,85/1,0 × 4/5, con recorte si no cabe en el lienzo 900×1150.
- **Archivos**: ps3recomp/libs/video/rsx_d3d12_backend.c (`s_ovn_size`, `ov_render_panel`, handler de F10).
- **Verificación**: En juego los cinco estados: normal, grande, oculto, mínimo y compacto.
- **Lección**: El panel debe convivir con el HUD; el mínimo es la opción útil para jugar.

<a id="e48"></a>
## E48 · `[copy-tex]` fuerza un vaciado del lote cada fotograma (PENDIENTE)

- **Área**: Render/Texturas.
- **Síntoma**: Parpadeos de texturas.
- **Evidencia**: 60–70 eventos por segundo, con ~697 registros esperando; primer evento en la línea 2357 del log del portable v0.1.7.
- **Causa probable**: Una subida de textura pisa una textura que aún leen dibujos pendientes; el puerto fuerza «read records first» y rompe el batching cada frame.
- **Plan**: Identificar la textura/registro implicados y si el parpadeo coincide con sus eventos; valorar doble búfer de esa textura.
- **Estado**: PENDIENTE — analizado en `docs/notes/2026-12-05-analisis-portable-v0.1.7.md` (2026-12-05).

<a id="e49"></a>
## E49 · `[rt-feedback] op 983` lee su propio render target (PENDIENTE)

- **Área**: Render/RT.
- **Síntoma**: Parpadeo o estela en un efecto.
- **Evidencia**: `op 983 unit 3 reads its own target 0x1D90000`; pico inicial de 32.636–49.914/s y luego 60/s.
- **Causa probable**: Un dibujo muestrea el RT en el que dibuja; el puerto copia el RT (1,1 MB, 1280×720) y el efecto lee una copia.
- **Plan**: Identificar el dibujo 983 (¿FMV/UI?) y decidir si el feedback es legítimo o hay que emularlo de otra forma (RT_FEEDBACK).
- **Estado**: PENDIENTE — analizado en `docs/notes/2026-12-05-analisis-portable-v0.1.7.md` (2026-12-05).

<a id="e50"></a>
## E50 · Cargas de texturas de 4–16 s y pop-in (PENDIENTE)

- **Área**: VRAM/Texturas.
- **Síntoma**: «Tarda en cargar las texturas» y texturas que aparecen tarde.
- **Evidencia**: 25 cargas de 4,0–15,7 s (≈152 s); el gestor mueve 55 MB–1,4 GB por carga; pool al 100 % (`room left 0,2 MB`), 6–63 MB de huecos, hasta 43 trims.
- **Causa probable**: El pool de texturas emulado (memoria RSX) está al límite y compacta constantemente.
- **Plan**: Revisar tamaño/evicción del pool y el umbral de compactación; medir las mismas cargas antes y después.
- **Estado**: PENDIENTE — analizado en `docs/notes/2026-12-05-analisis-portable-v0.1.7.md` (2026-12-05).

<a id="e51"></a>
## E51 · Fallos de audio en sesiones largas (PENDIENTE)

- **Área**: Audio/SPU.
- **Síntoma**: Cortes o glitches de audio.
- **Evidencia**: Dispositivo estéreo 2 canales con el juego en 6 (downmix); búfer 2.880 frames (60 ms), cola 30 ms; 24 bloques SPU interpretados (hasta 28,9 M llamadas; 1,7–1,9 M reales); `[mfc-list] STALL` ×32. Sin errores de audio en el log.
- **Causa probable**: Hipótesis: mezclador en la SPU ejecutado por intérprete + inanición durante las ventanas de carga; agravado por el downmix y `steady_audio`.
- **Plan**: Telemetría de xruns; medir con `SPU_INTERP_STATS`; revisar el búfer de 60 ms; comprobar si el fallo cae en las cargas grandes.
- **Estado**: PENDIENTE — analizado en `docs/notes/2026-12-05-analisis-portable-v0.1.7.md` (2026-12-05).

<a id="e52"></a>
## E52 · Nitidez: 1440p estirado a 4K en el present (PENDIENTE)

- **Área**: Render/Escalado.
- **Síntoma**: Imagen blanda o inestable.
- **Evidencia**: `scaler output: 2560x1440 into a 3840x2160 window (stretched at present)`; `output_resolution=2560x1440` con ventana borderless 4K.
- **Causa probable**: Cadena de tres escalados: 1280×720 → 1920×1080 (render_scale 1,5) → FSR 1 → 2560×1440 → stretch → 3840×2160.
- **Plan**: Alinear `output_resolution` con la ventana (o `auto`) y comparar; es configuración, no código.
- **Estado**: PENDIENTE — analizado en `docs/notes/2026-12-05-analisis-portable-v0.1.7.md` (2026-12-05).

<a id="e53"></a>
## E53 · Repack de la caché de shaders de 22,4 s (PENDIENTE)

- **Área**: Shaders.
- **Síntoma**: Pico de CPU en segundo plano durante la partida.
- **Evidencia**: `shader cache packed (the journal has grown): … 131,9 MB in 18,0 MB, 22,4 s`.
- **Causa probable**: El journal crece al compilar shaders nuevos y se compacta entero.
- **Plan**: Ver si el repack se puede trocear o programar en pausa.
- **Estado**: PENDIENTE — analizado en `docs/notes/2026-12-05-analisis-portable-v0.1.7.md` (2026-12-05).

<a id="e54"></a>
## E54 · Reinicios del anillo residente y lotes a conversión CPU (PENDIENTE)

- **Área**: Vértices.
- **Síntoma**: Geometría resubida; posible tirón.
- **Evidencia**: `[vtx-kept]` 27 reinicios del anillo (224 MB + 100 MB); 32.768 fills; 906 lotes a `index buffer full`.
- **Causa probable**: El anillo residente se queda corto para el flujo del título; el index buffer llena y cae a la conversión por CPU.
- **Plan**: Medir si los reinicios coinciden con tirones; revisar `VP_MAX_INDICES` y el tamaño del anillo.
- **Estado**: PENDIENTE — analizado en `docs/notes/2026-12-05-analisis-portable-v0.1.7.md` (2026-12-05).

<a id="e55"></a>
## E55 · `[VPFB] fallback proj` en algunos dibujos (PENDIENTE)

- **Área**: Render/Vértices.
- **Síntoma**: Posible deformación en 6 dibujos.
- **Evidencia**: `[VPFB] fallback proj on draw slot … (c00≈-0,196)`.
- **Causa probable**: El puerto sustituye la matriz de proyección cuando el caso no encaja.
- **Plan**: Revisar el caso y confirmar que no deforma la geometría.
- **Estado**: PENDIENTE — analizado en `docs/notes/2026-12-05-analisis-portable-v0.1.7.md` (2026-12-05).

<a id="e56"></a>
## E56 · `cellSaveData` stat callback error -4 (PENDIENTE)

- **Área**: Guardado.
- **Síntoma**: Fallos al consultar el guardado.
- **Evidencia**: 3 líneas `[cellSaveData] stat callback returned error -4`; 403 líneas de save data.
- **Causa probable**: Por confirmar (¿directorio PROFDATA?).
- **Plan**: Reproducir con un guardado nuevo y revisar el directorio.
- **Estado**: PENDIENTE — analizado en `docs/notes/2026-12-05-analisis-portable-v0.1.7.md` (2026-12-05).

<a id="e57"></a>
## E57 · Nueve inicializaciones de idioma al arrancar (PENDIENTE)

- **Área**: Launcher/Arranque.
- **Síntoma**: El arranque recorre varios idiomas.
- **Evidencia**: `[i18n] selected=en → es → pt-BR → fr → de → it → auto×3` en el log del portable.
- **Causa probable**: Por confirmar: ¿clics de idioma al inicio o algo que recorre todos?
- **Plan**: Confirmar si fue manual; si no, revisar el arranque del launcher.
- **Estado**: PENDIENTE — analizado en `docs/notes/2026-12-05-analisis-portable-v0.1.7.md` (2026-12-05).
