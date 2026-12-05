# Auditoría del port frente al proyecto de referencia
### GOWA_cMc_OmniPort · v0.1.7 · 2026-12-04

> **Objetivo**: medir con evidencia qué es nuestro, qué es de la referencia y cuánto nos hemos
> alejado, para dar a Ascension‑R **solo el crédito necesario** (el que exige su licencia) sin
> sobre‑mencionarla en el producto.
>
> **Método**: lectura del árbol, `git` (184 commits), comparación por hash con el clon de
> Ascension‑R 0.4.1 (`reference\investigación\Ascension-R-main`), conteo de líneas por
> directorio, auditoría de licencias y de menciones en la UI y en el binario.
> Nada se modificó durante la auditoría.

---

## 1. Resumen ejecutivo

| Pregunta | Respuesta medida |
|---|---|
| ¿Es este port un «port de Ascension‑R»? | **Es un fork de Ascension‑R 0.4.1 con la capa de launcher/UI/tooling reescrita** — no un port desde cero. Su `LICENSE` es **byte a byte** el de Ascension‑R (MIT © 2026 Ryan Bagas). |
| ¿Cuánto del árbol es motor de terceros? | `ps3recomp` vendorizado: **303.845 líneas** (76 % de los archivos versionados). Modificado por nosotros: **~2.894 líneas (≈1 %)**. |
| ¿Cuánto es código generado? | **3,47 millones de líneas** (`recompiled\` 2,80 M + `spu\` 0,67 M), salida de `ppu_lifter.py`/`spu_lifter.py` de ps3recomp. No es nuestro. |
| ¿Cuánto código propio hay? | **≈21.856 líneas escritas a mano** en `port\` (sin un `.cpp` de audio generado de 332.816) + **11.491 líneas** de `scripts\`. |
| ¿Dónde está la identidad del proyecto? | **Launcher propio (11 páginas, 59 ajustes, 3 presets), i18n de 6 idiomas (839 claves), ventana de shaders, empaquetado, herramientas y assets incrustados.** El motor gráfico no se reimplementó: se expone y se configura. |
| ¿Cuánta mención a Ascension‑R es obligatoria? | **Una línea de atribución MIT** (porción sustancial derivada) + `LICENSE`/`CREDITOS.md` en el paquete. Todo lo demás es cortesía. |

**Veredicto**: nos hemos alejado **mucho en producto** (launcher, idiomas, empaquetado, shaders,
herramientas) y **poco en motor** (que sigue siendo ps3recomp, con ajustes). La relación con
Ascension‑R es de **código base heredado y adaptado**, no de dependencia activa: en el repo no hay
un solo archivo de su árbol; su código vive en `port\` ya modificado (31 de 57 archivos) y en
`native\` (3 de 27).

---

## 2. Linaje real (tres capas)

```
┌─ ps3recomp (sp00nznet / Ned Heller, MIT) ─ vendorizado: 303.845 líneas ─ fork rigaz29/ps3recomp, rama gowa
│      └─ boot, PPU/SPU runtime, RSX/D3D12, audio, libs del sistema, third_party (SMAA, zstd, zlib, at3)
├─ Ascension-R 0.4.1 (Ryan Bagas, MIT) ─ base de la capa de juego
│      └─ port\: 57 archivos (20 idénticos, 31 modificados, 6 nuevos, 7 eliminados) y native\: 27 (24 idénticos, 3 nuevos)
└─ cMc-OmniPort ─ capa propia
       ├─ launcher moderno (launcher.cpp 4.939 l. + ui_new.inc 2.198 l.)
       ├─ i18n (130 l. + 6 × 839 claves)
       ├─ ventana de shaders (loading_screen.cpp 1.528 + modern.inc 620)
       ├─ empaquetado y herramientas (scripts\ 28 .py, 11.491 l.)
       └─ assets incrustados (13 RCDATA, 2,87 MB)
```

Evidencia de que **no** nacimos de Ascension‑R: el commit raíz `0a6637d` (2026‑11‑19,
*Self-contained 0.2.0 inside project*) importa **965 archivos de `ps3recomp/`** y **cero rutas con
«Ascension»**; el rebrand `3cf9aa2` dice literalmente *«ps3recomp vendorizado (sin dependencia de
Ascension-R)»*. Ascension‑R entra por la puerta del **código base copiado en `port\`**, no como
submódulo ni dependencia.

---

## 3. Cifras de divergencia

### 3.1 Historia (git)

| Métrica | Valor |
|---|---|
| Commits | **184** (197 con `main`, raíz separada sin ancestro común: historia reconstruida) |
| Autor | **uno solo** (alias `cMc`, `cMc-OmniPort`, `cMc292`) |
| Inserciones totales | **826.816** — de ellas 777.703 son el import raíz y 32.258 la recuperación de vendor |
| Trabajo incremental propio | **≈16.855 líneas (2,0 %)** |
| Commits que mencionan Ascension | 12 — **todos como vara de medir**, no código vendorizado |
| Etiquetas | `v0.1.5`, `v0.1.6`, `pre-rebase-v0.18`, y dos `v0.1.0-alpha.*-bcus` en la rama antigua |

### 3.2 Propiedad del código (unidad: líneas escritas a mano)

| Categoría | Líneas | % |
|---|---|---|
| Terceros/vendor **sin tocar** (motor, third_party, archivos de Ascension‑R idénticos) | 336.248 | **91,7 %** |
| Vendor **modificado** por nosotros (motor 2.894 + Ascension‑R 23.131) | 26.025 | **7,1 %** |
| **Totalmente propio** (6 archivos nuevos de `port\` sin audio + 3 scripts) | 4.245 | **1,2 %** |

> Excluidas las 3,47 M líneas generadas y el PCM embebido (`intro_launchers_2.cpp`, 332.816 l.).

### 3.3 Comparación por hash con Ascension‑R 0.4.1

| Directorio | Idénticos | Modificados | Nuevos | Eliminados |
|---|---|---|---|---|
| `port\` | 20 | **31** | **6** | 7 (`anr_get`, `dlss_get`, `multiplayer`, `online`, `texture_copies.inc`…) |
| `native\` | 24 | 1 | 3 | 0 |
| `scripts\` | 22 | 5 | 3 | 0 |

---

## 4. Mejoras propias (lo que sí es nuestro)

### 4.1 Launcher

| Capacidad | Evidencia |
|---|---|
| **11 páginas** (HOME, GRÁFICOS, PANTALLA, CONTROLES, PARCHES, CHEATS, MODS, SISTEMA, TROFEOS, ACERCA DE, LOG) | `ui_new.inc:66-70` |
| **59 ajustes** con etiqueta, descripción, valores y traducción (Gráficos 22, Pantalla 13, Sistema 12, Controles 6, Cheats 6) | `launcher.cpp:228-368` |
| **3 presets** (Smooth, Balanced, Ultra) | `launcher.cpp:1129-1149` |
| Chips de HOME: versión, idioma, música on/off, aviso de actualización | `ui_new.inc:2151-2182` |
| **Mods**: escaneo, orden, on/off, `.zip`, texturas | `mods.cpp` 950 l.; `ui_new.inc:1443-1504` |
| **Trofeos**: `TROPCONF.SFM` + PNG del `TROPHY.TRP` | `ui_new.inc:1012-1016`, `1367` |
| **Backups de guardado** con restaurar | `ui_new.inc:2098-2136` |
| **Informe** de sesión en ZIP con DEFLATE propio (sin librerías) | `report.cpp:754-806` |
| **Kit/descifrado**: `kit-build`, RPCS3, `.rap`, KLIC | `launcher.cpp:710-712` |
| **Búsqueda del juego** en todos los discos (`PARAM.SFO`) | `game_find.cpp:818-826` |
| **Música, portada y wordmark incrustados** (RCDATA 301/302/303) | `app.rc:18-20` |
| Compilación de shaders **bajo pedido** desde el launcher | `ui_new.inc:1990`; `launcher.cpp:3593-3633` |
| Retirada total del launcher clásico (`GOWA_CLASSIC_UI=0`, 29 bloques) | `launcher.cpp` |

### 4.2 i18n propio

- **6 idiomas** (`de, en, es, fr, it, pt-BR`), **839 claves** cada uno, **5.034 cadenas**;
  `check_locale.py` → 0 missing/extra/duplicadas.
- Motor de 130 líneas (`i18n_init`, `i18n_tr`, `gowa_i18n_tr` para C), **147 puntos de uso**.
- Traducidos: launcher completo, 48 ajustes con descripción, ventana de shaders (17 claves `load.*`).

### 4.3 Ventana de compilación de shaders

- 5 fases con textos traducidos, porcentaje y tiempo restante.
- Fondo con la portada del exe y velo; ventana fija 1280×720 (`borderless = 0`).
- **Gate** con mutex con nombre (`GOWA_cMc_OmniPort_shader_gate`) y evento
  `Local\gowa_shader_gate_active` que evita que el watchdog de arranque relance el juego durante
  compilaciones largas; anti‑recursión en `main.cpp:2106`.

### 4.4 Empaquetado y herramientas

- `scripts\`: **28 `.py` / 11.491 líneas** — `gowa.py` (3.538), `make_portable.py` (235),
  `modpack.py`, `gametext.py`, `check_locale.py`, `check_errors_db.py`, benchmarks (`bench.py`…),
  y una suite multijugador propia P2P (`mp_*.py`, ≈2.700 líneas).
- Paquete portable generado por manifiesto: 226 archivos, sin `.ini`, con 4 DLL AMD, 7 de FFmpeg,
  `kit\python`, `mods`, `locale`, docs y avisos.

### 4.5 Integraciones gráficas: matiz honesto

El port **no implementa** FSR ni XeSS ni DXC: **expone** los ajustes y valores por defecto, y el
motor (`ps3recomp`) hace el trabajo. Búsqueda literal en `port\`: **0** símbolos de
`amd_fidelityfx`, `ffx*`, `libxess` o `dxcompiler`. Lo nuestro es la **capa de configuración,
gating y presets**.

---

## 5. Qué queda de la referencia (y por qué es necesario)

| Pieza heredada | Dónde | Necesidad |
|---|---|---|
| Código de juego de Ascension‑R (parches, trofeos, cheats, preparación, utilidades) | `port\` 31 archivos modificados | Sin él no hay arranque ni parches del título |
| Runtime ps3recomp (PPU/SPU, RSX/D3D12, libs) | `ps3recomp\` (vendor) | Es el motor; reimplementarlo no está en el alcance |
| Cabeceras/comentarios `Ascension-R -- …` | 34 de 53 archivos de `port\` | Trazabilidad del código heredado |
| `AR_VERSION "0.4.0"` | `port\version.h` | Clave de caché de shaders e informe (no visible al usuario) |
| `%LOCALAPPDATA%\Ascension-R` | `main.cpp:1383` | Ruta de datos heredada |
| Plantillas de empaquetado | `reference\repo-extras` | `README`, `THIRD-PARTY`, `LEEME` |

---

## 6. Créditos: mínimo legal vs cortesía

### 6.1 Lo que la licencia **obliga**

- **MIT de ps3recomp** (`ps3recomp\LICENSE`, © 2026 Ned Heller / sp00nznet): incluir copyright y
  texto de permiso. **Ya cubierto** en `THIRD_PARTY_NOTICES.md`.
- **MIT de Ascension‑R** (`LICENSE`, © 2026 Ryan Bagas): hay **porción sustancial derivada**
  (31 archivos de `port\` modificados) → incluir copyright y permiso. Hoy el texto está, pero
  **solo a nombre de Ryan Bagas**, como si el proyecto entero fuese suyo.
- **Terceros con obligación en binario**: **zstd (BSD)** — cubierto; **FFmpeg (LGPL)** — falta
  `SOURCE_OFFER.txt`; **OFL de Cinzel y Silkscreen** — **falta el texto** en el paquete;
  **DXC/`dxil.dll`** y **VC++ runtime** — solo mención, sin licencia; **zlib** — cubierto.

### 6.2 Lo que es **cortesía** (y se puede reducir)

- Enlace al repositorio de Ascension‑R, agradecimientos, «port original y motor»:
  **todo eso se puede recortar** sin incumplir nada.
- Hoy Ascension‑R aparece **367 veces** en el repo (209 como «Ascension‑R», en 170 archivos) y
  **2 líneas por idioma** en la UI (12 cadenas en 6 locales).

### 6.3 Texto propuesto (mínimo legal, sin sobre‑mencionar)

**En la página AVANZADO (una línea por concepto):**

```
Motor y runtime: ps3recomp — © 2026 Ned Heller / sp00nznet (MIT).
Parte del código procede de Ascension-R — © 2026 Ryan Bagas (MIT).
Port a BCUS98232, launcher, traducciones y correcciones: cMc-OmniPort.
Texto íntegro de licencias: LICENSES/
```

**En `LICENSE`** (añadir sin tocar el texto de Ryan Bagas):

```
Port a BCUS98232, launcher, traducciones y correcciones:
Copyright (c) 2026 cMc (GOWA_cMc_OmniPort)
Código base de Ascension-R: Copyright (c) 2026 Ryan Bagas (MIT)
Runtime ps3recomp: Copyright (c) 2026 Ned Heller / sp00nznet (MIT)
```

**En `CREDITOS.md`** (cortesía, fuera de la UI): mantener el agradecimiento y el enlace a
Ascension‑R y a ps3recomp; ahí sí puede extenderse.

### 6.4 Cambios de forma recomendados (para reducir la mención)

| Dónde | Hoy | Propuesta |
|---|---|---|
| `README.md:237` | «**Ascension‑R** — port original y motor» | «**Código base heredado**: Ascension‑R (Ryan Bagas, MIT)» |
| `README.md:14-17` | «hecho con recompilación estática mediante ps3recomp» | Añadir «con launcher, i18n y empaquetado propios» |
| UI AVANZADO | 2 líneas (motor original + «Sobre Ascension-R: …») | 1 línea obligatoria + 1 de proyecto propio |
| Badge `README` | `version-v0.1.6` | `v0.1.7` (está desactualizado) |
| `adv.credit.engine` | «Motor y port original: Ascension‑R» | «Código base: Ascension‑R (© Ryan Bagas, MIT)» |

---

## 7. Hallazgos legales que hay que corregir antes de publicar

1. **`LICENSE` solo nombra a Ryan Bagas** → parece que todo el port es suyo. Añadir línea propia.
2. **`THIRD-PARTY.txt` no existe**, pero README, LEEME y CREDITOS lo citan; el empaquetador lo
   omite en silencio (`make_portable.py:38`). Crear desde `reference\repo-extras\packaging\THIRD-PARTY.txt`.
3. **No hay carpeta `LICENSES/`** con los textos por componente (existe una en la referencia con
   20 archivos: `Ascension-R.txt`, `ps3recomp.txt`, `SMAA.txt`, `zlib.txt`, `Zstandard.txt`,
   `SDL3.txt`, `Silkscreen.txt`, `FFmpeg-LGPL-2.1.txt`…).
4. **Falta `SOURCE_OFFER.txt`** para FFmpeg (LGPL exige oferta de fuente y DLLs reemplazables).
5. **Faltan los OFL** de Cinzel y Silkscreen y el texto de **DXC** y **VC++ runtime**.

---

## 8. Plan de acciones (propuesto, sin aplicar)

| # | Acción | Impacto | Riesgo |
|---|---|---|---|
| 1 | Reescribir créditos de AVANZADO a 3 líneas (motor, base, port propio) + `adv.credit.*` en 6 idiomas | Menos mención, más precisión | bajo |
| 2 | Añadir copyright propio a `LICENSE` (sin tocar el de Ryan Bagas) | Cumple MIT y aclara autoría | bajo |
| 3 | Crear `LICENSES/` (20 textos desde la referencia) y `SOURCE_OFFER.txt`; incluir en el ZIP | Cierra obligaciones LGPL/OFL/DXC | bajo |
| 4 | Crear `THIRD-PARTY.txt` real (o corregir las 3 referencias) | Cadena de avisos completa | bajo |
| 5 | README: «código base heredado» en vez de «port original y motor»; badge v0.1.7 | Precisión | bajo |
| 6 | `CREDITOS.md`: mantener cortesía y enlace; no en la UI | Cortesía donde no estorba | bajo |
| 7 (opcional) | Renombrar `AR_VERSION` → `GOWA_UPDATE_VERSION` y la ruta `%LOCALAPPDATA%\Ascension-R` | Quita la marca de identificadores internos | medio (clave de caché/informe) |

---

## 9. Conclusión

- **Motor**: ps3recomp vendorizado (303.845 líneas; tocado ≈1 %). No es nuestro y no debe
  presentarse como tal.
- **Capa de juego**: fork de **Ascension‑R 0.4.1** con 31 archivos modificados y 6 nuevos. Es la
  porción que **exige** la atribución MIT.
- **Producto**: launcher, i18n, ventana de shaders, empaquetado y herramientas son **enteramente
  nuestros** (≈22 k líneas a mano + 11 k de scripts) y son, de hecho, lo que hace distinto a
  `GOWA_cMc_OmniPort` frente a Ascension‑R.
- **Crédito suficiente**: una línea MIT para ps3recomp, una para Ascension‑R, una para el port
  propio, y las licencias completas en `LICENSES/`. El resto de menciones es cortesía y puede
  reducirse a `CREDITOS.md`.
