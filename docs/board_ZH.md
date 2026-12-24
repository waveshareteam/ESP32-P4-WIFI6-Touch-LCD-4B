# 开发板信息

[English](board.md) · [简体中文](board_ZH.md)

本文档区分独立的 ESP32-P4-WIFI6-Touch-LCD-4B 与相关的 ESP32-P4-86-Panel-ETH-2RO
装配体及其底板。官方产品页面表明二者的主 PCB 与外壳配置不同；文档未将该底板
描述为独立 4B 的即插即用选项。
引脚事实来自官方产品文档、`hardware/schematic/README.md` 中列出的原理图以及当前的
板级支持配置。某个引脚已被文档记录，本身并不能证明相应外设已经在实体硬件上
测试过。

## 主显示板

| 项目 | 值 |
| --- | --- |
| 产品 | ESP32-P4-WIFI6-Touch-LCD-4B |
| ESP-IDF 目标 | `esp32p4` |
| 默认示例基线 | ESP-IDF 示例使用 ESP32-P4 rev3.x，板包设置 PSRAM 为 200 MHz。Arduino 默认选择 `postv3` |
| 出厂工程 | `rev1_x` 和 `rev3_x` 分别构建 |
| Flash | 32 MB |
| PSRAM | 32 MB；维护的 Brookesia 默认配置中为 Hex 模式 |
| 显示屏 | 4 英寸、720 x 720、双通道 MIPI DSI、ST7703 或 JD9365DA |
| 触摸 | GT911 电容式触摸 |
| 播放编解码器 | ES8311 |
| 录音编解码器 | ES7210 |
| 无线协处理器 | 通过 SDIO 连接的 ESP32-C6-MINI-1U-H8 |
| 摄像头 | MIPI CSI 连接器；当前固件默认使用 OV5647 模式 |
| 存储 | 四线 SDMMC MicroSD 卡槽 |

### 显示与触摸

| 功能 | 信号 | GPIO / 设置 |
| --- | --- | --- |
| LCD | 分辨率 | 720 x 720 |
| LCD | 接口 | 双通道 MIPI DSI |
| LCD | DSI 通道速率 | 每通道 480 Mbit/s |
| LCD | 复位 | GPIO27 |
| LCD 背光 | PWM | GPIO26 |
| LCD 背光 | 使能 | 未连接（0R NC；请勿配置 GPIO33） |
| 触摸 / 共享控制总线 | SDA | GPIO7 |
| 触摸 / 共享控制总线 | SCL | GPIO8 |
| 触摸 | 复位 | ESP-IDF 使用 GPIO23，低电平有效。Arduino 不驱动复位 |
| 触摸 | 中断 | 两个框架均轮询读取 GT911 |

ESP-IDF 板包使用 I2C1。Arduino 在 I2C0 上依次探测 `0x5D` 和 `0x14`，保留 ST7703 初始化序列。
两个框架都通过 GPIO27 复位 LCD。

### 音频

| 信号 | GPIO |
| --- | ---: |
| 共享编解码器 I2C SDA / SCL | 7 / 8 |
| I2S 播放数据输出 | 9 |
| I2S LRCK / 字选择 | 10 |
| I2S 录音数据输入 | 11 |
| I2S 位时钟 | 12 |
| I2S 主时钟 | 13 |
| 功率放大器使能 | 53 |

维护的固件使用 ES8311 播放、ES7210 录音。其在开发板上观测到的 ES7210 串行化 TDM 顺序为
MIC1、MIC3（回声参考）、MIC2、MIC4。物理麦克风选择掩码与串行化 TDM 时隙掩码属于不同的
命名空间，不能互换。

### MicroSD

| 信号 | GPIO |
| --- | ---: |
| D0 | 39 |
| D1 | 40 |
| D2 | 41 |
| D3 | 42 |
| CLK | 43 |
| CMD | 44 |
| 电源控制 | 45 |

### ESP32-C6 无线协处理器

P4 主机将 GPIO6、GPIO14、GPIO16、GPIO18、GPIO19、GPIO20、GPIO22 和 GPIO54 用于
C6 的 SDIO/控制连接。信号级映射与时序由 Hosted 配置和匹配的 C6 固件决定；启用无线支持时，
不要将这些引脚复用为通用 GPIO。

官方示例压缩包不包含 C6 从机源代码、二进制文件或构建说明。请参阅
`docs/p4-c6-hosted-wifi_ZH.md`。

### 摄像头与共享总线

