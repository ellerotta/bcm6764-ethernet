# SPDX-License-Identifier: GPL-2.0-only
# Copyright (C) 2026 Ioann Mel'nikov
include $(TOPDIR)/rules.mk
include $(INCLUDE_DIR)/kernel.mk

PKG_NAME:=bcm6764-ethernet
PKG_RELEASE:=1
PKG_LICENSE:=GPL-2.0-only
PKG_LICENSE_FILES:=COPYING
PKG_BUILD_DIR:=$(KERNEL_BUILD_DIR)/bcm6764-ethernet

include $(INCLUDE_DIR)/package.mk

REPO:=$(CURDIR)/../..
VENDOR_URL:=https://raw.githubusercontent.com/RMerl/asuswrt-merlin.ng/20f8e49dde8953d0de96bc0301fe5cded77f6624/release/src-rt-5.04behnd.4916/bcmdrivers/opensource/phy

define Download/ucode
  URL:=$(VENDOR_URL)/Serdes146Class
  FILE:=merlin16_shortfin_ucode_image.h
  HASH:=9ad95303685ba2595e38d3d024d919bdbd2417f48d27da04af271ccbcf44452d
endef
$(eval $(call Download,ucode))

define Download/blackfin
  URL:=$(VENDOR_URL)/firmware
  FILE:=blackfin_b0_firmware.bin
  HASH:=c63351f36034ceeeb77ad25679039b25df4d2c476667c7ed8e381194a7996fce
endef
$(eval $(call Download,blackfin))

define KernelPackage/cudy-ethernet
  SUBMENU:=Network Devices
  TITLE:=BCM6764 switch, SerDes and external BCM53134
  DEPENDS:=@arm
  FILES:= \
	$(PKG_BUILD_DIR)/drivers/enet6764/enet6764.ko \
	$(PKG_BUILD_DIR)/drivers/serdes6764/serdes6764.ko \
	$(PKG_BUILD_DIR)/drivers/extsw6764/extsw6764.ko
endef

# not AutoLoad: it sorts by name, but extsw6764 needs the SerDes first
define KernelPackage/cudy-ethernet/install
	$(INSTALL_DIR) $(1)/etc/modules.d $(1)/etc/modules-boot.d
	printf '%s\n' 'enet6764 split=1 tag_fmt=1' serdes6764 extsw6764 \
		> $(1)/etc/modules.d/15-cudy-ethernet
	$(LN) ../modules.d/15-cudy-ethernet $(1)/etc/modules-boot.d/15-cudy-ethernet
endef

define KernelPackage/cudy-eth
  SUBMENU:=Network Devices
  TITLE:=BCM6764 SYSTEMPORT datapath (interrupt-driven, zero-copy)
  DEPENDS:=+kmod-cudy-ethernet
  FILES:=$(PKG_BUILD_DIR)/drivers/cudy-eth/cudy-eth.ko
endef

define KernelPackage/cudy-eth/install
	$(INSTALL_DIR) $(1)/lib/preinit
	$(INSTALL_DATA) ./files/77_cudy_eth $(1)/lib/preinit/
endef

define KernelPackage/cudy-e-wan
  SUBMENU:=Network Devices
  TITLE:=WR3600E (R82) WAN on BCM53134 port 3 via 802.1Q
  DEPENDS:=+kmod-cudy-ethernet
  FILES:=$(PKG_BUILD_DIR)/drivers/cudy-e-wan/cudy-e-wan.ko
endef

define KernelPackage/cudy-e-wan/install
	$(INSTALL_DIR) $(1)/lib/preinit
	$(INSTALL_DATA) ./files/78_cudy_e_wan $(1)/lib/preinit/
endef

define KernelPackage/cudy-h-wan
  SUBMENU:=Network Devices
  TITLE:=WR3600H (R69) 2.5G WAN PHY on SF2 port 6
  DEPENDS:=+kmod-cudy-ethernet
  FILES:=$(PKG_BUILD_DIR)/drivers/cudy-h-wan/cudy-h-wan.ko
endef

define KernelPackage/cudy-h-wan/install
	$(INSTALL_DIR) $(1)/lib/preinit $(1)/lib/firmware
	$(INSTALL_DATA) ./files/76_cudy_h_wan $(1)/lib/preinit/
	$(INSTALL_DATA) $(PKG_BUILD_DIR)/blackfin_b0_firmware.bin $(1)/lib/firmware/
endef

define Build/Prepare
	$(INSTALL_DIR) $(PKG_BUILD_DIR)
	$(CP) $(REPO)/COPYING $(REPO)/Kbuild $(REPO)/drivers $(REPO)/scripts $(PKG_BUILD_DIR)/
	DL=$(DL_DIR) $(PKG_BUILD_DIR)/scripts/fetch-firmware.sh ucode
	DL=$(DL_DIR) $(PKG_BUILD_DIR)/scripts/fetch-firmware.sh blackfin
endef

define Build/Compile
	$(KERNEL_MAKE) M=$(PKG_BUILD_DIR) modules
endef

$(eval $(call KernelPackage,cudy-ethernet))
$(eval $(call KernelPackage,cudy-eth))
$(eval $(call KernelPackage,cudy-e-wan))
$(eval $(call KernelPackage,cudy-h-wan))
