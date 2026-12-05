> **Nota para el launcher.** La página ACERCA DE muestra esta información desde las claves
> `about.*` de `locale\*.lang`: la versión sale de `port\version.h`, y la fecha de compilación y
> el SHA-256 se calculan del ejecutable que se está ejecutando. Para publicar una versión nueva:
> edita `about.news.N` (y `about.feature.N` si tocan) en los seis idiomas, sube
> `GOWA_RELEASE_VERSION`, pasa `scripts\check_locale.py` y copia `locale\` a `build2\locale`.
> La página dibuja mientras la clave exista, así que puedes añadir o quitar viñetas sin tocar código.

 Créditos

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

Características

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

Aviso legal

Este release no contiene archivos del juego: ni PS3_GAME, ni *.psarc, ni EBOOT, ni vídeos, ni
trofeos, ni claves o licencias de la consola.
El ejecutable contiene código traducido del juego, obra derivada de God of War: Ascension: se
ofrece para usarse con una copia legítima y la licencia MIT del proyecto no la cubre.
God of War es una marca de Sony Interactive Entertainment LLC / Santa Monica Studio. Proyecto de aficionados, sin ánimo de lucro, no afiliado a Sony.

Licencia

El código del proyecto está bajo la licencia **MIT**; consulta `LICENSE`.
La licencia MIT **no cubre** el juego ni el código derivado de él.

Información de la build

Paquete:      v0.1.7
Ejecutable:   B5F180C495BB8D51C951BF05BCFDDB29786631B0620FD25EAB6E3A20DB0A36BB
Compilado:    2026-12-05
Tamaño:       106.208.256 bytes
**Full Changelog**: https://github.com/cMc292/GOWA_cMc_OmniPort/compare/v0.1.6...v0.1.7
