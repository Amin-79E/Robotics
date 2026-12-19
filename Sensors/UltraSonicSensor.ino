int DISTANCE;
int LED = 13;
int TrigPin = 9;
int EchoPin = 10;
int THRESHOLD = 10;  // placeholder in cm: replace with your own measured value

void setup() {
  Serial.begin(9600);
  pinMode(LED, OUTPUT);
  pinMode(TrigPin, OUTPUT);
  pinMode(EchoPin, INPUT);
}

void loop() {
  // send a 10 microsecond pulse
  digitalWrite(TrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(TrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(TrigPin, LOW);

  // time the echo and convert to cm
  long duration = pulseIn(EchoPin, HIGH, 30000);
  DISTANCE = duration * 0.034 / 2;

  Serial.println(DISTANCE);

  if (DISTANCE > 0 && DISTANCE < THRESHOLD) {
    digitalWrite(LED, HIGH);   // water is close to the sensor: level high
  } else {
    digitalWrite(LED, LOW);
  }

  delay(500);
}
