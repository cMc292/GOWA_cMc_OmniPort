# Base de conocimiento — sesión «build v0.1.8»

> **Para qué sirve.** Esta es la puerta de entrada para la sesión **build v0.1.8**: recoge el
> protocolo de trabajo, el mapa del proyecto, el entorno, los hooks de depuración, **todo lo que se
> resolvió en la sesión anterior** («Estética del launcher notas» / build2) y **el backlog** de
> errores conocidos del portable v0.1.7, con su causa raíz y su plan.
>
> **Cómo leerla.** Si vienes a arreglar un error: apartado 8 (base de errores) y apartado 9
> (backlog). Si vienes a tocar UI/idiomas: apartados 5–8. Si vienes a publicar: apartado 10.

---

## 0. Índice

| # | Sección |
|---|---|
| 1 | Estado de partida (v0.1.7) |
| 2 | Protocolo de trabajo (reglas de oro) |
| 3 | Mapa del proyecto |
| 4 | Entorno, compilación y verificación |
| 5 | Hooks de depuración |
| 6 | i18n: reglas y trampas |
| 7 | Identidad visual del launcher (tokens) |
| 8 | **Base de errores** (canónica: E01 … E57) |
| 9 | **Backlog v0.1.8** (E48 … E57, pendientes) |
| 10 | Zonas protegidas y publicación |
| 11 | Anexos |

---

## 1. Estado de partida (v0.1.7)

| Dato | Valor |
|---|---|
| Versión | `0.1.7` (`port/version.h` → `GOWA_RELEASE_VERSION`) |
| Ejecutable publicado | 2026-12-05 00:03:17 · **106.208.256 bytes** · SHA-256 `B5F180C495BB8D51C951BF05BCFDDB29786631B0620FD25EAB6E3A20DB0A36BB` |
| Build reportada por el propio juego | `port v0.1.6-129-gfd3bbd9c-dirty` — **el exe salió de un árbol sucio** (no reproducible desde un tag). Anotarlo para v0.1.8 |
| Idiomas | 6 locales (`es`, `en`, `de`, `fr`, `it`, `pt-BR`), **925 claves** por locale al cierre de esta sesión (`scripts/check_locale.py` falla si hay paridad rota) |
| Overlay del juego | lienzo **1280×2462** (`OV_W=1280`; `OV_H` = 96 + 1150 + 96 + 160 + 960), panel de rendimiento **900×1150** (`OVS_W/OVS_H`) |
| Repositorio | <https://github.com/cMc292/GOWA_cMc_OmniPort> |

Distribución: `portable.txt` + `mods/` + `AVISO-LEGAL.txt` + `LICENSES/` + `recomplauncher.json`;
**nunca** `GOWA.elf`, cachés de shaders ni archivos del juego.

---

## 2. Protocolo de trabajo (reglas de oro)

Estas reglas no se negocian; vienen de `REGLAS.md`/`CLAUDE.md` y de la disciplina de esta sesión.

1. **Diagnóstico → diff exacto → «ok» → compilar → verificar en log *y* en pantalla.** Un cambio
   por zona; nada de refactors oportunistas.
2. **No tocar** sin permiso explícito: FSR/XeSS/FG, cadena de swap, `CMakeLists.txt`,
   `.vcxproj` y el **overlay de cristal** (el panel de rendimiento). Si el usuario lo pide
   expresamente, se puede, pero acotando el diff a su función de dibujo.
3. **Nunca** restaurar backups completos: se revierte solo el cambio concreto.
4. **Respetar las ediciones del usuario**: si editó un archivo, su versión manda. Releer antes de
   editar (suele haber otra sesión trabajando en los mismos archivos).
5. **Verificar de verdad**: compilación con `exit 0`, log sin errores nuevos y captura de pantalla
   del resultado. Un «debería funcionar» no vale.
6. **Documentación viva**: cuando se resuelve algo que alguien podría reintroducir, se anota en la
   base de errores (apartado 8).

---

## 3. Mapa del proyecto

