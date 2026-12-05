<div align="center">

# GOWA_cMc_OmniPort

**God of War: Ascension · BCUS98232 · Windows x64**

![Versión](https://img.shields.io/badge/version-v0.1.7-orange)
![Plataforma](https://img.shields.io/badge/platform-Windows%20x64-lightgrey)
![Estado](https://img.shields.io/badge/status-alpha-orange)
![Licencia](https://img.shields.io/badge/license-MIT-blue)

</div>

Port nativo de **God of War: Ascension** (PS3, BCUS98232) para Windows x64.
El código del juego se ejecuta traducido a x86-64 y el RSX se dibuja con Direct3D 12:
no hay emulador durante la partida. RPCS3 se usa solo para descifrar tu copia.

Repositorio y versiones:
<https://github.com/cMc292/GOWA_cMc_OmniPort>

> [!IMPORTANT]
> Este paquete **no contiene archivos del juego**. Necesitas tu propia copia legítima de
> **BCUS98232 1.12** con su Update. No se incluye `GOWA.elf`: se genera en la primera ejecución.
> Consulta [Legal](#user-content-legal).

**Novedades de v0.1.7:** el panel de ajustes **F1** y el **aviso de Escape** estrenan la identidad del
launcher (Cinzel, paleta, insignias), el **panel GC** pasa a cuatro tamaños, todos los **avisos del
overlay** van traducidos, y **XeSS sale del escalado**: quedan **FSR 4.1 (escalador ML 4.1.2)** y
**FSR 3.1**, con la **generación de fotogramas** de FSR.

## Contenido <a id="user-content-contenido"></a>

- [Estado](#user-content-estado)
- [Características](#user-content-características)
- [Descarga e instalación](#user-content-descarga-e-instalación)
- [Requisitos](#user-content-requisitos)
- [Primera ejecución](#user-content-primera-ejecución)
- [Mods](#user-content-mods)
- [Controles](#user-content-controles)
- [Solución de problemas](#user-content-solución-de-problemas)
- [Preguntas frecuentes](#user-content-preguntas-frecuentes)
- [Legal](#user-content-legal)
- [Créditos](#user-content-créditos)
- [Licencia](#user-content-licencia)
- [Información de la build](#user-content-información-de-la-build)

## Estado <a id="user-content-estado"></a>

- **Juego:** God of War: Ascension **BCUS98232 1.12**, con su Update instalado en RPCS3.
- **Plataforma:** Windows 10 u 11, 64 bits.
- **GPU:** compatible con Direct3D 12.
- **Online:** no soportado; el port es para un jugador.
- **Primera carga:** compila los shaders del juego; puede tardar varios minutos.
- **Paquete:** portable, sin instalador. La configuración, los logs y el caché quedan junto al
  ejecutable gracias a `portable.txt`.

## Características <a id="user-content-características"></a>

- **Launcher cMc:** 11 páginas para gráficos, pantalla, controles, parches, cheats, mods, sistema,
  trofeos, acerca de y log.
- **Launcher moderno único:** la interfaz clásica se retiró; ya no se puede volver a ella.
- **Portada, wordmark y música dentro del ejecutable:** se ven y suenan igual en cualquier equipo.
- **Música del launcher con interruptor** en la pantalla de inicio.
- **Aviso de nueva versión** en la pantalla de inicio, con enlace a la página del release.
- **Idiomas:** launcher en inglés, español, portugués de Brasil, francés, alemán e italiano;
  cambio en caliente al pulsar **GUARDAR**.
- **Juego:** idioma limitado a los idiomas reales del disco: English, French, Portuguese (Brazil)
  y Spanish (Latin America).
- **Imagen:** FSR, SMAA, filtrado anisotrópico, vibrance y contraste.
- **Pantalla:** ventana, borderless, ultrawide, VSync, límite de FPS y panel GC.
- **Shaders:** compilación con DXC y caché persistente entre ejecuciones. La ventana de
  compilación es normal (1280×720), muestra el progreso traducido y se cierra sola al terminar.
- **Parches:** MLAA, profundidad de campo, motion blur, sombras y mesh trimming.
- **Cheats:** daño, orbes, magia, objetos, furia y dobles saltos.
- **Controles:** Xbox/XInput y PlayStation mediante SDL3; teclado y ratón.
- **Panel de ajustes en juego (F1):** el mismo vocabulario visual que el launcher — Cinzel, paleta,
  radios e insignias — y en sus seis idiomas, con la descripción de cada ajuste.
- **Aviso de Escape:** texto nítido a resolución del panel y los botones del mando conectado
  (**A/B** con Xbox, **✕/○** con PlayStation) en el pie.
- **Panel GC (F10):** banda con el título, gráfico de fotogramas en oro y cuatro tamaños —
  **mínimo** (solo lecturas y gráfico), compacto, normal y grande — con ocultar en el mismo ciclo.
- **Avisos del overlay traducidos:** cambio ventana/borderless (F11), texturas (F9), capturas y
  panel, con la estética del launcher.
- **Mods:** carpeta `mods` funcional; mods por carpeta o `.zip`.
- **Guardados:** copias de seguridad antes de sobrescribir.
- **Informes:** `GOWA-cMc.exe --report` genera un ZIP con los logs y tus rutas ocultas.

### Gráficos: FSR 4.1.2, generación de fotogramas y HDR

- **Escalado:** Bilineal, Bilineal nítido, AMD FSR 1, **AMD FSR 3.1** y **AMD FSR 4.1**, en el
  launcher y en el panel F1. Con **FSR 4.1** se fija el **escalador ML 4.1.2**, en AMD Radeon RX 6000
  y posteriores (en las RX 6000, controlador 26.10.1 o posterior); con **FSR 3.1** se usa el
  escalador temporal **3.1.6**, que funciona en cualquier GPU. FSR 4.1 deja bordes y líneas finas más
  limpios; FSR 3.1 conserva algo más de nitidez en las texturas y cuesta menos a la GPU.
- **Generación de fotogramas** (apagada por defecto): duplica los fotogramas que llegan a la
  pantalla —30 a 60 Hz, 60 a 120 Hz— con los vectores de movimiento, la profundidad y el jitter de
  FSR. El juego queda a la mitad del refresco del monitor, así que conviene **VSync**; por debajo de
  25 FPS se aparta sola, y `graphics.frame_generation_refresh` fija el ritmo a mano para pantallas
  VRR. Necesita el parche **Disable MLAA** activo y el **motion blur** del juego sin desactivar: de
  sus pases salen los vectores.
- **Resolución interna** (720p, 1080p, 1440p, 4K o la ventana) y **resolución de salida de los
  escaladores** (auto, 720p–4K): la escena se dibuja a la resolución que elijas y FSR la lleva al
  tamaño de la ventana.
- **FSR 4 en color lineal** (`graphics.fsr_linear`): un pase extra para que vibrance, contraste y
  nitidez mantengan su aspecto con el escalador ML.
- **HDR10**, con brillo máximo y blanco de papel, en una pantalla que Windows tenga en HDR.
- **Movimiento y latencia:** **VSync**, **baja latencia** (un fotograma en vuelo), límite de
  **20/30/120/144 FPS** y **contador de FPS** con la carga de CPU, GPU, PPU, SPU y RSX.
- **Sin XeSS desde v0.1.7:** el escalado solo ofrece FSR; la generación de fotogramas de XeSS queda
  en un aviso y el valor `xess` del `.ini` migra a FSR 4.1 o 3.1.

## Descarga e instalación <a id="user-content-descarga-e-instalación"></a>

1. Descarga el ZIP desde la página de releases.
2. Comprueba el SHA-256 con el archivo `SHA256SUMS-v0.1.7.txt` incluido en el release.
3. Extrae el ZIP en una **ruta corta**, por ejemplo `C:\GOWA` o el Escritorio. Evita rutas
   profundas: Windows y el juego tienen un límite práctico de 260 caracteres que puede impedir
   abrir WAD o vídeos.
4. No hace falta instalar Visual C++, FFmpeg ni DXC: van incluidos.

`portable.txt` está incluido. No borres `portable.txt` si quieres que la configuración, los logs y
el caché sigan junto al ejecutable.

### RecompLauncher

El release incluye `recomplauncher.json` en la raíz del ZIP con el nombre del proyecto, el
repositorio, el ejecutable y las rutas de configuración y guardados.

## Requisitos <a id="user-content-requisitos"></a>

- Windows 10 u 11, 64 bits.
- CPU con AVX2 y FMA.
- GPU compatible con Direct3D 12.
- Tu copia legítima de **BCUS98232 1.12** con el Update `1.04–1.12`.
- RPCS3 para descifrar el juego la primera vez, o tu propio `GOWA.elf`.

El paquete no incluye el juego, licencias, `PS3_GAME`, `*.psarc`, `EBOOT`, vídeos ni trofeos.

## Primera ejecución <a id="user-content-primera-ejecución"></a>

1. Ejecuta `GOWA-cMc.exe`.
2. En **SISTEMA**, elige la carpeta que contiene **`PS3_GAME`**. No elijas `Update\BCUS98232`:
   no tiene `ARCHIVES` y el juego se cerraría después de la pantalla de carga.
3. El launcher busca el Update y descifra `GOWA.SELF` con RPCS3.
4. Aparecerá **COMPILANDO SHADERS** en una ventana normal. Deja que termine; es normal que tarde
   varios minutos la primera vez. No es un cuelgue: la ventana muestra el progreso y se cierra sola.
5. Cuando HOME muestre `GOWA.elf listo` y los shaders estén listos, pulsa **PLAY**.
6. En los siguientes arranques se usa el `GOWA.elf` y el caché ya generados.

Si ya tienes un `GOWA.elf`, usa **USAR GOWA.ELF...** en SISTEMA.

## Mods <a id="user-content-mods"></a>

El paquete incluye una carpeta `mods` funcional, con `skip-intro` ya convertido al formato del port:

```text
mods\skip-intro\mod.ini
mods\skip-intro\archive\INTRO\BOOT_BCES01741.TXT
mods\skip-intro\archive\INTRO\BOOT_BCUS98232.TXT
```

- **MODS** en el launcher lista los mods y permite activarlos, desactivarlos y ordenarlos.
- Un mod puede ser una carpeta o un `.zip` dentro de `mods`.
- Formato: `mod.ini` y archivos en `archive\` o `USRDIR\`.
- Los mods son solo archivos: no se ejecuta código de un mod.
- El paquete incluye `kit\python` y `kit\scripts\modpack.py` para empaquetar los mods en el primer
  arranque.

`skip-intro` salta los avisos y logos iniciales. Se puede desactivar en MODS.

## Controles <a id="user-content-controles"></a>

| Tecla | Acción |
|---|---|
| `F10` | Panel GC: mínimo → compacto → normal → grande → oculto |
| `F11` | Ventana / borderless |
| `F12` | Captura de pantalla |
| `F9` | Releer texturas |
| `ESC` | Cerrar el juego, si está activado en SISTEMA |

El launcher se controla con ratón y teclado; los mandos Xbox y PlayStation se configuran en
**CONTROLES**.

## Solución de problemas <a id="user-content-solución-de-problemas"></a>

### Se queda en COMPILANDO SHADERS

Es la primera compilación. No cierres el juego; cuando termine se guarda el caché y los siguientes
arranques son rápidos. Si se cierra, vuelve a abrirlo: continúa desde donde iba.

### La ventana de shaders está en otro idioma

El idioma de esa ventana es el que hayas elegido en el launcher. Cámbialo con el botón de idioma de
la pantalla de inicio o en SISTEMA, y vuelve a compilar.

### El juego se cierra después de la pantalla de carga

Estás apuntando al Update. Selecciona la carpeta del **disco**, la que contiene `PS3_GAME`.

### No reconoce el mando PlayStation

Comprueba que `SDL3.dll` está junto a `GOWA-cMc.exe`. El paquete lo incluye. Xbox usa XInput;
PS4/PS5 usa SDL3.

### No compilan los pixel shaders

Comprueba que están junto al ejecutable:

```text
dxcompiler.dll
dxil.dll
```

y el runtime de Visual C++:

```text
MSVCP140.dll
VCRUNTIME140.dll
VCRUNTIME140_1.dll
CONCRT140.dll
```

### Error al abrir WAD o vídeos

Extrae el paquete en una ruta más corta. No uses una carpeta con una ruta muy profunda.

### El launcher no encuentra el juego

En SISTEMA elige manualmente la carpeta que contiene `PS3_GAME`. No elijas `Update\BCUS98232`.

## Preguntas frecuentes <a id="user-content-preguntas-frecuentes"></a>

### ¿Es una versión oficial de PC?

No. *God of War: Ascension* solo salió en PlayStation 3. Este es un proyecto de aficionados, sin
ánimo de lucro y no afiliado a Sony.

### ¿Necesito el juego original?

Sí. El paquete no contiene código ni archivos del juego. Necesitas una copia legítima de BCUS98232
1.12 y su Update.

### ¿Por qué el paquete no incluye `GOWA.elf`?

Porque es código derivado del juego. El launcher lo genera desde tu `GOWA.SELF` con RPCS3 y tu
copia legal.

### ¿RPCS3 es necesario para jugar?

No. Solo se usa para descifrar la primera vez. Después, el juego se ejecuta nativo con Direct3D 12.

### ¿Puedo usar mods?

Sí. La carpeta `mods` está incluida y es funcional. Añade carpetas o `.zip` y actívalos en MODS.

### ¿Por qué tarda la primera vez?

Porque compila los shaders del juego. Es un proceso único por versión; después se usa el caché
generado.

## Legal <a id="user-content-legal"></a>

Aviso legal

Este release no contiene archivos del juego: ni PS3_GAME, ni *.psarc, ni EBOOT, ni vídeos, ni
trofeos, ni claves o licencias de la consola.

El ejecutable contiene código traducido del juego, obra derivada de God of War: Ascension: se
ofrece para usarse con una copia legítima y la licencia MIT del proyecto no la cubre.

God of War es una marca de Sony Interactive Entertainment LLC / Santa Monica Studio. Proyecto de
aficionados, sin ánimo de lucro, no afiliado a Sony.

## Créditos <a id="user-content-créditos"></a>

- **Motor y runtime:** ps3recomp — © 2026 Ned Heller / sp00nznet (MIT):
  <https://github.com/sp00nznet/ps3recomp>
- **Código base heredado:** Ascension-R — © 2026 Ryan Bagas (MIT):
  <https://github.com/rigaz29/Ascension-R>
- **Port a BCUS98232, launcher, traducciones y correcciones:** cMc-OmniPort:
  <https://github.com/cMc292/GOWA_cMc_OmniPort>
- **RecompLauncher** — manifiesto de integración:
  <https://recomplauncher.com>

El texto íntegro de las licencias de terceros está en `LICENSES/`, `THIRD-PARTY.txt` y
`THIRD_PARTY_NOTICES.md`. La oferta de fuente de FFmpeg está en `SOURCE_OFFER.txt`.

## Licencia <a id="user-content-licencia"></a>

El código del proyecto está bajo la licencia **MIT**; consulta `LICENSE`.
La licencia MIT **no cubre** el juego ni el código derivado de él.

## Información de la build <a id="user-content-información-de-la-build"></a>

```text
Paquete:      v0.1.7
Ejecutable:   B5F180C495BB8D51C951BF05BCFDDB29786631B0620FD25EAB6E3A20DB0A36BB
Compilado:    2026-12-05
Tamaño:       106.208.256 bytes
Repositorio:  https://github.com/cMc292/GOWA_cMc_OmniPort
```

**Full Changelog**: https://github.com/cMc292/GOWA_cMc_OmniPort/compare/v0.1.6...v0.1.7
