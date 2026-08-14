#define BLYNK_TEMPLATE_ID "TMPLxxxxxx"
#define BLYNK_TEMPLATE_NAME "Smart Dustbin"
#define BLYNK_AUTH_TOKEN "YOUR_BLYNK_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <ESP32Servo.h>

#define LID_TRIG 4
#define LID_ECHO 5
#define LVL_TRIG 18
#define LVL_ECHO 19
#define SERVO_PIN 21
#define BUZZER_PIN 22
#define RED_LED 23
#define GREEN_LED 32

#define BIN_HEIGHT 30
#define FULL_THRESHOLD 85

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

Servo lidServo;

void setup() {
  Serial.begin(115200);
  
  pinMode(LID_TRIG, OUTPUT);
  pinMode(LID_ECHO, INPUT);
  pinMode(LVL_TRIG, OUTPUT);
  pinMode(LVL_ECHO, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);

  lidServo.attach(SERVO_PIN);
  lidServo.write(0);

  WiFi.begin(ssid, pass);
  Blynk.config(BLYNK_AUTH_TOKEN);
}

long getDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return 400;
  return (duration * 0.0343) / 2;
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    Blynk.run();
  }

  long lidDistance = getDistance(LID_TRIG, LID_ECHO);
  long lvlDistance = getDistance(LVL_TRIG, LVL_ECHO);

  Serial.print("Lid Distance: ");
  Serial.print(lidDistance);
  Serial.print(" cm | Level Distance: ");
  Serial.print(lvlDistance);
  Serial.println(" cm");

  if (lidDistance > 0 && lidDistance < 20) {
    lidServo.write(90);
    delay(3000);
  } else {
    lidServo.write(0);
  }

  int fillLevel = BIN_HEIGHT - lvlDistance;
  if (fillLevel < 0) fillLevel = 0;
  int fillPercentage = (fillLevel * 100) / BIN_HEIGHT;
  if (fillPercentage > 100) fillPercentage = 100;

  if (WiFi.status() == WL_CONNECTED) {
    Blynk.virtualWrite(V1, fillPercentage);
  }

  if (fillPercentage >= FULL_THRESHOLD) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);
    digitalWrite(BUZZER_PIN, HIGH);
  } else {
    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(BUZZER_PIN, LOW);
  }

  delay(200);
}