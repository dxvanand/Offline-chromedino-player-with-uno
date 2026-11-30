/*
 * Automatic Dino Game Player (Arduino Uno + LDR + Servo)
 * - Uses a photoresistor (LDR) placed on the screen ahead of the dino to detect dark obstacles.
 * - Calibrates ambient screen brightness briefly on startup.
 * - Moves a servo horn down to tap the key/spacebar and returns to rest position.
 */

#include <Servo.h>

// --- Pin Definitions ---
const int LDR_PIN   = A0; // Voltage divider midpoint (LDR + resistor)
const int SERVO_PIN = 9;  // Servo signal wire (PWM pin)

// --- Servo Angles (Tune to your mechanical setup) ---
const int REST_ANGLE = 90; // Angle where the servo arm does NOT press the key
const int TAP_ANGLE  = 62; // Angle where the servo arm presses the key/spacebar

// --- Timing & Sensitivity Settings ---
const unsigned long TAP_HOLD_MS   = 85;  // How long the servo holds the press
const unsigned long COOLDOWN_MS   = 110; // Minimum pause before another jump
const int DARK_DELTA_THRESHOLD  = 45;  // How much darker the LDR must get to trigger a jump

Servo dinoServo;

int baselineLight = 0;
unsigned long lastJumpTime = 0;

void setup() {
  Serial.begin(9600);

  dinoServo.attach(SERVO_PIN);
  dinoServo.write(REST_ANGLE);
  delay(500);

  // Sample ambient screen brightness for ~1 second during startup
  long sum = 0;
  const int samples = 50;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(LDR_PIN);
    delay(20);
  }
  baselineLight = sum / samples;

  Serial.print(F("Calibrated baseline LDR value: "));
  Serial.println(baselineLight);
}

void loop() {
  unsigned long now = millis();
  int currentLight = analogRead(LDR_PIN);

  // On a light background, a dark cactus/bird lowers the analog reading;
  // if your voltage divider is wired inverted, adjust accordingly.
  bool obstacleDetected = (baselineLight - currentLight) > DARK_DELTA_THRESHOLD;

  if (obstacleDetected && (now - lastJumpTime >= COOLDOWN_MS)) {
    dinoServo.write(TAP_ANGLE);
    delay(TAP_HOLD_MS);
    dinoServo.write(REST_ANGLE);

    lastJumpTime = now;

    // Gently adapt baseline for gradual screen/ambient drift
    baselineLight = (baselineLight * 15 + currentLight) / 16;
  }
}
