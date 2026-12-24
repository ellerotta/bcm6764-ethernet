# bcm6764-ethernet

Open Linux drivers for the wired network of the Broadcom BCM6764 (also called
BCM96764), the four-core Cortex-A7 router chip in the Cudy WR3600 family. They
are out-of-tree modules for Linux 6.12 and need none of Broadcom's binary
drivers. Two small vendor files are not in here because they have no licence;
a script fetches them.

I use this on my own router every day. Part of it is my work, part is the work
of others: [PROVENANCE.md](PROVENANCE.md) says which is which. It is not
connected with Broadcom or Cudy.

## Boards

| board | WAN jack | state |
|---|---|---|
| Cudy WR3600E (R82) | port 3 of the external switch | runs on my router, kernel 6.12.123, OpenWrt 25.12 |
| Cudy WR3600 (R77) | PHY inside the BCM6764 | I do not have one. `enet6764`, `serdes6764` and `extsw6764` were written on this board by the author of the community port, with Linux 6.6. `cudy-eth` has not been run on it that I know of |
| Cudy WR3600H (R69) | 2.5G PHY next to the chip | I do not have one, and I know of no run of these modules on it |
| anything else with a BCM6764 | ? | not tried |

If your board is not in the first row, keep a serial console or another way
back into the router at hand.

## How the hardware hangs together

```
  BCM6764
 +------------------------------------------------------+
 |  memory                                              |
 |    |                                                 |
 |  SYSTEMPORT   DMA, one RX and one TX ring in use     |
 |    |                                                 |
 |    | port 8                                          |
 |  +-+-----------------------------------+             |
 |  |  SF2, the internal switch           |             |
 |  +-+-------------+-------------------+-+             |
 |    | port 0      | port 5            | port 6        |
 |  gigabit PHY   SerDes core 0       SerDes core 1     |
 +----+-------------+-------------------+---------------+
      |             | 2.5G              | up to 2.5G
      |             | port 8            |
      |          +--+---------+       2.5G PHY
      |          |  BCM53134  |         |
      |          +-+--+--+--+-+         |
      |            0  1  2  3           |
      |            |  |  |  |           |
   WAN of the      LAN jacks         WAN of the
   WR3600          (WR3600E: 3 is    WR3600H
                   the WAN)
```

Both switches are reached over one MDIO bus, which belongs to the SF2. The
Linux side sees two network devices that share the DMA rings. The SF2 puts a
four-byte Broadcom tag on every frame, and the driver sorts by it: `eth0` is
port 0 (or 6), `eth1` is port 5 with everything behind the BCM53134.

On the WR3600E nothing is connected to port 0. WAN and LAN both arrive on
`eth1`, and `cudy-e-wan` makes the BCM53134 tag the WAN with VLAN 2.

| module | what it does |
|---|---|
| `enet6764` | powers the switch block, resets and sets up the SF2, owns the MDIO bus. Also has a simple polled network driver, `sysport6764` |
| `serdes6764` | loads the microcode of the Merlin SerDes and brings the link to the BCM53134 up at 2.5G |
| `extsw6764` | resets and sets up the BCM53134 and its four PHYs |
| `cudy-eth` | the real network driver: takes the SYSTEMPORT over from `sysport6764`, with interrupts and without copying received frames |
| `cudy-e-wan` | WR3600E only: separates the WAN jack from the LAN jacks |
| `cudy-h-wan` | WR3600H only: starts the 2.5G PHY |

The names are the ones that installed routers already have.

## Building

You need a Linux 6.12 tree that is configured and built for your board, and
the cross compiler it was built with. The kernel needs `CONFIG_MODULES`,
`CONFIG_OF`, `CONFIG_MTD` built in (the MAC address is read from flash) and,
for the WR3600E, `CONFIG_VLAN_8021Q`. The WR3600H also needs `CONFIG_FW_LOADER`.
Mainline has no support for this chip, so the tree will most likely come from
one of the two community ports named in PROVENANCE.md.

```sh
./scripts/fetch-firmware.sh
make KDIR=/path/to/linux ARCH=arm CROSS_COMPILE=arm-linux-gnueabihf-
make KDIR=/path/to/linux ARCH=arm INSTALL_MOD_PATH=/path/to/rootfs modules_install
```

`fetch-firmware.sh` needs `curl` and checks what it gets with sha256. For the
WR3600H run `./scripts/fetch-firmware.sh blackfin` too and put the file into
`/lib/firmware` on the router.

I build it with GCC 14.3 against 6.12.123, with no compiler warnings, also with
`W=1`. OpenWrt's kernel strips the descriptions out of modules
(`CONFIG_MODULE_STRIPPED`), so there `W=1` says that they are missing.
With OpenWrt's flag `-fno-caller-saves` the modules are the same machine code
as in the image on my router. Linux 6.13 and later are not supported yet:
`hrtimer_init()` and `platform_driver.remove_new`, which later kernels
dropped, are still used here.

### Device tree

