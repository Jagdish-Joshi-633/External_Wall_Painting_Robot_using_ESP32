# Autonomous External Wall Painting Robot

An ESP32-based robot that automates exterior wall painting to reduce manual effort, risk and time. Stepper motors give vertical and horizontal motion across the wall, a relay switches the paint spray, and the whole system is controlled remotely from a phone through the Blynk app.

> Final-year project, B.E. Electronics & Telecommunication, Sinhgad College of Engineering, Pune. Sponsored by Fevino Industries LLP.

<!-- ADD: a clear photo or GIF of the working robot, saved as images/robot.jpg -->
![Robot](Images/robot.jpg)

**Demo video:** [Watch the demo video](/Project_Demonstration_Video.mp4)
**Wokwi simulation:** https://wokwi.com/projects/447339841016826881

## Recognition
- Winner (Zonal level), Avishkar Project Competition, Pune, and selected for University level (Oct–Nov 2025)
- Final round, NLPC Project Competition, Division level, Pune (Apr 2026)

## Features
- Remote control from a phone (up, down, left, right) using Blynk over Wi-Fi
- Dual-axis motion with NEMA 23 and NEMA 17 stepper motors driven by TB6600 and A4988 drivers
- Relay-controlled paint spray
- IoT camera module for live video and remote monitoring
- Simulation version with an HC-SR04 ultrasonic proximity warning (buzzer alert below 50 cm), an emergency stop and four-driver motion control

## Repository structure
```
├── firmware/
│   └── hardware_version/   ESP32 code for the built robot (Blynk control)
├── simulation/
│   └── wokwi/              Wokwi project: sketch.ino, diagram.json, libraries.txt
├── docs/                   Project report (PDF and Word) and presentation
└── images/                 Photos and diagrams
```

## Hardware version (built robot)
| Function | ESP32 GPIO |
|---|---|
| NEMA 23 driver 1: STEP / DIR | 27 / 32 |
| NEMA 23 driver 2: STEP / DIR | 33 / 25 |
| NEMA 17 driver 1: STEP / DIR | 23 / 22 |
| NEMA 17 driver 2: STEP / DIR | 18 / 26 |
| Relay (paint spray) | 19 |

Blynk virtual pins: V0 up, V1 down, V2 left, V3 right, V4 spray on/off.

## Simulation version (Wokwi)
Four A4988 drivers with stepper motors, a relay module wired to a buzzer, and an HC-SR04 ultrasonic sensor. Blynk virtual pins V21 to V27 handle up, down, horizontal sweep, buzzer, warning LED, emergency stop and distance display. Open the Wokwi link above to run it.

Note: the simulation maps one driver's STEP and DIR to GPIO 34 and 35. These two pins are input-only on a real ESP32, so use other output-capable pins when moving that design to hardware.

## Setup
1. Install the Arduino IDE and add ESP32 board support.
2. Install the libraries: Blynk (and AccelStepper for the simulation version).
3. In the sketch folder you want to use, copy `secrets_example.h` to `secrets.h` and enter your own Blynk template ID, auth token and Wi-Fi details. `secrets.h` is excluded from this repository.
4. Select your ESP32 board and port, then upload the sketch.

## Results
<!-- ADD only real, measured values, for example wall area covered, wall height handled or motor speeds. Delete this section if you have none. -->

## Future work
- Scale the design for buildings up to 15 floors
- Replace the wired prototype with a custom PCB

## Author
**Jagdish Joshi**, B.E. Electronics & Telecommunication
[LinkedIn](https://linkedin.com/in/jagdish-joshi-4abb1a2a9) | jagdishjoshi.scoe.entc@gmail.com
