[English](README.md) · [Arduino 示例](../../README_ZH.md)

# LCD-4B Arduino 显示辅助库

将 [lcd4b_pins](../lcd4b_pins/) 和本库一起放入 Arduino 库目录。引脚映射对应
[waveshare_boards 0.3.9](https://github.com/waveshareteam/waveshare_boards/tree/v0.3.9/boards/esp32_p4_wifi6_touch_lcd_4b)。
草图直接使用 Arduino 驱动，无需运行 `idf.py bmgr`。

Arduino 保留 ST7703 的初始化序列、GPIO27 复位、GPIO26 低有效背光和 I2C0。
音频草图使用 I2S0 和 100 kHz Wire，SD 草图以单线模式挂载。

GT911 辅助库刻意不驱动触摸 INT 或 RST。它先探测 I2C 地址 `0x5D`，再探测 `0x14`，
使用响应的地址并以轮询方式读取触摸状态。编译成功不代表已在硬件上验证触摸行为。

同级的 `GFX_Library_for_Arduino` 与 `lvgl` 目录是完整随附的第三方库，通过 Arduino
`--libraries` 选项使用，并非独立的产品草图。
