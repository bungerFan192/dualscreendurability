# NDS Megabonk Starter Kit

Proyecto base en C/C++ para **Nintendo DS** (orientado a **BlocksDS** / `libnds` vía GitHub Actions) con un pipeline preparado para integrar personajes y mejoras (*upgrades*) generados desde un editor web y compilados automáticamente a `.nds`.

## Estructura del proyecto

- `source/main.c` — Bucle principal del juego estilo *survivors/hordas* (estado, jugador, oleadas, subida de nivel, selección de *upgrades* y pantallas superior/inferior).
- `include/game_data.h` — Estructuras en C para personajes, *upgrades* y estado de partida.
- `data/characters/default_characters.json` — Definición inicial de personajes personalizables.
- `data/upgrades/default_upgrades.json` — Definición inicial de mejoras (*upgrades*) al subir de nivel.
- `tools/validate_and_generate.py` — Valida los JSON de personajes y *upgrades* y genera `include/generated_content.h` antes de compilar.
- `Makefile` — *Makefile* listo para compilar con **BlocksDS** (`WONDERFUL_TOOLCHAIN` / `BLOCKSDS`) y un objetivo local (`make validate`) para probar la generación de datos sin toolchain.
- `.github/workflows/build-nds.yml` — Workflow de GitHub Actions que valida los datos, instala BlocksDS, compila el `.nds` y lo publica como *artifact*.

## Cómo probarlo

### 1. Validación local rápida (sin SDK de NDS)
```bash
python3 tools/validate_and_generate.py
# o:
make validate
```

### 2. Compilar `.nds` con BlocksDS
Asegúrate de tener configurado `WONDERFUL_TOOLCHAIN` (por ejemplo `/opt/wonderful`) y `BLOCKSDS` (`$WONDERFUL_TOOLCHAIN/drive/blocksds/core`):
```bash
make
```
El archivo resultante `nds_megabonk_starter.nds` se puede abrir en emuladores como **melonDS** o **DeSmuME**, o probar en hardware real / flashcart.

### 3. Flujo con Editor Web + GitHub Actions
1. Edita o exporta tus personajes y *upgrades* hacia `data/characters/` y `data/upgrades/` (o agrega nuevos archivos `.json` en esas carpetas).
2. Haz *commit* y *push* al repositorio en GitHub.
3. GitHub Actions ejecutará `.github/workflows/build-nds.yml`, validará los JSON, regenerará `include/generated_content.h`, compilará el `.nds` y dejará el binario descargable en la pestaña **Actions** (*Artifacts*).
"# dualscreendurability" 
