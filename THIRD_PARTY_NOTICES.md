# Third-party notices

## ps3recomp

`CMakeLists.txt`, `port/main.cpp`, `port/stubs.cpp` and `config.toml` started as copies
of `templates/project/` from [ps3recomp](https://github.com/sp00nznet/ps3recomp),
and `tools/hle_coverage.py` imports ps3recomp's `tools/`. The runtime itself is
the `ps3recomp/` (vendored copy) (fork: [rigaz29/ps3recomp](https://github.com/rigaz29/ps3recomp)).

```
MIT License

Copyright (c) 2026 Ned Heller / sp00nznet

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
```

## AMD FSR API

The runtime carries the FSR API's headers, unchanged, from
[FSR SDK 2.4.0](https://github.com/GPUOpen-LibrariesAndSDKs/FidelityFX-SDK) in `ps3recomp/third_party/fsr_api/`, and
`gowa.py build` copies the SDK's signed DLLs beside the exe. They are not in this repository. MIT License,
Copyright (C) Advanced Micro Devices, Inc.; the full text is at the top of each header.

## Intel XeSS SDK

The runtime carries the official XeSS SDK 3.0.2 headers, unchanged, in
`ps3recomp/third_party/xess/`. `gowa.py build` copies the SDK's `libxess.dll` (Super Resolution),
`libxess_fg.dll` (Frame Generation) and `libxell.dll` (XeLL latency reduction) beside the exe for a
local build. The **release package carries only `libxess.dll`**: `libxess_fg.dll` and `libxell.dll`
are **not distributed** (XeSS Frame Generation is in development). The DLLs are not committed; they
are copies from the SDK, unmodified (binario sin modificar), © 2025 Intel Corporation. Intel
Simplified Software License (Version October 2022), Copyright (C) 2025 Intel Corporation; the full
text is in `LICENSES/XeSS-SDK.txt`, and the SDK's third-party notices are in
`LICENSES/XeSS-SDK-third-party-programs.txt`.

## AMD FidelityFX Super Resolution 1

The runtime carries `ffx_a.h` and `ffx_fsr1.h`, unchanged, from
[GPUOpen-Effects/FidelityFX-FSR](https://github.com/GPUOpen-Effects/FidelityFX-FSR)
(commit `a21ffb8f6c13233ba336352bdff293894c706575`), in
`ps3recomp/third_party/fidelityfx_fsr1/`. They are embedded in the executable for the
"AMD FSR 1" scaling option. MIT License, Copyright (c) 2021 Advanced Micro Devices, Inc.; the
full text is at the top of both files.

## SMAA

The runtime carries `SMAA.hlsl`, `AreaTex.h`, `SearchTex.h` and `LICENSE.txt`, unchanged, from
[iryoku/smaa](https://github.com/iryoku/smaa) (commit `71c806a838bdd7d517df19192a20f0c61b3ca29d`),
in `ps3recomp/third_party/smaa/`, for the "SMAA 1x" anti-aliasing option. MIT License,
Copyright (C) 2013 Jorge Jimenez, Jose I. Echevarria, Belen Masia, Fernando Navarro and Diego
Gutierrez; the full text is in that folder's `LICENSE.txt`.

## zlib

`third_party/zlib/` carries the files of [zlib 1.3.1](https://github.com/madler/zlib/releases/tag/v1.3.1) that
inflate needs, unchanged, from `zlib-1.3.1.tar.gz` (SHA-256
`9a93b2b7dfdac77ceba5a558a580e74667dd6fede4585b91eefb60f03b72df23`): `adler32.c`, `crc32.c`, `crc32.h`, `gzguts.h`,
`inffast.c`, `inffast.h`, `inffixed.h`, `inflate.c`, `inflate.h`, `inftrees.c`, `inftrees.h`, `zconf.h`, `zlib.h`,
`zutil.c`, `zutil.h`, `LICENSE` and `README`. `port/precompile.cpp` reads the game's PSARC archives with it. zlib
license, Copyright (C) 1995-2024 Jean-loup Gailly and Mark Adler; the full text is in that folder's `LICENSE`.

## Silkscreen

The launcher draws its headings, buttons and captions in the pixel font Silkscreen, unchanged from
[google/fonts](https://github.com/google/fonts) (`ofl/silkscreen`; source
[googlefonts/silkscreen](https://github.com/googlefonts/silkscreen)) and carried in the exe as resources
(`port/app.rc`): `third_party/silkscreen/` holds `Silkscreen-Regular.ttf` and `Silkscreen-Bold.ttf`. SIL Open Font
License 1.1, Copyright 2001 The Silkscreen Project Authors; the full text is in `LICENSES/Silkscreen-OFL.txt`. The rest of its
text is in Windows' own Bahnschrift, which is not carried.

## Zstandard

The runtime carries the library sources of [Zstandard 1.5.7](https://github.com/facebook/zstd/releases/tag/v1.5.7),
unchanged, in `ps3recomp/third_party/zstd/` (its README lists the files taken). The D3D12 backend keeps its shader cache
in one zstd frame. Zstandard is dual-licensed, BSD or GPLv2; it is used under the BSD license, Copyright (c) Meta
Platforms, Inc. and affiliates; the full text is in that folder's `LICENSE`.

## FFmpeg

The game's movies are decoded with [FFmpeg](https://ffmpeg.org): the runtime loads `avcodec` and `avutil` at start-up
(`ps3recomp/libs/codec/ffmpeg_runtime.c`). The build shipped in `build_hybrid/ffmpeg/bin` is **FFmpeg 8.1.3**, made
from the official release tarball https://ffmpeg.org/releases/ffmpeg-8.1.3.tar.xz (SHA-256
`7138d28c96d9d3e3af4ee3d8cad72741f8ffb40da90c1112235dea3ecd3178a3`) with `scripts/gowa.py ffmpeg` (MSYS2 gcc
16.2.0, NASM 3.02, GNU Make 4.4.1). It is under the **GNU Lesser General Public License, version 2.1 or later**
(`avcodec_license()` returns "LGPL version 2.1 or later"). The text is `LICENSES/FFmpeg-LGPL-2.1.txt`; the exact
configuration, toolchain, versions and hashes are in `LICENSES/FFmpeg-build.txt`; the source offer is in
`SOURCE_OFFER.txt`.

Two DLLs are shipped: `avcodec-62.dll` (libavcodec 62.28.103; 2,441,523 bytes; SHA-256
`618BA60D691DFEE20127C2E17CB41CDF32177F26E12A4AF61611D447971B7854`) and `avutil-60.dll` (libavutil 60.26.103;
1,308,300 bytes; SHA-256 `948016DEDB66EB5C593A9DB4794FA77555B238DC7D68F4286D4535981864172A`). They are dynamic and
the user can replace them. Only the H.264 and MPEG-2 video decoders are enabled; the build uses
`--disable-everything --disable-autodetect` and has **no third-party `--enable-lib*` libraries**. `objdump -p`
shows that `avcodec-62.dll` imports only `avutil-60.dll`, KERNEL32.dll and msvcrt.dll, and `avutil-60.dll` imports
only bcrypt.dll, KERNEL32.dll and msvcrt.dll.

The FFmpeg `LICENSE.md` adds, for `libavcodec/jfdctfst.c`, `libavcodec/jfdctint_template.c` and
`libavcodec/jrevdct.c` (taken from libjpeg): **this software is based in part on the work of the Independent JPEG
Group**. The credit stays: `nm -a` and `objdump -t` of the shipped `avcodec-62.dll` list `ff_j_rev_dct`,
`ff_j_rev_dct1`, `ff_j_rev_dct2`, `ff_j_rev_dct4`, `ff_jpeg_fdct_islow_8`, `ff_jpeg_fdct_islow_10` and the
source-file symbols `jrevdct.c`, `jfdctfst.c`, `jfdctint.c`.

## SDL

The controllers XInput does not read go through [SDL](https://www.libsdl.org) 3: the runtime loads `SDL3.dll` from the
exe's folder when it starts (`libs/input/cellPad.c` in the fork). Neither the DLL nor SDL's headers are in this
repository; `gowa.py build` takes them from `../sdl3` or `local.json`'s `sdl3_dir`, the official
`SDL3-devel-3.4.20-VC.zip` of libsdl-org/SDL, and a release carries that `SDL3.dll`. SDL is under the zlib license,
Copyright (C) 1997-2026 Sam Lantinga; see its `LICENSE.txt`.

## DirectX Shader Compiler

`gowa.py build` copies `dxcompiler.dll` and `dxil.dll` beside the exe, from the Windows SDK or `local.json`'s `dxc_dir`, to
compile the game's shaders. They are not in this repository. Both are DirectX Shader Compiler 1.8.2502.11 under the
University of Illinois/NCSA Open Source License ("LLVM Release License"): `dxcompiler.dll` is
[DirectX Shader Compiler](https://github.com/microsoft/DirectXShaderCompiler); `dxil.dll` is DXC (NCSA), signed by
Microsoft. The text is `LICENSES/LLVM-DXC.txt` (the release's `LICENSE.TXT`, copied verbatim). It includes dependency
sections (googletest, autoconf/config.guess GPL-2.0) that are build/test only and are not distributed in the binary [INF].

## Microsoft Visual C++ runtime

`gowa.py build` copies `msvcp140.dll`, `vcruntime140.dll` and `vcruntime140_1.dll` beside the exe from the Visual Studio
redistributable folder. They are not in this repository, and they come under Visual Studio's license terms.

## ATRAC decoder

`ps3recomp/third_party/at3_standalone/` holds FFmpeg's ATRAC decoder, under the GNU Lesser General Public License 2.1 or
later. It is not part of this port's exe: the game does not import `cellAtrac`, so the NID table skips that module and the
linker leaves the decoder out. Its licence text is `ps3recomp/third_party/at3_standalone/COPYING.LGPLv2.1`; the notice
and the LGPL 2.1 text belong beside the package only if this component is ever distributed.

## Code taken from other ports

Whenever code is copied from another repository, add it here with its source,
commit and license before committing it. See [CONTRIBUTING.md](CONTRIBUTING.md)
for which sources may be copied and which may only be read.

### Ascension-R (MIT, © 2026 Ryan Bagas; version 0.4.1)

The port of the game layer started from Ascension-R (the fork of ps3recomp),
<https://github.com/rigaz29/Ascension-R>. Features and fixes adapted from version 0.4.1
(see `docs/notes/2026-11-25-mejoras-portadas-de-ascension-r.md`): **HDR** (display.hdr and the
HDR10 encode pass), the **lote A** (contrast, FOV, deband, CAS), ambient occlusion, and the
shadow/effects resolution (`rs_dims`). The licence text is `LICENSES/Ascension-R.txt`.

### GoW-Ascension-Recomp (MIT, © 2026 BilalReloaded; v0.2.0)

SPURS scheduling and ST_POOL/ST_FPC are adapted from `bc160201983/GoW-Ascension-Recomp`
v0.2.0: `ps3recomp/libs/spurs/cellSpurs.c`, `ps3recomp/runtime/spu/spu_workload.c` and
`ps3recomp/runtime/spu/spu_stask.inc` (the comment at the head of each block says so).
The licence text is `LICENSES/GoW-Ascension-Recomp-MIT.txt`.

### Button icons from GoW-Ascension-Recomp (MIT, © 2026 BilalReloaded)

`port/icons/playstation/e1cfa86343d629a9.png` (circle) and `port/icons/playstation/fda7bb060fbbecb0.png`
(cross) are byte-identical to the reference project's
`ascension/launcher/button-icons/playstation/` files; the reference draws them itself
(`ascension/launcher/app/icon_draw.py`, `ps_symbol`). The licence is MIT (Copyright (c) 2026
BilalReloaded), text in `LICENSES/MIT-button-icons-reference.txt`. No other file under
`port/icons/` is covered by it.

### RPCS3 (GPL-2.0)

The key tables in `port/self_decrypt.cpp` come from RPCS3 (`rpcs3/Crypto/key_vault.h` and
`key_vault.cpp`); the structure of `port/edat.c` follows RPCS3's `Crypto/unedat.cpp`. No RPCS3
binary is bundled. Text: `LICENSES/RPCS3-GPL-2.0.txt` and `LICENSES/GPL-2.0.txt`.

## SpartanPort launcher: controller pictures

`port/assets/pads/pad-xbox.png` and `port/assets/pads/pad-dualshock4.png` are the controller
bodies of [SpartanPort]'s launcher (`launcher-rust/assets/pads`), adapted there: recoloured, the
makers' logos removed, each input cut out as its own mask (only the two base bodies are used here).
MIT License:

	xbox: `xbox/template.svgz` and `xbox/base.svgz` of https://github.com/mrmcpowned/gamepad-viewer,
	MIT License, Copyright (c) 2021 Dracula Theme.
	dualshock4: `design/dualshock.svg` of https://github.com/daidr/dualsense-tester, MIT License,
	Copyright (c) 2023 Xuezhou Dai (daidr).

Permission is hereby granted, free of charge, to any person obtaining a copy of this software and
associated documentation files (the "Software"), to deal in the Software without restriction,
including without limitation the rights to use, copy, modify, merge, publish, distribute, sublicense,
and/or sell copies of the Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all copies or substantial
portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED, INCLUDING BUT NOT
LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT.
IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION
WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

[SpartanPort]: https://github.com/FelipePrado0/SpartanPort

## Cinzel (display serif)

	third_party/cinzel/Cinzel-Regular.ttf, used by the launcher of this port. Cinzel is (c) Natanael Gama, under the SIL Open Font License 1.1; the full text is in 	LICENSES/Cinzel-OFL.txt.

## Source Sans 3

`third_party/source-sans-3/SourceSans3-Regular.ttf` and `SourceSans3-Semibold.ttf`, used by the launcher
of this port. Source Sans 3 is Copyright 2010-2024 Adobe, with Reserved Font Name 'Source', under the
SIL Open Font License 1.1; the full text is in `LICENSES/SourceSans3-OFL.txt`.

## JetBrains Mono

`third_party/jetbrains-mono/JetBrainsMono-Regular.ttf` and `JetBrainsMono-SemiBold.ttf`, used by the
launcher of this port. JetBrains Mono is Copyright 2020 The JetBrains Mono Project Authors, under the
SIL Open Font License 1.1; the full text is in `LICENSES/JetBrainsMono-OFL.txt`.

## stb (stb_image, stb_image_write, stb_truetype)

`ps3recomp/libs/codec/stb_image.h` (v2.30), `ps3recomp/libs/codec/stb_image_write.h` (v1.16) and
`ps3recomp/libs/font/stb_truetype.h` (v1.26), by Sean Barrett, are public domain or MIT (the two
at the end of each file, choose whichever you prefer). The full text is in `LICENSES/stb.txt`.

## Input Prompts Pack (button icons)

The button icons in `port/icons/` (the Xbox set: `xbox_a.png`, `xbox_b.png`, `xbox_x.png`, `xbox_y.png` and the View
bar `xbox_view.png`) are derived from the [FREE Input Prompts Pack V7](https://juliocacko.itch.io/free-input-prompts)
by JulioCacko: its Xbox set's `T_X_A_Color.png`, `T_X_B_Color.png`, `T_X_X_Color.png`, `T_X_Y_Color.png`, and the View
bar drawn here around the shape of its `T_X_Share` glyph. The pack is **CC0 1.0 Universal** (public domain
dedication): free to use in any project, commercial or non-commercial, no attribution required (one given here,
thank you). The pack's page states: "License: CC0 1.0 Universal. Free to use in any project, commercial or
non-commercial. No attribution required (but appreciated!)."

## bcdec

`port/bcdec.h` carries bcdec v0.985 by Sergii "iOrange" Kudlai, unchanged, for reading a texture mod's DDS pictures
(BC1-BC7 blocks). It is under MIT licence / public domain (the two at the end of the file, choose whichever you
prefer); the full text is in that file and in `LICENSES/bcdec.txt`.
## RPCS3 (SELF decryption key tables, GPL-2.0)

`port/self_decrypt.cpp` and `port/aes_xt.h` implement the port's own SELF/NPDRM decryption
(AES-128/256, SHA-256 and the SELF format, written for this project). The **key tables** it
uses (NP_KLIC_KEY, NP_KLIC_FREE and the NPDRM revision 0x1C erk/riv) are taken from
[RPCS3](https://github.com/RPCS3/rpcs3)'s `rpcs3/Crypto/key_vault.h` and `key_vault.cpp`,
licensed under the **GNU General Public License v2.0**. No RPCS3 binary is bundled.
The notice and the license reference are in `LICENSES/RPCS3-GPL-2.0.txt`.

## Python and Cryptodome (kit)

`kit/python/` (built by `gowa.py kit --python`) carries python.org's embeddable Python package:
PSF License, text `LICENSES/Python.txt`. Its `pycryptodomex` module (`kit/python/Cryptodome/`)
is partially in the public domain and partially under the BSD 2-Clause license (PyCryptodome's own
notice beside it: `kit/python/CRYPTODOME-LICENSE.txt`).

## Launcher Iced (GOWA-cMc-Launcher.exe)

`GOWA-cMc-Launcher.exe` is built from `launcher-iced/` with Rust. It links the project's own
`gowa-launcher 0.0.0` package (MIT, root `LICENSE`) and 187 third-party crates from the normal
Windows x64 dependency graph (`cargo tree --locked --target x86_64-pc-windows-msvc -e normal`).
The complete crate list — name, version, SPDX expression, chosen license, authors and the full
license/copyright texts — is generated in `LICENSES/Launcher-Rust-crates.txt` by
`scripts/gen_launcher_licenses.py`.

All 187 crates have a license text attached: 163 from the local cargo registry (verbatim) and
24 fetched from the crate's upstream repository at the default branch's commit, in
`LICENSES/Launcher-Rust-upstream/`. `hexf-parse 0.2.1` is **documented** with both of its
sources, quoted without choosing between them: its `Cargo.toml` declares `CC0-1.0`; the upstream
repository includes an ISC-type `LICENSE`; both sources are included. The official CC0 1.0
Universal legal text (it starts with "Creative Commons Legal Code") is in
`LICENSES/CC0-1.0.txt`; the ISC text follows verbatim:
  - Its `Cargo.toml` (crate `hexf-parse 0.2.1`) declares `license = "CC0-1.0"`; the published
    crate carries no licence file.
  - The upstream repository (`https://github.com/lifthrasiir/hexf`, branch `master`, commit
    `0e69bc4f63895feb51e9b738a8a2d4ec9398957b`) has a `LICENSE` (607 bytes, SHA-256
    `3662a9adfe6feddb077f96dfad3cb30408540a2a3eae5a656b7ff4375e622be0`) that is an ISC-type text
    without a licence-name header. Verbatim:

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

The `0.2.1` tag has no licence file; the upstream LICENSE was fetched from the repository on
2026-12-25 and is kept in `LICENSES/Launcher-Rust-upstream/hexf-parse-0.2.1/` with its
`SOURCE.json`. No licence has been chosen here.

For OR expressions the chosen license is MIT when available, otherwise Apache-2.0. In particular
`self_cell 1.3.0` is taken under Apache-2.0 and `r-efi 7.2.0` under MIT. No crate requires
GPL, LGPL or MPL; there are no MPL crates in the graph. AND expressions take both chosen licenses
(for example `unicode-ident 1.0.27`: MIT AND Unicode-3.0). The generic texts
`BSD-2-Clause.txt`, `BSD-3-Clause.txt`, `ISC.txt`, `Unicode-3.0.txt`, `BSL-1.0.txt`, `0BSD.txt`
and `Apache-2.0-LLVM-exception.txt` are in `LICENSES/`; `LICENSES/README.md` records the crate each
one was copied from. This section covers the Rust crates only, not the launcher's images, fonts
or music. The port's own artwork and music are covered in `LICENSES/ARTWORK.txt`.

## Material criptográfico

Constantes y material de clave que el port contiene o usa; **no se reproduce ningún valor**. Tabla de
origen y alcance (bytes):

| constante | long. | propósito | archivo:línea | origen declarado | licencia del origen | viaja en |
|---|---:|---|---|---|---|---|
| `kNPKlicKey` | 16 | descifra (AES-ECB) el KLIC candidato que abre la cabecera NPDRM | `port/self_decrypt.cpp:19` (uso `:86`) | RPCS3 `rpcs3/Crypto/key_vault.h/.cpp` (comentario `:1-3`) | GPL-2.0 | exe |
| `kNPKlicFree` | 16 | KLIC de licencia libre con el que se descifra el `EBOOT.BIN` del update | `port/self_decrypt.cpp:20` (uso `:183`) | RPCS3 `key_vault.h/.cpp` | GPL-2.0 | exe |
| `kNPErk1C` | 32 | ERK de NPDRM, revisión 0x1C | `port/self_decrypt.cpp:21-22` (usos `:183,189`) | RPCS3 `key_vault.h/.cpp` | GPL-2.0 | exe |
| `kNPRev1C` | 16 | RIV de NPDRM, revisión 0x1C | `port/self_decrypt.cpp:23` (usos `:183,189`) | RPCS3 `key_vault.h/.cpp` | GPL-2.0 | exe |
| `kTargetSha256` | 32 | **no es clave**: hash esperado del `GOWA.elf` 1.12, para validar la salida | `port/self_decrypt.cpp:24-25` (uso `:191`) | hash del proyecto | — (dato) | exe |
| `SBOX`, `RSBOX` | 256, 256 | tablas del algoritmo AES, **no** material de clave | `port/aes_xt.h:11,13` | implementación AES propia | MIT del proyecto | exe (sólo vía `self_decrypt`) |
| `EDAT_KEY_0`, `EDAT_KEY_1` | 16, 16 | claves por bloque de EDAT (ERK/hash de la cabecera) | `ps3recomp/libs/filesystem/edat.c:319-322` | «published NPDRM constants… las mismas dos para todo EDAT» (`edat.c:316-318`; `edat.h:21-23`) | GPL-2.0 [INF] (las lleva RPCS3; el aviso no da licencia propia) | solo repositorio |
| `KLIC_CANDIDATES` — `NP_PSX_KEY`, `NP_KLIC_FREE`, `NP_PSP_KEY_1`, `NP_PSP_KEY_2` | 4 × 16 | KLIC candidatos por tipo de contenido (PSOne Classics / free / PSP Minis / PSP Remasters) | `edat.c:324-333` | «published NPDRM constants» (`edat.h:21-23`) | GPL-2.0 [INF] | solo repositorio |
| `NP_OMAC_KEY_2` | 16 | clave OMAC/CMAC (XOR con el klic) de los hashes de bloque EDAT | `edat.c:353-354` | «published NPDRM constants» | GPL-2.0 [INF] | solo repositorio |
| `SDAT_KEY` | 16 | clave fija de SDATA autodescifrable | `edat.c:355-356` | «published NPDRM constants» | GPL-2.0 [INF] | solo repositorio |
| `s_guest_klic` | 16 × 16 | klicensee que aporta el invitado en `sceNpDrmIsAvailable`; **no es constante** | `edat.c:337`, alta `:340-351`; llamada `ps3recomp/libs/network/sceNp.c:406` | el juego, en ejecución | — | solo repositorio |
| vectores `k`, `p` de `edat_selftest` | 16, 16 | **no son claves**: vectores de prueba AES | `edat.c:376-378` | prueba estándar | — | solo repositorio |
| `SDAT_KEY`, `EDAT_KEY_0`, `ZERO_IV` | 16, 16, 16 | clave SDATA/EDAT y un IV todo ceros (no secreto) para `cellFsSdataOpen` | `ps3recomp/runtime/ppu/sdata_decrypt.h:132-134` | «fixed keys… verified against RPCS3 Crypto/unedat.cpp» (`sdata_decrypt.h:5-8`) | GPL-2.0 [INF] | solo repositorio |
| `PS3_NPDRM_KEY` | 16 | clave AES-CTR del flujo PKG retail (`crypt_stream`) | `scripts/ps3pkg.py:32` (uso `:334-336`) | formato de PKG tomado de PyKG (MIT, © 2026 Aphelion; `ps3pkg.py:1-5`); [INF] la constante viene con ese código | MIT (PyKG) | `kit\scripts\ps3pkg.py` (idéntico al del repo) y repositorio; no en el exe |
| `NP_KLIC_KEY`, `NPDRM_ERK_1C`, `NPDRM_RIV_1C`, `APP_ERK_1C`, `APP_RIV_1C`, `NP_KLIC_FREE` | 16, 32, 16, 32, 16, 16 | prototipo Python del descifrador propio; `APP_ERK_1C`, `APP_RIV_1C` y `NP_KLIC_FREE` están declaradas sin uso | `scripts/decrypt_self_port.py:13-18` | «Claves portadas de RPCS3 (GPL-2.0), key_vault.h/.cpp» (`:8`; cita un `docs/DECRYPT-PORT-NOTES.md` que no existe) | GPL-2.0 | solo repositorio (no está en `kit\scripts`) |
| `TARGET_SHA256` | 32 (64 hex) | **no es clave**: hash esperado, declarado sin uso | `scripts/decrypt_self_port.py:19` | ídem | — (dato) | solo repositorio |
| `SDAT_KEY`, `EDAT_KEY_0` | 16, 16 | descifrar SDATA para extraer job modules | `ps3recomp/tools/extract_jobmods.py:23-24` | «same algorithm as the runtime's sdata_decrypt.h… verified against RPCS3 Crypto/unedat.cpp» (`:7-9`) | GPL-2.0 [INF] | solo repositorio (no está en el kit) |

No hay clave fija en `port/game_prepare.cpp`: su ruta saca en ejecución ventanas de 16 bytes de los
datos del `EBOOT.BIN` del jugador y se las pasa a `rpcs3.exe --decrypt` por stdin
(`port/game_prepare.cpp:257-319,426-439`). `port/launcher.cpp:3795-3820` convierte un KLIC que teclea
el jugador en un `.rap`; tampoco hay una constante.

Alcance: `PS3RECOMP_NO_DECRYPT=ON` (el build actual, `CMakeCache.txt`; `scripts/gowa.py:444`) deja
`edat.c` en stubs (`edat.c:28-37`) y no incluye `sdata_decrypt.h` (`ppu_fs.cpp:22-26`): **las
constantes EDAT/SDATA de arriba no van en el `GOWA-cMc.exe` de `build_hybrid`**. Las de
`port/self_decrypt.cpp` sí están enlazadas en el exe (`GOWA-cMc.map`). `PS3_NPDRM_KEY` viaja en
`kit\scripts\ps3pkg.py` (y en el repo), no en el exe. Las de `decrypt_self_port.py` y
`extract_jobmods.py` están sólo en el árbol del repositorio.
