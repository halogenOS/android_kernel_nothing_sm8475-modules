/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (C) 2026 The halogenOS Project
 *
 * Entry layouts of the /proc/shs files as the msm-5.10 datarmnet-ext wrote
 * them. A shsusrd built against that version reads the files with these
 * layouts, so the current entries are translated on export. Field names
 * follow the current structures they are copied from.
 */

#ifndef _RMNET_SHS_WQ_MEM_LEGACY_H_
#define _RMNET_SHS_WQ_MEM_LEGACY_H_

#include <linux/kernel.h>
#include <linux/minmax.h>
#include <linux/string.h>
#include <linux/types.h>

#include "rmnet_shs_wq_mem.h"

#define RMNET_SHS_LEGACY_MAX_FFLOWS 4

struct __packed rmnet_shs_legacy_cpu_cap {
	u64 DATARMNET18b7a5b761;
	u64 DATARMNET4da6031170;
	u64 DATARMNET4df302dbd6;
	u16 DATARMNET42a992465f;
};

struct __packed rmnet_shs_legacy_ss_flow {
	u64 DATARMNET324c1a8f98;
	u64 DATARMNET253a9fc708;
	u64 DATARMNETbb80fccd97;
	u32 hash;
	u16 DATARMNET42a992465f;
};

struct __packed rmnet_shs_legacy_netdev {
	char name[DATARMNET9ae5f81f71];
	u64 DATARMNET77de6e34f2;
	u64 hw_evict;
	u64 DATARMNET870c3dafcb;
	u64 coal_tcp;
	u64 coal_tcp_bytes;
	u64 coal_udp;
	u64 coal_udp_bytes;
	u64 DATARMNET257fc4b2d4;
	u64 DATARMNET4eb77c78e6;
	u8 mux_id;
};

static inline void rmnet_shs_legacy_write_caps(char *dst,
		const struct DATARMNET33582f7450 *caps, size_t count)
{
	struct rmnet_shs_legacy_cpu_cap *out = (void *)dst;
	size_t i;

	for (i = 0; i < count; i++) {
		out[i].DATARMNET18b7a5b761 = caps[i].DATARMNET18b7a5b761;
		out[i].DATARMNET4da6031170 = caps[i].DATARMNET4da6031170;
		out[i].DATARMNET4df302dbd6 = caps[i].DATARMNET4df302dbd6;
		out[i].DATARMNET42a992465f = caps[i].DATARMNET42a992465f;
	}
}

static inline void rmnet_shs_legacy_write_ss_flows(char *dst, u16 used,
		const struct DATARMNET3a84fbfeae *flows, size_t count)
{
	struct rmnet_shs_legacy_ss_flow *out = (void *)(dst + sizeof(used));
	size_t i;

	memcpy(dst, &used, sizeof(used));
	for (i = 0; i < count; i++) {
		out[i].DATARMNET324c1a8f98 = flows[i].DATARMNET324c1a8f98;
		out[i].DATARMNET253a9fc708 = flows[i].DATARMNET253a9fc708;
		out[i].DATARMNETbb80fccd97 = flows[i].DATARMNETbb80fccd97;
		out[i].hash = flows[i].hash;
		out[i].DATARMNET42a992465f = flows[i].DATARMNET42a992465f;
	}
}

/* The fast flow entries kept their layout; only fewer of them fit. */
static inline void rmnet_shs_legacy_write_fflows(char *dst, u16 used,
		const struct DATARMNETc13d990bf1 *flows)
{
	u16 kept = min_t(u16, used, RMNET_SHS_LEGACY_MAX_FFLOWS);

	memcpy(dst, &kept, sizeof(kept));
	memcpy(dst + sizeof(kept), flows,
	       RMNET_SHS_LEGACY_MAX_FFLOWS * sizeof(*flows));
}

static inline void rmnet_shs_legacy_write_netdevs(char *dst, u16 used,
		const struct DATARMNET57ccbe14f3 *devs, size_t count)
{
	struct rmnet_shs_legacy_netdev *out = (void *)(dst + sizeof(used));
	size_t i;

	memcpy(dst, &used, sizeof(used));
	for (i = 0; i < count; i++) {
		memcpy(out[i].name, devs[i].name, sizeof(out[i].name));
		out[i].DATARMNET77de6e34f2 = devs[i].DATARMNET77de6e34f2;
		out[i].hw_evict = devs[i].hw_evict;
		out[i].DATARMNET870c3dafcb = devs[i].DATARMNET870c3dafcb;
		out[i].coal_tcp = devs[i].coal_tcp;
		out[i].coal_tcp_bytes = devs[i].coal_tcp_bytes;
		out[i].coal_udp = devs[i].coal_udp;
		out[i].coal_udp_bytes = devs[i].coal_udp_bytes;
		out[i].DATARMNET257fc4b2d4 = devs[i].DATARMNET257fc4b2d4;
		out[i].DATARMNET4eb77c78e6 = devs[i].DATARMNET4eb77c78e6;
		out[i].mux_id = devs[i].mux_id;
	}
}

#endif