[dts/bcm6764-ethernet.dtsi](dts/bcm6764-ethernet.dtsi) has all the nodes the
modules look up, and [dts/example-wr3600e.dts](dts/example-wr3600e.dts) shows
how to use it and what differs between the boards. A device tree taken from
the stock firmware has these nodes already. My router boots such a tree. The
new file has the same addresses and interrupts, but I have only compiled it.

### OpenWrt

[openwrt/bcm6764-ethernet](openwrt/bcm6764-ethernet) builds four packages:
`kmod-cudy-ethernet`, `kmod-cudy-eth`, `kmod-cudy-e-wan` and
`kmod-cudy-h-wan`. Link that directory into `package/` of an OpenWrt tree that
has a target for your board:

```sh
ln -s /path/to/bcm6764-ethernet/openwrt/bcm6764-ethernet package/bcm6764-ethernet
```

The packages load everything in the right order while the system starts. I
have built them with OpenWrt 25.12. The start scripts are shortened versions
of the ones on my router, and the shortened ones have not run on hardware.

Do not install these packages next to the ones in my firmware or in a
community port: the package and module names are the same.

## Loading

The order matters.

```sh
insmod enet6764.ko split=1 tag_fmt=1
insmod serdes6764.ko
insmod extsw6764.ko
echo 80340400.systemport > /sys/bus/platform/drivers/sysport6764/unbind
insmod cudy-eth.ko
```

Now there are `eth0` (WAN) and `eth1` (LAN). On the WR3600E continue with

```sh
insmod cudy-e-wan.ko
ip link set eth0 name gphy0
ip link set eth1 up
ip link add link eth1 name eth0 type vlan id 2
ip link set eth0 up
```

and the WAN is `eth0` again. The stock firmware gives the WAN the LAN's MAC
address plus one, here you have to set that yourself.

On the WR3600H load `enet6764.ko split=1 tag_fmt=1 wan_port=6`,
`serdes6764.ko cores=0x3` and `cudy-eth.ko wan_port=6`, and then
`cudy-h-wan.ko`.

Three things to know:

- **Never bind `sysport6764` again** after `serdes6764` and `extsw6764` are
  loaded. It resets the SF2, and afterwards nothing was received any more on
  my router until I rebooted it.
- **The LAN stays dark at first.** `extsw6764` switches the LAN PHYs on when
  `eth1` is opened, but not before 10 seconds after it reset the switch. This
  way a PC notices that the link was gone and asks for a new address. If
  `eth1` is never opened, they go on after 60 seconds.
- **The WAN jack of the WR3600E has no link** until `cudy-e-wan` has separated
  it from the LAN. `extsw6764` recognises the board by `BCM96764/R82` in the
  device tree's `model`. On any other board it treats all four ports as LAN.
  Before `extsw6764` loads, the switch is as the boot loader left it. On my
  router that is "every port may talk to every port", but without a link in the
  one boot log I checked.

## Parameters

`modinfo` lists them all. These are the ones you may need:

| module | parameter | default | meaning |
|---|---|---|---|
| `enet6764` | `split` | 0 | 1 = separate WAN and LAN devices. `cudy-eth` needs the same value |
| | `tag_fmt` | 1 | how the SF2's tag is read, 1 is right for this chip |
| | `wan_port` | 0 | SF2 port of the WAN, 6 on the WR3600H. `cudy-eth` needs the same value |
| `serdes6764` | `cores` | 1 | SerDes cores to start, 0x3 on the WR3600H |
| `extsw6764` | `reset_gpio` | 24 | GPIO of the BCM53134's reset line |
| | `reset_active_low` | 1 | |
| | `lan_dev` | eth1 | device that switches the LAN PHYs on and off |
| | `phy_hold_ms` | 10000 | LAN PHYs stay off at least this long |
| | `phy_hold_max_ms` | 60000 | and at most this long if `lan_dev` is not opened |
| `cudy-eth` | `split` | 1 | see above |
| | `wan_port` | 0 | see above |
| | `tx_ring` | 128 | frames in flight, 16 to 512 |
| | `irq_cpu` | 0 | CPU for the interrupt, -1 = do not touch |
| | `irq_mode` | 1 | 0 = polling only |
| | `flow_control` | -1 | pause frames on the SF2 ports: -1 = as found, 0 = off, 1 = on. The BCM53134's side is not set by this |
| | `rx_ddr` | 0 | 1 = receive ring of 1024 in memory instead of 32 on the chip, experimental |
| | `tx_csb` | 0 | 1 = completions reported through memory, as the stock driver does, experimental |
| `cudy-e-wan` | `wan_port` | 3 | port of the BCM53134 with the WAN jack |
| | `lan_mask` | 0x7 | ports with the LAN jacks |
| | `wan_vid` | 2 | VLAN of the WAN on `eth1` |

## Counters

`ethtool -S eth1` shows them. Without `ethtool` read
`/sys/bus/platform/devices/80340400.systemport/sysport66_stats`. The first
four belong to the device, all others to the shared hardware.

