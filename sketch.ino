// Credentials live in secrets.h (not uploaded). Copy secrets_example.h to secrets.h and fill it in.
#include "secrets.h"
#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <AccelStepper.h>


// -------------------- Wi-Fi --------------------
char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASS;
char auth[] = BLYNK_AUTH_TOKEN;

// -------------------- Motor Driver Pins --------------------
#define DIR_V1 19
#define STEP_V1 18
#define EN_V1 21

#define DIR_V2 16
#define STEP_V2 17
#define EN_V2 5

#define DIR_H1 26
#define STEP_H1 27
#define EN_H1 14

#define DIR_H2 35
#define STEP_H2 34
#define EN_H2 13

// -------------------- Relay/Buzzer --------------------
#define RELAY_BUZZER 22

// -------------------- Ultrasonic Sensor --------------------
#define TRIG_PIN 33
#define ECHO_PIN 32

// -------------------- Blynk Virtual Pins --------------------
#define VPIN_UP V21
#define VPIN_DOWN V22
#define VPIN_HORIZONTAL V23
#define VPIN_BUZZER V24
#define VPIN_WARNING_LED V25
#define VPIN_STOP_ALL V26
#define VPIN_DISTANCE_DISPLAY V27

// -------------------- Motor Setup --------------------
AccelStepper stepperV1(AccelStepper::DRIVER, STEP_V1, DIR_V1);
AccelStepper stepperV2(AccelStepper::DRIVER, STEP_V2, DIR_V2);
AccelStepper stepperH1(AccelStepper::DRIVER, STEP_H1, DIR_H1);
AccelStepper stepperH2(AccelStepper::DRIVER, STEP_H2, DIR_H2);

bool verticalMoving = false;
bool horizontalMoving = false;
bool allStopped = false;

#define SAFE_DISTANCE 50 // cm warning limit

BlynkTimer timer;

// -------------------- Functions --------------------
long getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 40000); // 40ms timeout for better reliability
  long distance = duration * 0.034 / 2; // convert to cm
  return distance;
}

void enableAllMotors(bool state) {
  // LOW = enabled, HIGH = disabled for A4988
  digitalWrite(EN_V1, !state);
  digitalWrite(EN_V2, !state);
  digitalWrite(EN_H1, !state);
  digitalWrite(EN_H2, !state);
}

// -------------------- Ultrasonic Data Send --------------------
void sendDistanceToBlynk() {
  long distance = getDistance();

  if (distance > 0 && distance < 400) {
    Blynk.virtualWrite(VPIN_DISTANCE_DISPLAY, distance);
    Serial.print("📏 Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  }

  if (distance < SAFE_DISTANCE && distance > 0) {
    Blynk.virtualWrite(VPIN_WARNING_LED, 1);
    digitalWrite(RELAY_BUZZER, HIGH);
    Serial.println("⚠️ WARNING: Object Detected <50cm!");
  } else {
    Blynk.virtualWrite(VPIN_WARNING_LED, 0);
    digitalWrite(RELAY_BUZZER, LOW);
  }
}

// -------------------- Setup --------------------
void setup() {
  Serial.begin(115200);
  Blynk.begin(auth, ssid, pass);

  pinMode(RELAY_BUZZER, OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(EN_V1, OUTPUT);
  pinMode(EN_V2, OUTPUT);
  pinMode(EN_H1, OUTPUT);
  pinMode(EN_H2, OUTPUT);
  enableAllMotors(true); // enabled at start

  stepperV1.setMaxSpeed(800);
  stepperV2.setMaxSpeed(800);
  stepperH1.setMaxSpeed(800);
  stepperH2.setMaxSpeed(800);

  stepperV1.setAcceleration(400);
  stepperV2.setAcceleration(400);
  stepperH1.setAcceleration(400);
  stepperH2.setAcceleration(400);

  timer.setInterval(1000L, sendDistanceToBlynk); // update distance every 1s

  Serial.println("✅ System Initialized & Connected to Blynk");
}

// -------------------- Blynk Control Functions --------------------

// UP
BLYNK_WRITE(VPIN_UP) {
  int value = param.asInt();
  if (value == 1 && !allStopped) {
    Serial.println("⬆️ Moving UP");
    verticalMoving = true;

    enableAllMotors(true);
    stepperV1.moveTo(10000);
    stepperV2.moveTo(10000);
    stepperV1.setSpeed(600);
    stepperV2.setSpeed(600);
  } else {
    Serial.println("🛑 Stop UP");
    verticalMoving = false;
    stepperV1.stop();
    stepperV2.stop();
  }
}

// DOWN
BLYNK_WRITE(VPIN_DOWN) {
  int value = param.asInt();
  if (value == 1 && !allStopped) {
    Serial.println("⬇️ Moving DOWN");
    verticalMoving = true;

    enableAllMotors(true);
    stepperV1.moveTo(-10000);
    stepperV2.moveTo(-10000);
    stepperV1.setSpeed(-600);
    stepperV2.setSpeed(-600);
  } else {
    Serial.println("🛑 Stop DOWN");
    verticalMoving = false;
    stepperV1.stop();
    stepperV2.stop();
  }
}

// Horizontal
BLYNK_WRITE(VPIN_HORIZONTAL) {
  int value = param.asInt();
  if (value == 1 && !allStopped) {
    Serial.println("➡️ Starting Horizontal");
    horizontalMoving = true;
    enableAllMotors(true);
    stepperH1.moveTo(5000);
    stepperH2.moveTo(5000);
    stepperH1.setSpeed(600);
    stepperH2.setSpeed(600);
  } else {
    Serial.println("🛑 Stop Horizontal");
    horizontalMoving = false;
    stepperH1.stop();
    stepperH2.stop();
  }
}

// Buzzer
BLYNK_WRITE(VPIN_BUZZER) {
  int buzzerState = param.asInt();
  digitalWrite(RELAY_BUZZER, buzzerState);
  Serial.println(buzzerState ? "🔊 Buzzer ON" : "🔇 Buzzer OFF");
}

// Stop All
BLYNK_WRITE(VPIN_STOP_ALL) {
  int state = param.asInt();
  if (state == 1) {
    Serial.println("🚨 Emergency STOP Activated!");
    verticalMoving = false;
    horizontalMoving = false;
    enableAllMotors(false);
    allStopped = true;
  } else {
    Serial.println("✅ Motors Re-enabled");
    enableAllMotors(true);
    allStopped = false;
  }
}

// -------------------- Main Loop --------------------
void loop() {
  Blynk.run();
  timer.run();

  if (!allStopped) {
    if (verticalMoving) {
      stepperV1.runSpeed();
      stepperV2.runSpeed();
    }

    if (horizontalMoving) {
      if (stepperH1.distanceToGo() == 0) {
        static bool dir = false;
        dir = !dir;
        long pos = dir ? 5000 : -5000;
        stepperH1.moveTo(pos);
        stepperH2.moveTo(pos);
      }
      stepperH1.runSpeed();
      stepperH2.runSpeed();
    }
  }
}
