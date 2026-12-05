# Sesión dedicada: publicar releases en GitHub

> Guía operativa para publicar **v0.1.7** de `GOWA_cMc_OmniPort` en
> <https://github.com/cMc292/GOWA_cMc_OmniPort>.
> Solo se trabaja con el paquete, el README y el release. No se toca código, juego ni estética.

---

## 0. Empieza por aquí (todo listo para copiar y pegar)

**Valores exactos de esta publicación**

| Dato | Valor |
|---|---|
| Versión / tag | `0.1.7` / `v0.1.7` (`port\version.h` y `VERSION` de `build_pkg.py`) |
| Rama actual | `perf-present` |
| Ejecutable a empaquetar | `build2\GOWA-cMc.exe` · **2026-12-05 00:03:17** · **106.208.256 bytes** |
| SHA-256 del ejecutable | `B5F180C495BB8D51C951BF05BCFDDB29786631B0620FD25EAB6E3A20DB0A36BB` |
| ZIP | `GOWA_cMc_OmniPort-v0.1.7-Windows-x64.zip` |
| Checksums | `SHA256SUMS-v0.1.7.txt` |
| Cuerpo del release | `docs\notes\RELEASE-NOTES-v0.1.7.md` — **ya está rellenado: se pega tal cual** |
| Página del release | `https://github.com/cMc292/GOWA_cMc_OmniPort/releases/tag/v0.1.7` |
| `python` / `git` / `gh` | 3.12.10 · 2.55.0 · 2.101.0 (autenticado como cMc292) |

**Comandos, en orden** (PowerShell, desde la raíz del repositorio):

```powershell
cd C:\GOWA-Independent\GOWA_cMc_OmniPort

# 1) Comprobar que el ejecutable es el esperado
Get-Item build2\GOWA-cMc.exe | Select-Object LastWriteTime,Length
(Get-FileHash build2\GOWA-cMc.exe -Algorithm SHA256).Hash
# Esperado: 2026-12-05 00:03:17 · 106.208.256 bytes
#           B5F180C495BB8D51C951BF05BCFDDB29786631B0620FD25EAB6E3A20DB0A36BB

# 2) Idiomas del paquete al día
python scripts\check_locale.py
Copy-Item locale\*.lang build2\locale\ -Force

# 3) Commitear todo (el empaquetado exige el árbol limpio)
git add -A
git commit -m "v0.1.7: paneles F1/GC, aviso de Escape y avisos del overlay en la identidad del launcher; textos"

# 4) Empaquetar (la plantilla rellena versión, hash y fecha del README del ZIP)
python C:\GOWA-Independent\_work\lang-tools\build_pkg.py
# -> C:\GOWA-Independent\dist\GOWA_cMc_OmniPort-v0.1.7-Windows-x64.zip

# 5) Checksums junto al ZIP
$zip = "C:\GOWA-Independent\dist\GOWA_cMc_OmniPort-v0.1.7-Windows-x64.zip"
(Get-FileHash $zip -Algorithm SHA256).Hash.ToLower() + "  " + (Split-Path $zip -Leaf) |
    Set-Content "C:\GOWA-Independent\dist\SHA256SUMS-v0.1.7.txt" -Encoding ascii

# 6) Tag y subida de la rama
git tag v0.1.7
git push origin v0.1.7
git push origin perf-present

# 7) Release (si instalas gh; si no, por la web: apartado 4)
winget install --id GitHub.cli
gh auth login
gh release create v0.1.7 `
    "C:\GOWA-Independent\dist\GOWA_cMc_OmniPort-v0.1.7-Windows-x64.zip" `
    "C:\GOWA-Independent\dist\SHA256SUMS-v0.1.7.txt" `
    --title "GOWA_cMc_OmniPort-v0.1.7-Windows-x64" `
    --notes-file docs\notes\RELEASE-NOTES-v0.1.7.md
```

Si el paso 1 **no** da ese hash: alguien recompiló. En ese caso hay que recalcularlo y actualizarlo en
**tres sitios**: el bloque `## Información de la build` de `RELEASE-NOTES-v0.1.7.md`, el apartado 7 de
este documento y el README del paquete (el empaquetador lo rellena solo desde el ejecutable).

### Definición de hecho

