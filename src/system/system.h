/*
  ************************************************************************************
  * System layer: clock setup, 1 ms tick, delays, pseudo-random numbers
  ************************************************************************************
*/
#pragma once
#include <stdint.h>
#include <ch5xx.h>

#ifndef F_CPU
#define F_CPU 24000000UL
#endif

//API
void     SYS_Init( void );                // set Fsys, start 1 ms tick, enable interrupts
uint16_t SYS_Millis( void );              // milliseconds since start (wraps at 65536)
void     SYS_DelayMs( uint16_t ms );      // blocking delay
uint16_t SYS_Random( uint16_t max );      // pseudo-random value 0..max-1 (max > 0)

// SDCC requires every ISR prototype to be visible in the file that contains main()
void SYS_Timer0ISR( void ) __interrupt(INT_NO_TMR0);
