#include <Arduino.h>
// Confirmed PoC wiring: row 1..8, color Green/Red/Blue, decoder A0/A1/A2.
const uint8_t ROW_PINS[8] = {7,15,16,17,18,8,9,10};
const uint8_t COLOR_PINS[3] = {11,12,13}; // Color_IN(0)=G, (1)=R, (2)=B
const uint8_t ADDRESS_PINS[3] = {4,5,6}; // A0 (LSB), A1, A2
// VHDL bit order is B-R-G.
const uint8_t COLOR_OFF=0, GREEN=1, RED=2, YELLOW=3;
const uint8_t BLUE=4, CYAN=5, MAGENTA=6, WHITE=7;

void blankLEDs() {
  for (uint8_t i=0;i<8;i++) digitalWrite(ROW_PINS[i],LOW);
  for (uint8_t i=0;i<3;i++) digitalWrite(COLOR_PINS[i],LOW);
}
void addressColumn(uint8_t colZeroBased) {
  for (uint8_t i=0;i<3;i++)
    digitalWrite(ADDRESS_PINS[i], (colZeroBased & (1U<<i)) ? HIGH : LOW);
}
void setRows(uint8_t mask) {
  for (uint8_t i=0;i<8;i++)
    digitalWrite(ROW_PINS[i], (mask & (1U<<i)) ? HIGH : LOW);
}
void setColor(uint8_t mask) {
  for (uint8_t i=0;i<3;i++)
    digitalWrite(COLOR_PINS[i], (mask & (1U<<i)) ? HIGH : LOW);
}
void showColumn(uint8_t columnZeroBased, uint8_t rowMask, uint8_t colorMask) {
  // Decoder is always enabled. Blank FPGA outputs before changing address.
  blankLEDs();
  addressColumn(columnZeroBased);
  delayMicroseconds(5);
  setRows(rowMask);
  setColor(colorMask);
}
void beginPins() {
  for (uint8_t i=0;i<8;i++) {
    digitalWrite(ROW_PINS[i],LOW);
    pinMode(ROW_PINS[i],OUTPUT);
  }
  for (uint8_t i=0;i<3;i++) {
    digitalWrite(COLOR_PINS[i],LOW);
    pinMode(COLOR_PINS[i],OUTPUT);
    digitalWrite(ADDRESS_PINS[i],LOW);
    pinMode(ADDRESS_PINS[i],OUTPUT);
  }
  blankLEDs();
}
void beginSerial() {
  Serial.begin(115200);
  delay(700);
  Serial.setTimeout(25);
}

// TEST CASE 9: continuous scan of the exact red 'A' from revised proposal.
// Bit 0=physical Row 1, bit 7=physical Row 8.
// Physical col 1 empty; col 2 rows 3..8; cols 3..5 rows 2 and 5;
// physical col 6 rows 3..8; cols 7/8 empty.
const uint8_t columnRows[8] = {0x00,0xFC,0x12,0x12,0x12,0xFC,0x00,0x00};
const uint32_t COLUMN_DWELL_US=1000; // approx 125 full scans per second
uint8_t currentColumn=0;
uint32_t previousMicros=0;
bool running=true;
void setup() {
  beginPins(); beginSerial();
  Serial.println("CASE 9: Red A pattern scanning. Send STOP to blank, START to resume.");
  previousMicros=micros()-COLUMN_DWELL_US;
}
void loop() {
  if (Serial.available()) {
    String command=Serial.readStringUntil('\n');
    command.trim(); command.toUpperCase();
    if (command=="STOP" || command=="OFF") {
      running=false;blankLEDs();Serial.println("LEDs OFF; decoder still enabled.");
    } else if (command=="START" || command=="A") {
      running=true;previousMicros=micros()-COLUMN_DWELL_US;
      Serial.println("Red A scanning.");
    }
  }
  if (running && (uint32_t)(micros()-previousMicros)>=COLUMN_DWELL_US) {
    previousMicros=micros();
    showColumn(currentColumn,columnRows[currentColumn],RED);
    currentColumn=(currentColumn+1)&7;
  }
}
