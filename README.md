# Colour detector

Hold something in front of the sensor and read the name of its colour.

**[Try it in your browser](https://nodenexus.github.io/TCS3200_Color_Detection/)**

[![Colour detector, shown in its browser demo](https://nodenexus.github.io/TCS3200_Color_Detection/preview.png)](https://nodenexus.github.io/TCS3200_Color_Detection/)

## What it does

- Names 11 colours: red, orange, yellow, green, cyan, blue, purple, pink, white, grey and black.
- Shows the red, green and blue levels below the name.
- Calibrates to your sensor and light with two keys, and remembers it.
- Says so when the sensor is not connected.

## Parts

- Arduino Uno
- TCS3200 colour sensor module
- 16×2 LCD (parallel)
- 10 kΩ potentiometer for the contrast

## Wiring

| Part | Pin | Board |
|---|---|---|
| TCS3200 | S0, S1 | D8, D9 |
| TCS3200 | S2, S3 | D10, D11 |
| TCS3200 | OUT | D12 |
| LCD | RS, EN | D2, D3 |
| LCD | D4 to D7 | D4 to D7 |

Sensor and display to 5 V. The display's RW pin goes to GND.

## Build it

1. Open `Arduino_Color_Detection.ino` in the Arduino IDE, choose the board **Arduino Uno** and upload.
2. Open the Serial Monitor at 9600 baud. Hold white paper 1 to 2 cm in front of the sensor and send `w`.
3. Hold something black there and send `b`.

Libraries, from the Arduino Library Manager: LiquidCrystal 1.0.7.

## Commands

| Send | What happens |
|---|---|
| `w` | Save the current reading as white |
| `b` | Save the current reading as black |

## How it works

The sensor reports each colour as a pulse, and a brighter colour gives a shorter pulse. The sketch places every pulse between your white and black references, works out hue and saturation, and picks a name from those. That is why the distance matters less than with fixed limits.

## Tested

The sketch compiles for the **Arduino Uno** (arduino:avr 1.8.8), and GitHub compiles it again on every push. The naming rules live in `color_classifier.h` without any Arduino code. `tests/test_color_classifier.cpp` checks them on a computer. The code was rewritten in December 2026 and has not run on a real board since. Check the wiring and try it without a load first.

```bash
g++ -std=c++17 tests/test_color_classifier.cpp -o test_colors && ./test_colors
```

## Good to know

- Shiny surfaces and strong room light confuse the sensor. A short dark tube around it helps.

## Licence

[MIT](LICENSE)
