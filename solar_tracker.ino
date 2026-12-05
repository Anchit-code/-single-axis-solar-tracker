#include <Servo.h>

// Pin Definitions (Matching Circuit Architecture)
const int LDR_EAST_PIN = A0;   // Left/East LDR voltage divider
const int LDR_WEST_PIN = A1;   // Right/West LDR voltage divider
const int SERVO_PIN    = 9;    // SG90 PWM control pin

// Servo Angle Limits (±60° around 90° center position)
const int CENTER_ANGLE = 90;
const int MIN_ANGLE    = 30;   // -60° from center
const int MAX_ANGLE    = 150;  // +60° from center

// Control Tuning Parameters
const int ERROR_THRESHOLD = 15; // Deadband to prevent servo jitter
const int STEP_DELAY_MS   = 25; // Smooth rotational speed control

Servo trackerServo;
int currentAngle = CENTER_ANGLE;

void setup() {
  Serial.begin(9600);
  trackerServo.attach(SERVO_PIN);
  trackerServo.write(currentAngle);
  delay(500);
}

void loop() {
  // 1. Sense: Read analog light intensity (0 - 1023)
  int eastLight = analogRead(LDR_EAST_PIN);
  int westLight = analogRead(LDR_WEST_PIN);

  // 2. Process: Calculate light differential
  int error = eastLight - westLight;

  // 3. Adjust: Rotate toward brighter side if error exceeds deadband
  if (abs(error) > ERROR_THRESHOLD) {
    if (error > 0 && currentAngle < MAX_ANGLE) {
      currentAngle++;
    } else if (error < 0 && currentAngle > MIN_ANGLE) {
      currentAngle--;
    }
    trackerServo.write(currentAngle);
  }

  // Telemetry output for serial debugging
  Serial.print("East (A0): "); Serial.print(eastLight);
  Serial.print(" | West (A1): "); Serial.print(westLight);
  Serial.print(" | Angle: "); Serial.println(currentAngle);

  delay(STEP_DELAY_MS);
}
