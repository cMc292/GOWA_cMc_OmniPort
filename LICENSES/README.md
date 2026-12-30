# LICENSES — índice

Textos de licencia de los componentes de GOWA_cMc_OmniPort. Cada fila dice a qué componente
cubre el texto, dónde está su evidencia principal y si el fichero está presente. Las
entradas marcadas **SIN TEXTO** no están todavía en esta carpeta.

| licencia | componente | ruta | estado |
|---|---|---|---|
| MIT, © 2026 Ryan Bagas | Ascension-R: capa de juego y bloques portados (HDR, lote A, AO, shadow-res) | `LICENSES/Ascension-R.txt` | presente |
| MIT, © 2026 BilalReloaded | GoW-Ascension-Recomp: SPURS/ST_POOL (`cellSpurs.c`, `spu_workload.c`, `spu_stask.inc`) | `LICENSES/GoW-Ascension-Recomp-MIT.txt` | presente |
| MIT, © 2026 BilalReloaded | GoW-Ascension-Recomp: iconos de botones de PlayStation `port/icons/playstation/e1cfa86343d629a9.png` y `port/icons/playstation/fda7bb060fbbecb0.png` (idénticos byte a byte a `ascension/launcher/button-icons/playstation/` del proyecto de referencia; los dibuja el propio proyecto) | `LICENSES/MIT-button-icons-reference.txt` | presente |
| MIT, © 2026 Ned Heller / sp00nznet | ps3recomp (runtime y lifters vendorizados) | `LICENSES/ps3recomp.txt` | presente |
| MIT, © 2013 Jorge Jimenez et al. | SMAA | `LICENSES/SMAA.txt` | presente |
| MIT, © 2021 Advanced Micro Devices, Inc. | AMD FidelityFX Super Resolution 1 (`ffx_a.h`, `ffx_fsr1.h`) | `LICENSES/AMD-FSR1.txt` | presente |
| MIT, © 2022 Sergii Kudlai (o Unlicense, a elección) | bcdec v0.985 (`port/bcdec.h`) | `LICENSES/bcdec.txt` | presente |
| MIT, © 2017 Sean Barrett (o dominio público, a elección) | stb_image, stb_image_write, stb_truetype | `LICENSES/stb.txt` | presente |
| MIT, © 2021 Dracula Theme; © 2023 Xuezhou Dai | gamepad-viewer y dualsense-tester: cuerpos de mando de `port/assets/pads/` (vía SpartanPort) | `LICENSES/MIT-pads.txt` | presente |
| CC0 1.0 Universal | FREE Input Prompts Pack V7, JulioCacko: iconos de botones | `LICENSES/Input-Prompts-CC0.txt` | presente |
| CC0 1.0 Universal (texto legal completo) | hexf-parse 0.2.1 (fuente declarada en su `Cargo.toml`) y los fondos e iconos propios del arte declarados en `LICENSES/ARTWORK.txt` | `LICENSES/CC0-1.0.txt` | presente (copia verbatim; empieza por «Creative Commons Legal Code») |
| Términos propios (CC0 y permiso limitado) | Arte e iconos propios; título/logo, música y fotografía de GOWA_cMc_OmniPort | `LICENSES/ARTWORK.txt` | presente |
| SIL Open Font License 1.1 | Cinzel | `LICENSES/Cinzel-OFL.txt` | presente |
| SIL Open Font License 1.1 | Silkscreen | `LICENSES/Silkscreen-OFL.txt` | presente |
| SIL Open Font License 1.1 | Source Sans 3 | `LICENSES/SourceSans3-OFL.txt` | presente |
| SIL Open Font License 1.1 | JetBrains Mono | `LICENSES/JetBrainsMono-OFL.txt` | presente |
| zlib | zlib | `LICENSES/zlib.txt` | presente |
| zlib | SDL3 | `LICENSES/SDL3.txt` | presente |
| BSD, © Meta Platforms | Zstandard | `LICENSES/Zstandard.txt` | presente |
| GNU LGPL versión 2.1 o posterior | FFmpeg: los dos binarios que se distribuyen (`avcodec-62.dll`, `avutil-60.dll`) | `LICENSES/FFmpeg-LGPL-2.1.txt` | presente |
| GNU LGPL versión 2.1 o posterior | ATRAC (`ps3recomp/third_party/at3_standalone`), si se distribuyera | sin fichero propio: `ps3recomp/third_party/at3_standalone/COPYING.LGPLv2.1` | SIN TEXTO (solo si se distribuye) |
| University of Illinois/NCSA Open Source License (LLVM Release License) | DirectX Shader Compiler 1.8.2502.11: `dxcompiler.dll` y `dxil.dll` | `LICENSES/LLVM-DXC.txt` | presente |
| Apache License 2.0 | OpenSSL 3.0.16 (`libcrypto-3.dll`, `libssl-3.dll`) | `LICENSES/OpenSSL.txt` | presente |
| BSD 3-Clause | Capstone 5.0.9 — **no se distribuye**: `capstone.dll` ya no está en el kit; se conserva su texto | `LICENSES/Capstone.txt` | presente (sin binario) |
| Dominio público | SQLite (`sqlite3.dll`) | sin fichero de licencia en disco; ver nota | anotado, sin texto |
| Microsoft Visual C++ Runtime, términos del redistribuidor | `msvcp140.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`, `concrt140.dll` | `LICENSES/Microsoft-Visual-C++-Runtime.txt` | presente |
| PSF License | Python embebido del kit (`kit/python`), incluidas sus DLL y sus `.pyd` de la biblioteca estándar | `LICENSES/Python.txt` | presente |
| Dominio público / BSD 2-Clause (PyCryptodome) | `Cryptodome` (`pycryptodomex`, paquete y sus 42 `.pyd`) en `kit/python/Cryptodome/` | `LICENSES/Cryptodome.txt` | presente (copia verbatim de `kit/python/CRYPTODOME-LICENSE.txt`) |
| MIT (proyecto) | `GOWA-cMc-Launcher.exe` (Iced): paquete `gowa-launcher` y su código Rust | `LICENSE` | presente |
| MIT / Apache-2.0 / BSD / ISC / Unicode-3.0 / BSL-1.0 / 0BSD / Zlib / CC0 / Unlicense, por crate | 187 crates Rust de terceros enlazados en `GOWA-cMc-Launcher.exe` (grafo normal de Windows x64); `hexf-parse 0.2.1` documentado con sus dos fuentes | `LICENSES/Launcher-Rust-crates.txt` | presente (187 con texto) |
| BSD 2-Clause (texto genérico) | crates Rust que eligen BSD-2-Clause | `LICENSES/BSD-2-Clause.txt` | presente |
| BSD 3-Clause (texto genérico) | crates Rust que eligen BSD-3-Clause | `LICENSES/BSD-3-Clause.txt` | presente |
| ISC (texto genérico) | crates Rust que eligen ISC | `LICENSES/ISC.txt` | presente |
| Unicode-3.0 (texto genérico) | crates Rust que eligen Unicode-3.0 | `LICENSES/Unicode-3.0.txt` | presente |
| BSL-1.0 (texto genérico) | crates Rust que eligen BSL-1.0 | `LICENSES/BSL-1.0.txt` | presente |
| 0BSD (texto genérico) | crates Rust que eligen 0BSD | `LICENSES/0BSD.txt` | presente |
| Apache-2.0 WITH LLVM-exception (texto genérico) | crates Rust que eligen Apache-2.0 con excepción LLVM | `LICENSES/Apache-2.0-LLVM-exception.txt` | presente |
| Intel Simplified Software License (octubre 2022) + third-party programs | Intel XeSS SDK: se distribuye solo `libxess.dll` (superresolución). `libxess_fg.dll` y `libxell.dll` no se distribuyen (FG en desarrollo) | `LICENSES/XeSS-SDK.txt`, `LICENSES/XeSS-SDK-third-party-programs.txt` | presente |
| AMD FidelityFX SDK (MIT) | AMD FidelityFX SDK 2.4.0 (FSR 3/4, Frame Generation) y `amd_fidelityfx_*.dll` | `LICENSES/AMD-FidelityFX-SDK.txt` | presente |
| GPL-2.0 | RPCS3: tablas de claves de `port/self_decrypt.cpp` | `LICENSES/RPCS3-GPL-2.0.txt` | presente |
| GPL-2.0 (texto oficial) | RPCS3, texto completo | `LICENSES/GPL-2.0.txt` | presente |
| GPL-3.0 (texto oficial) | texto oficial de la GPL v3 (referencia general; sin componente GPL v3 distribuido) | `LICENSES/GPL-3.0.txt` | presente |
| — (datos del build, no licencia) | FFmpeg: versión, configuración y SHA-256 de las dos DLL | `LICENSES/FFmpeg-build.txt` | presente |

