

https://github.com/user-attachments/assets/aebba908-e08a-4ee0-a262-b44fb858b2cd



# esp32-s3-starter

My first steps into Embedded & Hardware development on the ESP32-S3 microcontroller using C, ESP-IDF, and PlatformIO.

## What's Inside

• Hardware Bring-Up: Solved the ESP32-S3 bootloop issue by configuring flash memory settings (disabling mandatory XMC flash verification in sdkconfig).
• Sine-Wave PWM LED (main.c): Implemented a smooth LED "breathing" effect using hardware LEDC PWM modulated by a mathematical sine wave (sinf).
• KiCad Schematic: Designed the initial circuit diagram (YD-ESP32-S3 + current-limiting resistors + LED).

## Tech Stack

• MCU: ESP32-S3
• Language & Framework: C, ESP-IDF, FreeRTOS
• Tools: PlatformIO, KiCad



https://github.com/user-attachments/assets/928f65f8-f99e-4b35-8a66-21a3c2e4ce0a




  
![KiCad Schematic](schematic.png)
