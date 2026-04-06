// Turns red, green and blue levels into a colour name.
// No Arduino code in here, so the same file is tested on a computer.
#pragma once
#include <stdint.h>

struct Rgb {
  uint8_t r, g, b;
};

// The sensor reports pulse lengths in microseconds: shorter means brighter.
// white and black are the pulses measured during calibration.
inline uint8_t levelFromPulse(uint32_t pulse, uint32_t white, uint32_t black) {
  if (pulse == 0 || white == 0 || black <= white) return 0;
  const float low = 1.0f / black, high = 1.0f / white;
  const float level = (1.0f / pulse - low) / (high - low);
  return level <= 0 ? 0 : level >= 1 ? 255 : (uint8_t)(level * 255 + 0.5f);
}

inline const char *colorName(Rgb c) {
  const int high = c.r > c.g ? (c.r > c.b ? c.r : c.b) : (c.g > c.b ? c.g : c.b);
  const int low = c.r < c.g ? (c.r < c.b ? c.r : c.b) : (c.g < c.b ? c.g : c.b);
  const int range = high - low;
  if (high < 45) return "Black";
  const int saturation = range * 100 / high;
  if (saturation < 18) return high > 170 ? "White" : "Grey";

  int hue;  // 0-359 degrees
  if (high == c.r) hue = 60 * (c.g - c.b) / range;
  else if (high == c.g) hue = 120 + 60 * (c.b - c.r) / range;
  else hue = 240 + 60 * (c.r - c.g) / range;
  if (hue < 0) hue += 360;

  if ((hue < 15 || hue >= 335) && saturation < 55 && high > 150) return "Pink";
  if (hue < 15 || hue >= 345) return "Red";
  if (hue < 42) return "Orange";
  if (hue < 72) return "Yellow";
  if (hue < 165) return "Green";
  if (hue < 195) return "Cyan";
  if (hue < 255) return "Blue";
  if (hue < 300) return "Purple";
  return "Pink";
}
