#define TRIG_PIN 23
#define ECHO_PIN 19

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  Serial.println("DigitalLab - ESP32 Distance Meter");
  Serial.println("--------------------------------");
}

void loop() {
  // Send ultrasonic trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Measure echo duration
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);
  
  Serial.print("Echo duration: ");
  Serial.print(duration);
  Serial.print(" micro second");
  if (duration == 0) {
    Serial.println("No object detected");
  } else {
    float distance = duration * 0.0343 / 2;

    Serial.print(" | Distance: ");
    Serial.print(distance, 1);
    Serial.println(" cm");
  }

  delay(500);
}