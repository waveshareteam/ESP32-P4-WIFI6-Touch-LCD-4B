# Audio Playback

[English](README.md) | [简体中文](README_ZH.md)

## 功能

通过 ES8311 编解码器和板载扬声器播放简短音调序列。

## 硬件需求

- ESP32-P4-WIFI6-Touch-LCD-4B 开发板

## 怎么运行

1. 安装 Arduino-ESP32 3.3.12，选择 ESP32P4 Dev Module 并加载[随附库](../../libraries/)。
2. 启用 PSRAM，选择 32 MB Flash 和 Chip Variant v3.00 or newer。
3. 上传 `09_Audio_Playback.ino`。

## 预期现象

板载扬声器播放音调序列。

## 常见问题

试听时请保持扬声器通道畅通。
