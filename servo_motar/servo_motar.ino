

#include<Servo.h>
int ServoPin = 9;
Servo myServo;
const int buttonPin = 2;
int val;
int buttonState = 0;
int led1 = 3;
int led2 = 4;

void setup()
{
  myServo.attach(ServoPin);
  pinMode(buttonPin, INPUT);
  pinMode(led1, OUTPUT); //setup LED1 as an output
  pinMode(led2, OUTPUT); //setup LED2 as an output
}

void loop()
{
   buttonState = digitalRead(buttonPin);
   if (buttonState == HIGH) {
      val = 180;
     digitalWrite(led1,HIGH);
    digitalWrite(led2,LOW);
   }
   else {
    val = 0;
    digitalWrite(led2,HIGH);
    digitalWrite(led1,LOW);
   }

   myServo.write(val);
   delay(15);
}