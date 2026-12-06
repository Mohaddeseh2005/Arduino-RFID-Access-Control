# Working Principle

## 1. Introduction

This project is a simple RFID-based access control system developed using an Arduino Uno and an RC522 RFID reader module.

The system identifies RFID cards by reading their unique identification number (UID) and comparing it with a predefined authorized UID stored in the Arduino program.

Based on the result, the system indicates whether access is granted or denied using an LCD display and two LEDs.

## 2. System Initialization

When the Arduino Uno is powered on, the following operations take place:

1. The Arduino initializes the SPI communication interface.
2. The LCD display is initialized.
3. The RFID RC522 module is reset and initialized.
4. The system checks whether the RFID reader is connected and responding.
5. If the reader is detected, the LCD displays "Scan Your Card".

If the RC522 module is not detected, the system displays an error message and stops further operation.

## 3. RFID Card Detection

When an RFID card is placed near the RC522 reader:

1. The RC522 detects the card using 13.56 MHz radio frequency communication.
2. The Arduino sends commands to the RFID module through the SPI protocol.
3. The card's UID (Unique Identifier) is read.
4. The UID is sent to the Arduino for authorization checking.

## 4. Access Verification

The Arduino compares the detected card UID with the authorized UID stored in the program.

The authorized UID in this project is:

`62 70 69 F8`

The system checks both the UID length and the value of each byte.

There are two possible results:

### Authorized Card

If the detected UID matches the stored UID:

- The green LED turns ON.
- The red LED remains OFF.
- The LCD displays "Card Accepted".
- The second LCD line displays "Access OK".
- The Serial Monitor displays "Access Granted".

### Unauthorized Card

If the detected UID does not match the stored UID:

- The red LED turns ON.
- The green LED remains OFF.
- The LCD displays "Not Recognized".
- The second LCD line displays "Access Denied".
- The Serial Monitor displays "Access Denied".

## 5. Reset and Next Scan

After displaying the access result:

1. The system waits for 2 seconds.
2. Both LEDs turn OFF.
3. The LCD returns to "Scan Your Card".
4. The system becomes ready to detect the next RFID card.

This process continues repeatedly while the Arduino is powered on.

## 6. System Workflow

The overall operation of the system can be summarized as follows:

```text
      System Start
           |
           v
   Initialize Arduino
           |
           v
    Initialize LCD
           |
           v
   Initialize RFID RC522
           |
           v
    Detect RFID Reader
           |
           v
     Scan RFID Card
           |
           v
       Read UID
           |
           v
   Compare UID with
   Authorized UID
           |
      +----+----+
      |         |
      v         v
   Match     No Match
      |         |
      v         v
 Green LED   Red LED
    ON          ON
      |         |
      v         v
 Access      Access
 Granted     Denied
      |         |
      +----+----+
           |
           v
     Reset Display
           |
           v
     Ready for Scan
```

## 7. Main Features

- RFID card identification using the RC522 module.
- UID-based access verification.
- LCD messages for system status.
- Green and red LED indicators.
- Serial Monitor output for debugging and UID monitoring.
- Automatic return to scanning mode after each card reading.

## 8. Technologies and Protocols

| Technology | Purpose |
|---|---|
| RFID | Wireless identification of cards and tags |
| SPI | Communication between Arduino Uno and RC522 |
| Arduino C/C++ | Programming and controlling the system |
| 4-bit LCD Interface | Sending data and commands to the LCD |

## 9. Important Note

This project is an educational prototype of an RFID access control system.

It uses UID comparison as its authorization method. Since card UIDs can potentially be copied or emulated, this method alone should not be considered secure enough for professional security systems.
