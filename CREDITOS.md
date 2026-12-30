# Créditos

**GOWA_cMc_OmniPort** es un port de aficionados de *God of War: Ascension*
(PS3, BCUS98232) para Windows x64.

Los textos completos de las licencias están en `LICENSES/` (índice en `LICENSES/README.md`),
`THIRD_PARTY_NOTICES.md`, `THIRD-PARTY.txt` y `LICENSE`; el código del proyecto está bajo MIT
(`LICENSE`). Esta lista recoge los componentes que se distribuyen en el paquete.

## Motor y port original

- **Ascension-R** — port nativo de referencia, motor y launcher original (MIT, © 2026 Ryan Bagas):
  <https://github.com/rigaz29/Ascension-R>
- **ps3recomp** — toolkit de recompilación estática y runtime de PS3 (MIT, © 2026 Ned Heller /
  sp00nznet): <https://github.com/sp00nznet/ps3recomp>
- **GoW-Ascension-Recomp** — SPURS y ST_POOL/ST_FPC adaptados (MIT, © 2026 BilalReloaded, v0.2.0):
  <https://github.com/bc160201983/GoW-Ascension-Recomp>
- **SpartanPort** — cuerpos de mando de la interfaz: <https://github.com/FelipePrado0/SpartanPort>
- **gamepad-viewer** (© 2021 Dracula Theme) y **dualsense-tester** (© 2023 Xuezhou Dai) — dibujos de
  mando (MIT); **FREE Input Prompts Pack V7** de JulioCacko — iconos de botones (CC0 1.0).

## Port BCUS98232

- **cMc-OmniPort** — adaptación a BCUS98232, launcher cMc, empaquetado portable y traducciones.
- Repositorio: <https://github.com/cMc292/GOWA_cMc_OmniPort>

## Launcher y bibliotecas del paquete

- **GOWA-cMc-Launcher.exe** — launcher Iced en Rust: el paquete propio `gowa-launcher 0.0.0` (MIT)
  y, con **Iced** (iced_wgpu, iced_winit, etc.), 187 crates de terceros (grafo normal de Windows
  x64), bajo licencias permisivas MIT/Apache-2.0/BSD/ISC/Unicode-3.0/BSL-1.0/0BSD/Zlib. Lista y
  textos completos en `LICENSES/Launcher-Rust-crates.txt` y `LICENSES/Launcher-Rust-upstream/`.
  Un crate, `hexf-parse 0.2.1`, queda documentado con sus dos fuentes: su `Cargo.toml` declara
  `CC0-1.0`; el repositorio upstream incluye un `LICENSE` tipo ISC; se incluyen ambas fuentes
  (`LICENSES/CC0-1.0.txt` y el texto ISC en `LICENSES/Launcher-Rust-crates.txt`), sin elegir cuál
  aplica.
- **Intel XeSS SDK 3.0.2** — superresolución XeSS: se distribuye solo `libxess.dll` (© 2025 Intel
  Corporation), bajo Intel Simplified Software License (octubre 2022) y sus third-party programs;
  `libxess_fg.dll` y `libxell.dll` no se distribuyen (Frame Generation en desarrollo).
  Textos: `LICENSES/XeSS-SDK.txt`, `LICENSES/XeSS-SDK-third-party-programs.txt`.
- **AMD FidelityFX SDK 2.4.0** — FSR 3/4 y Frame Generation: `amd_fidelityfx_*.dll`; licencia del
  SDK (MIT) en `LICENSES/AMD-FidelityFX-SDK.txt`; **AMD FSR 1** (MIT) en `LICENSES/AMD-FSR1.txt`.
- **FFmpeg 8.1.3** — decodificación de vídeo: `avcodec-62.dll`, `avutil-60.dll`, bajo GNU LGPL 2.1
  o posterior (`LICENSES/FFmpeg-LGPL-2.1.txt`); incluye partes de libjpeg del Independent JPEG Group.
  Configuración y hashes: `LICENSES/FFmpeg-build.txt`. <https://ffmpeg.org>
- **SDL3 3.4.20** — mandos y entrada: `SDL3.dll`, licencia zlib (`LICENSES/SDL3.txt`).
- **DirectX Shader Compiler (DXC) 1.8.2502.11** — compilación de shaders: `dxcompiler.dll` y
  `dxil.dll`, University of Illinois/NCSA Open Source License (LLVM Release License;
  `LICENSES/LLVM-DXC.txt`). <https://github.com/microsoft/DirectXShaderCompiler>
- **zlib 1.3.1** — compresión (`LICENSES/zlib.txt`).
- **Zstandard 1.5.7** — caché de shaders (BSD; `LICENSES/Zstandard.txt`).
- **SMAA** — antialiasing (MIT; `LICENSES/SMAA.txt`).
- **bcdec** — lectura de texturas DDS (MIT / dominio público; `LICENSES/bcdec.txt`).
- **stb** (stb_image, stb_image_write, stb_truetype; Sean Barrett) — imágenes y fuentes
  (MIT / dominio público; `LICENSES/stb.txt`).
- **Cinzel** — tipografía del launcher (SIL OFL 1.1; `LICENSES/Cinzel-OFL.txt`).
- **Silkscreen** — tipografía de títulos del launcher (SIL OFL 1.1; `LICENSES/Silkscreen-OFL.txt`).
- **Source Sans 3** — tipografía del launcher (SIL OFL 1.1; `LICENSES/SourceSans3-OFL.txt`).
- **JetBrains Mono** — tipografía del launcher (SIL OFL 1.1; `LICENSES/JetBrainsMono-OFL.txt`).
- **Microsoft Visual C++ Runtime** — `msvcp140.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`,
  `concrt140.dll` (`LICENSES/Microsoft-Visual-C++-Runtime.txt`).
- **Python 3.12 embebido** — `kit/python`, incluidas sus DLL y sus `.pyd` de la biblioteca estándar
  (PSF License; `LICENSES/Python.txt`).
- **PyCryptodome (`Cryptodome`)** — cifrado del kit: paquete y 42 `.pyd`, dominio público / BSD
  2-Clause (`LICENSES/Cryptodome.txt`, copia del `CRYPTODOME-LICENSE.txt` del kit).
- **OpenSSL 3.0.16** — `libcrypto-3.dll`, `libssl-3.dll` en el Python del kit (Apache License 2.0;
  `LICENSES/OpenSSL.txt`).
- **SQLite** — `sqlite3.dll` en el Python del kit (dominio público; ver `LICENSES/README.md`).
- **libffi** — `libffi-8.dll` en el Python del kit (licencia de Python).
- **RPCS3** — tablas de claves de descifrado SELF (GPL-2.0; `LICENSES/RPCS3-GPL-2.0.txt` y
  `LICENSES/GPL-2.0.txt`; origen y alcance en `THIRD_PARTY_NOTICES.md`, «Material criptográfico»).
  No se distribuye binario de RPCS3.
- **RecompLauncher** — manifiesto de integración: <https://recomplauncher.com>

## Agradecimientos

A la comunidad de ps3recomp y Ascension-R por el trabajo de ingeniería que
hace posible este port, y a los jugadores que prueban y reportan problemas.
