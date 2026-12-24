// SPDX-License-Identifier: Apache-2.0
#include "managed_display.h"
#include "esp_check.h"
#include "esp_board_manager.h"
#include "dev_display_lcd.h"
#include "dev_lcd_touch.h"
#include "periph_ledc.h"
#include "lcd_panel_probe.h"

static const char *TAG = "managed_display";
static lv_indev_t *input;
static dev_lcd_touch_handles_t *touch;
static periph_ledc_handle_t *backlight;
static uint32_t max_duty;

const char *managed_display_panel_name(void)
{
    switch (waveshare_lcd_panel_get_kind()) {
    case WAVESHARE_LCD_PANEL_JD9365: return "JD9365DA";
    case WAVESHARE_LCD_PANEL_ST7703: return "ST7703";
    default: return "unknown";
    }
}

bool managed_display_identified(void)
{
    return waveshare_lcd_panel_is_identified();
}

esp_err_t managed_display_brightness(int percent)
{
    if (!backlight) {
        return ESP_ERR_INVALID_STATE;
    }
    percent = percent < 0 ? 0 : (percent > 100 ? 100 : percent);
    ESP_RETURN_ON_ERROR(ledc_set_duty(backlight->speed_mode, backlight->channel, max_duty * percent / 100),
                        TAG, "Set brightness");
    return ledc_update_duty(backlight->speed_mode, backlight->channel);
}

int managed_display_get_brightness(void)
{
    if (!backlight || !max_duty) {
        return 0;
    }
    const uint32_t duty = ledc_get_duty(backlight->speed_mode, backlight->channel);
    return (duty * 100U + max_duty / 2) / max_duty;
}

lv_indev_t *managed_display_input(void)
{
    return input;
}

esp_lcd_touch_handle_t managed_display_touch(void)
{
    return touch ? touch->touch_handle : NULL;
}

esp_err_t managed_display_start(const esp_lv_adapter_config_t *adapter,
                                esp_lv_adapter_tear_avoid_mode_t mode, lv_display_t **display)
{
    ESP_RETURN_ON_FALSE(adapter && display, ESP_ERR_INVALID_ARG, TAG, "Missing LVGL configuration");
    ESP_RETURN_ON_ERROR(esp_lv_adapter_init(adapter), TAG, "Initialize LVGL");
    periph_ledc_config_t *pwm;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_periph_config("ledc_backlight", (void **)&pwm), TAG, "PWM");
    max_duty = (1U << pwm->duty_resolution) - 1U;
    ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name("lcd_brightness"), TAG, "Backlight");
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_handle("lcd_brightness", (void **)&backlight), TAG, "LEDC");

    dev_display_lcd_handles_t *lcd;
    dev_display_lcd_config_t *cfg;
    ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name("display_lcd"), TAG, "Probe panel");
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_handle("display_lcd", (void **)&lcd), TAG, "LCD");
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config("display_lcd", (void **)&cfg), TAG, "Geometry");
    const esp_lcd_dpi_panel_config_t *dpi = &cfg->sub_cfg.dsi.dpi_config;
    ESP_RETURN_ON_FALSE(dpi->video_timing.h_size == LCD4B_WIDTH && dpi->video_timing.v_size == LCD4B_HEIGHT,
                        ESP_ERR_INVALID_SIZE, TAG, "Unexpected panel size");
    const esp_lv_adapter_display_config_t display_cfg = {
        .panel = lcd->panel_handle,
        .panel_io = lcd->io_handle,
        .profile = {
            .interface = ESP_LV_ADAPTER_PANEL_IF_MIPI_DSI,
            .rotation = ESP_LV_ADAPTER_ROTATE_0,
            .hor_res = dpi->video_timing.h_size,
            .ver_res = dpi->video_timing.v_size,
            .buffer_height = 50,
        },
        .tear_avoid_mode = mode,
    };
    *display = esp_lv_adapter_register_display(&display_cfg);
    ESP_RETURN_ON_FALSE(*display, ESP_FAIL, TAG, "Register LCD");
    ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name("lcd_touch"), TAG, "Initialize touch");
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_handle("lcd_touch", (void **)&touch), TAG, "GT911");
    const esp_lv_adapter_touch_config_t touch_cfg = ESP_LV_ADAPTER_TOUCH_DEFAULT_CONFIG(*display, touch->touch_handle);
    input = esp_lv_adapter_register_touch(&touch_cfg);
    ESP_RETURN_ON_FALSE(input, ESP_FAIL, TAG, "Register touch");
    return esp_lv_adapter_start();
}
