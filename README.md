# Arduino RFID Access Control System

An RFID-based access control prototype developed using Arduino Uno and the RC522 RFID reader module.

This project identifies RFID cards by reading their unique identification numbers (UIDs) and checking them against a predefined authorized UID. The system uses an LCD display and two LEDs to indicate whether a card is authorized or denied.

---

## Project Overview

The system is designed to demonstrate a basic RFID-based identification and access control mechanism.

When an RFID card is placed near the RC522 reader, the Arduino reads its UID and compares it with the authorized UID stored in the program.

- **Authorized Card:** The green LED turns ON, and the LCD displays "Card Accepted" and "Access OK".
- **Unauthorized Card:** The red LED turns ON, and the LCD displays "Not Recognized" and "Access Denied".

After displaying the result, the system automatically returns to scanning mode.

## Hardware Components

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| RFID RC522 Module | 1 |
| RFID Card / Tag | 1 or more |
| LCD 16x2 Display | 1 |
| Green LED | 1 |
| Red LED | 1 |
| Potentiometer | 1 |
| Current-Limiting Resistors | 2 |
| Breadboard | 1 |
| Jumper Wires | Several |
| USB Cable | 1 |

For detailed information, see [Components Documentation](Documentation/Components.md).

---

## Project Images

### Hardware Components

![Hardware Components](Images/components.jpg)

### Authorized Card

When a registered card is detected, the green LED turns ON.

![Access Granted](Images/access-granted.jpg)

### Unauthorized Card

When an unrecognized card is detected, the red LED turns ON.

![Access Denied](Images/access-denied.jpg)

### Wokwi Simulation

![Wokwi Simulation](Images/wokwi-simulation.png)

---

## Circuit Connections

The RC522 RFID module communicates with the Arduino Uno through the SPI protocol.

| RC522 Pin | Arduino Uno Pin |
|---|---|
| SDA (SS) | D10 |
| SCK | D13 |
| MOSI | D11 |
| MISO | D12 |
| RST | D9 |
| 3.3V | 3.3V |
| GND | GND |

The LCD operates in 4-bit mode.

| LCD Pin | Arduino Uno Pin |
|---|---|
| RS | D2 |
| E | D3 |
| D4 | D4 |
| D5 | D5 |
| D6 | D6 |
| D7 | D7 |

Additional connections:

| Component | Arduino Pin |
|---|---|
| Green LED | D8 |
| Red LED | A0 |

For complete wiring information, see [Circuit Connections](Documentation/Circuit-Connections.md).

---

## Software and Technologies

- Arduino Uno
- Arduino C/C++
- SPI Communication Protocol
- RFID Technology (13.56 MHz)
- RC522 RFID Reader
- LCD 16x2 Display
- Wokwi Circuit Simulation

---

## RFID Authorization

The project uses a predefined authorized UID stored in the Arduino source code.

```cpp
byte authorizedUID[] = {
  0x62, 0x70, 0x69, 0xF8
};
```

The system compares the UID read from the RFID card with this value to determine whether access should be granted or denied.

---

## How to Run the Project

1. Connect the components according to the circuit connection documentation.
2. Open the Arduino source code: `Code/RFID.ino`.
3. Connect the Arduino Uno to your computer using a USB cable.
4. Select Arduino Uno as the board in Arduino IDE.
5. Select the correct COM port.
6. Upload the program to the Arduino Uno.
7. Open the Serial Monitor at 9600 baud.
8. Place an RFID card near the RC522 reader to test the system.

---

## Simulation

The circuit was also designed and tested in Wokwi.

**[Open RFID Project Simulation](Simulation/Wokwi-Link.md)**

---

## Documentation

Additional project documentation:

- [Hardware Components](Documentation/Components.md)
- [Circuit Connections](Documentation/Circuit-Connections.md)
- [Working Principle](Documentation/Working-Principle.md)

---

## Important Notes

- The RC522 module operates at 3.3V.
- The final physical circuit does not use a separate logic level converter.
- Direct 5V logic signals from the Arduino Uno may damage the RC522 module. Appropriate 3.3V logic level shifting is recommended.
- This project uses UID-based authorization and is intended for educational purposes. UID comparison alone does not provide strong security against card cloning or emulation.

---

## Future Improvements

Possible extensions for this project include:

- Adding a servo motor or electronic door lock.
- Integrating the system with a smart home platform.
- Adding Wi-Fi connectivity using ESP32.
- Sending access logs to an MQTT broker.
- Managing authorized cards dynamically.
- Adding a web-based access monitoring dashboard.

---

## Author

**Mohaddeseh Khaksar**

GitHub: [@Mohaddeseh2005](https://github.com/Mohaddeseh2005)

---

## License

This project is open-source and available for educational and learning purposes.