摄像头使用专用 MIPI CSI 接口，并共享 GPIO7/GPIO8 I2C 控制总线。在启用并非随该开发板提供的
摄像头前，请验证传感器电压、排线方向和所选传感器模式。

## 86 面板底板

以太网、继电器和 RS485 位于相关 86 面板产品装配体的底板上。它们不是独立 4B 开发板的功能，
本仓库也不声称两种主 PCB 或外壳配置可以互换。

| 功能 | 信号 | GPIO / 设置 |
| --- | --- | --- |
| 继电器 1 | 高电平有效输出 | GPIO32 |
| 继电器 2 | 高电平有效输出 | GPIO46 |
| RS485 | UART1 TX | GPIO47 |
| RS485 | UART1 RX | GPIO48 |
| RS485 | 示例串口格式 | 115200、8 数据位、无校验、1 停止位 |
| IP101 | PHY 地址 | 1 |
| IP101 | 复位 | GPIO51 |
| IP101 | MDC / MDIO | GPIO31 / GPIO52 |
| IP101 | RMII 时钟输入 | GPIO50 |
| IP101 | TX_EN / TXD0 / TXD1 | GPIO49 / GPIO34 / GPIO35 |
| IP101 | CRS_DV / RXD0 / RXD1 | GPIO28 / GPIO29 / GPIO30 |

当前官方产品文档将 RS485 接口描述为使用自动方向控制；因此应用仅使用 UART TX/RX，
不使用单独的方向 GPIO。在依赖接收操作前，请确认实际底板版本。

4B 板定义未包含 86 面板的继电器、以太网和 RS485。出厂工程在
[HardwareApps](../examples/factory/components/HardwareApps/) 中保留这些接口原有的控制逻辑。

### 历史 V1.3 RS485 差异

在已审阅的历史文件
`hardware/schematic/ESP32-P4-86-Panel-Bottom-Board-V1.3.pdf` 中，RS485 收发器的 `/RE` 与 `DE` 信号
被连接在一起，该网络通过 4.7 kOhm 上拉。该状态选择发送模式并禁用接收器。因此，该 V1.3
开发板可能无法进行接收操作。

这是针对特定版本原理图的结论。在将其应用于其他版本前，请确认实际底板和当前官方原理图。

不要在回环测试中将 RS485 A 与 B 短接。这会使差分总线失效。在方向控制和总线所有权明确前，
不要连接另一个主动驱动的 RS485 适配器。

## 选板与芯片版本

ESP-IDF 示例和出厂工程固定使用 [waveshare_boards 0.3.9](https://github.com/waveshareteam/waveshare_boards/tree/v0.3.9/boards/esp32_p4_wifi6_touch_lcd_4b)。
激活对应的 ESP-IDF 环境后，在各工程内运行 `idf.py bmgr -b esp32_p4_wifi6_touch_lcd_4b`。
屏幕探测、GT911、ES8311、ES7210、摄像头和 SPIFFS 由 Board Manager 管理。
[Arduino](../examples/arduino/README_ZH.md) 使用原生驱动和共享引脚映射。

[出厂工程](../examples/factory/README_ZH.md) 的芯片配置在板包默认值之后生效。
`rev1_x` 对应 1.00 至 1.99，PSRAM 为 200 MHz。`rev3_x` 对应 3.00 至 3.99，PSRAM 为 250 MHz。
两者共用板名和屏幕探测逻辑。请按芯片版本选择[出厂镜像](../firmware/README_ZH.md)，避免交叉烧录。

## 验证状态

### 由源材料支持

- 上述主板与底板引脚表。
- 显示控制器、分辨率、触摸控制器、编解码器、C6 模块、Flash 与 PSRAM 容量。
- 历史 V1.3 RS485 方向网络拓扑。

### 编译验证

成功的 ESP-IDF 或 Arduino 构建会检查所选框架版本的源代码/API 兼容性。应单独记录工作流结果及其
确切依赖解析；本文档不会仅因存在矩阵条目便声称构建已经通过。

### 仍需硬件验证

- 确认主板、底板和 ESP32-P4 芯片版本。
- 显示屏、触摸、背光、扬声器、所有已连接麦克风和音频时钟。
- 摄像头传感器及受支持的模式。
- MicroSD、USB、C6 Wi-Fi、IP101 以太网、继电器和 RS485 行为。
- 确切的 C6 从机固件和兼容的 P4 主机栈。

记录结果时，请包含硬件版本、框架版本、示例路径、依赖版本，以及测试是仅编译还是在实体开发板上进行。
