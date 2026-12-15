# Arduino Optical Density Measurement

An educational optical measurement prototype for liquid samples. The project combines Arduino firmware, an optical sensor, an electrical circuit and a mechanical enclosure.

## How it works

1. A button press starts reference calibration. The firmware switches on the LED and averages 20 sensor readings from the reference sample.
2. Subsequent button presses measure the sample using the analogue input.
3. The firmware estimates optical density using `OD = log10(reference / sample)` and displays the result on an OLED screen.

The firmware also includes button debouncing and an I2C timeout.

## Repository contents

| File or directory | Description |
| --- | --- |
| [Code/OD_Arduino.ino](Code/OD_Arduino.ino) | Arduino firmware |
| [Schaltplan.pdf](Schaltplan.pdf) | Electrical schematic |
| [Konstruktion/](Konstruktion/) | CAD enclosure parts and assembly |
| [schaltung.png](schaltung.png) | Circuit image |

## Hardware and software

- Arduino Uno
- Optical sensor, LED and push button
- SH1107 OLED display (I2C)
- Arduino IDE, Adafruit GFX and Adafruit SH110X libraries
- CAD enclosure files in STEP and Fusion archive formats

## Trying the firmware

Open the Arduino sketch in Arduino IDE (place it in a folder named OD_Arduino if needed). Install the display libraries, select the board and upload the sketch. Refer to the schematic before assembling the hardware. The firmware uses A0 for the sensor, D2 for the LED and D3 for the button. The display is configured for I2C address 0x3C.

Use a suitable reference sample before measuring other samples. The on-screen prompts are currently in German.

## Current limitations

This is a learning prototype, not a calibrated laboratory instrument or clinically validated medical device. The firmware uses raw analogue readings, clips readings at the reference to zero OD, and returns a sentinel value for non-positive sample readings. Accuracy, repeatability and comparison with a reference instrument have not been documented here.

Further work could include dark-signal correction, validation of the reference measurement and recording repeatability across samples.
