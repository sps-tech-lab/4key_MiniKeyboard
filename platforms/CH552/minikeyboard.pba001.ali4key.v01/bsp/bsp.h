/*
  ************************************************************************************
  * 4-key CH552G macro keyboard (AliExpress)
  ************************************************************************************
*/
#pragma once
#include <ch5xx.h>

//Buttons | port 1 | active low with internal pull-ups
#define BUTTON1_MASK   (1 << 5)   // P1.5
#define BUTTON2_MASK   (1 << 6)   // P1.6
#define BUTTON3_MASK   (1 << 7)   // P1.7
#define BUTTON4_MASK   (1 << 1)   // P1.1
#define BUTTONS_MASK   (BUTTON1_MASK | BUTTON2_MASK | BUTTON3_MASK | BUTTON4_MASK)
#define BUTTONS_PORT   P1

//WS2812 data line | P3.4
#define NEO_MASK       (1 << 4)

//Debug LED of the CH552 dev board | P3.0 (Aliexpress board has no such pin)
#define DBG_LED_MASK   (1 << 0)
#define DBG_LED        P3_0
#define DEBUG_LED      1   //[1]ON/[0]OFF

//API
void bsp_buttons_init( void );   // button pins
void bsp_led_init( void );       // WS2812 data pin and debug LED
