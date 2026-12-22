# 4key_MiniKeyboard

![GitHub tag (latest by date)](https://img.shields.io/github/v/tag/GBenG/4key_MiniKeyboard?label=version)

## Description

Custom firmware for a 4-key macro keyboard from Aliexpress, utilizing the CH552 microcontroller to transform it into an AltCodes keyboard. 

![Ali_Keyboard](./docs/img/rd_1.jpg)

For now I havn't written any external key sequence configurator, so you just need to hardcode your own sequences and build own *.hex

### Backlight

Added three backlight light patterns

* **Rainbbow style** - slow rainbow colors shif
* **Cyberpunk style** - magenta vs cyan colors slow change
* **Portal style** - orange vs cyan colors puls change

![config](./docs/img/rd_patterns.png)

To change the pattern, press and hold `BUTTON 1` until the pattern changes.

### Bootloader

To enter bootloader mode, press and hold `BUTTON 4` until the backlight changes to blue.

---

## Build

The firmware is plain C, built with [SDCC](https://sdcc.sourceforge.net/) and CMake.

### Requirements

- SDCC 4.2+
- CMake 3.20+
- Python 3
- Ninja (or any other CMake generator)
- ch55xtool (`pip install ch55xtool`) or wchisp for flashing

If SDCC is not on `PATH` on Windows, add `-DSDCC_ROOT="C:/Program Files/SDCC"`.

### Build

```sh
python3 scripts/generate_presets.py --generator Ninja   # once: creates CMakePresets.json
cmake --preset MiniKeyboard_CH552
cmake --build --preset MiniKeyboard_CH552
```

Outputs in `build/minikeyboard_ch552/`

Build prints flash and XRAM usage

### Flash

1. Put the keyboard into bootloader mode: long press on the bootloader key (see [Bootloader](#bootloader)),
   or as shown in the picture:
   - ![config](./platforms/CH552/minikeyboard.pba001.ali4key.v01/hw/docs/bootloader_pads.jpg)
2. Run:

```sh
cmake --build --preset flash
```

`FLASH_TOOL` selects the uploader: `ch55xtool` (default, flashes the `.bin`) or `wchisp` (flashes the `.hex`):

```sh
cmake --preset MiniKeyboard_CH552 -DFLASH_TOOL=wchisp
```

On Windows the bootloader device needs the WinUSB driver for these tools (install it once with [Zadig](https://zadig.akeo.ie/)).

### Build options

- `F_CPU` - clock, 32/24/16/12 MHz, default 24 (24 MHz and up need 5 V)
- `USER_USB_RAM` - XRAM for USB buffers, default 148
- `FLASH_TOOL` - `ch55xtool` (default) or `wchisp`
- `SDCC_ROOT` - SDCC folder, if not on `PATH`

---

## Pinout

- BUTTON 1: P1.5
- BUTTON 2: P1.6
- BUTTON 3: P1.7
- BUTTON 4: P1.1
- NEO LEDS: P3.4

## Datasheet

- [CH552DS1_en.pdf](./platforms/CH552/minikeyboard.pba001.ali4key.v01/hw/docs/CH552DS1_en.pdf)

## Resources

- [ch552g_mini_keyboard](https://github.com/eccherda/ch552g_mini_keyboard/tree/master)
- [Ch55xduino: Small Devices Arduino for ch55x devices](https://github.com/DeqingSun/ch55xduino)
- [How to Program a Really Cheap Microcontroller](https://hackaday.com/2019/02/17/how-to-program-a-really-cheap-microcontroller/#more-345535)
- [RGB Macropad Custom Firmware](https://hackaday.io/project/189914-rgb-macropad-custom-firmware)
- [CH552G Macropad Plus](https://oshwlab.com/wagiminator/ch552g-macropad-plus)
- [ch554_sdcc on GitHub](https://github.com/Blinkinlabs/ch554_sdcc)
- [CH552G Product Page](https://www.esclabs.in/product/ch552g-8-bit-usb-device-microcontroller/)
- [LCSC Product Page](https://www.lcsc.com/product-detail/Microcontroller-Units-MCUs-MPUs-SOCs_WCH-Jiangsu-Qin-Heng-CH552G_C111292.html?utm_source=digipart&utm_medium=cpc&utm_campaign=CH552G)
- [CH552G Datasheet](http://www.wch-ic.com/downloads/file/309.html)