- [ ] El ZIP está en `dist\` y su hash está en `SHA256SUMS-v0.1.7.txt`.
- [ ] El release publicado tiene el ZIP y el `SHA256SUMS` adjuntos.
- [ ] El cuerpo del release es `RELEASE-NOTES-v0.1.7.md`, con el bloque de build correcto.
- [ ] El ZIP descargado desde la página del release se ha verificado y extraído en `C:\GOWA`.
- [ ] El tag `v0.1.7` apunta al commit de la publicación.

---

## 1. Qué se publica

Cada release lleva **dos archivos** y el **mismo texto** que el README del paquete:

| Cosa | Valor |
|---|---|
| Tag | `vX.Y.Z` (el de `port\version.h` → `GOWA_RELEASE_VERSION`) |
| Nombre del release | el mismo del ZIP, como en v0.1.6 |
| ZIP | `GOWA_cMc_OmniPort-vX.Y.Z-Windows-x64.zip` |
| Checksums | `SHA256SUMS-vX.Y.Z.txt` |
| Cuerpo del release | el README del ZIP: las 19 secciones, con `## Información de la build` y el enlace **Full Changelog** al final |
| Página | `https://github.com/cMc292/GOWA_cMc_OmniPort/releases/tag/vX.Y.Z` |

El README del paquete se genera desde `scripts\README-portable.template.md`. Para v0.1.7 el texto ya
está montado en `docs\notes\RELEASE-NOTES-v0.1.7.md`: se pega tal cual como cuerpo del release.

## 2. Reglas que no se saltan

1. El README conserva **19 secciones y su orden**; no se reescribe, solo se **agrega** contenido.
2. El paquete incluye `portable.txt`, `mods\` y `AVISO-LEGAL.txt`; **no** incluye `GOWA.elf`,
   cachés de shaders ni archivos del juego.
3. El aviso legal debe aparecer íntegro en `README.md`, `LEEME-PRIMERO.txt` y `AVISO-LEGAL.txt`
   (el empaquetador falla si falta o se altera).
4. La documentación del ZIP no menciona rutas internas: solo “extrae en una ruta corta,
   por ejemplo `C:\GOWA`”.
5. El asset lleva `-Windows-x64` en el nombre y `recomplauncher.json` va en la raíz del ZIP.
6. Una versión publicada no se reutiliza: si hay que corregir, se publica la siguiente.
7. El **Contenido** del release necesita anclas escritas a mano: GitHub **no** genera anclas para los
   títulos del cuerpo de un release (sí para los archivos del repositorio). Cada `## Título` termina
   en `<a id="user-content-<slug>"></a>` y el índice enlaza a `#user-content-<slug>`. El saneador de
   GitHub respeta los `id` que ya empiezan por `user-content-`, así que el salto funciona sin
   JavaScript, y también en cualquier visor de Markdown que no añada prefijo. Sin ese ancla, los
   enlaces del índice no hacen nada en la página del release.

## 3. Antes de empaquetar

1. La versión de `port\version.h` es la que se va a publicar, y coincide con `VERSION` de
   `_work\lang-tools\build_pkg.py` y con el badge del README del repositorio. Si no coinciden,
   primero se alinean.
2. Comprobar el ejecutable (paso 1 de arriba): fecha, tamaño y SHA-256.
3. Commitear el árbol: el empaquetado exige el repositorio limpio.
4. Empaquetar con `build_pkg.py` (paso 4): debe crear
   `C:\GOWA-Independent\dist\GOWA_cMc_OmniPort-v0.1.7-Windows-x64.zip`.
5. Generar el archivo de checksums (paso 5).

## 4. Publicar

### Opción A: desde la web de GitHub

1. `git tag v0.1.7; git push origin v0.1.7`
2. Releases → **Draft a new release** → tag `v0.1.7`.
3. Nombre del release: `GOWA_cMc_OmniPort-v0.1.7-Windows-x64`.
4. Adjuntar el ZIP y `SHA256SUMS-v0.1.7.txt`.
5. Pegar el cuerpo desde `docs\notes\RELEASE-NOTES-v0.1.7.md`.
6. Publicar.

### Opción B: con GitHub CLI

