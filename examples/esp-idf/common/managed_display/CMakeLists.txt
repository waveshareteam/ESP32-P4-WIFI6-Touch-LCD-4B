idf_component_register(SRCS "managed_display.c"
                       INCLUDE_DIRS "include"
                       REQUIRES esp_lvgl_adapter esp_lcd_touch
                       PRIV_REQUIRES gen_bmgr_codes esp_board_manager esp_driver_ledc esp_lcd)
