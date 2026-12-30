# GOWA_cMc_OmniPort

**God of War: Ascension · BCUS98232 · Windows x64**

Repositorio: <https://github.com/cMc292/GOWA_cMc_OmniPort> · [Última versión](https://github.com/cMc292/GOWA_cMc_OmniPort/releases)

Port nativo de **God of War: Ascension** (PS3, BCUS98232) para Windows x64,
hecho con recompilación estática mediante [ps3recomp](https://github.com/sp00nznet/ps3recomp).
El código PPU y SPU se traduce a x86-64 y el RSX se dibuja con Direct3D 12:
no hay emulador durante la partida. El port no necesita RPCS3: instala y descifra tu copia con
sus propios medios.

> [!IMPORTANT]
> El paquete publicado no incluye archivos del juego. Necesitas tu propia copia legítima de
> **BCUS98232 1.12** con su Update. Consulta [Qué no incluye](#qué-no-incluye) y
> [Legal](#legal).

## Estado

- **Versión:** v0.1.9.
- **Juego:** God of War: Ascension, BCUS98232 1.12, con su Update.
- **Plataforma:** Windows 10 u 11, 64 bits.
- **GPU:** compatible con Direct3D 12.
- **Online:** no soportado; el port es para un jugador.
- **Paquete:** portable, sin instalador; la configuración, los logs y la caché quedan junto al
  ejecutable.
- **Primera carga:** los shaders se compilan la primera vez; tarda unos minutos y después se
  reutiliza la caché.

## El launcher

El launcher es `GOWA-cMc-Launcher.exe`. Tiene diez páginas: Inicio, Gráficos, Juego, Controles,
Parches, Mods, Trofeos, Comunidad, Avanzado y Acerca de. Avanzado se divide en Suministro,
Interfaz, Motor, Registro y Rendimiento.

- **Inicio:** muestra el estado del suministro y ofrece **JUGAR** (`PLAY` en la interfaz en
  inglés) y **SUMINISTRO .PKG** (`SUPPLY .PKG`).
- **Avanzado → Suministro:** se elige la carpeta del juego, se instala la actualización y se
  genera `GOWA.elf`.
- **Comunidad:** la red de la comunidad aún no está integrada en este port.

El paquete incluye `recomplauncher.json`, el manifiesto de integración con
[RecompLauncher](https://recomplauncher.com).

## Capturas

Las capturas muestran la interfaz en inglés.

![Inicio](docs/img/launcher/01_home.png)

*Inicio.*

![Gráficos: imagen](docs/img/launcher/02_graphics_image.png)

*Gráficos: imagen.*

![Gráficos: pantalla](docs/img/launcher/03_graphics_display.png)

*Gráficos: pantalla.*

![Juego: sistema](docs/img/launcher/05_game_system.png)

*Juego: sistema.*

![Mandos](docs/img/launcher/06_controls.png)

*Mandos.*

![Parches](docs/img/launcher/07_patches.png)

*Parches.*

![Mods](docs/img/launcher/08_mods.png)

*Mods.*

![Acerca de](docs/img/launcher/13_about.png)

*Acerca de.*

![Suministro de ficheros del juego](docs/img/launcher/15_advanced_supply.png)

*Suministro de ficheros del juego.*

## Requisitos

- Windows 10 u 11, 64 bits.
- CPU con AVX2 y FMA.
- GPU compatible con Direct3D 12.
- Tu copia legítima de **BCUS98232 1.12** y la carpeta con los `.pkg` de su actualización
  (1.04 a 1.12).
- No hace falta RPCS3: el suministro instala la actualización y genera `GOWA.elf`. Si ya tienes
  un `GOWA.elf`, puedes indicar su ruta en el campo **Eje del puerto (ELF)** de Avanzado →
  Suministro.

## Qué no incluye

- Archivos del juego: `PS3_GAME`, `*.psarc`, `EBOOT`, vídeos, trofeos y licencias RAP/RIF.
- `GOWA.elf`: se genera al instalar la actualización sobre tu copia.
- Firmware de consola ni RPCS3.
- El Update: lo aporta el usuario.
- Una carpeta `icons\xbox`: los iconos Xbox incrustados sí van en el ejecutable.

## Instalación y primer uso

1. Descarga el ZIP portable y extráelo en una **ruta corta**, cerca de la raíz de una unidad.
   Evita rutas profundas: Windows y el juego tienen un límite práctico de 260 caracteres.
2. Ejecuta `GOWA-cMc-Launcher.exe`. `GOWA-cMc.exe` es el motor y la línea de comandos; no hace
   falta abrirlo para jugar.
3. En **Avanzado → Suministro**, elige la carpeta del juego: la que contiene **`PS3_GAME`**.
   No elijas `Update\BCUS98232`; no tiene `ARCHIVES`.
4. En esa misma página, pulsa **SUMINISTRO .PKG** y elige la carpeta con los `.pkg` de la
   actualización (1.04 a 1.12). El launcher instala la actualización y genera `GOWA.elf`. No hace
   falta RPCS3.
5. Cuando Inicio muestre **`GOWA.elf listo`** (`GOWA.elf ready` en la interfaz en inglés), pulsa
   **JUGAR**.
6. La primera vez que pulses **JUGAR**, el motor compila los shaders; tarda unos minutos. En los
   arranques siguientes se usa la caché.

Si ya tienes un `GOWA.elf`, indica su ruta en el campo **Eje del puerto (ELF)** de Avanzado →
Suministro.

## Notas conocidas

- En el primer arranque, el motor compila los shaders; en la máquina de pruebas tardó unos 4 minutos y la caché ocupa entre 430 y 460 MB. Se reutiliza en los arranques siguientes.
- Con VSync activado, el objetivo es 60 fotogramas por segundo; en escenas muy exigentes puede bajar ligeramente.
- Pueden aparecer tirones puntuales de décimas de segundo, sobre todo al salir de algunas cinemáticas.

## Atajos de teclado

| Tecla | Acción |
|---|---|
| `F1` | Abre y cierra el panel de ajustes en juego. |
| `F9` | Vuelve a cargar las texturas desde la memoria del juego (diagnóstico). |
| `F10` | Recorre los cuatro tamaños del panel GC y el estado oculto. |
| `F11` | Alterna ventana y pantalla completa sin bordes. |
| `F12` | Captura de pantalla. |
| `Esc` | Cierra el juego, si está activado en CONTROLES. |

El panel GC tiene cuatro tamaños (mínimo, compacto, normal y grande) y se puede ocultar; `F10`
solo actúa si el contador de FPS está activado. Con el escalado XeSS activo, `F11` no cambia la
salida y muestra un aviso.

Por defecto, `Esc` pide confirmación antes de cerrar. Las opciones **Esc cierra el juego** y
**Esc pregunta antes de cerrar** están en **CONTROLES**: si desactivas la pregunta, cierra al
momento; si desactivas **Esc cierra el juego**, la tecla queda libre para el juego.

## Mando

El port admite mandos Xbox por XInput y PlayStation por SDL3, además de teclado y ratón.

En los mandos, SELECT y START pasan la pulsación normal al juego. Mantén **SELECT 500 ms** para
abrir el panel F1 y **START 1500 ms** para mostrar el aviso de cierre (el mismo que abre Escape).

## Iconos de botones

En **CONTROLES → Iconos de botones** se elige entre automático (Xbox con un mando XInput; si no,
PlayStation), Xbox y PlayStation. El paquete no incluye una carpeta de iconos: lleva cinco glifos
Xbox incrustados (A, B, X, Y y View), del FREE Input Prompts Pack V7 de JulioCacko (CC0 1.0), y
el resto de las texturas son las del juego cuando no hay un pack.

El motor admite una carpeta `icons\xbox` opcional, junto a la configuración o al ejecutable, para
usar un pack propio. Esa carpeta no se distribuye en el paquete.

## Mods

El port lee la carpeta `mods` situada junto a la configuración. Un mod puede ser una carpeta o un
`.zip`; el launcher lo muestra en **MODS**, donde se activa, desactiva y ordena.

Formato admitido:

```text
mod.ini
archive\...
USRDIR\...
```

El paquete incluye el mod **Saltar intro cMc** (MIT). Quita solo las pantallas de aviso y los
logotipos del arranque y pasa directo a la carga; no salta las cinemáticas de la historia. Se
activa o desactiva desde MODS, con la casilla **Saltar intro** de Inicio o con la opción **Omitir
pantallas de inicio (solo mod Saltar intro cMc)** de Juego.

Los mods son solo archivos: el port no ejecuta código de un mod. Para texturas se admiten PNG y
DDS (BC1, BC2, BC3, BC5, BC7 y texeles de 32 bits); el detalle está en
[docs/MODDING.md](docs/MODDING.md).

## Idiomas

El launcher está traducido a seis idiomas: inglés, español, portugués de Brasil, francés, alemán
e italiano. El idioma del launcher se elige en **Avanzado → Interfaz** y es una opción aparte del
idioma del juego.

## Red y privacidad

El port no añade telemetría ni cuentas. El launcher (`GOWA-cMc-Launcher.exe`) no hace peticiones
de red: no comprueba si hay versión nueva ni descarga RPCS3. Los enlaces se abren en el navegador
del sistema. El launcher arranca el juego con `GOWA-cMc.exe --no-launcher`.

El port es para un jugador. La red de PS3 está offline por defecto: `cellNetCtl` responde como sin
conexión y `sys_net` solo abre sockets reales con `PS3_NET_ONLINE=1` en el entorno (no es un ajuste
del `.ini`).

Si abres `GOWA-cMc.exe` directamente, aparece el launcher antiguo integrado, que sí puede usar la
red: si `launcher.update_check` está activo, consulta las versiones de este repositorio en
`api.github.com` (dos `GET` por HTTPS, con `User-Agent`, `Accept` y `X-GitHub-Api-Version` propios,
sin cuerpo, cuenta ni cookies) y, solo al pulsar **DESCARGAR RPCS3**, descarga RPCS3 desde GitHub
con peticiones `Range`. Esas peticiones no envían datos de la partida. Con `--no-launcher`, como
hace este launcher, no se ejecutan.

## Informes de problemas

En **Avanzado → Interfaz**, la acción **Informe de problema** (botón **ABRIR**) ejecuta
`GOWA-cMc.exe --report`. El informe es un ZIP que se guarda en `logs`, junto a la configuración,
como `report-AAAAMMDD-HHMMSS.zip` (fecha y hora local). Al terminar, el launcher muestra su ruta y
abre el ZIP con el programa predeterminado de Windows.

El ZIP incluye los logs recientes, la configuración, los datos del sistema y los eventos de
Windows del juego. Las rutas, el usuario y el nombre del PC se ocultan. No incluye archivos del
juego ni las partidas: estas solo entran si se ejecuta a mano
`GOWA-cMc.exe --report --with-saves`. El informe no se envía a ninguna parte.

El mismo ZIP se puede crear sin abrir el launcher con `GOWA-cMc.exe --report`.

## Notas de Windows

### SmartScreen y archivos descargados

El ejecutable no está firmado. Al ejecutar por primera vez un archivo descargado de Internet,
Windows puede mostrar el aviso de SmartScreen; el archivo lleva la marca Mark of the Web. Si
descargaste el paquete de este repositorio, puedes continuar desde **Más información** →
**Ejecutar de todas formas**. Para quitar la marca del archivo: clic derecho → **Propiedades** →
**Desbloquear**. Más información sobre la marca y el Administrador de datos adjuntos:
<https://support.microsoft.com/en-us/windows/security/information-about-the-attachment-manager-in-microsoft-windows>.

### Ediciones N y KN

Las ediciones N y KN de Windows no incluyen Media Foundation de serie. El launcher lo usa para
su música y el motor para la música de la pantalla de carga. Si no se oye, instala el Media
Feature Pack para tu versión de Windows:
<https://support.microsoft.com/en-us/windows/experience/platform-variants/media-feature-pack-list-for-windows-n-editions>.

## Créditos y licencias

La página **Acerca de** muestra estos créditos:

- cMc-OmniPort — cMc — MIT.
- ps3recomp — © 2026 Ned Heller / sp00nznet — MIT.
- Ascension-R — © 2026 Ryan Bagas — MIT.
- GoW-Ascension-Recomp — © 2026 BilalReloaded — MIT.
- Iced y 187 crates Rust de terceros — © 2019 Héctor Ramón, Iced contributors, y autores de cada crate — MIT y otras licencias permisivas; detalle en LICENSES/.
- FFmpeg — proyecto FFmpeg — GNU LGPL 2.1 o posterior.
- DirectX Shader Compiler (DXC) — University of Illinois at Urbana-Champaign — University of Illinois/NCSA (LLVM Release License).
- Intel XeSS SDK — © 2025 Intel Corporation — Intel Simplified Software License (octubre de 2022).
- AMD FidelityFX SDK y FSR 1 — Advanced Micro Devices, Inc. — MIT.
- SDL3 — © 1997-2026 Sam Lantinga — zlib.
- Cinzel — © 2020 The Cinzel Project Authors — SIL OFL 1.1.
- Silkscreen — © 2001 The Silkscreen Project Authors — SIL OFL 1.1.
- Arte y música propios: imágenes dibujadas mediante código (shaders, gráficos SVG y scripts de Python) escrito por Claude, de Anthropic, a petición de cMc; música: composiciones de cMc. Términos en LICENSES/ARTWORK.txt.
- Python — © 2001-2023 Python Software Foundation — PSF License Version 2; PyCryptodome — autores de cada pieza — dominio público / BSD 2-Clause.
- Imágenes de mandos: SpartanPort, con orígenes en gamepad-viewer (© 2021 Dracula Theme) y dualsense-tester (© 2023 Xuezhou Dai), MIT; iconos de botones: FREE Input Prompts Pack V7 de JulioCacko, CC0 1.0.

Los cinco iconos Xbox incrustados (A, B, X, Y y View) proceden de ese pack y son CC0 1.0.

Además, los textos y avisos del proyecto reconocen:

- RPCS3 — tablas de claves de descifrado SELF (GPL-2.0; `LICENSES/RPCS3-GPL-2.0.txt` y `LICENSES/GPL-2.0.txt`). No se distribuye binario de RPCS3.
- PyKG — formato de PKG (MIT, © 2026 Aphelion; <https://github.com/AphelionWasTaken/PyKG>); base de `scripts/ps3pkg.py`.
- Source Sans 3 — tipografía de la interfaz (SIL OFL 1.1; © 2010-2024 Adobe; `third_party/source-sans-3/OFL.txt`).
- JetBrains Mono — tipografía monoespaciada (SIL OFL 1.1; © 2020 The JetBrains Mono Project Authors; `third_party/jetbrains-mono/OFL.txt`).

Los textos completos están en [CREDITOS.md](CREDITOS.md), [LICENSE](LICENSE),
[LICENSES/](LICENSES/README.md), [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md),
[THIRD-PARTY.txt](THIRD-PARTY.txt) y [SOURCE_OFFER.txt](SOURCE_OFFER.txt). Léelos antes de
redistribuir.

## Legal

Aviso legal

Este release no contiene archivos del juego: ni PS3_GAME, ni *.psarc, ni EBOOT, ni vídeos, ni trofeos, ni licencias RAP/RIF. El port incluye su propio descifrador de SELF/PKG (port/self_decrypt.cpp, aes_xt.h; ps3pkg.py en el kit (kit\scripts\ps3pkg.py)), que usa constantes del esquema NPDRM de PS3, de origen público (RPCS3, GPL-2.0, y PyKG, MIT). No incluye el juego ni firmware de consola; el usuario aporta su propio juego.

El ejecutable contiene código traducido del juego, obra derivada de God of War: Ascension: se ofrece para usarse con una copia legítima y la licencia MIT del proyecto no la cubre.

God of War es una marca de Sony Interactive Entertainment LLC / Santa Monica Studio. Proyecto de aficionados, sin ánimo de lucro, no afiliado a Sony.

## Licencia

El código propio del proyecto está bajo la licencia **MIT**; consulta [LICENSE](LICENSE). Esa
licencia detalla el alcance por rutas y **no cubre** el juego ni el código derivado de él. Los
términos del arte y la música propios están en [LICENSES/ARTWORK.txt](LICENSES/ARTWORK.txt); los
textos de terceros, en [LICENSES/](LICENSES/README.md) y
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).
