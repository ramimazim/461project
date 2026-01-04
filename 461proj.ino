#include <Servo.h>

// --- Sensor pins (unchanged) ---
// Front Sensor (sonar 1)
const int FRONT_TRIG = A4;
const int FRONT_ECHO = A3;

// Back Sensor (sonar 2)\
const int BACK_TRIG  = A2;
const int BACK_ECHO  = A1;

// Soil capacitive sensor
const int SOIL_PIN   = A5;   // AOUT from capacitive soil sensor

// Ultrasonic timing
const unsigned long TIMEOUT_US = 25000;

// Soil calibration (update with your measured values)
const int SOIL_DRY  = 170;   // sensor value in dry air/soil
const int SOIL_WET  = 200;   // sensor value in water/fully wet soil

// --- Servo on L293D shield ---
Servo myServo;
const int SERVO_PIN = 10;    // Servo header on L293D shield (use 9 if on SERVO2)

void setup() {
  Serial.begin(9600);

  // Ultrasonic sensor pins
  pinMode(FRONT_TRIG, OUTPUT);
  pinMode(FRONT_ECHO, INPUT);
  pinMode(BACK_TRIG,  OUTPUT);
  pinMode(BACK_ECHO,  INPUT);

  // Soil sensor pin
  pinMode(SOIL_PIN, INPUT);

  digitalWrite(FRONT_TRIG, LOW);
  digitalWrite(BACK_TRIG,  LOW);

  // Attach servo and move once to fixed angle (e.g. 90°)
  myServo.attach(SERVO_PIN);
  myServo.write(90);   // adjust angle if you want different fixed position

  Serial.println("System Initialized: Dual Ultrasonic + Soil + Servo (fixed)");
}

void loop() {
  // --- Read sensors ---
  int backDist  = readUltrasonic(BACK_TRIG,  BACK_ECHO);
  delay(20);
  int frontDist = readUltrasonic(FRONT_TRIG, FRONT_ECHO);
  delay(20);

  int soilRaw = analogRead(SOIL_PIN);

  // Map RAW value to 0–100% (0 = completely dry, 100 = completely wet)
  // Note: SOIL_DRY > SOIL_WET for capacitive sensors, so map accordingly.
  int soilPercent = map(soilRaw, SOIL_DRY, SOIL_WET, 0, 100);
  soilPercent = constrain(soilPercent, 0, 100);  // clamp output [0,100]

  // --- Single-line output ---
  Serial.print("Front: ");
  Serial.print(frontDist);
  Serial.print(" cm | Back: ");
  Serial.print(backDist);
  Serial.print(" cm | SoilRaw: ");
  Serial.print(soilRaw);
  Serial.print(" | Soil%: ");
  Serial.println(soilPercent);

  delay(200);
}

// --- Helper for ultrasonic ---

int readUltrasonic(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, TIMEOUT_US);
  if (duration == 0) {
    return -1;
  }
  int distance = duration * 0.034 / 2;
  return distance;
}
