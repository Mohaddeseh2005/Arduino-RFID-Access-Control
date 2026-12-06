# Components

This project uses an Arduino Uno and an RFID module to create a simple access control system. The system identifies RFID cards and displays the access status using an LCD and two LEDs.

## Hardware Components

| No. | Component | Description |
|---|---|---|
| 1 | Arduino Uno | The main microcontroller board responsible for processing RFID data and controlling the output components. |
| 2 | RFID RC522 Module | A 13.56 MHz RFID reader module used to detect and read RFID card identifiers (UIDs). |
| 3 | RFID Card / Tag | Used to communicate with the RC522 reader. Each card has a unique identifier (UID). |
| 4 | 16x2 LCD Display | Displays system messages and informs the user about the access status. |
| 5 | Green LED | Indicates successful card recognition and authorized access. |
| 6 | Red LED | Indicates an unrecognized card or denied access. |
| 7 | Potentiometer | Used to adjust the LCD display contrast. |
| 8 | Resistors | Used to limit the current flowing through the LEDs. |
| 9 | Breadboard | Provides a platform for connecting electronic components without soldering. |
| 10 | Jumper Wires | Used to establish electrical connections between the components. |
| 11 | USB Cable | Used to upload the Arduino program and provide power to the board. |

## Important Notes

- The Arduino Uno is the main controller of the system.
- The RC522 module operates at 3.3V.
- The Arduino Uno provides a 3.3V power output.
- A separate logic level converter was not used in the final physical circuit.

**Note:** The level converter visible in the initial components photo was not used in the final circuit.
