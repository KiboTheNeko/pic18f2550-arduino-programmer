# AN1310 Bootloader Compilation & Flashing Guide for PIC18F2550

This document details how to compile Microchip's **AN1310 High-Speed Serial Bootloader** for the PIC18F2550 and flash it using an ICSP programmer. 

⚠️ **CRITICAL NOTE**: This is a **one-time procedure** that requires a dedicated ICSP programmer (MPLAB Snap, PICkit 3/4, or compatible). Once the bootloader is installed, you will **never need the ICSP programmer again** for firmware updates. The Arduino Uno R3 bridge will handle all future uploads.

---

## 📦 Prerequisites

| Item | Requirement |
|------|-------------|
| IDE | MPLAB X IDE v6.00+ |
| Compiler | Microchip XC8 v2.40+ (Free mode is sufficient) |
| Hardware Programmer | MPLAB Snap, PICkit 3/4, or ICD 3/4 |
| Target Board | PIC18F2550 with 20MHz crystal, 2×22pF caps, 10kΩ MCLR pull-up |
| Host PC | Windows/Linux/macOS with MPLAB X installed |

---

## 📥 Step 1: Obtain AN1310 Source Code

1. Visit Microchip's Application Notes archive or search for **"AN1310 High-Speed Serial Bootloader for PIC16 and PIC18 Devices"**
2. Download the source package (typically `AN1310_Source.zip`)
3. Extract to a permanent location, e.g.:
   ```
   ~/microchip_projects/AN1310_Bootloader/
   ```

> 💡 If the official download link is archived, you can find community-maintained forks on GitHub by searching `AN1310 PIC18 bootloader`. Ensure the code is compatible with XC8 v2.x.

---

## 🛠️ Step 2: Create MPLAB X Project

1. Open **MPLAB X IDE**
2. `File > New Project`
3. Categories: `Microchip Embedded` → Project Type: `Standalone Project` → `Next`
4. **Family**: `Mid-Range 8-bit MCUs (PIC10/12/16/18)` → **Device**: `PIC18F2550` → `Next`
5. **Tool**: Select your ICSP programmer (e.g., `MPLAB Snap`) → `Next`
6. **Compiler**: `XC8 (v2.xx)` → `Next` → `Finish`

---

## ⚙️ Step 3: Import & Configure AN1310 Source

1. In the **Projects** window, right-click `Source Files` → `Add Existing Item...`
2. Navigate to the extracted AN1310 folder and add:
   - `main.c` (or `bootloader.c`)
   - `uart.c` / `serial.c`
   - `memory.c` / `flash.c`
   - `config_bits.c` (or `system.c`)
3. Add header files to `Header Files` accordingly
4. Open `main.c` or `config.h` and locate the **BAUD RATE** definition:
   ```c
   #define BAUDRATE 115200  // Must match Arduino bridge & Python uploader
   #define SYSTEM_CLOCK 20000000UL // 20 MHz external crystal
   ```

---

## 🔧 Step 4: Configuration Bits & Memory Layout

Open the configuration file (usually `config_bits.c` or `main.c`) and ensure these pragmas are set exactly as shown:

```c
// CONFIG1L
#pragma config WDT = OFF        // Watchdog Timer Disabled
#pragma config PWRT = ON        // Power-up Timer Enabled
#pragma config BOR = OFF        // Brown-out Reset Disabled
#pragma config BORV = 3         // Brown-out Voltage (3V)
#pragma config CPUDIV = OSC1_PLL2 // No CPU clock divider

// CONFIG1H
#pragma config FOSC = HS        // HS Oscillator (20 MHz)
#pragma config FCMEN = OFF      // Fail-Safe Clock Monitor Disabled
#pragma config IESO = OFF       // Oscillator Switchover Disabled

// CONFIG2L
#pragma config VREGEN = OFF     // USB Voltage Regulator Disabled
#pragma config CP0 = OFF        // Code Protection Block 0 Disabled
#pragma config CP1 = OFF        // Code Protection Block 1 Disabled

// CONFIG2H
#pragma config WRT0 = OFF       // Write Protection Block 0 Disabled
#pragma config WRT1 = OFF       // Write Protection Block 1 Disabled
#pragma config WRTB = OFF       // Boot Block Write Protection (Managed by Bootloader)
#pragma config WRTC = OFF       // Config Register Write Protection Disabled
#pragma config WRTD = OFF       // Data EEPROM Write Protection Disabled

// CONFIG3L
#pragma config CPB = OFF        // Boot Block Code Protection Disabled
#pragma config LVP = OFF        // Low-Voltage Programming Disabled (Secure mode)

// CONFIG3H
#pragma config PBADEN = OFF     // PORTB A/D as Digital I/O
#pragma config MCLRE = ON       // MCLR Pin Enabled
```

