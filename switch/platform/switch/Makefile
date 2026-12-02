# Metadata-only operations work without devkitA64; package requires a real libnx ELF.
TJ_PROJECT_ROOT := $(abspath $(dir $(lastword $(MAKEFILE_LIST)))/../..)
include $(TJ_PROJECT_ROOT)/platform/switch/metadata.mk
OUT ?= $(TJ_PROJECT_ROOT)/build-switch-package
NACPTOOL ?= $(if $(DEVKITPRO),$(DEVKITPRO)/tools/bin/nacptool,nacptool)
ELF2NRO ?= $(if $(DEVKITPRO),$(DEVKITPRO)/tools/bin/elf2nro,elf2nro)
PYTHON ?= python3
.PHONY: metadata package validate
metadata:
	mkdir -p "$(OUT)"
	"$(NACPTOOL)" --create "$(APP_TITLE)" "$(APP_AUTHOR)" "$(APP_VERSION)" "$(OUT)/TubeJumpers.nacp"
validate:
	$(PYTHON) "$(TJ_PROJECT_ROOT)/tools/verify_switch_metadata.py" --nacp "$(OUT)/TubeJumpers.nacp"
package: metadata
	@test -n "$(ELF)" || { echo 'ELF is required: provide the real libnx-linked AArch64 game. No placeholder NRO is built.'; exit 1; }
	$(PYTHON) "$(TJ_PROJECT_ROOT)/tools/verify_switch_metadata.py" --elf "$(ELF)"
	mkdir -p "$(OUT)/romfs"
	cp -R "$(TJ_PROJECT_ROOT)/assets" "$(TJ_PROJECT_ROOT)/data" "$(TJ_PROJECT_ROOT)/licenses" "$(OUT)/romfs/"
	"$(ELF2NRO)" "$(ELF)" "$(OUT)/TubeJumpers.nro" "--icon=$(ICON)" "--nacp=$(OUT)/TubeJumpers.nacp" "--romfsdir=$(OUT)/romfs"
	$(PYTHON) "$(TJ_PROJECT_ROOT)/tools/verify_switch_metadata.py" --nro "$(OUT)/TubeJumpers.nro"