- `MIT-button-icons-reference.txt` cubre solo los dos iconos de botones de PlayStation indicados en la fila.
  El resto de `port/icons/xbox/` (33 PNG) no está cubierto por ese texto.

Notas:

- `FFmpeg-LGPL-2.1.txt` es el texto del build que se distribuye: copia literal de
  `build_hybrid/ffmpeg/COPYING.LGPLv2.1` (el mismo `COPYING.LGPLv2.1` del tarball de FFmpeg 8.1.3).
- `LICENSES/` no contiene texto de ATRAC en su propio fichero: el `COPYING.LGPLv2.1` está en
  `ps3recomp/third_party/at3_standalone/` y solo se debe distribuir su aviso si se
  distribuyese el componente.
- `LLVM-DXC.txt` es el `LICENSE.TXT` de DXC 1.8.2502.11, copiado literal (29.840 bytes; empieza por
  «LLVM Release License» y «University of Illinois/NCSA Open Source License»). Incluye secciones de
  dependencias que solo son de compilación/pruebas —googletest (`:204`), `autoconf/config.guess`
  con GPL-2.0 (`:294`)—: **esas secciones no se distribuyen en el binario** [INF]. `dxcompiler.dll`
  es «DXC, licencia NCSA (LLVM Release License)»; `dxil.dll` es «DXC (NCSA); firmado por Microsoft»
  (firma Authenticode verificada: `CN=Microsoft Corporation`).
