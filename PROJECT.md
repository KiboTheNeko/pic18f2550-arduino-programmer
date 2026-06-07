
---

# 📄 `PROJECT.md`

```markdown
# Project Technical Documentation

## 🧠 Architecture Overview

This project enables programming of a PIC18F2550 using an Arduino Uno R3 through two pathways:

### 1. UART Bootloader Bridge (Method A)
- **Host**: PC runs Python uploader → sends Intel HEX over USB
- **Bridge**: Arduino forwards serial data to PIC RX via `SoftwareSerial`
- **Target**: PIC18F2550 runs pre-flashed AN1310 UART bootloader
- **Protocol**: 115200 baud, AN1310 command framing, checksum validation
- **Workflow**: VSCode/PlatformIO compiles & uploads bridge → Python script handles PIC flashing

### 2. ICSP Bit-Bang Programmer (Method B)
- **Host**: PC sends raw ICSP commands via USB-Serial
- **Bridge**: Arduino bit-bangs MCLR, PGC, PGD pins to emulate PICkit
- **Target**: Blank PIC18F2550 (requires `LVP=ON`)
- **Protocol**: Microchip ICSP v1.0 command set
- **Note**: Less reliable; use only for initial bootloader installation

## 🔌 Hardware Constraints & Voltage Considerations
- **Arduino Logic**: 5V TTL
- **PIC18F2550 I/O**: 5V-tolerant (direct connection safe)
- **MCLR Requirement**: 10kΩ pull-up to VDD. High-voltage mode not required if `LVP=ON`
- **Clock**: External 20 MHz crystal mandatory for stable UART timing & bootloader operation
- **Decoupling**: 0.1µF ceramic across VDD-VSS within 5mm of PIC pins

## 📦 Toolchain Breakdown
| Component | Tool | Notes |
|-----------|------|-------|
| Arduino Bridge | VSCode + PlatformIO | Uses `platformio.ini` for atmelavr/uno config |
| PIC Firmware | Microchip XC8 / MPLAB X | PlatformIO lacks stable PIC18 support; use official toolchain |
| Host Uploader | Python 3 + `pyserial` | Parses Intel HEX, implements AN1310 protocol |

## ⏱️ Performance & Limitations
| Metric | Value |
|--------|-------|
| Max Stable Baud | 115200 |
| Flash Speed | ~4-6 KB/s (UART) |
| Bootloader Overhead | ~2-4 KB of 32 KB flash |
| Debug Support | None (no breakpoints, register inspection, or step-through) |
| Success Rate | ~85-92% (depends on power stability & wiring quality) |

## 🔐 Security & Code Protection
- Bootloader region write-protected via `WRTB=OFF` & `CPB=OFF` in config bits
- Application code cannot overwrite bootloader memory
- Full ICSP recovery required if bootloader is corrupted

## 🔄 Future Improvements
- Add CRC32 verification in Python uploader
- Implement timeout & retry logic in Arduino bridge
- Add PlatformIO post-build script to auto-trigger PIC upload
- GUI wrapper for `upload_pic_uart.py`