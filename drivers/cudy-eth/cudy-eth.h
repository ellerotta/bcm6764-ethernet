/* SPDX-License-Identifier: GPL-2.0 */
/*
 * BCM6764 SYSTEMPORT v2.1 datapath driver - register map and constants.
 *
 * Copyright (C) 2026 Ioann Mel'nikov
 *
 * Sources quoted below:
 *   XB  = Broadcom's 6764_crossbow.h (struct sysport, offsets relative to the
 *         block base 0x80340000; its absolute 0x80498xxx comments are wrong
 *         for this chip), Copyright (c) 2023 Broadcom
 *   AG  = Broadcom's archer_gpl.c (INTC -> INTRL2 -> GIC line),
 *         Copyright (c) 2021 Broadcom
 *   UB  = U-Boot 2019.07, drivers/net/bcmbca/bcmbca_sysport_v2.{c,h},
 *         Copyright 2019 Broadcom Ltd.
 *   OLD = enet6764 in this repository
 *   ML  = mainline drivers/net/ethernet/broadcom/bcmsysport.{c,h} (v1),
 *         Copyright (C) 2014 Broadcom Corporation
 *   "stock archer.ko" = register writes observed in the stock binary driver;
 *         CONFIRMED is what it does, INFERRED is what I take it to mean
 */
#ifndef _CUDY_ETH_H
#define _CUDY_ETH_H

#include <linux/bits.h>

/* ------------------------------------------------------------------ */
/* SYSTEMPORT windows (DT node "systemport@0x340000")                  */
/* ------------------------------------------------------------------ */

/* TOPCTRL, "systemport-topctrl-base" 0x80340000 len 0x5c (XB SYSTEMPORT_TOPCTRL) */
#define TOPCTRL_REV_CNTL		0x00
#define TOPCTRL_RX_FLUSH_CNTL		0x04
#define TOPCTRL_TX_FLUSH_CNTL		0x08
#define TOPCTRL_MISC_SWAP_CFG		0x20
#define  TOPCTRL_SWAP_CSB_MASK		GENMASK(13, 11)	/* XB CSB_SWAP */
#define TOPCTRL_SIB_RX_CTRL		0x40	/* stock archer.ko sets bit 0 */
#define TOPCTRL_SIB_TX_CTRL		0x44	/* logged, not written */

/* RBUF, "systemport-rbuf-base" 0x80340400 len 0x2c (XB SYSTEMPORT_RBUF) */
#define RBUF_CONTROL			0x00
#define  RBUF_RSB_MODE_MASK		GENMASK(1, 0)
#define  RBUF_RSB_MODE_RSB32		2
#define  RBUF_4B_ALIGN			BIT(2)
#define  RBUF_BTAG_STRIP		BIT(3)
#define  RBUF_BAD_PKT_DISCARD		BIT(4)
#define  RBUF_CUTTHROUGH_EN		BIT(6)
#define RBUF_PKT_RDY_THRESH		0x04
#define RBUF_OVFL_DISCARD_CNT		0x0c
#define RBUF_ERR_PKT_CNT		0x10
#define RBUF_BP_COUNT			0x24

/* RDMA, "systemport-rdma-base" 0x80342000 len 0x1288 (XB SYSTEMPORT_RDMA) */
#define RDMA_DESC(i)			((i) * 8)	/* on-chip descriptor RAM */
#define RDMA_CONTROL			0x1080
#define  RDMA_EN			BIT(0)
#define  RDMA_RING_CFG_MASK		GENMASK(2, 1)
#define  RDMA_RING_CFG_DDR		BIT(1)	/* stock: &= ~5, |= 2 */
#define RDMA_STATUS			0x1084
#define  RDMA_STATUS_DISABLED		BIT(0)
#define  RDMA_STATUS_DESC_RAM_BUSY	BIT(1)
#define RDMA_LOCRAM_RING(q)		(0x10b0 + (q) * 4)
#define  RDMA_RING_EN			BIT(17)
#define RDMA_PKTBUF_SIZE(q)		(0x10d0 + (q) * 4)	/* log2 bytes */
#define RDMA_PINDEX(q)			(0x10f0 + (q) * 4)	/* read-only on 6764 */
#define RDMA_CINDEX(q)			(0x1110 + (q) * 4)	/* [15:0] writable */
#define RDMA_BUFDONE_INTR_CFG(q)	(0x1130 + (q) * 4)
#define  RDMA_BUFDONE_THRESH_MASK	GENMASK(15, 0)
#define  RDMA_BUFDONE_TIMEOUT_SHIFT	16
#define RDMA_DDR_RING_START(i)		(0x1170 + (i) * 4)
#define RDMA_DDR_RING_SIZE(q)		(0x11b0 + (q) * 4)
#define RDMA_DISCARD_CNT(q)		(0x1210 + (q) * 4)