### 🔗 Linker/Application Start Address
AN1310 reserves the first **0x1000 (4KB)** of flash for itself. You must tell the compiler where user applications begin:

1. Open `project.properties` or `Makefile` (if present)
2. Add/modify the application reset vector offset:
   ```c
   #define APP_RESET_ADDRESS 0x1000
   #define APP_INTERRUPT_HIGH 0x1008
   #define APP_INTERRUPT_LOW  0x1018
   ```
3. In MPLAB X: `Window > PIC Memory Views > Configuration Bits` → Verify `WRTB` and `CPB` are **OFF** during development.

---

## 🏗️ Step 5: Compile the Bootloader

1. `Window > Dashboard` → Ensure `PIC18F2550` and `XC8` are selected
2. `Clean and Build Main Project` (`Shift+F11`)
3. Check **Output** window for:
   ```
   BUILD SUCCESSFUL (total time: Xs)
   Loading code from .../dist/default/production/AN1310_Bootloader.production.hex
   ```
4. The compiled HEX file will be located at:
   ```
   dist/default/production/AN1310_Bootloader.production.hex
   ```

---

## 🔌 Step 6: Flash via ICSP (One-Time Only)

1. Connect your ICSP programmer to the PIC18F2550 board:
   | Programmer Pin | PIC18F2550 Pin | Function |
   |----------------|----------------|----------|
   | MCLR/VPP       | Pin 1          | Reset/Prog |
   | VDD            | Pin 14         | Power    |
   | VSS            | Pins 1,8,19,28 | Ground   |
   | PGC            | Pin 26 (RB6)   | Clock    |
   | PGD            | Pin 25 (RB7)   | Data     |

2. In MPLAB X IDE:
   - Select your programmer from the toolbar
   - `Window > Target Memory Views > Program Memory` → Verify device is detected
   - Click `Production > Program Device` (or `Make and Program Device`)
3. Wait for:
   ```
   Programming/Verify complete
   ```
4. **Power cycle** the PIC. The bootloader is now permanently installed.

---

## ✅ Step 7: Verify Bootloader Operation

1. Wire the Arduino Uno R3 bridge as documented in `README.md`
2. Open a serial terminal (PuTTY, `screen`, or VSCode Serial Monitor) at `115200 baud`
3. Press the PIC's reset button (or cycle power)
4. You should receive a bootloader handshake response (typically `0x06` or `BOOT READY`)
5. Run the Python uploader:
   ```bash
   python tools/upload_pic_uart.py pic_firmware/led_blink.hex /dev/ttyUSB0
   ```
6. If upload succeeds and LED blinks → **Bootloader is fully operational**

---

## 🚨 Troubleshooting & Recovery

| Symptom | Cause | Solution |
|---------|-------|----------|
| `PIC not detected by ICSP` | Poor wiring, MCLR pulled down, or VDD unstable | Verify 5V supply, check MCLR 10kΩ pull-up, ensure crystal oscillating |
| `Build fails with "address conflict"` | App reset vector overlaps bootloader | Change `APP_RESET_ADDRESS` to `0x1000` in linker/config |
| `UART handshake fails` | Baud mismatch or wrong crystal | Verify `BAUDRATE=115200`, check crystal frequency & load caps |
| `Bootloader overwritten by app` | App linker script not offset | Ensure PIC firmware project starts at `0x1000`, not `0x0000` |
| `Bricked PIC (no response)` | Corrupted bootloader or config bits | Re-flash AN1310 HEX via ICSP. This is the only recovery path. |

---

## 📝 Important Notes for Future Development

- **All future firmware** must be compiled with a linker script that starts user code at `0x1000`
- **Never disable `LVP`** if you plan to use the Arduino ICSP bit-bang method later
- **Code Protection**: Enable `CP0=ON` and `WRTB=ON` in production to prevent accidental bootloader overwrite
- **Backup**: Save `AN1310_Bootloader.production.hex` in a version-controlled location. You will need it for recovery or new boards.

---

## 🔄 Next Steps

Once verified, you can:
1. Archive the ICSP programmer
2. Use only the Arduino Uno R3 + Python uploader for all firmware iterations
3. Integrate the upload script into PlatformIO `extra_scripts` for one-click builds

For wiring diagrams and Python uploader usage, see:
- `README.md` → Quick Start
- `docs/wiring_method_a_uart.md` → Bridge Connections
- `tools/upload_pic_uart.py` → Host Uploader
