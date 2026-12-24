# SPDX-License-Identifier: GPL-2.0-only
#
#   ./scripts/fetch-firmware.sh
#   make KDIR=/path/to/linux ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf-
#
# KDIR is a configured and built kernel tree (or its O= directory).

KDIR ?= /lib/modules/$(shell uname -r)/build
UCODE := drivers/serdes6764/merlin16_shortfin_ucode.h

modules: $(UCODE)
	$(MAKE) -C $(KDIR) M=$(CURDIR) modules

modules_install clean:
	$(MAKE) -C $(KDIR) M=$(CURDIR) $@

$(UCODE):
	@echo "$@ is missing: run ./scripts/fetch-firmware.sh first" >&2; exit 1

.PHONY: modules modules_install clean
