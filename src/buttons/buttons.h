/*
  ************************************************************************************
  * Buttons processing
  ************************************************************************************
*/
#pragma once
//Includes
#include <stdint.h>
#include <stdbool.h>

//Config (BTN_* processing runs once per millisecond)
#define BTN_DEBOUNCE_TIMEOUT 10   //ms
#define BTN_LONG_PRESS_TIME  1000  //ms

//Button struct
struct button_s{
  bool     press;
  bool     hold;
  bool     prev_state;
  uint8_t  mask;      //bit in BUTTONS_PORT
  uint8_t  debounce;
  uint16_t timer;
};

enum btn_press_t{
  BTN_NO_PRESS     = 0,
  BTN_SHORT_PRESS  = 1,
  BTN_LONG_PRESS   = 2,
};

//API
void BTN_Main( void );
enum btn_press_t BTN_Processing( struct button_s *btn );
