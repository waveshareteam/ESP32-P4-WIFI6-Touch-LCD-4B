// SPDX-License-Identifier: Apache-2.0
#include "video_storage.h"
#include "dev_fs_fat.h"
#include "esp_board_manager.h"
#include "esp_check.h"
#include "esp_ldo_regulator.h"
#include "esp_vfs_fat.h"

esp_err_t video_storage_mount(void)
{
    dev_fs_fat_config_t *sd;
    ESP_RETURN_ON_ERROR(esp_board_manager_get_device_config("fs_sdcard", (void **)&sd),
                        "VideoPlayer", "Missing SDMMC settings");
    // Keep fixed 3.3 V, slot 0 IOMUX and no internal pull-ups. Initializing
    // fs_sdcard itself would also toggle the SD power GPIO.
    static esp_ldo_channel_handle_t supply;
    if (!supply) {
        const esp_ldo_channel_config_t ldo = {
            .chan_id = sd->sub_cfg.sdmmc.ldo_chan_id,
            .voltage_mv = 3300,
        };
        ESP_RETURN_ON_ERROR(esp_ldo_acquire_channel(&ldo, &supply), "VideoPlayer", "Power SDMMC");
    }
    sdmmc_host_t host = SDMMC_HOST_DEFAULT();
    host.slot = sd->sub_cfg.sdmmc.slot;
    host.max_freq_khz = sd->frequency;
    const sdmmc_slot_config_t slot = {
        .cd = SDMMC_SLOT_NO_CD,
        .wp = SDMMC_SLOT_NO_WP,
        .width = sd->sub_cfg.sdmmc.bus_width,
        .flags = 0,
    };
    const esp_vfs_fat_sdmmc_mount_config_t mount = {
        .format_if_mount_failed = sd->vfs_config.format_if_mount_failed,
        .max_files = sd->vfs_config.max_files,
        .allocation_unit_size = 64 * 1024,
    };
    static sdmmc_card_t *card;
    return esp_vfs_fat_sdmmc_mount(sd->mount_point, &host, &slot, &mount, &card);
}
