#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
Servo gateServo;

int trigPin = 3;
int echoPin = 2;

long duration;
int distance;

void setup() 
{
  lcd.init();
  lcd.backlight();

  Serial.begin(9600);

  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);

  gateServo.attach(13);

  lcd.setCursor(0, 0);
  lcd.print("Smart Gate");
  lcd.setCursor(0, 1);
  lcd.print("Ready...");
  delay(2000);
  lcd.clear();
}

void loop() 
{
  // Ultrasonic trigger
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.01723;

  Serial.println(distance);

  // Line 1: Distance
  lcd.setCursor(0, 0);
  lcd.print("Dist: ");
  lcd.print(distance);
  lcd.print(" cm   "); // clears old values

  // Line 2: Gate status
  lcd.setCursor(0, 1);

  if (distance <= 20) {
    gateServo.write(100);
    lcd.print("Gate OPEN  ");
  } else {
    gateServo.write(180);
    lcd.print("Gate CLOSED");
  }

  delay(200);
}