// SPDX-License-Identifier: GPL-2.0-only
/* Copyright (c) 2015-2018, The Linux Foundation. All rights reserved.
 */

#include <drm/drm_managed.h>

#include "dpu_hwio.h"
#include "dpu_hw_catalog.h"
#include "dpu_hw_lm.h"
#include "dpu_hw_dspp.h"
#include "dpu_kms.h"


/* DSPP_PCC */
#define PCC_EN BIT(0)
#define PCC_DIS 0
#define PCC_RED_R_OFF 0x10
#define PCC_RED_G_OFF 0x1C
#define PCC_RED_B_OFF 0x28
#define PCC_GREEN_R_OFF 0x14
#define PCC_GREEN_G_OFF 0x20
#define PCC_GREEN_B_OFF 0x2C
#define PCC_BLUE_R_OFF 0x18
#define PCC_BLUE_G_OFF 0x24
#define PCC_BLUE_B_OFF 0x30
#define PCC_C_OFF 0x4
#define PCC_RR_OFF 0x64

/* DSPP_GC */
#define GC_EN BIT(0)
#define GC_DIS 0
#define GC_8B_ROUND_EN BIT(1)
#define GC_LUT_SWAP_OFF 0x1c
#define GC_C0_OFF 0x4
#define GC_C1_OFF 0xc
#define GC_C2_OFF 0x14
#define GC_C0_INDEX_OFF 0x8
#define GC_C1_INDEX_OFF 0x10
#define GC_C2_INDEX_OFF 0x18

/* DSPP_IGC */
#define IGC_EN BIT(0)
#define IGC_DIS 0
#define IGC_DITHER_OFF 0x7e0
#define IGC_DITHER_MASK GENMASK(3, 0)
#define IGC_DATA_MASK GENMASK(11, 0)
#define IGC_INDEX_UPDATE BIT(25)
#define IGC_DSPP_SEL_MASK(n) ((GENMASK(3, 0) & ~BIT(n)) << 28)

static void dpu_setup_dspp_pcc(struct dpu_hw_dspp *ctx,
		struct dpu_hw_pcc_cfg *cfg)
{

	u32 base;

	if (!ctx) {
		DRM_ERROR("invalid ctx %p\n", ctx);
		return;
	}

	base = ctx->cap->sblk->pcc.base;

	if (!base) {
		DRM_ERROR("invalid ctx %p pcc base 0x%x\n", ctx, base);
		return;
	}

	if (!cfg) {
		DRM_DEBUG_DRIVER("disable pcc feature\n");
		DPU_REG_WRITE(&ctx->hw, base, PCC_DIS);
		return;
	}

	DPU_REG_WRITE(&ctx->hw, base + PCC_RED_R_OFF, cfg->r.r);
	DPU_REG_WRITE(&ctx->hw, base + PCC_RED_G_OFF, cfg->r.g);
	DPU_REG_WRITE(&ctx->hw, base + PCC_RED_B_OFF, cfg->r.b);

	DPU_REG_WRITE(&ctx->hw, base + PCC_GREEN_R_OFF, cfg->g.r);
	DPU_REG_WRITE(&ctx->hw, base + PCC_GREEN_G_OFF, cfg->g.g);
	DPU_REG_WRITE(&ctx->hw, base + PCC_GREEN_B_OFF, cfg->g.b);

	DPU_REG_WRITE(&ctx->hw, base + PCC_BLUE_R_OFF, cfg->b.r);
	DPU_REG_WRITE(&ctx->hw, base + PCC_BLUE_G_OFF, cfg->b.g);
	DPU_REG_WRITE(&ctx->hw, base + PCC_BLUE_B_OFF, cfg->b.b);

	DPU_REG_WRITE(&ctx->hw, base, PCC_EN);
}

static void dpu_setup_dspp_pcc_v4(struct dpu_hw_dspp *ctx,
				  const struct dpu_hw_pcc_v4 *cfg)
{
	/* rb comes before gb in the registers */
	static const u8 reg[8] = { 0, 1, 2, 3, 4, 6, 5, 7 };
	u32 base = ctx->cap->sblk->pcc.base;
	int i, j;

	for (i = 0; i < 3; i++) {
		for (j = 0; j < 8; j++)
			DPU_REG_WRITE(&ctx->hw, base + PCC_C_OFF + reg[j] * 12 + i * 4,
				      cfg->coeff[i][j]);
		for (j = 0; j < 3; j++)
			DPU_REG_WRITE(&ctx->hw, base + PCC_RR_OFF + j * 12 + i * 4,
				      cfg->coeff2[i][j]);
	}

	DPU_REG_WRITE(&ctx->hw, base, PCC_EN);
}

