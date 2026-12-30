/* Copyright (c) 2017-2018, The Linux Foundation. All rights reserved.
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2 and
 * only version 2 as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 */

#include <linux/module.h>
#include <linux/gpio.h>
#include "cam_debug_util.h"
#include "cam_res_mgr_api.h"
#include "cam_soc_util.h"

int cam_res_mgr_gpio_request(struct device *dev, uint gpio,
		unsigned long flags, const char *label)
{
	int rc;

	rc = gpio_request_one(gpio, flags, label);
	if (rc)
		CAM_ERR(CAM_RES, "gpio %d:%s request fails",
			gpio, label);

	return rc;
}
EXPORT_SYMBOL(cam_res_mgr_gpio_request);

void cam_res_mgr_gpio_free_arry(struct device *dev,
		const struct cam_gpio *array, size_t num)
{
	while (num--)
		gpio_free(array[num].gpio);
}
EXPORT_SYMBOL(cam_res_mgr_gpio_free_arry);

int cam_res_mgr_gpio_set_value(unsigned int gpio, int value)
{
	gpio_set_value_cansleep(gpio, value);

	return 0;
}
EXPORT_SYMBOL(cam_res_mgr_gpio_set_value);

MODULE_DESCRIPTION("Camera resource manager driver");
MODULE_LICENSE("GPL v2");
