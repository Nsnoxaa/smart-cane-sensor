# Smart cane sensor

An obstacle sensor for a friend's smart cane project. An ESP32 reads an ultrasonic distance sensor and drives a vibration motor, so the person holding the cane feels how close an obstacle is.

## How it works

The sketch measures distance about ten times a second and prints it to the serial monitor. The vibration changes with distance:

| Distance | Serial output | Vibration |
| --- | --- | --- |
| over 150 cm | SAFE | none |
| 100 to 150 cm | WARNING | slow pulses |
| 50 to 100 cm | CLOSE | fast pulses |
| under 50 cm | DANGER | constant |

If no echo comes back within 30 ms, it prints "No object detected" and the motor stays off.

## Wiring

| Part | ESP32 pin |
| --- | --- |
| Ultrasonic sensor trigger | GPIO 16 |
| Ultrasonic sensor echo | GPIO 17 |
| Vibration motor input | GPIO 5 |

## Running it

Open `smart-cane-sensor.ino` in the Arduino IDE, select your ESP32 board, upload, and open the serial monitor at 115200 baud.

## Credits

I wired and tested the hardware. The sketch was written with AI coding tools.
