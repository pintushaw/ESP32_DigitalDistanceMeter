
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

#define TRIG_PIN 23
#define ECHO_PIN 19
#define MAX_DISTANCE 100.0

// Change to 0x3F if required
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  // Initialize I2C
  Wire.begin(21, 22);

  // Initialize LCD
  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("DigitalLab");
  lcd.setCursor(0, 1);
  lcd.print("Distance Meter");

  delay(2000);
  lcd.clear();
}

void loop() {

  // Send ultrasonic trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  // Read Echo pulse duration in microseconds
  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  lcd.setCursor(0, 0);
  lcd.print("Distance Meter ");

  lcd.setCursor(0, 1);

  if (duration == 0) {
    Serial.println("No Echo received");
    lcd.setCursor(0, 1);
    lcd.print("No Echo         ");
  }
  else {
    float distance = duration * 0.0343 / 2;

     if (distance > MAX_DISTANCE) {
      Serial.println("Out of Range");

      lcd.setCursor(0, 1);
      lcd.print("Out of Range    ");
    }
    else {
      Serial.print("Distance: ");
      Serial.print(distance, 1);
      Serial.println(" cm");

      lcd.setCursor(0, 1);
      lcd.print("Distance: ");
      lcd.print(distance, 1);
      lcd.print(" cm  ");
    }
  }

  delay(500);
}
