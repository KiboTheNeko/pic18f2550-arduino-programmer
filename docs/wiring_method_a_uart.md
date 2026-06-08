# Wiring Method A: UART Bootloader

This document describes the wiring for connecting an Arduino Uno R3 (acting as a USB-to-Serial bridge) to a PIC18F2550 for UART Bootloader operation.

```text
┌─────────────────┐                    ┌──────────────────┐
│  Arduino Uno R3 │                    │   PIC18F2550     │
│                 │                    │   (DIP-28)       │
│            5V o─┼────────────────────┼─o 14 VDD         │
│           GND o─┼────────────────────┼─o 1,8,19,28 VSS  │
│                 │                    │                  │
│  Serial UART    │                    │  UART Interface  │
│     TX (1) o────┼────────────────────┼─o 27 RC7/RX/DT   │
│     RX (0) o────┼────────────────────┼─o 26 RC6/TX/CK   │
│                 │                    │                  │
│  ICSP (Unused)  │                    │  Oscillator      │
│                 │                    │     15 OSC1 o────┼──
│                 │                    │     16 OSC2 o────┼──┤
│                 │                    │                  │  │
│                 │                    │  MCLR            │  │
│                 │                    │      1 MCLR o────┼──┴──[10k]──5V
│                 │                    │                  │
└─────────────────┘                    └──────────────────┘
                                                │
                                                ├──[22pF]──GND
                                                │
                                                └──[22pF]──GND
```

## Important Notes:
- **TX connects to RX, RX connects to TX.** Notice that Arduino TX (Pin 1) connects to PIC RC7 (RX), and Arduino RX (Pin 0) connects to PIC RC6 (TX).
- A 20MHz crystal oscillator with 22pF capacitors must be connected to OSC1 and OSC2.
- A 10kΩ pull-up resistor on MCLR is required to keep the PIC running.
- Ensure common ground (GND) is shared between the Arduino and the PIC18F2550.
- Ensure the Arduino has its reset pin tied to GND or is running the bare `SoftwareSerial` pass-through sketch if needed, to prevent the ATMega328P from interfering with the serial lines. Alternatively, carefully remove the ATMega328P chip from the Arduino Uno to use it as a pure USB-to-TTL converter.