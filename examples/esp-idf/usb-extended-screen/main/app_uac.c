/*
 * SPDX-FileCopyrightText: 2024 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include "app_usb.h"
#include "esp_check.h"
#include "esp_log.h"
#include "usb_device_uac.h"
#include "usb_descriptors.h"
#include "managed_audio.h"


static const char *TAG = "app_uac";
static esp_codec_dev_handle_t speaker, microphone;

static esp_err_t set_codec_format(int rate, int bits, int channels)
{
    esp_codec_dev_sample_info_t format = {
        .sample_rate = rate,
        .bits_per_sample = bits,
        .channel = channels,
    };
    ESP_RETURN_ON_ERROR(esp_codec_dev_close(speaker), TAG, "Close speaker");
    ESP_RETURN_ON_ERROR(esp_codec_dev_close(microphone), TAG, "Close microphone");
    ESP_RETURN_ON_ERROR(esp_codec_dev_open(speaker, &format), TAG, "Open speaker");
    ESP_RETURN_ON_ERROR(esp_codec_dev_open(microphone, &format), TAG, "Open microphone");
    return esp_codec_dev_set_in_gain(microphone, 24.0f);
}

static esp_err_t uac_device_output_cb(uint8_t *buf, size_t len, void *arg)
{
    (void)arg;
    ESP_RETURN_ON_FALSE(buf && len && speaker, ESP_ERR_INVALID_ARG, TAG, "Invalid playback buffer");
    return esp_codec_dev_write(speaker, buf, len);
}

static esp_err_t uac_device_input_cb(uint8_t *buf, size_t len, size_t *bytes_read, void *arg)
{
    (void)arg;
    ESP_RETURN_ON_FALSE(buf && len && microphone && bytes_read, ESP_ERR_INVALID_ARG, TAG, "Invalid capture buffer");
    *bytes_read = 0;
    ESP_RETURN_ON_ERROR(esp_codec_dev_read(microphone, buf, len), TAG, "I2S read failed");
    *bytes_read = len;
    return ESP_OK;
}

static void uac_device_set_mute_cb(uint32_t mute, void *arg)
{
    (void)arg;
    ESP_LOGD(TAG, "uac_device_set_mute_cb: %"PRIu32"", mute);
    if (esp_codec_dev_set_out_mute(speaker, mute != 0) != ESP_OK) {
        ESP_LOGE(TAG, "codec mute update failed");
    }
}

static void uac_device_set_volume_cb(uint32_t volume, void *arg)
{
    (void)arg;
    ESP_LOGD(TAG, "uac_device_set_volume_cb: %"PRIu32"", volume);
    if (esp_codec_dev_set_out_vol(speaker, (int)volume) != ESP_OK) {
        ESP_LOGE(TAG, "codec volume update failed");
    }
}

esp_err_t app_uac_init(void)
{
    ESP_RETURN_ON_ERROR(managed_audio_init(AUDIO_USB_DUPLEX, &speaker, &microphone), TAG, "codec init failed");
    // Keep the original 16 kHz startup format before applying the USB stream format.
    ESP_RETURN_ON_ERROR(set_codec_format(16000, 16, 2), TAG, "Initial codec format");
    ESP_RETURN_ON_ERROR(set_codec_format(CONFIG_UAC_SAMPLE_RATE,
                                               CONFIG_UAC_BYTES_PER_SAMPLE * 8,
                                               CONFIG_UAC_SPEAKER_CHANNEL_NUM),
                        TAG, "codec sample format config failed");

    uac_device_config_t config = {
        .skip_tinyusb_init = true,
        .output_cb = uac_device_output_cb,
        .input_cb = uac_device_input_cb,
        .set_mute_cb = uac_device_set_mute_cb,
        .set_volume_cb = uac_device_set_volume_cb,
        .cb_ctx = NULL,
#if CONFIG_UAC_SPEAKER_CHANNEL_NUM > 0
        .spk_itf_num = ITF_NUM_AUDIO_STREAMING_SPK,
#endif
#if CONFIG_UAC_MIC_CHANNEL_NUM > 0
        .mic_itf_num = ITF_NUM_AUDIO_STREAMING_MIC,
#endif
    };

    return uac_device_init(&config);
}
