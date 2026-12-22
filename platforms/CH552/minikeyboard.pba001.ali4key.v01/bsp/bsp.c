/*
  ************************************************************************************
  * 4-key CH552G macro keyboard (AliExpress)
  ************************************************************************************
*/
//Includes
#include "bsp.h"

/**
  **************************************************************************************************
  * @brief      Configure button pins as inputs with pull-ups
  **************************************************************************************************
**/
void bsp_buttons_init( void ){
  P1_MOD_OC |= BUTTONS_MASK;
  P1_DIR_PU |= BUTTONS_MASK;
  BUTTONS_PORT |= BUTTONS_MASK;  //release the open-drain driver
}

/**
  **************************************************************************************************
  * @brief      Configure LED pins as push-pull outputs
  **************************************************************************************************
**/
void bsp_led_init( void ){
  P3 &= ~NEO_MASK;               //idle low
  P3_MOD_OC &= ~NEO_MASK;
  P3_DIR_PU |=  NEO_MASK;
#if DEBUG_LED
  P3_MOD_OC &= ~DBG_LED_MASK;
  P3_DIR_PU |=  DBG_LED_MASK;
#endif
}
