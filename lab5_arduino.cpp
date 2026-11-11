const int outputPin = 9;
const int inputPin = A0;

void setup() {
  Serial.begin(115200);
  pinMode(outputPin, OUTPUT);

  Serial.println("time_ms,adc");
  tone(outputPin, 120);
}

void loop() {
  unsigned long time_us = micros();
  int adc = analogRead(inputPin);

  Serial.print(time_us / 1000.0, 3);
  Serial.print(",");
  Serial.println(adc);

  delay(1);
}