/* TDMA, "systemport-tdma-base" 0x80344000 len 0xe60 (XB SYSTEMPORT_TDMA) */
#define TDMA_WRITE_PORT_LO(r)		((r) * 8 + 0)
#define TDMA_WRITE_PORT_HI(r)		((r) * 8 + 4)
#define TDMA_RING_CONTROL(r)		(0x200 + (r) * 4)
#define  TDMA_RING_EN			BIT(1)
#define TDMA_RING_COUNT(r)		(0x300 + (r) * 4)
#define TDMA_RING_MAX_THRESH(r)		(0x380 + (r) * 4)
#define TDMA_RING_INTR_CONTROL(r)	(0x400 + (r) * 4)
#define  TDMA_RING_INTR_TIMEOUT_SHIFT	16		/* 1 us ticks (XB) */
#define TDMA_RING_PC_INDEX(r)		(0x480 + (r) * 4)
#define  TDMA_PC_CONS_SHIFT		16
#define TDMA_RING_MAPPING(r)		(0x500 + (r) * 4)
#define  TDMA_MAPPING_IGNORE_STATUS	BIT(6)
#define TDMA_DDR_RING_START(i)		(0x600 + (i) * 4)
#define TDMA_DDR_RING_SIZE(r)		(0x700 + (r) * 4)
#define TDMA_DDR_RING_CTRL(r)		(0x780 + (r) * 4)
#define TDMA_DDR_RING_PUSH_TIMER(r)	(0x800 + (r) * 4)
#define TDMA_CONTROL			0x904
#define  TDMA_EN			BIT(0)
#define  TDMA_TSB_EN			BIT(1)
#define  TDMA_RING_CFG			BIT(19)
#define  TDMA_ACB_EN			BIT(27)
#define  TDMA_CSB_WR_EN			BIT(28)	/* XB CSB_WR_EN */
#define  TDMA_TPD_16B_EN		BIT(29)
#define TDMA_STATUS			0x908
#define  TDMA_STATUS_DISABLED		BIT(0)
#define  TDMA_STATUS_LL_RAM_INIT_BUSY	BIT(1)
#define TDMA_TIER1_ARB_CTRL(i)		(0x910 + (i) * 4)
#define TDMA_TIER1_ARB_QUEUE_EN(i)	(0x930 + (i) * 4)
#define TDMA_TIER2_ARB_CTRL		0x950
#define TDMA_FREE_LIST_COUNT		0x964
/* XB: threshold [15:0], timeout [31:16]; stock writes 1 */
#define TDMA_CSB_INTR_CFG		0x968
#define TDMA_CSB_ADDR_LO		0x96c
#define TDMA_CSB_ADDR_HI		0x970

/*
 * TX completion status block (stock archer.ko): 128 bytes
 * of coherent DDR, the TDMA writes the u16 consumer count of ring r to
 * csb + 2 * r (CONFIRMED: archer reads it from that offset; byte
 * order = MISC_SWAP_CFG CSB_SWAP reset value, INFERRED "no swap").
 */
#define SP66_CSB_LEN			128
#define SP66_CSB_INTR_CFG_STOCK		1

/*
 * TDMA_RING_MAX_THRESH: UB/OLD write 0x00100009 for a one-descriptor ring.
 * ML programs the same register (RING_MAX_HYST) as "max threshold [10:0] =
 * ring size, hysteresis [21:11]".  Whether v2.1 uses that split or 16-bit
 * halves, putting the ring size in [10:0] and keeping the upper bits at the
 * boot value 0x0010xxxx is consistent with both readings.  Stock archer.ko
 * writes 32 for its 1024-entry DDR rings, so the field bounds what
 * a ring keeps on chip, not the ring length; in write-port mode every queued
 * descriptor is on chip, hence the ring size.
 */
#define TDMA_MAX_THRESH_SIZE_MASK	GENMASK(10, 0)
#define TDMA_MAX_THRESH_UPPER		0x00100000
/* UB/OLD value of TDMA_RING_INTR_CONTROL, restored when no TX interrupt is used */
#define TDMA_RING_INTR_CONTROL_BOOT	0x3

