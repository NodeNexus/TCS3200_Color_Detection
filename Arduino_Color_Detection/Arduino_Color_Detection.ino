/*
 * TCS3200 colour detector
 * Names the colour in front of the sensor on a 16x2 display.
 *
 * Calibrate once: hold white paper in front and send "w" in the Serial Monitor,
 * then something black and send "b". The values are kept when power is off.
 */
#include <EEPROM.h>
#include <LiquidCrystal.h>
#include "color_classifier.h"

const byte S0 = 8, S1 = 9, S2 = 10, S3 = 11, OUT_PIN = 12;
LiquidCrystal lcd(2, 3, 4, 5, 6, 7);  // RS, EN, D4, D5, D6, D7

struct Calibration {
  uint16_t marker;
  uint16_t white[3], black[3];  // pulse lengths for red, green and blue
};
const uint16_t MARKER = 0xC01A;
Calibration calibration = {MARKER, {25, 28, 22}, {220, 240, 190}};  // rough start values

// Average pulse length behind one filter, or 0 if the sensor is not answering.
uint16_t readFilter(byte s2, byte s3) {
  digitalWrite(S2, s2);
  digitalWrite(S3, s3);
  delay(5);
  unsigned long total = 0;
  for (byte i = 0; i < 8; i++) {
    const unsigned long pulse = pulseIn(OUT_PIN, LOW, 20000);
    if (pulse == 0) return 0;
    total += pulse;
  }
  return total / 8;
}

bool readPulses(uint16_t pulses[3]) {
  pulses[0] = readFilter(LOW, LOW);
  pulses[1] = readFilter(HIGH, HIGH);
  pulses[2] = readFilter(LOW, HIGH);
  return pulses[0] && pulses[1] && pulses[2];
}

void printLine(byte row, const char *text) {
  char line[17];
  snprintf(line, sizeof(line), "%-16s", text);
  lcd.setCursor(0, row);
  lcd.print(line);
}

void calibrate(uint16_t target[3], const uint16_t pulses[3], const __FlashStringHelper *name) {
  memcpy(target, pulses, sizeof(uint16_t) * 3);
  EEPROM.put(0, calibration);
  Serial.print(F("Saved the reference for "));
  Serial.println(name);
}

void setup() {
  Serial.begin(9600);
  const byte selectPins[] = {S0, S1, S2, S3};
  for (byte pin : selectPins) pinMode(pin, OUTPUT);
  pinMode(OUT_PIN, INPUT);
  digitalWrite(S0, HIGH);  // 20% output scaling: pulses long enough for an Uno to time well
  digitalWrite(S1, LOW);

  Calibration saved;
  EEPROM.get(0, saved);
  if (saved.marker == MARKER) calibration = saved;
  else Serial.println(F("Not calibrated yet. Send w over white, then b over black."));
  lcd.begin(16, 2);
}

void loop() {
  uint16_t pulses[3];
  if (!readPulses(pulses)) {
    printLine(0, "No sensor");
    printLine(1, "Check pin 12");
    delay(500);
    return;
  }
  const char command = Serial.read();
  if (command == 'w') calibrate(calibration.white, pulses, F("white"));
  if (command == 'b') calibrate(calibration.black, pulses, F("black"));

  const Rgb color = {levelFromPulse(pulses[0], calibration.white[0], calibration.black[0]),
                     levelFromPulse(pulses[1], calibration.white[1], calibration.black[1]),
                     levelFromPulse(pulses[2], calibration.white[2], calibration.black[2])};
  char text[17];
  printLine(0, colorName(color));
  snprintf(text, sizeof(text), "%u %u %u", color.r, color.g, color.b);
  printLine(1, text);
  Serial.print(colorName(color));
  Serial.print(' ');
  Serial.println(text);
  delay(200);
}
