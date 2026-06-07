# PIC18F2550 Arduino Programmer (PlatformIO Edition)

A low-cost, open-source toolchain to program a Microchip PIC18F2550 using an **Arduino Uno R3** as a USB-to-Serial bridge. Built for **VSCode + PlatformIO** workflow.

## 🚀 Quick Start

### Prerequisites
- VSCode with [PlatformIO IDE extension](https://platformio.org/platformio-ide)
- Microchip XC8 Compiler & MPLAB X (or CLI toolchain for PIC)
- Python 3.8+ with `pyserial` and `intelhex`
- Hardware: Arduino Uno R3, PIC18F2550, 20MHz crystal, 2×22pF caps, 10kΩ resistor, LED + 220Ω

### Method A: UART Bootloader (Recommended)
1. **Install Bootloader**: Flash Microchip's AN1310 bootloader via ICSP (requires one-time hardware programmer)
2. **Wire Bridge**: Arduino TX→PIC RX, Arduino RX→PIC TX, shared GND, 5V→VDD
3. **Build & Upload Arduino Bridge**: Open `arduino_bridge/` in VSCode → PlatformIO → `Upload`
4. **Compile PIC Firmware**: Build `pic_firmware/led_blink.c` → `led_blink.hex` (via XC8/MPLAB)
5. **Flash PIC**: 
   ```bash
   cd tools
   python upload_pic_uart.py ../pic_firmware/led_blink.hex /dev/ttyUSB0
   ```

### Method B: ICSP Bit-Bang (Blank Chips Only)
⚠️ Requires `LVP=ON` in PIC config bits.
1. Wire: MCLR→D10, PGC→D11, PGD→D12, VDD→5V, VSS→GND
2. Upload Arduino bridge via PlatformIO
3. Run uploader with `--mode icsp`

## 🛠️ VSCode + PlatformIO Workflow

1. **Open Project**: `File > Open Folder >` select `arduino_bridge/`
2. **Install Dependencies**: PlatformIO auto-installs `atmelavr` platform & Arduino framework
3. **Build**: `PlatformIO > Build` or `Ctrl+Shift+B` / `Cmd+Shift+B`
4. **Upload**: `PlatformIO > Upload` or `Ctrl+Shift+P > PlatformIO: Upload`
5. **Serial Monitor**: `PlatformIO > Serial Monitor` (115200 baud)

## 🔧 Troubleshooting
| Issue | Fix |
|-------|-----|
| `Target not responding` | Verify MCLR pull-up, check crystal, ensure LVP is enabled |
| `Upload stalls` | Match baud rate in `platformio.ini` & Python script |
| `Arduino resets during flash` | Power PIC externally, add 10µF cap between Arduino RESET & GND |
| `Garbage serial output` | Verify TX/RX cross-wiring, use level shifter for 3.3V PICs |

## 📚 Documentation
- Deep technical breakdown → [`PROJECT.md`](PROJECT.md)
- Wiring diagrams → [`docs/`](docs/)
- Bootloader setup → [`docs/bootloader_integration.md`](docs/bootloader_integration.md)

## ⚠️ Disclaimer
Educational & hobbyist use only. Production development requires official Microchip programmers (MPLAB Snap, PICkit 4) for reliability, debugging, and code protection.

## 📜 License
MIT License. See `LICENSE` for details.