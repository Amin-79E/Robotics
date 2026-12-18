#include<Servo.h>
#include<math.h>
#define VRX_PIN A0
#define VRY_PIN A1
#define SW_PIN 2

Servo myServo;
int angle = 0;

void setup(){
  myServo.attach(9);
  Serial.begin(115200);
  pinMode(SW_PIN, INPUT_PULLUP);
  Serial.println("Ready.");
}

void loop(){

  int xValue = analogRead(VRX_PIN) - 511;
  int yValue = -1 * (analogRead(VRY_PIN) - 511);
  int buttonState = digitalRead(SW_PIN);
  int i;

  Serial.println("axis x");
  Serial.println(xValue);
  Serial.println("axis y");
  Serial.println(yValue);

  angle = ((xValue + yValue))/13;
  Serial.println(angle);

  if (angle > 80) {
    angle = 80;
  }
  if (angle < 0) {
    angle = -1* angle;
  }
  
 for(int i = 0; i <= angle; i++){
    myServo.write(i);
    
  }  

  if(buttonState == LOW){
    Serial.println("Pressed");
  }
  else{
    Serial.println("Not pressed");
  }

  delay(700); 
}
