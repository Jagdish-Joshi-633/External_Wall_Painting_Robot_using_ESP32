#define BLYNK_PRINT Serial

// Credentials live in secrets.h (not uploaded). Copy secrets_example.h to secrets.h and fill it in.
#include "secrets.h"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// -------- WiFi --------
char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASS;

// ===== NEMA23 =====
#define STEP23_1 27
#define DIR23_1  32
#define STEP23_2 33
#define DIR23_2  25

// ===== NEMA17 =====
#define STEP17_1 23
#define DIR17_1  22
#define STEP17_2 18
#define DIR17_2  26

// ===== RELAY =====
#define RELAY_PIN 19

// 🔥 Separate delays
int stepDelay23 = 2500;   // strong lifting
int stepDelay17 = 1500;   // faster movement

// Flags
bool upFlag = false;
bool downFlag = false;
bool leftFlag = false;
bool rightFlag = false;

// ===== BLYNK BUTTONS =====
BLYNK_WRITE(V0) { upFlag = param.asInt(); }
BLYNK_WRITE(V1) { downFlag = param.asInt(); }
BLYNK_WRITE(V2) { leftFlag = param.asInt(); }
BLYNK_WRITE(V3) { rightFlag = param.asInt(); }

// Pump Control
BLYNK_WRITE(V4)
{
  digitalWrite(RELAY_PIN, param.asInt());
}

void setup()
{
  Serial.begin(9600);

  pinMode(STEP23_1, OUTPUT);
  pinMode(DIR23_1, OUTPUT);
  pinMode(STEP23_2, OUTPUT);
  pinMode(DIR23_2, OUTPUT);

  pinMode(STEP17_1, OUTPUT);
  pinMode(DIR17_1, OUTPUT);
  pinMode(STEP17_2, OUTPUT);
  pinMode(DIR17_2, OUTPUT);

  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);  // Pump OFF initially

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop()
{
  Blynk.run();

  // ===== NEMA23 =====
  if (upFlag)
  {
    moveNEMA23(HIGH);
  }

  if (downFlag)
  {
    moveNEMA23(LOW);
  }

  // ===== NEMA17 =====
  if (leftFlag)
  {
    moveNEMA17(LOW);
  }

  if (rightFlag)
  {
    moveNEMA17(HIGH);
  }
}

// ===== MOTOR FUNCTIONS =====
void moveNEMA23(bool direction)
{
  // 🔥 BOTH MOTORS SAME DIRECTION (UPDATED)
  digitalWrite(DIR23_1, direction);
  digitalWrite(DIR23_2, direction);

  digitalWrite(STEP23_1, HIGH);
  digitalWrite(STEP23_2, HIGH);
  delayMicroseconds(stepDelay23);

  digitalWrite(STEP23_1, LOW);
  digitalWrite(STEP23_2, LOW);
  delayMicroseconds(stepDelay23);
}

void moveNEMA17(bool direction)
{
  digitalWrite(DIR17_1, direction);
  digitalWrite(DIR17_2, direction);

  digitalWrite(STEP17_1, HIGH);
  digitalWrite(STEP17_2, HIGH);
  delayMicroseconds(stepDelay17);

  digitalWrite(STEP17_1, LOW);
  digitalWrite(STEP17_2, LOW);
  delayMicroseconds(stepDelay17);
}