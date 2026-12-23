# Makefile base para BlocksDS (Nintendo DS)
# Requiere WONDERFUL_TOOLCHAIN y BLOCKSDS configurados en el entorno.

BLOCKSDS ?= $(WONDERFUL_TOOLCHAIN)/drive/blocksds/core
BLOCKSDSEXT ?= $(WONDERFUL_TOOLCHAIN)/drive/blocksds/external

# Si compilas con BlocksDS, descomenta o usa las reglas estándar de BlocksDS:
# include $(BLOCKSDS)/sys/default_rules.mk

TARGET      := nds_megabonk_starter
SOURCES     := source
INCLUDES    := include
DATA_GEN    := include/generated_content.h
VALIDATOR   := tools/validate_and_generate.py

.PHONY: all validate generate clean help

all: generate
	@echo "Listo para invocar el toolchain de BlocksDS para $(TARGET).nds"
	@echo "Asegurate de tener WONDERFUL_TOOLCHAIN y BLOCKSDS instalados e incluir $(BLOCKSDS)/sys/default_rules.mk"

validate:
	python3 $(VALIDATOR) --check-only

generate:
	python3 $(VALIDATOR)

clean:
	rm -f $(DATA_GEN) $(TARGET).nds $(TARGET).elf

help:
	@echo "Objetivos disponibles:"
	@echo "  make validate  - Valida los JSON de personajes y upgrades"
	@echo "  make generate  - Valida y genera include/generated_content.h"
	@echo "  make clean     - Limpia archivos generados"
