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

// TEST CASE 7: FPGA row/color output tests (from VHDL testbench).
// One test stays active until ENTER advances to the next test.
// Decoder stays on column 1 (zero-based address 0); inspect FPGA outputs.
const uint8_t testRows[4]   = {1,2,3,4};
const uint8_t testColors[4] = {RED,BLUE,GREEN,WHITE};
const char* testNames[4] = {"Row 1 RED", "Row 2 BLUE", "Row 3 GREEN", "Row 4 WHITE"};
uint8_t testIndex=0;
void displayTest() {
  showColumn(0, (uint8_t)(1U << (testRows[testIndex]-1)), testColors[testIndex]);
  Serial.printf("Test %u/4: %s. Check FPGA outputs. Press ENTER for next.\n",
    testIndex+1,testNames[testIndex]);
}
void setup() {
  beginPins(); beginSerial();
  Serial.println("CASE 7: FPGA outputs; G/R/B bits are Color_IN(0/1/2).");
  displayTest();
}
void loop() {
  if (Serial.available()) {
    Serial.readStringUntil('\n');
    testIndex = (testIndex+1)%4;
    displayTest();
  }
}
