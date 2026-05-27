/*
 * Copyright (c) 2020 Libre Solar Technologies GmbH
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
#include <lvgl.h>
#include <zephyr/logging/log.h>
#include <zephyr/drivers/rtc.h>
#include <zephyr/drivers/pwm.h>
LOG_MODULE_REGISTER(app);

const struct device *rtc_dev = DEVICE_DT_GET(DT_NODELABEL(rtc));
const struct device *screen_bl_dev = DEVICE_DT_GET(DT_NODELABEL(screen_bl));

int set_brightness(uint32_t brightness);
int handle_battery_icon(lv_obj_t *bat_label);

int bat_cnt = 0;
rtc_time _rtc_time;
bool charging = true;
uint32_t brightness = 100;
int main(void)
{

		
	lv_display_t *display = lv_display_get_default();

	lv_obj_t *screen= lv_screen_active();
	lv_obj_set_style_bg_color(screen, lv_color_hex(0xffffff), LV_PART_MAIN);
	lv_obj_set_style_text_color(screen, lv_color_hex(0x00), LV_PART_MAIN);

	lv_obj_t *bat_label = lv_label_create(screen);
	handle_battery_icon(bat_label);
	lv_obj_set_style_text_font(bat_label,&lv_font_montserrat_14 , LV_PART_MAIN);


	lv_obj_t *time_label = lv_label_create(screen);
	lv_obj_align(time_label, LV_ALIGN_TOP_LEFT, 10, 10);

	lv_obj_t *label = lv_label_create(screen);
	lv_label_set_text(label, "Hello world");
	lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
	lv_timer_handler();

	while (1)
	{
		set_brightness(brightness);

		rtc_get_time(rtc_dev, &_rtc_time);
		lv_label_set_text_fmt(time_label, "%02d : %02d : %02d", _rtc_time.tm_hour, _rtc_time.tm_min, _rtc_time.tm_sec);

		handle_battery_icon(bat_label);
		lv_timer_handler();
		k_msleep(500);
	}

	return 0;
}

int set_brightness(uint32_t brightness){
    // Clamp brightness to 0-100
    if (brightness > 100) brightness = 100;
    if (brightness < 0) brightness = 0;
    
    uint32_t period = PWM_KHZ(4);  // 1ms = 1kHz frequency
    uint32_t pulse = (brightness * period) / 100;  // Map 0-100 to 0-100% duty cycle
    
    return pwm_set(screen_bl_dev, 1, period, pulse, PWM_POLARITY_NORMAL);
}
int handle_battery_icon(lv_obj_t *bat_label)
{

	if (charging)
	{
		switch (bat_cnt % 5)
		{
		case 0:
			lv_label_set_text(bat_label, LV_SYMBOL_BATTERY_EMPTY);
			break;
		case 1:
			lv_label_set_text(bat_label, LV_SYMBOL_BATTERY_1);
			break;
		case 2:
			lv_label_set_text(bat_label, LV_SYMBOL_BATTERY_2);
			break;
		case 3:
			lv_label_set_text(bat_label, LV_SYMBOL_BATTERY_3);
			break;
		case 4:
			lv_label_set_text(bat_label, LV_SYMBOL_BATTERY_FULL);
			break;
		}

		bat_cnt++;
	}
	else
	{

		lv_label_set_text(bat_label, LV_SYMBOL_BATTERY_FULL);
	}
	lv_obj_set_style_text_color(bat_label, lv_color_hex(0x0a0a0a), LV_PART_MAIN);
	lv_obj_align(bat_label, LV_ALIGN_TOP_RIGHT, -10, 10);

	return 0;
}