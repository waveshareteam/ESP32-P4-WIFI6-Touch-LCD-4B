[简体中文](README_ZH.md) · [Arduino examples](../../README.md)

# LCD-4B Arduino display helper

Install [lcd4b_pins](../lcd4b_pins/) alongside this library. The mapping follows
[waveshare_boards 0.3.9](https://github.com/waveshareteam/waveshare_boards/tree/v0.3.9/boards/esp32_p4_wifi6_touch_lcd_4b).
The sketches use native Arduino drivers and require no `idf.py bmgr` step.

Arduino retains the ST7703 initialization sequence, GPIO27 reset, active-low
backlight on GPIO26 and I2C0. Audio uses I2S0 and 100 kHz Wire. The SD sketch
mounts the card in one-bit mode.

The GT911 helper deliberately does not drive the touch INT or RST pins. It
probes I2C address `0x5D` and then `0x14`, uses the responding address, and
polls touch state. A successful compile does not validate touch behavior on
hardware.

The sibling `GFX_Library_for_Arduino` and `lvgl` directories are complete
bundled third-party libraries. They are consumed through the Arduino
`--libraries` option and are not separate product sketches.
