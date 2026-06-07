#include <Arduino.h>
#include <SoftwareSerial.h>

// Pin Definitions
const uint8_t PIC_RX_PIN = 2;  // Arduino TX → PIC RX
const uint8_t PIC_TX_PIN = 3;  // PIC TX → Arduino RX
const uint8_t MCLR_PIN   = 10; // ICSP MCLR control (Method B)
const uint8_t PGC_PIN    = 11; // ICSP Clock (Method B)
const uint8_t PGD_PIN    = 12; // ICSP Data (Method B)
const uint8_t STATUS_LED = 13; // Onboard LED for activity

// Communication
SoftwareSerial picSerial(PIC_RX_PIN, PIC_TX_PIN);

#ifndef BAUD_RATE
#define BAUD_RATE 115200
#endif

void blinkLED(uint8_t count, uint16_t delayMs) {
  for (uint8_t i = 0; i < count; i++) {
    digitalWrite(STATUS_LED, HIGH);
    delay(delayMs);
    digitalWrite(STATUS_LED, LOW);
    delay(delayMs);
  }
}

void setup() {
  // Initialize USB Serial (to PC)
  Serial.begin(BAUD_RATE);
  while (!Serial) { delay(10); } // Wait for serial monitor to connect
  
  // Initialize SoftwareSerial (to PIC)
  picSerial.begin(BAUD_RATE);
  picSerial.listen();
  
  // Configure ICSP pins (Method B)
  pinMode(MCLR_PIN, OUTPUT);
  pinMode(PGC_PIN, OUTPUT);
  pinMode(PGD_PIN, INPUT);
  digitalWrite(MCLR_PIN, HIGH); // Default: Run mode
  
  // Status LED
  pinMode(STATUS_LED, OUTPUT);
  digitalWrite(STATUS_LED, LOW);
  
  // Boot indicator
  blinkLED(3, 150);
  Serial.println("[BRIDGE] Ready. Send HEX data via serial.");
}

void loop() {
  // Forward PC → PIC
  if (Serial.available()) {
    uint8_t byte = Serial.read();
    picSerial.write(byte);
    digitalWrite(STATUS_LED, HIGH);
  }
  
  // Forward PIC → PC
  if (picSerial.available()) {
    uint8_t byte = picSerial.read();
    Serial.write(byte);
    digitalWrite(STATUS_LED, LOW);
  }
}