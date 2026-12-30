/* SPDX-License-Identifier: GPL-2.0-only */
/*
 * Copyright (c) 2017-2019, The Linux Foundation. All rights reserved.
 *
 * cam_compat_qcom.h - stubs for the downstream-only Qualcomm platform APIs
 * that the Spectra camera driver uses and mainline doesn't have:
 *
 *   - soc/qcom/socinfo.h : socinfo_get_id(). Mainline does not export it; it
 *     only selects SoC-revision quirks, and 0 selects none.
 */

#ifndef _CAM_COMPAT_QCOM_H_
#define _CAM_COMPAT_QCOM_H_

#include <linux/types.h>

/*
 * Downstream socinfo helper. 0 disables the revision-specific quirks.
 */
static inline uint32_t socinfo_get_id(void)
{
	return 0;
}

#endif /* _CAM_COMPAT_QCOM_H_ */
