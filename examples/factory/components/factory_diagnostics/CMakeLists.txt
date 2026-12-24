idf_component_register(
    SRCS "factory_diagnostics.cpp"
    INCLUDE_DIRS "include"
    REQUIRES brookesia_core MusicPlayer managed_display esp_hosted esp_driver_uart esp_driver_i2c esp_board_manager esp_psram spi_flash c6_updater esp_wifi esp_netif
)
