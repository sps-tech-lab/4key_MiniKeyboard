/*
 * WS2812 bit-bang output for CH55x, P3.4 only.
 * Extracted from the ch55xduino WS2812 library without Arduino.h dependencyes
 */
#pragma once
#include <stdint.h>

void neopixel_show_long_P3_4(uint32_t dataAndLen);

// ADDR must point to __xdata, LEN is the number of bytes (max 255)
#define neopixel_show_P3_4(ADDR, LEN)                                          \
  neopixel_show_long_P3_4((((uint16_t)(ADDR)) & 0xFFFF) |                      \
                          (((uint32_t)(LEN) & 0xFF) << 16))