| Archivo | Responsabilidad |
|---|---|
| `port/ui_new.inc` | Toda la UI nueva del launcher (≈2.100 líneas). Páginas, dispatch por índice, scroll, `new_nav`, `new_bar`, panel de mando, tarjetas de trofeos, **ACERCA DE** (`about_*`, `about_extra`), enlaces (`H_NEW_LINK`, `new_open`) |
| `port/launcher.cpp` | Ventana, D2D/DWrite, `s_tf_nav`, primitivas `fill/frame/round_fill/disc/ring`, `pad_live_poll`, `WM_TIMER` w=4, dispatcher de clics (`H_NEW_*`), wrapper `gowa_ui_xbox_icons()` |
| `port/loading_screen_modern.inc` + `port/loading_screen.cpp` | Ventana de compilación de shaders (GDI) con la identidad del launcher |
| `port/ingsettings.cpp` | **Panel de ajustes en juego (F1)**: hilo propio, dibujo GDI, navegación teclado/mando, `--panel-preview` |
| `ps3recomp/libs/video/rsx_d3d12_backend.c` | Backend D3D12: presentación, escalado, overlay (avisos, panel F10, aviso de Escape), caché de shaders, texturas y el anillo de vértices |
| `ps3recomp/libs/system/sys_dialog.c` | Lógica de la pregunta del sistema (ESC); el dibujo vive en el backend (`ovd_render`) |
| `port/i18n.cpp/.h` | `i18n_init/i18n_tr`, mapa de textos, wrappers C `gowa_i18n_tr` y `gowa_i18n_init` |
| `locale/*.lang` | Textos (UTF-8 sin BOM, `clave=valor`), 925 claves × 6 |
| `scripts/check_locale.py` | Paridad de claves entre los 6 idiomas |
| `scripts/check_errors_db.py` | Coherencia de la base de errores (MD ↔ CSV, anclas) |
| `scripts/README-portable.template.md` | Plantilla del README del paquete; el empaquetador rellena `{{VERSION}}`, `{{EXE_SHA256}}`, `{{DATE}}` |
| `docs/notes/` | Documentación: base de errores, release notes, guía de publicación, ACERCA DE, esta base y sus anexos |

---

## 4. Entorno, compilación y verificación

> **v0.1.8:** se compila en el árbol **`build_v0.1.8`** con `GOWA_BUILD_DIR=build_v0.1.8`; `build2`
> es la referencia congelada de v0.1.7 (guarda el exe publicado) y **no** se recompila.

### Compilar

```powershell
Get-Process GOWA-cMc -ErrorAction SilentlyContinue | Stop-Process -Force
# vcvars64 + cmake dentro de un cmd /c (el log a un archivo; Select-String dentro de cmd /c falla)
cmd /c "call ""<vcvars64.bat>"" >nul && ""<cmake.exe>"" --build <repo>\build2 --config Release > <log> 2>&1"
```

### Validaciones antes de commitear

```powershell
python <repo>\scripts\check_locale.py      # 925×6, sin duplicados
python <repo>\scripts\check_errors_db.py   # base de errores coherente y anclas presentes
Copy-Item <repo>\locale\*.lang <repo>\build2\locale\ -Force
```

### Capturas sin arrancar el juego

| Qué | Cómo |
|---|---|
| Panel de F1 | `GOWA-cMc.exe --panel-preview C:\ruta\panel.bmp` (1000×640; `GOWA_LAUNCHER_LANGUAGE=es` elige idioma) |
| Ventana de carga | `GOWA-cMc.exe --loading-preview <carpeta>` (escribe 7 BMP de los estados) |
| Página del launcher | `GOWA_UI_PAGE=<0..10>` al arrancar; `GOWA_UI_SCROLL9=1` lleva ACERCA DE al final (capturas) |

### Verificar en juego

- La tecla F1/F10/ESC se inyecta con `keybd_event` (el panel sondea `GetAsyncKeyState`, un
  `PostMessage` **no** sirve).
