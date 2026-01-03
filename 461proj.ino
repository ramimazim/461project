/*
 * Dual Ultrasonic Sensor Obstacle Direction + Low-Level-Trigger Buzzer
 * - Obstacle ahead  -> FRONT LED ON, buzzer ON (LOW), BACK LED OFF.
 * - Obstacle behind -> BACK LED ON,  buzzer ON (LOW), FRONT LED OFF.
 * - No obstacle     -> All LEDs OFF, buzzer OFF (HIGH).
 */

// --- Pin Definitions ---
// Front Sensor
const int FRONT_TRIG = 9;
const int FRONT_ECHO = 10;

// Back Sensor
const int BACK_TRIG = 11;
const int BACK_ECHO = 12;

// Indicator LEDs
const int FRONT_LED = 6;  // Lights when obstacle is in FRONT
const int BACK_LED  = 5;  // Lights when obstacle is at BACK

// Buzzer (LOW-level trigger)
const int BUZZER_PIN = 7; // I/O pin of buzzer module

// --- Configuration ---
const int THRESHOLD_DIST = 15;          // Obstacle threshold in centimeters
const unsigned long TIMEOUT_US = 25000; // 25 ms timeout for pulseIn

void setup() {
  Serial.begin(9600);

  // Sensor pins
  pinMode(FRONT_TRIG, OUTPUT);
  pinMode(FRONT_ECHO, INPUT);
  pinMode(BACK_TRIG,  OUTPUT);
  pinMode(BACK_ECHO,  INPUT);

  // LED pins
  pinMode(FRONT_LED, OUTPUT);
  pinMode(BACK_LED,  OUTPUT);

  // Buzzer pin
  pinMode(BUZZER_PIN, OUTPUT);

  // Ensure all outputs start OFF
  digitalWrite(FRONT_TRIG, LOW);
  digitalWrite(BACK_TRIG,  LOW);
  digitalWrite(FRONT_LED,  LOW);
  digitalWrite(BACK_LED,   LOW);
  digitalWrite(BUZZER_PIN, HIGH); // HIGH = buzzer OFF (low-level trigger)

  Serial.println("System Initialized: Autonomous Navigation Logic Started");
}

void loop() {
  int backDist  = readUltrasonic(BACK_TRIG,  BACK_ECHO);
  delay(30);
  int frontDist = readUltrasonic(FRONT_TRIG, FRONT_ECHO);
  delay(30);

  Serial.print("Back: ");
  Serial.print(backDist);
  Serial.print(" cm  |  Front: ");
  Serial.print(frontDist);
  Serial.println(" cm");

  // Back obstacle -> BACK LED ON, buzzer ON (LOW), FRONT LED OFF
  if (backDist > 0 && backDist < THRESHOLD_DIST) {
    obstacleBack();
    Serial.print("OBSTACLE BEHIND (");
    Serial.print(backDist);
    Serial.println(" cm)");
  }
  // Front obstacle -> FRONT LED ON, buzzer ON (LOW), BACK LED OFF
  else if (frontDist > 0 && frontDist < THRESHOLD_DIST) {
    obstacleFront();
    Serial.print("OBSTACLE AHEAD (");
    Serial.print(frontDist);
    Serial.println(" cm)");
  }
  // No obstacle close -> everything OFF
  else {
    clearObstacles();
  }
}

// --- Helper Functions ---

int readUltrasonic(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, TIMEOUT_US);
  if (duration == 0) {
    return -1; // no echo
  }

  int distance = duration * 0.034 / 2;
  return distance;
}

// Obstacle in front: FRONT LED ON, buzzer ON (LOW), BACK LED OFF
void obstacleFront() {
  digitalWrite(FRONT_LED, HIGH);
  digitalWrite(BACK_LED,  LOW);
  digitalWrite(BUZZER_PIN, LOW);  // LOW = buzzer ON (low-level trigger)
}

// Obstacle at back: BACK LED ON, buzzer ON (LOW), FRONT LED OFF
void obstacleBack() {
  digitalWrite(FRONT_LED, LOW);
  digitalWrite(BACK_LED,  HIGH);
  digitalWrite(BUZZER_PIN, LOW);  // LOW = buzzer ON
}

// No obstacle: LEDs OFF, buzzer OFF (HIGH)
void clearObstacles() {
  digitalWrite(FRONT_LED, LOW);
  digitalWrite(BACK_LED,  LOW);
  digitalWrite(BUZZER_PIN, HIGH); // HIGH = buzzer OFF
}
