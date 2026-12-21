# Basic Digital Doorbell System

A simple Arduino Uno doorbell simulated in Wokwi. Press the blue button to hear a two-note ding-dong, light the green LED, and add one to the visitor count in the Serial Monitor.

**Wokwi simulation:** https://wokwi.com/projects/484024027090250753

## Components and connections

| Component | Connection |
| --- | --- |
| Arduino Uno | Main controller |
| Push button | One terminal to D2, other to GND |
| Piezo buzzer | Positive (pin 2) to D8, negative (pin 1) to GND |
| Green LED | Anode to D13 through a 220 ohm resistor; cathode to GND |
| 220 ohm resistor | In series with the LED |

The button uses the Arduino's internal pull-up resistor, so no separate button resistor is required. All GND connections share a common ground.

## Working principle

- The button reads HIGH when released and LOW when pressed.
- Software debounce requires a stable state for at least 50 ms. Only a debounced HIGH-to-LOW transition increases the visitor count. Holding or releasing the button does not increase it.
- The piezo buzzer plays 1047 Hz for 800 ms, pauses for 100 ms, and then plays 784 Hz for 1200 ms.
- The green LED stays on during the melody. Additional accepted presses are queued so each gets its own melody, with a short off interval between rings.
- The Serial Monitor logs every accepted press at 9600 baud. The count starts at 0 whenever the simulation restarts.

## How to run

1. Open the Wokwi link above.
2. Click the green Start button.
3. Click and release the blue DOORBELL button.
4. Watch the green LED, the buzzer activity indicator and visitor count.
5. Press and release again to increase the count.

## Wokwi test results

| Test | Observed result |
| --- | --- |
| Start simulation | Visitor count 0; LED off; buzzer inactive |
| First valid press | Count 1; LED on; buzzer activity icon visible |
| Hold button for about 1.5 seconds | Count increases once to 2 |
| Further distinct valid presses | Serial Monitor reaches counts 3 and 4 |
| Wait after ringing | Count remains 4; LED and buzzer return to idle |

The sketch compiled and ran in Wokwi. Buzzer activity was verified using Wokwi's visual music-note indicator; physical audio level was not measured. A very rapid pair of clicks produced only one accepted event; the exact simulated release interval was not measured.

## Simulation screenshots

### First activation
![Visitor 1: LED on and buzzer active](screenshots/01-activation.jpg)

### Multiple visitors
![Visitor 4: LED on, buzzer active and four visitor messages](screenshots/02-multiple-visitors.jpg)

### Idle after ringing
![Count remains 4; LED and buzzer idle](screenshots/03-idle-after-ringing.jpg)

## Project files

- `sketch.ino` - Arduino source code
- `diagram.json` - complete Wokwi circuit diagram
- `screenshots/` - simulation test evidence
- `README.md` - project documentation and results