- **El juego debe lanzarse dentro de un trabajo que permanezca vivo**: si el shell que lo lanzó
  termina, el árbol de procesos se mata y el juego desaparece. Patrón usado: `Start-Process` y luego
  esperar a un fichero centinela.
- En el backend: `[rt-feedback]`, `[copy-tex]`, `[vram]`, `[vtx-kept]`, `[VPFB]`, `[spu-int]`,
  `[mfc-list]`, `[missed]` son diagnósticos de solo lectura; sirven para medir sin tocar código.

---

## 5. Hooks de depuración (variables de entorno y argumentos)

| Hook | Efecto |
|---|---|
| `GOWA_LAUNCHER_LANGUAGE=<código>` | Fuerza el idioma del launcher/overlay (anula el `.ini`) |
| `GOWA_UI_PAGE=<0..10>` | Abre el launcher en esa página (0 HOME … 8 TROFEOS, 9 ACERCA DE, 10 LOG) |
| `GOWA_UI_SCROLL9=1` | Desplaza ACERCA DE al final (capturas) |
| `GOWA_PAD_DEBUG_BITS=<máscara>` | Dibuja bits de mando para depurar el panel de CONTROLES |
| `--panel-preview <bmp>` | Panel F1 a BMP sin juego |
| `--loading-preview <dir>` | Ventana de carga a 7 BMP sin compilar shaders |
| `--set seccion.clave=valor` | Escribe un ajuste en el `.ini` desde la línea de comandos |
| `RT_FEEDBACK` (0/1/2) | Cambia cómo se resuelve la lectura del RT en el que se dibuja (diagnóstico) |
| `SPU_INTERP_STATS=<s>` | Cuánto código SPU se ejecuta interpretado, por imagen |
| `D3D12_IQ=1` | Vacía la cola del debug layer tras cada present (diagnóstico) |

---

## 6. i18n: reglas y trampas

1. **`i18n_tr()` devuelve un puntero DENTRO del mapa** (`g_text`), y `i18n_init()` hace
   `g_text.clear()`. **Nunca cachear** esos punteros entre llamadas (arrays `static`, structs
   estáticos…). Fue el error E39.
2. **El texto del overlay es UTF-8**: `ovs_put`/`ovs_width` convierten a wide y usan
   `ExtTextOutW`. Un `ExtTextOutA` con «·» o «é» muestra «Â·»/«Ã©». Fue el error E45.
3. **GDI ANSI vs consola**: `Get-Content` de PowerShell 5.1 muestra mojibake con archivos UTF-8
   correctos. Para comprobar de verdad: leer con `[System.Text.Encoding]::UTF8`.
4. **Nunca `\uXXXX` literal** en las ediciones de `.lang`: van caracteres reales (`Ü`, `À`, `ñ`).
5. **`check_locale.py` antes de copiar**; el `.ini` cae a `en.lang` si falta una clave, y los
   respaldos del código pueden estar desactualizados.
6. **Idioma en la partida**: el panel F1 y los avisos llaman a `i18n_init()` (perezoso) porque con
   `--no-launcher` nadie lo inicializa. Fue el error E41.
7. Claves reutilizables: el panel F1 usa `opt.<sección>.<clave>.label/.desc` (las mismas del
   launcher). Solo lo propio del panel vive en `panel.*`.

---

## 7. Identidad visual del launcher (tokens)

| Token | Valor |
|---|---|
| Fondo | `#0D0F12` · panel `#1A1E24` · campo `#141A20` · línea `#2A3038` |
| Rojo | `#9E1B1E` (acento) · `#6E1216` (banda) · `#D94A46` (texto rojo) |
| Oro | `#D97724` · oro alto `#F2A93B` |
| Texto | crema `#EAE6DF` · secundario `#8C929A` · descripción `#7D838B` |
| Tipografía | **Cinzel** (recurso RCDATA **103**, incrustada) para títulos; **Bahnschrift** (respaldo Segoe UI) para cuerpo |
| Radios | 8 / 12 / 15 según chip y panel; filete dorado de 1,5 px; bandas con el rojo `#6E1216` |
| Panel F1 | caja 1000×640, `--panel-preview` para revisarlo |
| Overlay | aviso, toasts y panel GC comparten esta paleta: carbón + oro + crema |

