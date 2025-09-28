# -*- coding: utf-8 -*-
"""
Created on Tue Jun 11 11:45:58 2024

@author: aryak
"""

import serial
import time

# Replace 'COM3' with the appropriate serial port for your ESP32
# On Linux or macOS, it might look like '/dev/ttyUSB0' or '/dev/tty.SLAB_USBtoUART'
ser = serial.Serial('COM4', 115200, timeout=1)
time.sleep(2)  # Wait for the connection to initialize

try:
    while True:
        data_to_send = input("Enter data to send to ESP32: ")
        ser.write(data_to_send.encode() + b'\n')
        time.sleep(2)  # Give ESP32 time to process and respond
        if ser.in_waiting > 0:
            received_data = ser.readline().decode('utf-8').strip()
            print(f"ESP32 says: {received_data}")
except KeyboardInterrupt:
    print("Exiting...")
finally:
    ser.close()