/* ------------------------------------------------------------------ */
/* "sysport-blk" window 0x80340000 len 0x10000: interrupt blocks       */
/* ------------------------------------------------------------------ */

/*
 * XB: SYSTEMPORT_INTRL2_DUAL[3] at +0x8200 (0x40 apart), each holding two
 * SYSTEMPORT_INTRL2 0x18 apart; SYSTEMPORT_INTC[3] at +0x8400 (0x40 apart).
 * Only this 0x400 range is mapped.  "intc" index i (0..5) selects
 * DUAL[i >> 1].intr[i & 1] (XB SYSPORT_INTC_TO_INTRL2*, AG
 * archer_gpl_intc_to_intrl2) and is wired to DT line
 * "sysport-irq-<(i >> 1) + 3 * (i & 1)>" (XB sysport_intc_to_irq_index(),
 * used by AG to pick the GIC line).
 * Stock archer.ko: RX = intc 0, INTC0 MAPPING_7_0 = 3 routes RDMA
 * multi-buffer-done to INTRL2 0 bit 0 -> sysport-irq-0; TX completion =
 * CSB done, intc 2: INTC1 CSB_EN = 0x0fffffff, RRING_CSB_INTR_SRC_EN = 1,
 * MAPPING_7_0 = 2, MAPPING_15_8/23_16/31_24 = 0 (written in this order),
 * INTRL2 2 bit 0 -> sysport-irq-1 (used with tx_csb=1).
 */
#define SP66_IRQ_WIN_OFF		0x8200
#define SP66_IRQ_WIN_LEN		0x400
#define SP66_NUM_INTRL2			6
#define SP66_INTRL2(i)			(((i) >> 1) * 0x40 + ((i) & 1) * 0x18)
#define INTRL2_CPU_STATUS		0x00
#define INTRL2_CPU_CLEAR		0x08
#define INTRL2_CPU_MASK_STATUS		0x0c
#define INTRL2_CPU_MASK_SET		0x10
#define INTRL2_CPU_MASK_CLEAR		0x14
#define SP66_INTC(k)			(0x200 + (k) * 0x40)
#define INTC_MAPPING_31_24		0x00
#define INTC_MAPPING_23_16		0x04
#define INTC_MAPPING_15_8		0x08
#define INTC_MAPPING_7_0		0x0c
#define INTC_PSB_EN			0x10
#define INTC_CSB_EN			0x14
#define INTC_RRING_CSB_INTR_SRC_EN	0x18
#define  INTC_SEL_MASK			0xf	/* selector of INTRL2 bit 0 */
#define  INTC_SEL_CSB_DONE		2	/* XB ..._CSB_DONE_INTR */
#define  INTC_SEL_RDMA_MBD		3	/* XB ..._RDMA_MULTI_BUFFER_DONE */
#define SP66_CSB_INTC			1	/* INTC block of intc 2/3 */
#define SP66_CSB_INTRL2			2
#define SP66_CSB_EN_STOCK		0x0fffffff
#define SP66_NUM_IRQ_LINES		6
/* unimplemented addresses inside the block read back as this */
#define SP66_DEADDEAD			0xdeaddead

static inline int sp66_intrl2_to_line(int intrl2)
{
	return (intrl2 >> 1) + ((intrl2 & 1) ? 3 : 0);
}

/* ------------------------------------------------------------------ */
/* Descriptors and rings                                               */
/* ------------------------------------------------------------------ */

/*
 * 8-byte descriptor (UB struct PktDesc, proven by OLD): word0 = buffer
 * address, word1 = addr_hi[7:0] | status[17:8] | length[31:18].
 * TX status: SOP|EOP = 3 << 16 (ML DESC_SOP/EOP are status bits 8/9) and
 * APPEND_CRC = 1 << 11 (UB __sp_send).  With TDMA_TPD_16B_EN a TX descriptor
 * is 16 bytes, pushed as lo,hi,lo,hi to the SAME write port (UB __sp_send).
 */
#define SP66_DESC_ADDR_HI_MASK		0xffu
#define SP66_DESC_LEN_SHIFT		18
#define SP66_DESC_LEN_MASK		0x3fffu
#define SP66_TXD_SOP_EOP		(3u << 16)
#define SP66_TXD_APPEND_CRC		BIT(11)

