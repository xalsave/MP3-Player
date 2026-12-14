# MP3-Player

Portable MP3 player with Bluetooth output, built around an ESP32-C3.

> 🚧 Work in progress

## Hardware

- ESP32-C3 — main controller
- 1.69" ST7789V3 TFT (240×280)
- DFPlayer Mini — microSD + MP3 decoding
- KCX_BT_EMITTER — Bluetooth audio transmitter
- Li-ion charger + 5 V boost (USB-C)

## Roadmap

- [ ] Breadboard prototype: DFPlayer controlled over UART
- [ ] Display UI
- [ ] Battery power + consumption measurements
- [ ] Schematic and PCB (KiCad)
- [ ] Enclosure
- [ ] v2: software decoding on the ESP32-C3 → I2S DAC
