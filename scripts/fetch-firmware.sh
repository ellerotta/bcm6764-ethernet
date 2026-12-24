#!/bin/sh
# Get the two vendor files this repository does not carry, from the Broadcom
# sources in asuswrt-merlin.ng at a fixed commit, and check their sha256.
#
#   scripts/fetch-firmware.sh             the SerDes microcode (every board)
#   scripts/fetch-firmware.sh blackfin    the firmware of the WR3600H's 2.5G PHY
#
# DL=dir takes the files from that directory instead of downloading them.
set -eu

here=$(cd "$(dirname "$0")/.." && pwd)
url=https://raw.githubusercontent.com/RMerl/asuswrt-merlin.ng/20f8e49dde8953d0de96bc0301fe5cded77f6624/release/src-rt-5.04behnd.4916/bcmdrivers/opensource/phy

die() { echo "fetch-firmware.sh: $*" >&2; exit 1; }

check() { # file sha256
	if command -v sha256sum > /dev/null; then
		sum=$(sha256sum "$1")
	else
		sum=$(shasum -a 256 "$1")
	fi
	[ "${sum%% *}" = "$2" ] || die "$1: wrong sha256 ${sum%% *}"
}

get() { # path-in-tree sha256 file
	if [ -n "${DL:-}" ]; then
		cp "$DL/${1##*/}" "$3"
	else
		curl -fsSL --retry 3 -o "$3" "$url/$1"
	fi
	check "$3" "$2"
}

tmp=$(mktemp -d)
trap 'rm -rf "$tmp"' EXIT

case "${1:-ucode}" in
ucode)
	out=$here/drivers/serdes6764/merlin16_shortfin_ucode.h
	get Serdes146Class/merlin16_shortfin_ucode_image.h \
		9ad95303685ba2595e38d3d024d919bdbd2417f48d27da04af271ccbcf44452d "$tmp/image.h"
	{
		echo '#ifndef _MERLIN16_SHORTFIN_UCODE_H_'
		echo '#define _MERLIN16_SHORTFIN_UCODE_H_'
		sed -e 's/^#define MERLIN16_SHORTFIN_UCODE_IMAGE_\([A-Z]*\) *\([^ ]*\).*/#define MERLIN16_UCODE_\1 \2/' \
			-e 's/^unsigned char merlin16_shortfin_ucode_image\[MERLIN16_SHORTFIN_UCODE_IMAGE_SIZE\] = {$/static const u8 merlin16_shortfin_ucode[MERLIN16_UCODE_SIZE] = {/' \
			"$tmp/image.h"
		echo '#endif'
	} > "$tmp/out"
	check "$tmp/out" e5e339f0239689570310949e3cb9bd0edf988e76dbc5b451cb220640eb7bb413
	;;
blackfin)
	out=$here/blackfin_b0_firmware.bin
	get firmware/blackfin_b0_firmware.bin \
		c63351f36034ceeeb77ad25679039b25df4d2c476667c7ed8e381194a7996fce "$tmp/out"
	;;
*)
	die "unknown file '$1': ucode or blackfin"
	;;
esac
mv "$tmp/out" "$out"
echo "$out"
