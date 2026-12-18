#include<Stepper.h>

const int stepsPerRevolution = 2048;

Stepper motor(stepsPerRevolution, 8, 10, 9, 11);

void setup() {
  motor.setSpeed(15); //RPM

}

void loop() {
  motor.step(stepsPerRevolution);
  delay(2000);

  motor.step(-stepsPerRevolution);
  delay(2000);

}
