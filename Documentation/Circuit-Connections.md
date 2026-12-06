# Circuit Connections

This section describes the hardware connections between the Arduino Uno and the electronic components used in the RFID Access Control System.

## 1. RFID RC522 Connections

The RC522 module communicates with the Arduino Uno using the SPI protocol.

| RC522 Pin | Arduino Uno Pin |
|---|---|
| SDA (SS) | D10 |
| SCK | D13 |
| MOSI | D11 |
| MISO | D12 |
| RST | D9 |
| GND | GND |
| 3.3V | 3.3V |

## 2. LCD 16x2 Connections

The LCD operates in 4-bit mode, which means only four data pins are used.

| LCD Pin | Arduino Uno Pin |
|---|---|
| RS | D2 |
| E (Enable) | D3 |
| D4 | D4 |
| D5 | D5 |
| D6 | D6 |
| D7 | D7 |
| VSS | GND |
| VDD | 5V |
| RW | GND |
| VO | Potentiometer Middle Pin |
| A (Backlight +) | 5V* |
| K (Backlight -) | GND* |

*LCD backlight connections depend on the display module. A current-limiting resistor may be required if it is not already included.*

## 3. LED Connections

Two LEDs are used to indicate the access status.

| Component | Arduino Uno Pin | Function |
|---|---|---|
| Green LED | D8 | Indicates authorized access |
| Red LED | A0 | Indicates denied access |

Each LED must be connected in series with a current-limiting resistor.

- LED Anode (+): Connected toward the Arduino output through a resistor.
- LED Cathode (-): Connected to GND.

## 4. Potentiometer Connections

The potentiometer controls the LCD contrast.

| Potentiometer Pin | Connection |
|---|---|
| First Outer Pin | 5V |
| Middle Pin | LCD VO |
| Second Outer Pin | GND |

## 5. Power Connections

| Component | Power Supply |
|---|---|
| Arduino Uno | USB 5V |
| RFID RC522 | 3.3V |
| LCD 16x2 | 5V |
| LEDs | Arduino Digital Outputs |

**Important:** The RC522 module operates at 3.3V logic levels. The final physical circuit does not use a separate logic level converter. Direct 5V signals from the Arduino Uno may exceed the RC522 input voltage limits, so appropriate 3.3V level shifting should be considered for safe hardware operation.

## 6. Communication Protocol

The RFID RC522 module communicates with the Arduino Uno through the SPI (Serial Peripheral Interface) protocol.

The LCD is controlled directly by the Arduino using 4-bit parallel communication.

All components share a common GND connection.
