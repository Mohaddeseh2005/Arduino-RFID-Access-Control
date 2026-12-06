#include <SPI.h>

// =================================
// PIN CONFIGURATION
// =================================

#define SS_PIN 10
#define RST_PIN 9

#define GREEN_LED 8
#define RED_LED A0

#define LCD_RS 2
#define LCD_EN 3
#define LCD_D4 4
#define LCD_D5 5
#define LCD_D6 6
#define LCD_D7 7

// =================================
// AUTHORIZED CARD
// =================================

byte authorizedUID[] = {
  0x62, 0x70, 0x69, 0xF8
};

byte authorizedSize = 4;

// =================================
// RC522 REGISTERS
// =================================

#define CommandReg       0x01
#define ComIrqReg        0x04
#define DivIrqReg        0x05
#define ErrorReg         0x06
#define FIFODataReg      0x09
#define FIFOLevelReg     0x0A
#define ControlReg       0x0C
#define BitFramingReg    0x0D

#define ModeReg          0x11
#define TxControlReg     0x14
#define TxASKReg         0x15

#define CRCResultRegH    0x21
#define CRCResultRegL    0x22

#define TModeReg         0x2A
#define TPrescalerReg    0x2B
#define TReloadRegH      0x2C
#define TReloadRegL      0x2D

#define VersionReg       0x37

#define PCD_IDLE         0x00
#define PCD_TRANSCEIVE   0x0C
#define PCD_CALCCRC      0x03

// =================================
// LCD FUNCTIONS
// =================================

void lcdPulse() {
  digitalWrite(LCD_EN, HIGH);
  delayMicroseconds(1);
  digitalWrite(LCD_EN, LOW);
  delayMicroseconds(50);
}

void lcdNibble(byte data) {
  digitalWrite(LCD_D4, data & 0x01);
  digitalWrite(LCD_D5, data & 0x02);
  digitalWrite(LCD_D6, data & 0x04);
  digitalWrite(LCD_D7, data & 0x08);
  lcdPulse();
}

void lcdWrite(byte data, bool rs) {
  digitalWrite(LCD_RS, rs);
  lcdNibble(data >> 4);
  lcdNibble(data & 0x0F);
}

void lcdCommand(byte cmd) {
  lcdWrite(cmd, LOW);

  if (cmd == 0x01 || cmd == 0x02) {
    delay(2);
  }
}

void lcdPrint(const char* text) {
  while (*text) {
    lcdWrite(*text++, HIGH);
  }
}

void lcdSetCursor(byte col, byte row) {
  lcdCommand(0x80 + (row ? 0x40 : 0x00) + col);
}

void lcdClear() {
  lcdCommand(0x01);
}

void lcdInit() {
  pinMode(LCD_RS, OUTPUT);
  pinMode(LCD_EN, OUTPUT);

  pinMode(LCD_D4, OUTPUT);
  pinMode(LCD_D5, OUTPUT);
  pinMode(LCD_D6, OUTPUT);
  pinMode(LCD_D7, OUTPUT);

  delay(50);

  digitalWrite(LCD_RS, LOW);

  lcdNibble(0x03);
  delay(5);

  lcdNibble(0x03);
  delayMicroseconds(150);

  lcdNibble(0x03);
  lcdNibble(0x02);

  lcdCommand(0x28);
  lcdCommand(0x0C);
  lcdCommand(0x06);

  lcdClear();
}

// =================================
// SPI FUNCTIONS
// =================================

void writeRegister(byte reg, byte value) {
  digitalWrite(SS_PIN, LOW);

  SPI.transfer((reg << 1) & 0x7E);
  SPI.transfer(value);

  digitalWrite(SS_PIN, HIGH);
}

byte readRegister(byte reg) {
  digitalWrite(SS_PIN, LOW);

  SPI.transfer(((reg << 1) & 0x7E) | 0x80);

  byte value = SPI.transfer(0x00);

  digitalWrite(SS_PIN, HIGH);

  return value;
}

void setBitMask(byte reg, byte mask) {
  writeRegister(reg, readRegister(reg) | mask);
}

void clearBitMask(byte reg, byte mask) {
  writeRegister(reg, readRegister(reg) & (~mask));
}

// =================================
// RFID INITIALIZATION
// =================================

void antennaOn() {
  byte value = readRegister(TxControlReg);

  if (!(value & 0x03)) {
    setBitMask(TxControlReg, 0x03);
  }
}

void rfidInit() {
  writeRegister(CommandReg, 0x0F);

  delay(50);

  writeRegister(TModeReg, 0x8D);
  writeRegister(TPrescalerReg, 0x3E);

  writeRegister(TReloadRegL, 30);
  writeRegister(TReloadRegH, 0);

  writeRegister(TxASKReg, 0x40);
  writeRegister(ModeReg, 0x3D);

  antennaOn();
}

// =================================
// CRC CALCULATION
// =================================

void calculateCRC(byte *data, byte length, byte *result) {
  writeRegister(CommandReg, PCD_IDLE);

  writeRegister(DivIrqReg, 0x04);

  setBitMask(FIFOLevelReg, 0x80);

  for (byte i = 0; i < length; i++) {
    writeRegister(FIFODataReg, data[i]);
  }

  writeRegister(CommandReg, PCD_CALCCRC);

  for (unsigned int i = 0; i < 5000; i++) {
    if (readRegister(DivIrqReg) & 0x04) {
      break;
    }
  }

  result[0] = readRegister(CRCResultRegL);
  result[1] = readRegister(CRCResultRegH);

  writeRegister(CommandReg, PCD_IDLE);
}

// =================================
// RFID COMMUNICATION
// =================================

