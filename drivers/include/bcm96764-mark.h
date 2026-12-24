/* SPDX-License-Identifier: GPL-2.0 */
#ifndef _BCM96764_MARK_H_
#define _BCM96764_MARK_H_

#include <linux/kconfig.h>
#include <linux/types.h>

/*
 * Kernels with the community port's board support write a one-byte "last stage
 * reached" code to a register that survives a reset. On any other kernel the
 * markers compile to nothing.
 */
#if IS_ENABLED(CONFIG_MACH_CUDY_WR3600)
extern void bcm96764_mark(u8 stage);
#else
static inline void bcm96764_mark(u8 stage) { }
#endif

#endif /* _BCM96764_MARK_H_ */
