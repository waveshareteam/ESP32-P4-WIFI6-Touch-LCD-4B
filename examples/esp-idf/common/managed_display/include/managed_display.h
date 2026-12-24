// SPDX-License-Identifier: Apache-2.0
#pragma once
#include "esp_lv_adapter.h"
#include "esp_lcd_touch.h"

#ifdef __cplusplus
extern "C" {
#endif

// Canvas geometry shared by the two LCD-4B panel profiles.
#define LCD4B_WIDTH  720
#define LCD4B_HEIGHT 720

esp_err_t managed_display_start(const esp_lv_adapter_config_t *adapter,
                                esp_lv_adapter_tear_avoid_mode_t mode, lv_display_t **display);
lv_indev_t *managed_display_input(void);
esp_lcd_touch_handle_t managed_display_touch(void);
esp_err_t managed_display_brightness(int percent);
int managed_display_get_brightness(void);
const char *managed_display_panel_name(void);
bool managed_display_identified(void);

#ifdef __cplusplus
}
#endif