bool communicate(
  byte command,
  byte *sendData,
  byte sendLen,
  byte *backData,
  byte *backLen
) {

  writeRegister(CommandReg, PCD_IDLE);

  writeRegister(ComIrqReg, 0x7F);

  setBitMask(FIFOLevelReg, 0x80);

  for (byte i = 0; i < sendLen; i++) {
    writeRegister(FIFODataReg, sendData[i]);
  }

  writeRegister(CommandReg, command);

  if (command == PCD_TRANSCEIVE) {
    setBitMask(BitFramingReg, 0x80);
  }

  bool completed = false;

  for (unsigned int i = 0; i < 5000; i++) {

    byte irq = readRegister(ComIrqReg);

    if (irq & 0x30) {
      completed = true;
      break;
    }

    if (irq & 0x01) {
      break;
    }
  }

  clearBitMask(BitFramingReg, 0x80);

  if (!completed) {
    return false;
  }

  if (readRegister(ErrorReg) & 0x1B) {
    return false;
  }

  byte count = readRegister(FIFOLevelReg);

  if (count > *backLen) {
    return false;
  }

  *backLen = count;

  for (byte i = 0; i < count; i++) {
    backData[i] = readRegister(FIFODataReg);
  }

  return true;
}

// =================================
// READ CARD
// =================================

bool readCard(byte *uid, byte *uidSize) {

  byte buffer[18];
  byte length;

  // Request card

  writeRegister(BitFramingReg, 0x07);

  byte request = 0x26;

  length = sizeof(buffer);

  if (!communicate(
        PCD_TRANSCEIVE,
        &request,
        1,
        buffer,
        &length
      )) {
    return false;
  }

  if (length != 2) {
    return false;
  }

  // Anti Collision

  writeRegister(BitFramingReg, 0x00);

  byte anti[2] = {0x93, 0x20};

  length = sizeof(buffer);

  if (!communicate(
        PCD_TRANSCEIVE,
        anti,
        2,
        buffer,
        &length
      )) {
    return false;
  }

  if (length != 5) {
    return false;
  }

  // BCC Check

  byte checksum =
    buffer[0] ^
    buffer[1] ^
    buffer[2] ^
    buffer[3];

  if (checksum != buffer[4]) {
    return false;
  }

  // Save UID

  for (byte i = 0; i < 4; i++) {
    uid[i] = buffer[i];
  }

  *uidSize = 4;

  // Select Card

  byte select[9];

  select[0] = 0x93;
  select[1] = 0x70;

  for (byte i = 0; i < 5; i++) {
    select[i + 2] = buffer[i];
  }

  byte crc[2];

  calculateCRC(select, 7, crc);

  select[7] = crc[0];
  select[8] = crc[1];

  length = sizeof(buffer);

  if (!communicate(
        PCD_TRANSCEIVE,
        select,
        9,
        buffer,
        &length
      )) {
    return false;
  }

  if (length != 3) {
    return false;
  }

  // Halt Card

  byte halt[4] = {
    0x50, 0x00, 0x00, 0x00
  };

  calculateCRC(halt, 2, crc);

  halt[2] = crc[0];
  halt[3] = crc[1];

  length = sizeof(buffer);

  communicate(
    PCD_TRANSCEIVE,
    halt,
    4,
    buffer,
    &length
  );

  return true;
}

// =================================
// CHECK AUTHORIZATION
// =================================

bool checkAuthorization(byte *uid, byte uidSize) {

  if (uidSize != authorizedSize) {
    return false;
  }

  for (byte i = 0; i < uidSize; i++) {
    if (uid[i] != authorizedUID[i]) {
      return false;
    }
  }

  return true;
}

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(9600);

  pinMode(SS_PIN, OUTPUT);
  pinMode(RST_PIN, OUTPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  digitalWrite(SS_PIN, HIGH);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  SPI.begin();

  lcdInit();

  lcdPrint("RFID SYSTEM");

  lcdSetCursor(0, 1);
  lcdPrint("Starting...");

  digitalWrite(RST_PIN, LOW);
  delay(10);

  digitalWrite(RST_PIN, HIGH);
  delay(50);

  rfidInit();

  delay(500);

  byte version = readRegister(VersionReg);

  Serial.print("RFID Version: 0x");
  Serial.println(version, HEX);

  lcdClear();

  if (version == 0x00 || version == 0xFF) {

    lcdPrint("RFID ERROR!");

    Serial.println("RC522 not detected!");

    while (true) {
      delay(100);
    }
  }

  lcdPrint("Scan Your Card");

  Serial.println("Ready. Scan your card.");
}

// =================================
// MAIN LOOP
// =================================

void loop() {

  byte uid[10];
  byte uidSize = 0;

  if (!readCard(uid, &uidSize)) {
    return;
  }

  // Print UID

  Serial.print("Card UID: ");

  for (byte i = 0; i < uidSize; i++) {

    if (uid[i] < 0x10) {
      Serial.print("0");
    }

    Serial.print(uid[i], HEX);
    Serial.print(" ");
  }

  Serial.println();

  // Check Authorization

  bool authorized = checkAuthorization(uid, uidSize);

  lcdClear();

  if (authorized) {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);

    lcdPrint("Card Accepted");

    lcdSetCursor(0, 1);
    lcdPrint("Access OK");

    Serial.println("Card Recognized!");
    Serial.println("Access Granted");

  } else {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    lcdPrint("Not Recognized");

    lcdSetCursor(0, 1);
    lcdPrint("Access Denied");

    Serial.println("Card Not Recognized!");
    Serial.println("Access Denied");
  }

  // Wait before next scan

  delay(2000);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  lcdClear();

  lcdPrint("Scan Your Card");

  Serial.println("Ready for next card.");

  delay(300);
}
