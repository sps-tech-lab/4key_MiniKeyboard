/*
  ************************************************************************************
  * System layer: clock setup, 1 ms tick, delays, pseudo-random numbers
  ************************************************************************************
*/
//Includes
#include "system.h"

// Timer0 runs at Fsys/12 in 8-bit auto-reload mode
// 8 overflows make one millisecond
#define T0_CLOCK       (F_CPU / 12UL)
#define T0_COUNTS      (T0_CLOCK / 8000UL)
#define T0_OVF_PER_MS  8

#if T0_COUNTS > 256 || T0_COUNTS < 16
#error "Unsupported F_CPU for the Timer0 tick"
#endif

static volatile __data uint8_t  t0_sub = 0;
static volatile __data uint16_t sys_ms = 0;
static __data uint16_t rng_state = 0xACE1;

/**
  **************************************************************************************************
  * @brief      Timer0 overflow interrupt, 1 ms tick
  **************************************************************************************************
**/
void SYS_Timer0ISR( void ) __interrupt(INT_NO_TMR0){
  if( ++t0_sub >= T0_OVF_PER_MS ){
    t0_sub = 0;
    sys_ms++;
  }
}

/**
  **************************************************************************************************
  * @brief      Switch to the internal oscillator at F_CPU and start the tick
  **************************************************************************************************
**/
void SYS_Init( void ){
  //System clock (CLOCK_CFG is write-protected, needs the safe mode sequence)
  SAFE_MOD = 0x55;
  SAFE_MOD = 0xAA;
#if   F_CPU == 32000000UL
  CLOCK_CFG = (CLOCK_CFG & ~MASK_SYS_CK_SEL) | 0x07;
#elif F_CPU == 24000000UL
  CLOCK_CFG = (CLOCK_CFG & ~MASK_SYS_CK_SEL) | 0x06;
#elif F_CPU == 16000000UL
  CLOCK_CFG = (CLOCK_CFG & ~MASK_SYS_CK_SEL) | 0x05;
#elif F_CPU == 12000000UL
  CLOCK_CFG = (CLOCK_CFG & ~MASK_SYS_CK_SEL) | 0x04;
#else
  #error "F_CPU must be 32, 24, 16 or 12 MHz"
#endif
  SAFE_MOD = 0x00;

  //Timer0: mode 2 (8-bit auto-reload), clock Fsys/12
  TMOD   = (TMOD & ~0x0F) | bT0_M1;
  T2MOD &= ~bT0_CLK;
  TH0    = (uint8_t)(256 - T0_COUNTS);
  TL0    = TH0;
  TF0    = 0;
  ET0    = 1;
  TR0    = 1;
  EA     = 1;

  //Let the internal RC settle
  SYS_DelayMs(5);
}

/**
  **************************************************************************************************
  * @brief      Atomic read of the millisecond counter
  **************************************************************************************************
**/
uint16_t SYS_Millis( void ){
  uint16_t ms;
  ET0 = 0;
  ms  = sys_ms;
  ET0 = 1;
  return ms;
}

/**
  **************************************************************************************************
  * @brief      Blocking delay, at least 'ms' full milliseconds
  **************************************************************************************************
**/
void SYS_DelayMs( uint16_t ms ){
  uint16_t start = SYS_Millis();
  while( (uint16_t)(SYS_Millis() - start) <= ms ){
    //wait
  }
}

/**
  **************************************************************************************************
  * @brief      16-bit xorshift
  **************************************************************************************************
**/
uint16_t SYS_Random( uint16_t max ){
  rng_state ^= rng_state << 7;
  rng_state ^= rng_state >> 9;
  rng_state ^= rng_state << 8;
  return rng_state % max;
}