- `OpenSSL.txt` es el texto de la Apache License 2.0 para OpenSSL 3.0.16: copiado literalmente de la
  licencia de OpenSSL tal como la distribuye Git for Windows (10.175 bytes), idéntico —salvo
  CRLF— a la sección Apache de `LICENSE.txt` del Python embebido (líneas 389-564).
- `Capstone.txt` es el `LICENSE.TXT` de `capstone-5.0.9.dist-info` del Python del kit (1.718 bytes),
  copiado literal. **Capstone 5.0.9 ya no se distribuye**: el Python de `build_hybrid\kit\python` no
  trae `capstone.dll` ni el paquete `capstone` y `build_pkg.py` lo quitó de su mapa de licencias
  (2026-12-25). El texto se conserva en `LICENSES/` porque la carpeta se copia entera.
- `Cryptodome.txt` es la copia verbatim de `kit/python/CRYPTODOME-LICENSE.txt` (2.987 bytes, mismo
  SHA-256), el aviso que el propio kit trae junto al paquete `Cryptodome`: código parcialmente en el
  dominio público y parcialmente bajo BSD 2-Clause (PyCryptodome).
- SQLite es de dominio público (https://www.sqlite.org/copyright.html); no se encontró un archivo
  de licencia para `sqlite3.dll` en el kit ni en disco, así que **no se copia ningún texto** y solo
  queda esta anotación.
- **Launcher Rust (Iced).** `LICENSES/Launcher-Rust-crates.txt` se genera con
  `scripts/gen_launcher_licenses.py` a partir de
  `cargo tree --locked --target x86_64-pc-windows-msvc -e normal`. Incluye el paquete propio
  `gowa-launcher 0.0.0` (MIT) y 187 crates de terceros: 163 con sus archivos de licencia/copyright
  del registro local (verbatim); 23 con el `LICENSE` obtenido del repositorio upstream, fijado al
  commit de su rama por defecto y guardado en `LICENSES/Launcher-Rust-upstream/` (con su
  `SOURCE.json`). 187 de 187 tienen texto adjunto. `hexf-parse 0.2.1` queda **documentado con sus dos
  fuentes**: su `Cargo.toml` declara `CC0-1.0`; el repositorio upstream incluye un `LICENSE` tipo ISC;
  se incluyen ambas fuentes (el texto oficial CC0 1.0 Universal está en `LICENSES/CC0-1.0.txt`), sin
  elegir por nuestra cuenta cuál aplica:
  - Su `Cargo.toml` (crate `hexf-parse 0.2.1`) declara `license = "CC0-1.0"`; el crate
    publicado no trae archivo de licencia.
  - El repositorio upstream (`https://github.com/lifthrasiir/hexf`, rama `master`, commit
    `0e69bc4f63895feb51e9b738a8a2d4ec9398957b`) publica un `LICENSE` (607 bytes, SHA-256
    `3662a9adfe6feddb077f96dfad3cb30408540a2a3eae5a656b7ff4375e622be0`) que es un texto tipo
    ISC, sin cabecera con nombre de licencia. Copiado verbatim:

    ```text
    Permission to use, copy, modify, and/or distribute this software for any
    purpose with or without fee is hereby granted.

    THE SOFTWARE IS PROVIDED "AS IS" AND THE AUTHOR DISCLAIMS ALL WARRANTIES WITH
    REGARD TO THIS SOFTWARE INCLUDING ALL IMPLIED WARRANTIES OF MERCHANTABILITY
    AND FITNESS. IN NO EVENT SHALL THE AUTHOR BE LIABLE FOR ANY SPECIAL, DIRECT,
    INDIRECT, OR CONSEQUENTIAL DAMAGES OR ANY DAMAGES WHATSOEVER RESULTING FROM
    LOSS OF USE, DATA OR PROFITS, WHETHER IN AN ACTION OF CONTRACT, NEGLIGENCE OR
    OTHER TORTIOUS ACTION, ARISING OUT OF OR IN CONNECTION WITH THE USE OR
    PERFORMANCE OF THIS SOFTWARE.
    ```

  No se ha elegido ni sustituido ninguna licencia en nombre del proyecto. La etiqueta `0.2.1`
  no lleva archivo de licencia; el `LICENSE` upstream se descargó del repositorio el 2026-12-25 y
  queda en `LICENSES/Launcher-Rust-upstream/hexf-parse-0.2.1/` con su `SOURCE.json`. El texto CC0
  1.0 Universal de `LICENSES/CC0-1.0.txt` es el oficial (empieza por «Creative Commons Legal
  Code»), copiado verbatim de los assets del proyecto.
- **Criterio de elección** en `Launcher-Rust-crates.txt`: en una expresión OR se elige MIT si
  existe; si no, Apache-2.0. `self_cell 1.3.0` elige Apache-2.0 y `r-efi 7.2.0` elige MIT.
  No hay ningún crate con GPL, LGPL o MPL obligatorio; ambos son alternativas OR. En las
  expresiones AND se cumplen las dos licencias elegidas (p. ej. `MIT AND Unicode-3.0` en
  `unicode-ident`).
- Los textos genéricos se copiaron literales de crates del registro local: `BSD-2-Clause.txt` de
  `kamadak-exif-0.6.2/LICENSE`; `BSD-3-Clause.txt` de `moxcms-0.8.2/LICENSE.md`; `ISC.txt` de
  `libloading-0.8.9/LICENSE`; `Unicode-3.0.txt` de `unicode-ident-1.0.27/LICENSE-UNICODE`;
  `BSL-1.0.txt` de `error-code-3.4.0/LICENSE`; `0BSD.txt` de `adler2-2.0.1/LICENSE-0BSD`;
  `Apache-2.0-LLVM-exception.txt` de `rustix-1.1.6/LICENSE-Apache-2.0_WITH_LLVM-exception`.
  `rustix` no está en el grafo normal de Windows, pero el texto faltaba igualmente en el índice.
- La licencia de los activos gráficos/sonoros incrustados del launcher no forma parte de estos
  avisos de crates Rust.
- La lista completa de avisos está en `THIRD_PARTY_NOTICES.md` y `THIRD-PARTY.txt`.
