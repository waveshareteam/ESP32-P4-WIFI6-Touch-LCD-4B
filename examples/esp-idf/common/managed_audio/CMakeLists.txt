idf_component_register(SRCS "managed_audio.c"
                       INCLUDE_DIRS "include"
                       REQUIRES esp_codec_dev
                       PRIV_REQUIRES esp_board_manager gen_bmgr_codes esp_driver_i2s)
