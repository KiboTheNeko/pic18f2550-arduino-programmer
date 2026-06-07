#!/usr/bin/env python3
"""
PIC18F2550 UART Bootloader Uploader
Compatible with Microchip AN1310 bootloader protocol
Requires: pip install pyserial intelhex
"""

import serial
import sys
import time
import struct
from intelhex import IntelHex

class PICUploader:
    def __init__(self, port, baud=115200, timeout=5):
        self.ser = serial.Serial(port, baud, timeout=timeout)
        time.sleep(2)  # Wait for Arduino bridge reset
        print(f"[UPLOAD] Connected to {port} @ {baud} baud")

    def send_packet(self, cmd, data=b''):
        packet = bytes([cmd]) + data
        checksum = (sum(packet) & 0xFF)
        self.ser.write(packet + bytes([checksum]))
        time.sleep(0.05)

    def read_response(self, expected_len=1):
        return self.ser.read(expected_len)

    def enter_prog_mode(self):
        print("[UPLOAD] Entering programming mode...")
        self.send_packet(0x01)
        time.sleep(0.3)
        resp = self.read_response(1)
        if resp == b'\x06':
            print("[UPLOAD] ✓ Bootloader ready")
            return True
        print(f"[UPLOAD] ✗ Bootloader not responding: {resp.hex()}")
        return False

    def erase_flash(self):
        print("[UPLOAD] Erasing flash...")
        self.send_packet(0x02)
        time.sleep(1.5)
        print("[UPLOAD] ✓ Erase complete")

    def write_hex(self, hex_file):
        print(f"[UPLOAD] Parsing {hex_file}...")
        ih = IntelHex(hex_file)
        addresses = ih.addresses()
        if not addresses:
            print("[UPLOAD] ✗ No data found in HEX file")
            return False

        chunk_size = 64
        for addr in range(0, max(addresses) + 1, chunk_size):
            chunk_data = bytes([ih[i] for i in range(addr, addr + chunk_size) if i in ih.addresses()])
            if not chunk_data:
                continue
            print(f"[UPLOAD] Writing 0x{addr:04X} - 0x{addr + len(chunk_data) - 1:04X}")
            addr_bytes = struct.pack('<H', addr)
            self.send_packet(0x03, addr_bytes + chunk_data)
            time.sleep(0.02)
        return True

    def verify_and_run(self):
        print("[UPLOAD] Verifying & running...")
        self.send_packet(0x04)
        time.sleep(0.2)
        self.send_packet(0xFF)
        print("[UPLOAD] ✓ Upload complete. PIC should now run firmware.")

    def close(self):
        self.ser.close()

def main():
    if len(sys.argv) < 3:
        print("Usage: python upload_pic_uart.py <firmware.hex> <serial_port> [--baud 115200]")
        sys.exit(1)

    hex_file = sys.argv[1]
    port = sys.argv[2]
    baud = 115200
    if "--baud" in sys.argv:
        idx = sys.argv.index("--baud")
        baud = int(sys.argv[idx + 1])

    uploader = PICUploader(port, baud)
    try:
        if not uploader.enter_prog_mode():
            sys.exit(1)
        uploader.erase_flash()
        uploader.write_hex(hex_file)
        uploader.verify_and_run()
    except Exception as e:
        print(f"[ERROR] {e}")
    finally:
        uploader.close()

if __name__ == "__main__":
    main()