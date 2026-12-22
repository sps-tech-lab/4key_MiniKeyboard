/*
  ************************************************************************************
  * Led custom indication patterns
  ************************************************************************************
*/
#pragma once
//Includes
#include <stdint.h>
#include <stdbool.h>

//Config
#define LED_PATTERN_SPEED 40  //Animation speed
#define LED_FD_STEPS      100
#define LED_TR_STEPS      30

enum ld_patterns{ 
  LDP_RAINBOW   = 0,
  LDP_CYBERPUNK = 1,
  LDP_PORTAL    = 2,
  LDP_NOLIGHT   = 3,
};


//API
void LED_Main( void );
void LED_SetPattern( uint8_t index );
void LED_NextPattern( void );
void LED_DebugBlink( bool state );