La Cinzel se carga con `AddFontMemResourceEx` desde el RCDATA 103 (`face_display()` en
`ingsettings.cpp`, `ovd_head_face()` y `ovs_title_face()` en el backend).

---

## 8. Base de errores (canónica)

**La base canónica es [`ERRORES-Y-SOLUCIONES.md`](ERRORES-Y-SOLUCIONES.md)**, con su gemelo para
máquinas [`errores.csv`](errores.csv) y el validador `scripts/check_errors_db.py` (debe salir
`exit 0`; comprueba MD ↔ CSV, 9 columnas, estados y que las anclas citadas siguen existiendo).
**No se borran entradas; los IDs no se reutilizan.** Estado actual: **57 entradas (E01…E57)**.

**Añadidas en la sesión build2 (2026-12-04/05):**

| ID | Área | Síntoma |
|---|---|---|
| E35 | Launcher/UI | Discos y anillos descolocados por doble escala DPI |
| E36 | Launcher/UI | No compila: `D2D1::RoundedRect` con seis argumentos |
| E37 | Launcher/ACERCA DE | El SHA-256 del ejecutable se cortaba |
| E38 | Launcher/ACERCA DE | El scroll no llegaba al final (capturas) |
| E39 | i18n | Los créditos pasaban a símbolos al cambiar de idioma |
| E40 | Launcher/F1 | El panel F1 no seguía la identidad ni los idiomas |
| E41 | Launcher/F1 | El panel F1 salía sin traducir con `--no-launcher` |
| E42 | Overlay/Escape | El aviso de Escape salía borroso |
| E43 | Overlay/Escape | Glifos PlayStation con mando Xbox |
| E44 | Overlay/Avisos | Avisos en inglés fijo y con el estilo viejo |
| E45 | Overlay/Panel GC | El panel mostraba «GC Â· RENDIMIENTO» |
| E46 | Overlay/Panel GC | Al volver del oculto se pintaba el tamaño anterior |
| E47 | Overlay/Panel GC | Ocupaba demasiado y no tenía tamaños |

**Lecciones transversales** (están también en cada entrada):

- `i18n_tr` no devuelve copias: no cachear punteros (E39).
- El overlay pinta en wide: nunca `ExtTextOutA` con acentos (E45).
- La nitidez del overlay depende de la resolución del lienzo (E42).
- Con doble búfer entre hilos, la imagen viaja con su estado (E46).
- Un cambio por zona y verificación en pantalla; compilar pronto.

---

## 9. Backlog v0.1.8 (entradas PENDIENTES de la base)

> Detalle con números de línea del log: [`2026-12-05-analisis-portable-v0.1.7.md`](2026-12-05-analisis-portable-v0.1.7.md).
> Estas diez entradas ya están dadas de alta en la base como **PENDIENTE** para que se cierren con
> su propio ID cuando se resuelvan.

| ID base | Síntoma | Causa probable | Primer paso |
|---|---|---|---|
| **E48** | Parpadeos de texturas | `[copy-tex]` 60–70/s con ~697 registros: vaciado del lote cada fotograma | Identificar textura/registro y si el parpadeo coincide |
| **E49** | Parpadeo/estela en un efecto | `[rt-feedback] op 983` 60/s: un dibujo lee su propio RT (se copia) | Aislar el `op 983` con `RT_FEEDBACK` |
| **E50** | «Tarda en cargar texturas» / pop-in | Pool al 100 %: 25 cargas de 4–16 s moviendo 55 MB–1,4 GB | Revisar tamaño/evicción del pool |
| **E51** | Fallos de audio | Downmix 6→2, búfer 60 ms y **24 bloques SPU interpretados** (hasta 28,9 M llamadas) | `SPU_INTERP_STATS` + telemetría de xruns |
| **E52** | Falta de nitidez | 1440p estirado a 4K en el present (`output_resolution` 2560×1440 con ventana 4K) | Alinear salida con la ventana y comparar |
| **E53** | Pico de CPU | Repack de la caché de shaders de **22,4 s** | Ver si se puede trocear |
| **E54** | Geometría resubida | `[vtx-kept]` 27 reinicios; 906 lotes a conversión CPU | Medir coincidencia con tirones |
| **E55** | Posible deformación | `[VPFB] fallback proj` en 6 dibujos | Revisar el caso |
| **E56** | Fallo al consultar guardado | `cellSaveData` stat error -4 | Reproducir con guardado nuevo |
| **E57** | Arranque raro | 9 `i18n_init` seguidos al inicio | Confirmar si fue manual |