```powershell
winget install --id GitHub.cli
gh auth login
gh release create v0.1.7 `
    "C:\GOWA-Independent\dist\GOWA_cMc_OmniPort-v0.1.7-Windows-x64.zip" `
    "C:\GOWA-Independent\dist\SHA256SUMS-v0.1.7.txt" `
    --title "GOWA_cMc_OmniPort-v0.1.7-Windows-x64" `
    --notes-file docs\notes\RELEASE-NOTES-v0.1.7.md
```

`--notes-file` usa el documento tal cual: no hay que copiar el texto a mano.

## 5. Verificar el release

1. Descargar el ZIP **desde la página del release** y comprobar el hash contra
   `SHA256SUMS-v0.1.7.txt`.
2. Comprobar el contenido: `portable.txt`, `mods\`, `AVISO-LEGAL.txt`, `LICENSES\`,
   `recomplauncher.json` en la raíz; sin `.ini`, `GOWA.elf` ni `d3d12_shader_cache*`.
3. Extraer en `C:\GOWA` y arrancar: el primer arranque crea el `.ini`, pide la carpeta del juego y
   compila shaders una sola vez.
4. Comprobar el enlace **Full Changelog** del release.

## 6. Si algo sale mal

- Un release se puede editar (texto y archivos) o borrar desde GitHub.
- No se reutiliza el número de versión: se publica la siguiente y se deja constancia en el README.
- Si el ZIP publicado tiene un ejecutable distinto al compilado, se retira el asset y se sube el
  correcto; si ya hubo descargas, se publica una versión nueva.

## 7. Estado actual (2026-12-05)

| Dato | Valor |
|---|---|
| Versión | v0.1.7 (`port\version.h` y `build_pkg.py`) |
| Rama | `perf-present` publicada (commit del release `f4d132b`; documentación después en la rama) |
| Ejecutable | 2026-12-05 00:03:17 · 106.208.256 bytes |
| SHA-256 del exe | `B5F180C495BB8D51C951BF05BCFDDB29786631B0620FD25EAB6E3A20DB0A36BB` |
| Cuerpo del release | `docs\notes\RELEASE-NOTES-v0.1.7.md` (publicado tal cual, con FSR 4.1.2, generación de fotogramas y HDR) |
| Tags publicados | `v0.1.5`, `v0.1.6`, `v0.1.7` |
| ZIP en `dist\` | `GOWA_cMc_OmniPort-v0.1.7-Windows-x64.zip` · 273.049.170 B · `a4fc6ca097c525870ecf2cd7a17ade9561d604b586b8b6ca2ad987c5b8b40e17` |
| Checksums | `SHA256SUMS-v0.1.7.txt` (junto al ZIP y adjunto al release) |
| Release | <https://github.com/cMc292/GOWA_cMc_OmniPort/releases/tag/v0.1.7> (sin borrador) |
| `gh` | 2.101.0, autenticado como cMc292 (el del entorno, fuera del PATH) |

Los assets se sustituyeron dos veces el 2026-12-05, con el mismo ejecutable, mientras el release
tenía 0 descargas: la primera para añadir FSR 4.1.2, Frame Generation y HDR al README del paquete;
la segunda para que el índice del release saltase a cada sección (regla 7). El hash del exe no
cambia, solo el del ZIP.

Cambios de la sesión de estética y traducción (2026-12-04/05), ya incluidos en
`docs\notes\RELEASE-NOTES-v0.1.7.md`, en la plantilla del README y en la página ACERCA DE:

- **Panel de ajustes en juego (F1):** identidad del launcher (Cinzel, paleta, radios, insignias),
  rótulos y descripciones desde los `.lang` (reutiliza las claves `opt.*`), título, estado,
  insignias y valores traducidos, descripción en dos líneas e idioma leído al abrirse.
- **Aviso de Escape:** caja de carbón con filete oro, título en Cinzel, botón elegido en rojo,
  lienzo del overlay al doble para texto nítido y glifos según el mando (A/B de Xbox, ✕/○ de
  PlayStation).
- **Panel GC (F10):** rediseñado con banda de título y gráfico en oro; cuatro tamaños (mínimo,
  compacto, normal, grande) y ocultar en el mismo ciclo; texto UTF-8 en todo el panel.
- **Avisos del overlay:** estilo del launcher y traducidos; idioma inicializado también al arrancar
  con `--no-launcher`.
- **ACERCA DE:** cuatro novedades y dos características nuevas.