/* XB SYSTEMPORT_RDMA_LOCRAM_DESCRING_SIZE_MAX: 32 on-chip RX descriptors */
#define SP66_RX_LOCRAM_RING		32
/*
 * DDR RX ring (stock archer.ko): 8-byte descriptors in coherent
 * DDR, word0 = buffer address, word1 = addr_hi only; the hardware never writes
 * them back, the frame length comes from the 32-byte RSB that RBUF RSB32 mode
 * puts in front of the frame: length = RSB word0[31:18].
 */
#define SP66_RX_DDR_MIN			64
#define SP66_RX_DDR_MAX			1024
#define SP66_RSB_LEN			32
#define SP66_RSB_LEN_ADJ_STOCK		36	/* stock: frame = RSB len - 36 */
/*
 * RSB word0 of every buffer handed to the RDMA in DDR mode: length 0x3fff,
 * more than a 2 KiB buffer holds, so the hardware never writes it
 */
#define SP66_RSB_POISON			0xffffffffu
#define SP66_RX_BUF_LEN			2048
#define SP66_RX_BUF_LOG2		11
#define SP66_RX_QUEUE			0
#define SP66_TX_RING			0
#define SP66_TX_RING_MIN		16
/* UB SYSTEMPORT_TDMA_LOCRAM_DESCRING_MAX: 896 16-byte TX descriptors */
#define SP66_TX_RING_MAX		512
/* largest frame the old driver accepted, without the 4-byte tag */
#define SP66_MAX_FRAME			1536

/* ------------------------------------------------------------------ */
/* Broadcom tag (OLD enet6764.h, split=1 tag_fmt=1)                    */
/* ------------------------------------------------------------------ */

#define SP66_TAG_LEN			4
#define SP66_TAG_EGRESS_OPCODE		0x20	/* opcode 1: directed egress */
#define SP66_TAG_OPCODE_SHIFT		5
#define SP66_TAG_SRC_PORT_MASK		0x1f
#define SP66_LAN_PORT			5	/* serdes towards the BCM53134 */
#define SP66_IMP_PORT			8

/* ------------------------------------------------------------------ */
/* SF2 switch core ("switchcore-base" 0x80200000, "switchreg-base")    */
/* ------------------------------------------------------------------ */

/* OLD enet6764.h / sf2_6764.c */
#define SF2_PORT_TRAFFIC_CTRL(i)	((i) * 8)	/* 64-bit slot */
#define  PORT_CTRL_RXTX_DISABLE		0x03
#define  PORT_CTRL_STP_STATE_MASK	(7u << 5)
#define  PORT_CTRL_SWITCH_RESERVE	(7u << 2)
#define  PORT_CTRL_IMP_RX_ALL_EN	0x1c	/* RX_{U,M,B}CST_EN */
#define SF2_WAN_PORT_SEL		0x00130
#define  SF2_EN_MAN_TO_WAN		BIT(9)
#define SF2_DIS_LEARN			0x001e0
#define SF2_BRCM_HDR_RX_DIS		0x01300
#define SF2_BRCM_HDR_TX_DIS		0x01310
#define  SF2_BRCM_HDR_PORTS_MASK	0x1ff
#define SF2_PORT_VLAN_CTRL(i)		(0x18800 + (i) * 16)
#define  SF2_PBVLAN_IMP			0x100
#define  SF2_PBVLAN_ALL			0x1ff
#define SF2_STS_OVERRIDE(n)		(0x72000 + (n) * 0x10)
#define  SF2_OVR_LINK			0x01
#define  SF2_OVR_FDX			0x02
#define  SF2_OVR_1000			0x08
#define  SF2_OVR_2500			0x0c
#define  SF2_OVR_PAUSE			0x30
#define  SF2_OVR_EN			0x40
#define SF2_NUM_PORTS			8
/*
 * MIB page 0x20 + port, offset = ((page << 8) | reg) << 3 like every SF2
 * register here; TxOctets 0x00 and RxOctets 0x44 are the internal-switch
 * layout noted in extsw6764.c (INFERRED for the SF2; RxOctets reads 0 there).  Only the low
 * 32 bits are read, as a diagnostic of where RX frames stop.
 */
#define SF2_MIB(port, reg)		((((0x20 + (port)) << 8) | (reg)) << 3)
#define  SF2_MIB_TX_OCTETS		0x00
#define  SF2_MIB_RX_OCTETS		0x44
/* switchreg: upper half of a 64-bit switch register is staged here */
#define SF2_DIRECT_DATA_WR		0x08

#endif /* _CUDY_ETH_H */
