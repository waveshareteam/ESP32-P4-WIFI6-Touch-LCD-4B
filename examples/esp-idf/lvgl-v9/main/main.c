#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "nvs_flash.h"
#include "nvs.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_check.h"
#include "esp_memory_utils.h"
#include "lvgl.h"
#include "managed_display.h"
#include "lv_demos.h"

void app_main(void)
{
    const esp_lv_adapter_config_t adapter = ESP_LV_ADAPTER_DEFAULT_CONFIG();
    lv_display_t *display = NULL;
    ESP_ERROR_CHECK(managed_display_start(&adapter, ESP_LV_ADAPTER_TEAR_AVOID_MODE_TRIPLE_PARTIAL, &display));
    ESP_ERROR_CHECK(managed_display_brightness(100));
    ESP_ERROR_CHECK(managed_display_brightness(50));

    ESP_ERROR_CHECK(esp_lv_adapter_lock(0));

    // lv_demo_music();
    lv_demo_benchmark();
    // lv_demo_widgets();

    esp_lv_adapter_unlock();
}