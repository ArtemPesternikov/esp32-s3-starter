# esp32-s3-starter

My first steps into Embedded & Hardware development on the ESP32-S3 microcontroller using C, ESP-IDF, and PlatformIO.

## What's Inside

• Hardware Bring-Up: Solved the ESP32-S3 bootloop issue by configuring flash memory settings (disabling mandatory XMC flash verification in sdkconfig).
• Sine-Wave PWM LED (main.c): Implemented a smooth LED "breathing" effect using hardware LEDC PWM modulated by a mathematical sine wave (sinf).
• KiCad Schematic: Designed the initial circuit diagram (YD-ESP32-S3 + current-limiting resistors + LED).

Tech Stack

• MCU: ESP32-S3
• Language & Framework: C, ESP-IDF, FreeRTOS
• Tools: PlatformIO, KiCad
<img width="1917" height="1007" alt="image" src="https://github.com/user-attachments/assets/1f499d18-7dce-45dc-9108-3b4bde630023" />
