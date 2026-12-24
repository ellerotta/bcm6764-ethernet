# Where the code comes from

I put this together for my own router. This file says for every part who wrote
it, what it was written from, under which licence it is, and why I think it may
be published here. "Me" in it is Ioann Mel'nikov. If you see your work here
without the credit it needs, or think that something should not be here, please
open an issue.

## The sources

- **The community port**, by nomorecoolnicknames:
  <https://github.com/nomorecoolnicknames/cudy-wr3600-openwrt>, commit
  `2f7fd6034e1b3a12c17e00777c0793fa957fd953` (24 November 2026). Its LICENSE
  file says GPL-2.0-only for the whole repository, and every file taken from it
  has a GPL-2.0 SPDX line. It names no copyright holder in the files.
- **Broadcom's GPL sources** for this chip, as Cudy and Asus publish them. I
  read them in Cudy's GPL package and in
  <https://github.com/RMerl/asuswrt-merlin.ng>, commit
  `20f8e49dde8953d0de96bc0301fe5cded77f6624`, under
  `release/src-rt-5.04behnd.4916`. The U-Boot files are GPL-2.0+ or GPL-2.0.
  The kernel files are under Broadcom's "DUAL/GPL" text: GPL-2.0 with a linking
  exception, and with the sentence that the software must not be combined with
  Broadcom software under any other licence without Broadcom's consent.
- **Linux**: `b53_regs.h` (ISC licence) and `bcmsysport.c` (GPL-2.0).
- **The stock firmware's binary driver `archer.ko`.** I disassembled it to learn
  which values it writes into which registers and in which order. Those facts
  are in comments and constants of `cudy-eth`. None of its code and no listing
  of it is in this repository.

## File by file

| file | written by | from | licence |
|---|---|---|---|
| `drivers/enet6764/enet6764.h` | nomorecoolnicknames; prototypes and the marker include are mine | register facts from Broadcom's `pmc.h`, `pmc_addr.h`, `BPCM.h`, `bcm_ethsw.h`, `ethsw.h`, `mii_shared.h`, `mdio_drv_common.c`, `bcmbca_sysport_v2.h` | GPL-2.0 |
| `drivers/enet6764/pmc6764.c` | nomorecoolnicknames | Broadcom's `pmc_drv.c`, `pmc_switch.c`, `pmc_wlan.c` | GPL-2.0 |
| `drivers/enet6764/sf2_6764.c` | nomorecoolnicknames | Broadcom's U-Boot `bcm_ethsw_impl1.c`, `bcm_ethsw_phy.c`, `mac_drv_sf2.c` | GPL-2.0 |
| `drivers/enet6764/sysport6764.c` | nomorecoolnicknames | Broadcom's U-Boot `bcmbca_sysport_v2.c` | GPL-2.0 |
| `drivers/include/enet66b.h` | nomorecoolnicknames; small changes are mine | | GPL-2.0 |
| `drivers/include/bcm96764-mark.h` | me | | GPL-2.0 |
| `drivers/serdes6764/serdes6764.c` | nomorecoolnicknames | Broadcom's U-Boot `phy_drv_146class_serdes.c`, `merlin16_shortfin_config.c`, `M1_merlin.h`, `serdes_access.c`, `serdes_access_6764.h` | GPL-2.0 |
| `drivers/extsw6764/extsw6764.c` | nomorecoolnicknames; keeping WAN and LAN apart at boot and switching the PHYs is mine | Broadcom's U-Boot `bcm_ethsw_ext.c`, `phy_drv_mii.c`, `mii_shared.h` | GPL-2.0 |
| `drivers/cudy-h-wan/cascade6764.c` | nomorecoolnicknames; one include is mine | Broadcom's `phy_drv_ext3.c` | GPL-2.0-only |
| `drivers/cudy-eth/cudy-eth.c`, `cudy-eth.h` | me, with parts that follow others | Reading the MAC address and setting up the SF2 follow `sysport6764.c` and `sf2_6764.c`. Starting and stopping the DMA follows Broadcom's `bcmbca_sysport_v2.c`. Register facts are from Broadcom's `6764_crossbow.h` and `archer_gpl.c` and from `archer.ko` as described above. The interrupt pattern follows Linux' `bcmsysport.c` | GPL-2.0 |
| `drivers/cudy-e-wan/cudy-e-wan.c` | me | register names from Linux' `b53_regs.h`, access to the switch as in `extsw6764.c` | GPL-2.0, the names ISC |
| `dts/*` | me | addresses, interrupts and names from the stock device tree and from what the drivers look up | GPL-2.0-only |
| `openwrt/bcm6764-ethernet/*` | me | the package and the module list follow the port for OpenWrt 25.12 by gfreenan755, <https://github.com/gfreenan755/cudy-wr3600-openwrt25> commit `42abc5a85fceca3b9204e85600303cc2a1399a9d`, GPL-2.0-only | GPL-2.0-only |
| `Makefile`, `Kbuild` files, `scripts/*`, the documents | me | | GPL-2.0-only |

Everything in the table is GPL-2.0 or compatible with it, so it may be passed on
under GPL-2.0 as long as the notices stay.

## What I changed in the port's files

The history has them as they were published, in one commit per component, and my
changes in commits of their own. There are two exceptions. A MAC address in a
comment of `sysport6764.c` is replaced by words. And the port's files had lost
the copyright lines of the Broadcom sources they were made from, so I put those
back, in the commit "put broadcom's copyright notices back".

`bcm_ethsw_phy.c` has no licence text of its own. I treat it as GPL because it
is part of Broadcom's U-Boot, is built into the same program as its GPL-2.0+
neighbours, and U-Boot is GPL as a whole.

## What is not here

- **`merlin16_shortfin_ucode_image.h`**, the microcode of the SerDes. It lies in
  Broadcom's GPL trees between files that have a licence, but has none itself.
  `scripts/fetch-firmware.sh` downloads it from asuswrt-merlin.ng. It becomes
  part of `serdes6764.ko` when you build it, so think about this before you give
  that module to others.
- **`blackfin_b0_firmware.bin`**, the firmware of the WR3600H's 2.5G PHY. It is
  the same case, and the same script fetches it.
- **The LED driver** of the community port. It is not part of the network.
- **The board support** for the kernel itself, which you find in the two ports.
- Everything else that is Broadcom's or Cudy's and not free.
