# ESP-pong
ESP32C3-SuperMini pong!, using 3 buttons and a 0.96" OLED

- Instructions for building at the bottom of the readme

### CODING TIMEEEEEEEE
<img width="600" height="300" alt="image" src="https://github.com/user-attachments/assets/d071b612-6902-41f3-aff6-3b9d01e8bb7d" />

*my 1.9" tft-st7789 broke so im using a regular 0.96" oled display*

## Final build
<img width="600" height="300" alt="image" src="https://github.com/user-attachments/assets/d5323507-974e-44e2-afc3-8480d87a4f6e" />

## [Bill of Materials (BOM)](https://github.com/darkchef1/ESP-pong/blob/main/ESPpongBOM.csv) (click for .csv file)
| Item | Reference | Qty | Value | Description | Package / Footprint | Notes |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | U1 | 1 | ESP32-C3 SuperMini | ESP32-C3 Wi-Fi + BLE microcontroller development board (USB-C) | Module (16-pin, 2.54mm pitch) | 3.3V logic |
| 2 | DS1 | 1 | 0.96" OLED (SSD1306) | 0.96" 128x64 I2C OLED display module | 4-pin header (2.54mm pitch) | VCC, GND, SCL, SDA (3.3V) |
| 3 | SW1, SW2, SW3 | 3 | Tactile Push Button | Momentary SPST push button switch | Through-hole / SMD (6x6mm typical) | Use internal pull-ups or external 10k resistors |
## pinout
<img width="400" height="400" alt="image" src="https://github.com/user-attachments/assets/e1560a31-4925-403b-84dd-58077cf8443a" />

## [Demmo](https://github.com/darkchef1/ESP-pong/blob/main/ESPpongmp4.mp4) (press for video file)
https://github.com/user-attachments/assets/be94412f-30f3-4066-a3b6-9a4a12d06a6b



## How to build?
1. Open ArduinoIDE, connect your ESP32C3-SuperMini to your computer and select it
<img width="200" height="200" alt="image" src="https://github.com/user-attachments/assets/b1b1124c-80a4-4dc7-b292-0b9ea142405c" />

2. [Paste the code](https://github.com/darkchef1/ESP-pong/blob/main/Code.cpp)
3. Verify and upload
4. Disconnect your ESP32C3-Supermini from computer and connect everything
5. Connect to computer again
6. Press RST on ESP32C3-SuperMini
7. GOOD LUCK!

# pcb

- I also created a PCB for this, using KiCad 9.0

## Schematics
<img width="600" height="600" alt="image" src="https://github.com/user-attachments/assets/5d3a9040-6876-4ec4-a033-dac43ae78c9d" />

## PCB layout
<img width="600" height="600" alt="image" src="https://github.com/user-attachments/assets/283460d3-eee3-4df6-b28e-94a22a855ad8" />

## 3D view
<img width="600" height="500" alt="image" src="https://github.com/user-attachments/assets/7638e6dd-a9bc-4961-8a0f-50652f91684e" />


  
