# 4-key CH552G macro keyboard (AliExpress)

Board Support Package for the off-the-shelf 4-key keyboard.

## Board

| Parameter  | Value                                     |
| ---------- | ----------------------------------------- |
| MCU        | `CH552G` (WCH, MCS-51 core)               |
| Clock      | `24 MHz` internal, 5 V                    |
| Flash      | 16 KB, top 2 KB is the bootloader         |
| RAM        | 256 B IRAM + 1 KB XRAM                    |
| Keys       | 4                                         |
| Backlight  | 4 x WS2812                                |

## Pin map

| Function  | Pin  | Notes                             |
| --------- | ---- | --------------------------------- |
| BUTTON 1  | P1.5 | active low, internal pull-up      |
| BUTTON 2  | P1.6 | active low, internal pull-up      |
| BUTTON 3  | P1.7 | active low, internal pull-up      |
| BUTTON 4  | P1.1 | active low, internal pull-up      |
| NEO LEDS  | P3.4 | fixed by the WS2812 bit-bang code |
| DEBUG LED | P3.0 | CH552 dev board only              |

## BSP API

```c
void bsp_buttons_init( void );
void bsp_led_init( void );
```

## Hardware docs

- [CH552 datasheet](hw/docs/CH552DS1_en.pdf)
- [Bootloader pads](hw/docs/bootloader_pads.jpg)
