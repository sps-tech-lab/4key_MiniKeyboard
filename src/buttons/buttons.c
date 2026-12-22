/*
  ************************************************************************************
  * Buttons processing
  ************************************************************************************
*/
//Includes
#include <ch5xx.h>
#include "bsp.h"
#include "system.h"
#include "USBHIDKeyboard.h"
#include "buttons.h"
#include "led.h"
#include "neo.h"


//Buttons
static struct button_s btn1 = { .mask = BUTTON1_MASK };
static struct button_s btn2 = { .mask = BUTTON2_MASK };
static struct button_s btn3 = { .mask = BUTTON3_MASK };
static struct button_s btn4 = { .mask = BUTTON4_MASK };


/**
  **************************************************************************************************
  * @brief      Button state machine, call once per millisecond
  **************************************************************************************************
**/
enum btn_press_t BTN_Processing( struct button_s *btn ){
  //Debounce
  if( btn->debounce != 0 ){
    btn->debounce--;
    return BTN_NO_PRESS;
  }
  //Processing
  btn->press = (BUTTONS_PORT & btn->mask) == 0;
  if( btn->prev_state != btn->press ){
    btn->prev_state = btn->press;
    if( btn->press ){
      btn->hold  = true;
      btn->timer = BTN_LONG_PRESS_TIME;
    } else {
      if( btn->hold == true ){
        btn->hold = false;
        return BTN_SHORT_PRESS;
      }
    }
    btn->debounce = BTN_DEBOUNCE_TIMEOUT;
  }else{
    if( btn->hold == true && btn->timer != 0 ){
      btn->timer--;
      if( btn->timer == 0 ){
        btn->hold = false;
        return BTN_LONG_PRESS;
      }
    }
  }
  return BTN_NO_PRESS;
}

/**
  **************************************************************************************************
  * @brief      Send an Alt+Numpad code, e.g. "0228"
  **************************************************************************************************
**/
static void BTN_SendAltCode( uint8_t d1, uint8_t d2, uint8_t d3, uint8_t d4 ){
  Keyboard_press(KEY_LEFT_ALT);
  Keyboard_click(d1);
  Keyboard_click(d2);
  Keyboard_click(d3);
  Keyboard_click(d4);
  Keyboard_release(KEY_LEFT_ALT);
  SYS_DelayMs(100);
  Keyboard_releaseAll();
}

/**
  **************************************************************************************************
  * @brief      Jump to the WCH USB bootloader
  **************************************************************************************************
**/
static void BTN_EnterBootloader( void ){
  NEO_writeColor(0, 0, 0, 255);
  NEO_writeColor(1, 0, 0, 255);
  NEO_writeColor(2, 0, 0, 255);
  NEO_writeColor(3, 0, 0, 255);
  NEO_update();

  USB_CTRL = 0;
  EA = 0;
  TMOD = 0;
  __asm lcall #BOOT_LOAD_ADDR __endasm;
}

/**
  **************************************************************************************************
  * @brief      Key actions
  **************************************************************************************************
**/
void BTN_Main( void ){
  enum btn_press_t res_bt1 = BTN_Processing( &btn1 );
  enum btn_press_t res_bt2 = BTN_Processing( &btn2 );
  enum btn_press_t res_bt3 = BTN_Processing( &btn3 );
  enum btn_press_t res_bt4 = BTN_Processing( &btn4 );

  if( res_bt4 == BTN_SHORT_PRESS ){
    BTN_SendAltCode(KEYPAD_0, KEYPAD_2, KEYPAD_2, KEYPAD_8);   //'ä'
  }else if( res_bt4 == BTN_LONG_PRESS ){
    LED_NextPattern();
  }
  if( res_bt3 == BTN_SHORT_PRESS ){
    BTN_SendAltCode(KEYPAD_0, KEYPAD_2, KEYPAD_4, KEYPAD_6);   //'ö'
  }
  if( res_bt2 == BTN_SHORT_PRESS ){
    BTN_SendAltCode(KEYPAD_0, KEYPAD_2, KEYPAD_5, KEYPAD_2);   //'ü'
  }
  if( res_bt1 == BTN_SHORT_PRESS ){
    BTN_SendAltCode(KEYPAD_0, KEYPAD_2, KEYPAD_2, KEYPAD_3);   //'ß'
  }else if( res_bt1 == BTN_LONG_PRESS ){
    BTN_EnterBootloader();
  }
}
