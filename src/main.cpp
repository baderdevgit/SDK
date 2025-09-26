#include <Arduino.h>
#include <ESP32Servo.h>

Servo myServo;
bool atZero = true;  // Tracks current servo position (starts at 0°)

void zeroto180() {
  if (atZero) {
    Serial.println("Moving servo from 0° to 180°...");
    for (int pos = 0; pos <= 180; pos++) {
      myServo.write(pos);
      delay(15);
    }
    atZero = false;
  } else {
    Serial.println("Moving servo from 180° to 0°...");
    for (int pos = 180; pos >= 0; pos--) {
      myServo.write(pos);
      delay(15);
    }
    atZero = true;
  }
  Serial.println("Done!");
}

void ninty() {
  Serial.println("Moving servo to 90°...");
  myServo.write(90);
  atZero = false; // We are no longer at 0°
  Serial.println("Done!");
}

void setup() {
  Serial.begin(115200);
  myServo.attach(13);
  myServo.write(0);
  Serial.println("Press 'd' to toggle servo between 0° and 180°");
  Serial.println("Press 'F' to move servo to 90°");
}

void loop() {
  if (Serial.available() > 0) {
    char input = Serial.read();

    if (input == 'd' || input == 'D') {
      zeroto180();
    } 
    else if (input == 'f' || input == 'F') {
      ninty();
    }
  }
}