static void dpu_setup_dspp_igc(struct dpu_hw_dspp *ctx,
			       const struct dpu_hw_igc_lut *igc_lut)
{
	/* the DSPPs' tables are written through the MDP's registers */
	struct dpu_hw_blk_reg_map mdp = {
		.blk_addr = ctx->hw.blk_addr - ctx->cap->base,
		.log_mask = ctx->hw.log_mask,
	};
	int i, j;
	u32 val;

	if (!igc_lut) {
		DPU_REG_WRITE(&ctx->hw, 0, IGC_DIS);
		return;
	}

	for (i = 0; i < 3; i++) {
		for (j = 0; j < IGC_TBL_LEN; j++) {
			val = igc_lut->lut[i][j] & IGC_DATA_MASK;
			val |= IGC_DSPP_SEL_MASK(ctx->idx - DSPP_0);
			if (j == 0)
				val |= IGC_INDEX_UPDATE;
			DPU_REG_WRITE(&mdp, DSPP_IGC_COLOR0_RAM_LUTN + i * 4, val);
		}
	}

	if (igc_lut->flags & IGC_DITHER_ENABLE)
		DPU_REG_WRITE(&ctx->hw, IGC_DITHER_OFF,
			      igc_lut->strength & IGC_DITHER_MASK);

	DPU_REG_WRITE(&ctx->hw, 0, IGC_EN);
}

static void dpu_setup_dspp_gc(struct dpu_hw_dspp *ctx,
		struct dpu_hw_gc_lut *gc_lut)
{
	int i = 0;
	u32 base, reg;

	if (!ctx) {
		DRM_ERROR("invalid ctx\n");
		return;
	}

	base = ctx->cap->sblk->gc.base;

	if (!base) {
		DRM_ERROR("invalid ctx %p gc base\n", ctx);
		return;
	}

	if (!gc_lut) {
		DRM_DEBUG_DRIVER("disable gc feature\n");
		DPU_REG_WRITE(&ctx->hw, base, GC_DIS);
		return;
	}

	DPU_REG_WRITE(&ctx->hw, base + GC_C0_INDEX_OFF, 0);
	DPU_REG_WRITE(&ctx->hw, base + GC_C1_INDEX_OFF, 0);
	DPU_REG_WRITE(&ctx->hw, base + GC_C2_INDEX_OFF, 0);

	for (i = 0; i < PGC_TBL_LEN; i++) {
		DPU_REG_WRITE(&ctx->hw, base + GC_C0_OFF, gc_lut->c0[i]);
		DPU_REG_WRITE(&ctx->hw, base + GC_C1_OFF, gc_lut->c1[i]);
		DPU_REG_WRITE(&ctx->hw, base + GC_C2_OFF, gc_lut->c2[i]);
	}

	DPU_REG_WRITE(&ctx->hw, base + GC_LUT_SWAP_OFF, BIT(0));

	reg = GC_EN | ((gc_lut->flags & PGC_8B_ROUND) ? GC_8B_ROUND_EN : 0);
	DPU_REG_WRITE(&ctx->hw, base, reg);
}

/**
 * dpu_hw_dspp_init() - Initializes the DSPP hw driver object.
 * should be called once before accessing every DSPP.
 * @dev:  Corresponding device for devres management
 * @cfg:  DSPP catalog entry for which driver object is required
 * @addr: Mapped register io address of MDP
 * Return: pointer to structure or ERR_PTR
 */
struct dpu_hw_dspp *dpu_hw_dspp_init(struct drm_device *dev,
				     const struct dpu_dspp_cfg *cfg,
				     void __iomem *addr)
{
	struct dpu_hw_dspp *c;

	if (!addr)
		return ERR_PTR(-EINVAL);

	c = drmm_kzalloc(dev, sizeof(*c), GFP_KERNEL);
	if (!c)
		return ERR_PTR(-ENOMEM);

	c->hw.blk_addr = addr + cfg->base;
	c->hw.log_mask = DPU_DBG_MASK_DSPP;

	/* Assign ops */
	c->idx = cfg->id;
	c->cap = cfg;
	if (c->cap->sblk->pcc.base)
		c->ops.setup_pcc = dpu_setup_dspp_pcc;
	if (c->cap->sblk->gc.base)
		c->ops.setup_gc = dpu_setup_dspp_gc;
	c->ops.setup_pcc_v4 = dpu_setup_dspp_pcc_v4;
	c->ops.setup_igc = dpu_setup_dspp_igc;

	return c;
}
