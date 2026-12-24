// SPDX-License-Identifier: Apache-2.0
#include "managed_audio.h"
#include "dev_audio_codec.h"
#include "esp_board_manager.h"
#include "esp_board_periph.h"
#include "esp_check.h"
#include "periph_i2s.h"

static const char *TAG = "managed_audio";
static i2s_chan_handle_t tx_channel, rx_channel;
static bool dac_ready, adc_ready;

// Preserve the applications' clock, framing and direction settings. Port, role,
// GPIOs and polarity come from the board, including the shared BCLK and MCLK.
static esp_err_t configure_bus(audio_bus_profile_t profile)
{
    periph_i2s_config_t *out, *in;
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("i2s_audio_out", (void **)&out), TAG, "Missing TX");
    ESP_RETURN_ON_ERROR(esp_board_periph_get_config("i2s_audio_in", (void **)&in), TAG, "Missing RX");
    periph_i2s_config_t tx = *out, rx = *in;
    const bool voice = profile == AUDIO_VOICE_TDM;
    const bool usb = profile == AUDIO_USB_DUPLEX;
    const int rate = voice ? 24000 : (usb ? 22050 : 16000);
    tx.i2s_cfg.std.clk_cfg = (i2s_std_clk_config_t)I2S_STD_CLK_DEFAULT_CONFIG(rate);
    tx.i2s_cfg.std.clk_cfg.mclk_multiple = (voice || usb) ? I2S_MCLK_MULTIPLE_256 : I2S_MCLK_MULTIPLE_384;
    tx.i2s_cfg.std.slot_cfg = (i2s_std_slot_config_t)I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(
        I2S_DATA_BIT_WIDTH_16BIT, usb ? I2S_SLOT_MODE_MONO : I2S_SLOT_MODE_STEREO);
    if (voice) {
        tx.i2s_cfg.std.gpio_cfg.din = I2S_GPIO_UNUSED;
        rx.i2s_cfg.tdm.gpio_cfg.dout = I2S_GPIO_UNUSED;
        rx.i2s_cfg.tdm.clk_cfg = (i2s_tdm_clk_config_t)I2S_TDM_CLK_DEFAULT_CONFIG(rate);
        rx.i2s_cfg.tdm.clk_cfg.mclk_multiple = I2S_MCLK_MULTIPLE_256;
        rx.i2s_cfg.tdm.clk_cfg.bclk_div = 8;
        rx.i2s_cfg.tdm.slot_cfg = (i2s_tdm_slot_config_t)I2S_TDM_PHILIPS_SLOT_DEFAULT_CONFIG(
            I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO,
            I2S_TDM_SLOT0 | I2S_TDM_SLOT1 | I2S_TDM_SLOT2 | I2S_TDM_SLOT3);
        rx.i2s_cfg.tdm.slot_cfg.total_slot = 4;
    } else {
        rx.mode = I2S_COMM_MODE_STD;
        rx.i2s_cfg.std = tx.i2s_cfg.std;
    }
    ESP_RETURN_ON_ERROR(esp_board_periph_override_config("i2s_audio_out", &tx, sizeof(tx)), TAG, "Configure TX");
    return esp_board_periph_override_config("i2s_audio_in", &rx, sizeof(rx));
}

static esp_err_t acquire_codec(const char *name, bool *ready, esp_codec_dev_handle_t *codec)
{
    dev_audio_codec_handles_t *handles = NULL;
    ESP_RETURN_ON_ERROR(esp_board_manager_init_device_by_name(name), TAG, "Initialize %s", name);
    *ready = true;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_handle(name, (void **)&handles), TAG, "Get %s", name);
    ESP_RETURN_ON_FALSE(handles && handles->codec_dev, ESP_ERR_INVALID_STATE, TAG, "Missing codec");
    *codec = handles->codec_dev;
    return ESP_OK;
}

esp_err_t managed_audio_enable_capture(esp_codec_dev_handle_t *adc)
{
    if (!adc) {
        return ESP_ERR_INVALID_ARG;
    }
    if (!dac_ready || !rx_channel || adc_ready) {
        return ESP_ERR_INVALID_STATE;
    }
    return acquire_codec("audio_adc", &adc_ready, adc);
}

void managed_audio_release(void)
{
    if (adc_ready) {
        esp_board_manager_deinit_device_by_name("audio_adc");
        adc_ready = false;
    }
    if (dac_ready) {
        esp_board_manager_deinit_device_by_name("audio_dac");
        dac_ready = false;
    }
    if (rx_channel) {
        esp_board_periph_unref_handle("i2s_audio_in");
        rx_channel = NULL;
    }
    if (tx_channel) {
        esp_board_periph_unref_handle("i2s_audio_out");
        tx_channel = NULL;
    }
    esp_board_periph_restore_config("i2s_audio_in");
    esp_board_periph_restore_config("i2s_audio_out");
}

esp_err_t managed_audio_init(audio_bus_profile_t profile, esp_codec_dev_handle_t *dac,
                             esp_codec_dev_handle_t *adc)
{
    if (!dac || profile < AUDIO_PCM_STEREO || profile > AUDIO_USB_DUPLEX) {
        return ESP_ERR_INVALID_ARG;
    }
    if (tx_channel || rx_channel) {
        return ESP_ERR_INVALID_STATE;
    }
    esp_err_t ret;
    // Acquire STD TX first so both channels share the same port and clock.
    ESP_GOTO_ON_ERROR(configure_bus(profile), fail, TAG, "Configure audio");
    ESP_GOTO_ON_ERROR(esp_board_periph_ref_handle("i2s_audio_out", (void **)&tx_channel), fail, TAG, "TX");
    ESP_GOTO_ON_ERROR(esp_board_periph_ref_handle("i2s_audio_in", (void **)&rx_channel), fail, TAG, "RX");
    ESP_GOTO_ON_ERROR(acquire_codec("audio_dac", &dac_ready, dac), fail, TAG, "ES8311");
    if (adc) {
        ESP_GOTO_ON_ERROR(managed_audio_enable_capture(adc), fail, TAG, "ES7210");
    }
    return ESP_OK;
fail:
    managed_audio_release();
    *dac = NULL;
    if (adc) {
        *adc = NULL;
    }
    return ret;
}
