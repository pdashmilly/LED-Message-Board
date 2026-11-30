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

// TEST CASE 6: Manual column-address generation and 74HC238 decoding.
// Decoder G1 tied HIGH; /G2A and /G2B tied LOW (no enable GPIO).
// Row and color outputs stay LOW throughout this test.
// Send a line (e.g. press Enter with Newline selected) to advance one address.
uint8_t currentColumn = 0;

void displayAddress() {
  blankLEDs();
  addressColumn(currentColumn);
  Serial.printf("Y%u should be HIGH | A2 A1 A0 = %u %u %u. ENTER=next.\n",
    currentColumn, (currentColumn >> 2) & 1,
    (currentColumn >> 1) & 1, currentColumn & 1);
}

void setup() {
  beginPins();
  beginSerial();
  Serial.println("CASE 6: Manual 74HC238 decoder check. Set Serial Monitor to 115200 / Newline.");
  displayAddress();  // Starts at address 000 (Y0).
}

void loop() {
  if (Serial.available()) {
    Serial.readStringUntil('\n'); // Consume input through Newline.
    currentColumn = (currentColumn + 1) % 8;
    displayAddress();
  }
}
