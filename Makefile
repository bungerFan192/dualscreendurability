BLOCKSDS ?= $(WONDERFUL_TOOLCHAIN)/drive/blocksds/core
BLOCKSDSEXT ?= $(WONDERFUL_TOOLCHAIN)/drive/blocksds/external

TARGET      := nds_megabonk_starter
DATA_GEN    := include/generated_content.h
VALIDATOR   := tools/validate_and_generate.py

.PHONY: all validate generate native clean help

all: generate
	@if [ -f "$(BLOCKSDS)/sys/default_rules.mk" ]; then \
		$(MAKE) -f Makefile.nds; \
	else \
		$(MAKE) native; \
	fi

validate:
	python3 $(VALIDATOR) --check-only

generate:
	python3 $(VALIDATOR)

native: generate
	gcc -O2 -Wall -Wextra -Iinclude source/main.c -lm -o $(TARGET)_native

clean:
	rm -f $(DATA_GEN) $(TARGET)_native $(TARGET).nds $(TARGET).elf assets/nds_tex/*.bin

help:
	@echo "Objetivos:"
	@echo "  make validate  - Valida JSONs y PNGs"
	@echo "  make generate  - Convierte PNGs a RGB555 y genera include/generated_content.h"
	@echo "  make native    - Compila y deja listo el binario de prueba $(TARGET)_native"
	@echo "  make           - Compila ROM .nds si hay BlocksDS, o binario nativo si no esta instalado"
	@echo "  make clean     - Limpia archivos generados"
