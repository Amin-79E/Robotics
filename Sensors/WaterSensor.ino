int WATER;
int LED= 13;
int SensorPin = A0;

void setup() {
   Serial.begin(9600);
   pinMode(13, OUTPUT);

}

void loop() {
  WATER = analogRead(SensorPin);

  Serial.println(WATER);

  if(WATER > 200){
    digitalWrite(LED, HIGH);
  }
  else{
    digitalWrite(LED, LOW);
  }

  delay(500);

}
