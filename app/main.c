/*
  ************************************************************************************
  * 4key Mini HID Keyboard
  ************************************************************************************
*/
//Includes
#include <stdint.h>
#include <ch5xx.h>
#include "bsp.h"
#include "system.h"
#include "USBhandler.h"
#include "USBHIDKeyboard.h"
#include "neo.h"
#include "led.h"
#include "buttons.h"

#ifndef USER_USB_RAM
#error "Bytes of XRAM reserved for USB buffers must be defined as USER_USB_RAM!"
#endif


void USB_ISR( void ) __interrupt(INT_NO_USB){
  USBInterrupt();
}


void main( void ){
  uint16_t last_tick;

  //Init peripherals
  SYS_Init();
  USBInit();
  bsp_buttons_init();
  bsp_led_init();

  LED_SetPattern(LDP_RAINBOW);   // Default pattern

  last_tick = SYS_Millis();
  for(;;){
    uint16_t now = SYS_Millis();
    if( now == last_tick ){
      continue;
    }
    last_tick = now;

    BTN_Main();  // Buttons
    LED_Main(); // Indication
  }
}
