idf_component_register(SRCS "src/factory_audio.c"
                       INCLUDE_DIRS "include"
                       REQUIRES esp_codec_dev esp_driver_gpio esp_driver_i2s
                       PRIV_REQUIRES managed_audio)
