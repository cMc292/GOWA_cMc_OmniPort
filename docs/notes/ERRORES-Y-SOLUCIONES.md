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