| counter | good value | meaning |
|---|---|---|
| `irq_verified` | 1 | the receive interrupt works |
| `polling_fallback` | 0 | 1 = it does not, frames are polled |
| `irq_rx`, `irq_line0` | growing | receive interrupts |
| `irq_spurious` | small | interrupts without a reason that I know |
| `irq_tx` | 0 | see the gaps below |
| `timer_napi_kicks` | growing | the 10 ms timer had to clean up sent frames |
| `rx_refill_fail` | 0 | no memory for a new buffer, frame dropped |
| `rx_bad_len`, `rx_ring_resync` | 0 | the ring got out of step |
| `rx_drop_down` | | frame for a device that is not up |
| `rx_tag_other` | small | tag with an unknown opcode, counted as LAN |
| `tx_ring_full` | small | the other device had filled the ring |
| `tx_inflight` | | frames not confirmed yet |
| `tx_timeouts` | 0 | the kernel's watchdog fired, see the gaps |
| `tx_map_err`, `tx_idx_anomaly` | 0 | errors |
| `hw_rdma_discard`, `hw_rbuf_ovfl_discard` | 0 | the hardware dropped frames because the driver was too slow |
| `hw_rbuf_err_pkt` | 0 | broken frames |
| `sf2_p5_tx_octets`, `sf2_imp_tx_octets` | growing | bytes sent by the SF2 to the BCM53134 and to the CPU |
| `sf2_p5_rx_octets`, `sf2_imp_rx_octets` | 0 | always 0, the register offset is wrong |

`rx_rsb_late`, `rx_slot_*`, `tx_csb` and `tx_done_csb` belong to `rx_ddr` and
`tx_csb`. A 255 in `tx_intrl2`, `tx_bit` or `tx_line` means "not found".

## Numbers

All from one WR3600E and one PC on gigabit Ethernet.

`cudy-eth` against the polled driver of the community port it replaces, on
Linux 6.6.93 with a 100 Hz tick, December 2026. The transfers are HTTP to and
from the router itself, so the CPU time of its web server is in them. The WAN
is PPPoE on a line of about 200 Mbit/s.

| | polled | `cudy-eth` |
|---|---|---|
| ping PC to router, average | 3.7 ms | 0.18 ms |
| router to PC | about 380 Mbit/s | 614 Mbit/s |
| PC to router | about 366 Mbit/s | 901 Mbit/s |
| WAN download, 4 connections | 30 to 59 Mbit/s | 121 to 207 Mbit/s, the servers varied |
| WAN download, 1 connection | about 22 Mbit/s | 150 Mbit/s |

What I measured is the polled driver from the community port's release of
November 2026. The source it publishes, which is in this repository, is not
quite the same version.

On Linux 6.12.123 with a 1000 Hz tick: ping 0.2 ms, WAN download over PPPoE
200, 208 and 207 Mbit/s in three runs with 1 to 16 % CPU. That is the limit of
my line. I can no longer tell whether OpenWrt's software flow offloading was on
in those runs.

**I do not know how fast it routes beyond that.** I have no gigabit line and
have not put a second PC on the WAN jack yet.

After about 1.5 million received frames in normal use the hardware had dropped
none, and there had been three interrupts for every four frames.

## Known gaps

- **Cables are not noticed.** Link is always reported as up, there is no speed
  and no state per jack. With a DHCP WAN, plugging the cable into another modem
  will not trigger a new lease.
- **A hung transmit ring is not reset.** `tx_timeout` only writes to the log. I
  have never seen it happen. Taking all devices of the driver down and up again
  should restart the DMA.
- **No flow control between the BCM6764 and the BCM53134.** With the polled
  driver this cost a lot of upload speed. I have not measured it with
  `cudy-eth`.
- **No provider VLANs on the WR3600E.** `cudy-e-wan` knows one VLAN for the LAN
  and one for the WAN, and the switch drops every other tag. Internet or IPTV
  that needs a VLAN tag does not work, and neither does a tagged link to
  another switch on a LAN port.
- **No checksum offload, scatter-gather or TSO.** The CPU does it all.
- **No transmit interrupt.** I did not find the bit. The driver looks for it for
  a minute, then sent frames are freed when something is received, when the ring
  is half full, or by a 10 ms timer. Traffic in one direction only may suffer.
- **No interrupt coalescing**, and the receive ring has only 32 entries.
- Multicast is flooded to all LAN jacks. The MTU limit is 1518 and only 1500 is
  tested.
- The jacks are not separate devices. A proper DSA driver on top of mainline's
  `b53` would be the right way to get that, and most of the above with it.

## How to help

- **Run it on a WR3600 or WR3600H** and send me the output of `dmesg` and
  `ethtool -S`. It contains MAC addresses, so cut them out if you mind.
- **Another board with this chip:** open an issue with the board's name, how the
  jacks are wired, and the stock device tree if you have it.
- **Measure routing** with a PC on each side at gigabit speed.
- Patches for anything in the list above are welcome. Say what you ran them on.
  Please send only code that you may publish under GPL-2.0, and nothing copied
  from Broadcom's binary drivers.

## Licence

GPL-2.0-only, see [COPYING](COPYING). Two sets of register names come under
other free licences, which are in [LICENSES](LICENSES).
