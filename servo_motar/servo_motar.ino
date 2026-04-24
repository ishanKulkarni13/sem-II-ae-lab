
// C++ code
//
#include <Servo.h>

int Ultrasensor = 0;

long readUltrasonicDistance(int triggerPin, int echoPin)
{
  pinMode(triggerPin, OUTPUT);  // Clear the trigger
  digitalWrite(triggerPin, LOW);
  delayMicroseconds(2);
  // Sets the trigger pin to HIGH state for 10 microseconds
  digitalWrite(triggerPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(triggerPin, LOW);
  pinMode(echoPin, INPUT);
  // Reads the echo pin, and returns the sound wave travel time in microseconds
  return pulseIn(echoPin, HIGH);
}

Servo servo_13;

void setup()
{
  Serial.begin(9600);
  servo_13.attach(13, 500, 2500);
}

void loop()
{
  Ultrasensor = 0.01723 * readUltrasonicDistance(3, 2);
  Serial.println(Ultrasensor);
  if (Ultrasensor <= 20) {
    servo_13.write(100);
  } else {
    servo_13.write(180);
  }
  delay(20); // Delay a little bit to improve simulation performance
}