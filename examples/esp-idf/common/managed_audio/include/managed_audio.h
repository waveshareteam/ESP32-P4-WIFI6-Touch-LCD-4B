// SPDX-License-Identifier: Apache-2.0
#pragma once

#include "esp_codec_dev.h"
#include "esp_err.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
    AUDIO_PCM_STEREO,   // 16 kHz, 384 x MCLK
    AUDIO_VOICE_TDM,    // 24 kHz, STD TX + four-slot TDM RX
    AUDIO_USB_DUPLEX,   // 22.05 kHz mono bus before UAC negotiates the codec format
} audio_bus_profile_t;

// Borrow devices for one application. Passing NULL for adc leaves the ADC closed.
esp_err_t managed_audio_init(audio_bus_profile_t profile, esp_codec_dev_handle_t *dac,
                             esp_codec_dev_handle_t *adc);
// Echo mode opens and unmutes the DAC before acquiring the microphone.
esp_err_t managed_audio_enable_capture(esp_codec_dev_handle_t *adc);
void managed_audio_release(void);

#ifdef __cplusplus
}
#endif
