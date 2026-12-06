# Hardware Components

This project uses an Arduino Uno and an RFID RC522 module to build a simple RFID-based access control system.

The system reads RFID card identifiers (UIDs), checks them against an authorized UID stored in the Arduino code, and displays the access status using an LCD and two LEDs.

## Components List

| No. | Component | Quantity | Description / Function |
|---|---|---:|---|
| 1 | Arduino Uno | 1 | Main microcontroller board that processes RFID data and controls the system. |
| 2 | RFID RC522 Module | 1 | Reads RFID card identifiers using 13.56 MHz radio frequency communication. |
| 3 | RFID Card / Tag | 1 or more | Used to communicate with the RC522 reader. Each card has a unique identifier (UID). |
| 4 | LCD 16x2 Display | 1 | Displays system messages and access status. |
| 5 | Green LED | 1 | Indicates successful card recognition and authorized access. |
| 6 | Red LED | 1 | Indicates an unrecognized card and denied access. |
| 7 | Potentiometer | 1 | Adjusts the contrast of the LCD display. |
| 8 | Current-Limiting Resistors | 2 | Limit the current flowing through the LEDs to protect them. |
| 9 | Breadboard | 1 | Provides a platform for connecting electronic components without soldering. |
| 10 | Jumper Wires | Several | Connect the electronic components to the Arduino Uno. |
| 11 | USB Cable | 1 | Connects the Arduino Uno to a computer for programming and power supply. |

## Additional Information

- The Arduino Uno is the main controller of the system.
- The RC522 module operates at 3.3V.
- The LCD is controlled in 4-bit mode.
- The RFID reader communicates with the Arduino using the SPI protocol.
- A separate logic level converter was not used in the final physical circuit.

**Note:** A logic level converter may be needed to protect the RC522 from the Arduino Uno's 5V logic signals.
