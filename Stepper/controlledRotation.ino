#include<Stepper.h>

const int stepsPerRevolution = 1;

Stepper motor(stepsPerRevolution, 8, 10, 9, 11);
#define VRX_PIN A0



void setup(){
  motor.setSpeed(10); //RPM
  Serial.begin(115200);
  
}

void loop(){

  int xValue = analogRead(VRX_PIN);
  Serial.println("axis x");
  Serial.println(xValue);

  //float angle = xValue * 30.0 / 1021.0;
  //Serial.println(angle);

  if(xValue > 600 ){
    motor.step(stepsPerRevolution);
  }

  if(xValue < 400 ){
    motor.step(-stepsPerRevolution);
  }

}
