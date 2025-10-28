This project prints "Hello world!" to the serial console. It also blinks and LED on GPIO2.

ESP32-C61 has 30 programmable GPIOs.
GPIO2 is listed as a general-purpose IO in the datasheet and is commonly available for LEDs on many boards — a safe default for a simple blink demo.


Code Explanation:
----------------
When you build anything with ESP-IDF, you are not running on bare metal directly — you’re running on top of a FreeRTOS-based runtime that Espressif ships as part of the SDK.

ESP-IDF automatically creates and runs FreeRTOS tasks to manage system services (logging, event loop, Wi-Fi stack, etc.).

Your user entry point app_main() is actually executed inside a FreeRTOS task that ESP-IDF creates for you automatically at boot.

That's why we are including freertos header files: 
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"


What happens at boot:
Reset / Power-on
     │
     ▼
ROM Bootloader  ──>  loads 2nd-stage bootloader from flash
     │
     ▼
ESP-IDF bootloader  ──>  verifies, loads the “application” image into RAM/flash
     │
     ▼
ESP-IDF system startup  ──>  initializes heap, peripherals, logging, FreeRTOS
     │
     ▼
FreeRTOS scheduler starts
     │
     ▼
A default FreeRTOS task is created:
    "main" task  →  calls  app_main()
