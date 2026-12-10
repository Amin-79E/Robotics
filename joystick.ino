#define VRX_PIN A0
#define VRY_PIN A1
#define SW_PIN 2

void setup(){

  Serial.begin(115200);
  pinMode(SW_PIN, INPUT_PULLUP);
  Serial.println("Ready.");
}

void loop(){

  int xValue = analogRead(VRX_PIN) - 511;
  int yValue = -1 * (analogRead(VRY_PIN) - 511);
  int buttonState = digitalRead(SW_PIN);

  Serial.println("axis x");
  Serial.println(xValue);
  Serial.println("axis y");
  Serial.println(yValue);

  if(buttonState == LOW){
    Serial.println("Pressed");
  }
  else{
    Serial.println("Not pressed");
  }

  delay(500); 
}