**Pendientes menores de UI** (no están en la base; anotar si se abordan):

- El panel F1 muestra **`0,5`** crudo en «Resolución de sombras» (candidato: `panel.val.0.5` → «½»).
- El título de la ventana del panel F1 («Ajustes · F1») sigue fijo en español (ventana de
  herramienta, no se ve).
- Coste de memoria del overlay tras el rediseño: lienzo 1280×2462 → 12.605.440 B (**≈12,0 MiB**) por
  fotograma, ×3 en vuelo.

---

## 10. Zonas protegidas y publicación

**Protegidas** (no tocar sin permiso explícito): FSR/XeSS/FG, cadena de swap, `CMakeLists.txt`,
`.vcxproj` y el **overlay de cristal** (panel de rendimiento). El aviso de Escape y los *toasts*
comparten backend pero **no** son zona protegida; el panel F10 sí lo era y se rediseñó **con
permiso explícito**, acotando el diff a su función de dibujo.

**Publicación** (resumen; detalle en [`2026-12-04-sesion-publicacion-releases.md`](2026-12-04-sesion-publicacion-releases.md)):

1. `check_locale.py` + `check_errors_db.py` en verde y copiar `locale\` a `build2\locale\`.
2. Commitear (el empaquetador exige árbol limpio → **v0.1.8 debe salir de un árbol limpio**, no
   como v0.1.7).
3. `python <work>\lang-tools\build_pkg.py` → ZIP en `dist\`; `SHA256SUMS-vX.Y.Z.txt`.
4. `git tag vX.Y.Z` + `git push`; release con el ZIP, el checksums y
   `docs\notes\RELEASE-NOTES-vX.Y.Z.md` como cuerpo (`gh release create --notes-file`).
5. Verificar el ZIP descargado desde la página del release.

---

## 11. Anexos

| Documento | Contenido |
|---|---|
| [`ERRORES-Y-SOLUCIONES.md`](ERRORES-Y-SOLUCIONES.md) · [`errores.csv`](errores.csv) | **Base canónica de errores y soluciones** (57 entradas) |
| [`2026-12-05-build2-resuelto.md`](2026-12-05-build2-resuelto.md) | Acta de la sesión build2: qué se hizo, en qué orden y con qué verificación |
| [`2026-12-05-analisis-portable-v0.1.7.md`](2026-12-05-analisis-portable-v0.1.7.md) | Análisis profundo del log del portable v0.1.7 (31 min de juego) |
| [`RELEASE-NOTES-v0.1.7.md`](RELEASE-NOTES-v0.1.7.md) | Cuerpo del release publicado |
| [`2026-12-04-sesion-publicacion-releases.md`](2026-12-04-sesion-publicacion-releases.md) | Guía operativa de publicación |
| [`ACERCA DE.md`](ACERCA%20DE.md) | Texto fuente de la página ACERCA DE |

> **Mantenimiento.** Al cerrar un error en v0.1.8: añadirlo a `ERRORES-Y-SOLUCIONES.md` y
> `errores.csv` con el siguiente ID libre (`E58`, `E59`…), su ancla en `check_errors_db.py` y su
> verificación; pasar la entrada correspondiente de PENDIENTE a RESUELTO en el CSV. Esta base solo
> resume y enlaza.
