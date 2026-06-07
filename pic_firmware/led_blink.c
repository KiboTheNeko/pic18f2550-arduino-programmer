/*
 * PIC18F2550 LED Blink Example
 * Compiler: Microchip XC8 v2.40+
 * Clock: 20 MHz External Oscillator with PLL
 * LED: Connected to RB0 (Pin 27) via 220Ω resistor
 */

#include <xc.h>
#include <stdint.h>

// ⚙️ Configuration Bits (XC8 Pragma Format)
#pragma config WDT  = OFF      // Watchdog Timer Off
#pragma config PWRT = ON       // Power-up Timer On
#pragma config BOR  = OFF      // Brown-out Reset Off
#pragma config LVP  = ON       // Low-Voltage Programming ON (Required for Arduino ICSP)
#pragma config MCLRE = ON      // MCLR Pin Enabled
#pragma config FOSC = HSPLL_HS // HS Oscillator with PLL (4x = 80MHz CPU)
#pragma config CPUDIV = OSC1_PLL2 // CPU clock = 40MHz
#pragma config PBADEN = OFF    // PORTB A/D as Digital I/O
#pragma config CP0 = OFF       // Code Protection Off

#define _XTAL_FREQ 20000000    // 20 MHz oscillator
#define LED_PIN   PORTBbits.RB0
#define LED_TRIS  TRISBbits.TRISB0

void Delay_ms(uint16_t ms) {
  for (uint16_t i = 0; i < ms; i++) {
    __delay_ms(1);
  }
}

void main(void) {
  ADCON1 = 0x0F; // All pins digital
  CMCON  = 0x07; // Comparators off
  PORTB  = 0x00;
  LED_TRIS = 0;  // Set RB0 as output
  
  while (1) {
    LED_PIN = 1;
    Delay_ms(500);
    LED_PIN = 0;
    Delay_ms(500);
  }
}