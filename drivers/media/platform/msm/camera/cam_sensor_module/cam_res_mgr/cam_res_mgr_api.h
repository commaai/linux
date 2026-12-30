/* Copyright (c) 2017, The Linux Foundation. All rights reserved.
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

#ifndef __CAM_RES_MGR_API_H__
#define __CAM_RES_MGR_API_H__

/* Defined in cam_soc_util.h (replaces the removed <linux/gpio.h> struct gpio) */
struct cam_gpio;

/**
 * @brief: Request a gpio
 *
 * @dev   : Pointer to the device
 * @gpio  : The GPIO number
 * @flags : GPIO configuration as specified by GPIOF_*
 * @label : A literal description string of this GPIO
 *
 * @return Status of operation. Negative in case of error. Zero otherwise.
 */
int cam_res_mgr_gpio_request(struct device *dev, unsigned int gpio,
		unsigned long flags, const char *label);

/**
 * @brief: Free a array GPIO
 *
 * @dev   : Pointer to the device
 * @gpio  : Array of the GPIO number
 * @num   : The number of gpio
 *
 * @return Status of operation. Negative in case of error. Zero otherwise.
 */
void cam_res_mgr_gpio_free_arry(struct device *dev,
	const struct cam_gpio *array, size_t num);

/**
 * @brief: Set GPIO power level
 *
 * @gpio   : The GPIO number
 * @value  : The power level need to setup
 *
 * @return Zero.
 */
int cam_res_mgr_gpio_set_value(unsigned int gpio, int value);

#endif /* __CAM_RES_MGR_API_H__ */
