/*
 * SPDX-FileCopyrightText: 2021-2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/i2s_std.h"
#include "esp_check.h"
#include "esp_codec_dev.h"
#include "esp_log.h"
#include "managed_audio.h"
#include "example_config.h"

static const char *TAG = "audio_codec";
static esp_codec_dev_handle_t s_playback_dev;
#if CONFIG_EXAMPLE_MODE_ECHO
static esp_codec_dev_handle_t s_record_dev;
#endif

#if CONFIG_EXAMPLE_MODE_MUSIC
extern const uint8_t music_pcm_start[] asm("_binary_canon_pcm_start");
extern const uint8_t music_pcm_end[] asm("_binary_canon_pcm_end");
#endif

static esp_err_t audio_devices_init(void)
{
#if CONFIG_EXAMPLE_MODE_MUSIC
    ESP_RETURN_ON_ERROR(managed_audio_init(AUDIO_PCM_STEREO, &s_playback_dev, NULL), TAG, "Initialize PCM");
#else
    ESP_RETURN_ON_ERROR(managed_audio_init(AUDIO_VOICE_TDM, &s_playback_dev, NULL), TAG, "Initialize echo");
#endif

    esp_codec_dev_sample_info_t playback_format = {
        .sample_rate = EXAMPLE_SAMPLE_RATE,
        .channel = EXAMPLE_CHANNEL_COUNT,
        .bits_per_sample = EXAMPLE_BITS_PER_SAMPLE,
    };

    ESP_RETURN_ON_FALSE(s_playback_dev, ESP_FAIL, TAG, "initialize ES8311 playback codec");
    ESP_RETURN_ON_ERROR(esp_codec_dev_open(s_playback_dev, &playback_format), TAG, "open playback codec");
    ESP_RETURN_ON_ERROR(
        esp_codec_dev_set_out_vol(s_playback_dev, EXAMPLE_VOICE_VOLUME),
        TAG,
        "set playback volume"
    );
    ESP_RETURN_ON_ERROR(esp_codec_dev_set_out_mute(s_playback_dev, false), TAG, "unmute playback codec");

#if CONFIG_EXAMPLE_MODE_ECHO
    ESP_RETURN_ON_ERROR(managed_audio_enable_capture(&s_record_dev), TAG, "initialize ES7210 record codec");
    esp_codec_dev_sample_info_t record_format = {
        .sample_rate = EXAMPLE_SAMPLE_RATE,
        .channel = 4,
        .bits_per_sample = EXAMPLE_BITS_PER_SAMPLE,
        .channel_mask = ESP_CODEC_DEV_MAKE_CHANNEL_MASK(0) | ESP_CODEC_DEV_MAKE_CHANNEL_MASK(2),  // FL and FR
    };
    ESP_RETURN_ON_ERROR(esp_codec_dev_open(s_record_dev, &record_format), TAG, "open record codec");
#endif
    return ESP_OK;
}

#if CONFIG_EXAMPLE_MODE_MUSIC
static void audio_task(void *arg)
{
    (void)arg;
    const size_t music_size = (size_t)(music_pcm_end - music_pcm_start);
    ESP_LOGI(TAG, "Playing %u bytes of 16 kHz stereo PCM", (unsigned)music_size);

    while (true) {
        ESP_ERROR_CHECK(esp_codec_dev_write(s_playback_dev, (void *)music_pcm_start, music_size));
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
#else
static void audio_task(void *arg)
{
    (void)arg;
    uint8_t *buffer = malloc(EXAMPLE_ECHO_BUFFER_SIZE);
    if (buffer == NULL) {
        ESP_LOGE(TAG, "Unable to allocate echo buffer");
        vTaskDelete(NULL);
        return;
    }

    ESP_LOGI(TAG, "24 kHz FL/FR microphone echo started");
    while (true) {
        ESP_ERROR_CHECK(esp_codec_dev_read(s_record_dev, buffer, EXAMPLE_ECHO_BUFFER_SIZE));
        ESP_ERROR_CHECK(esp_codec_dev_write(s_playback_dev, buffer, EXAMPLE_ECHO_BUFFER_SIZE));
    }
}
#endif

void app_main(void)
{
    ESP_ERROR_CHECK(audio_devices_init());
    BaseType_t created = xTaskCreate(audio_task, "audio", 4096, NULL, 5, NULL);
    ESP_ERROR_CHECK(created == pdPASS ? ESP_OK : ESP_FAIL);
}
