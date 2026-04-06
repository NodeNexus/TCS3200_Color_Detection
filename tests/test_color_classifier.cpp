#include <cstdio>
#include <cstring>
#include "../Arduino_Color_Detection/color_classifier.h"

static int failures = 0;
static void expectColor(int r, int g, int b, const char *want) {
  const char *got = colorName(Rgb{(uint8_t)r, (uint8_t)g, (uint8_t)b});
  if (std::strcmp(got, want)) { failures++; std::printf("FAILED: %d,%d,%d is %s, expected %s\n", r, g, b, got, want); }
}
static void expect(bool ok, const char *what) {
  if (!ok) { failures++; std::printf("FAILED: %s\n", what); }
}

int main() {
  expectColor(210, 30, 35, "Red");
  expectColor(235, 120, 30, "Orange");
  expectColor(230, 210, 40, "Yellow");
  expectColor(40, 160, 70, "Green");
  expectColor(40, 190, 200, "Cyan");
  expectColor(30, 70, 200, "Blue");
  expectColor(120, 50, 180, "Purple");
  expectColor(240, 150, 165, "Pink");
  expectColor(245, 245, 240, "White");
  expectColor(120, 118, 122, "Grey");
  expectColor(12, 10, 14, "Black");

  expect(levelFromPulse(25, 25, 220) == 255, "the white reference reads 255");
  expect(levelFromPulse(220, 25, 220) == 0, "the black reference reads 0");
  expect(levelFromPulse(10, 25, 220) == 255, "brighter than white is capped");
  expect(levelFromPulse(0, 25, 220) == 0, "a missing pulse is dark, not bright");
  expect(levelFromPulse(50, 100, 100) == 0, "a broken calibration does not divide by zero");
  uint8_t last = 255;
  for (uint32_t pulse = 25; pulse <= 220; pulse++) {
    const uint8_t level = levelFromPulse(pulse, 25, 220);
    expect(level <= last, "longer pulses are never brighter");
    last = level;
  }
  for (int r = 0; r < 256; r += 5)
    for (int g = 0; g < 256; g += 5)
      for (int b = 0; b < 256; b += 5) expect(std::strlen(colorName(Rgb{(uint8_t)r, (uint8_t)g, (uint8_t)b})) > 0, "every colour has a name");
  std::printf(failures ? "%d checks failed\n" : "All colour checks passed\n", failures);
  return failures ? 1 : 0;
}
