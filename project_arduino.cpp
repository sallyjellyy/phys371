const byte OUTPUT_PIN = 10;
const byte CAPACITOR_PIN = A0;
const uint16_t POINTS = 256;
const byte BLOCKS = 4;
const unsigned long SAMPLE_US = 500UL;

unsigned long sampleTimes[POINTS];
uint16_t sampleWords[POINTS];

void recordSquareWave(unsigned int frequencyHz) {
  noTone(OUTPUT_PIN);
  digitalWrite(OUTPUT_PIN, LOW);
  Serial.print(F("# frequency_Hz="));
  Serial.println(frequencyHz);
  Serial.println(F("# Starting square wave; waiting 2 seconds"));
  Serial.flush();

  const unsigned long toneStartUs = micros();
  tone(OUTPUT_PIN, frequencyHz);
  delay(2000);
  Serial.println(F("block,time_us,adc,input_high"));

  for (byte block = 1; block <= BLOCKS; ++block) {
    Serial.flush();
    unsigned long nextSampleUs = micros();

    for (uint16_t i = 0; i < POINTS; ++i) {
      while ((long)(micros() - nextSampleUs) < 0) {
      }
      nextSampleUs += SAMPLE_US;
      sampleTimes[i] = micros() - toneStartUs;
      const bool inputHigh = digitalRead(OUTPUT_PIN) == HIGH;
      const uint16_t adc = analogRead(CAPACITOR_PIN);
      sampleWords[i] = adc | (inputHigh ? 0x8000U : 0U);
    }

    for (uint16_t i = 0; i < POINTS; ++i) {
      Serial.print(block);
      Serial.print(',');
      Serial.print(sampleTimes[i]);
      Serial.print(',');
      Serial.print(sampleWords[i] & 0x03FFU);
      Serial.print(',');
      Serial.println((sampleWords[i] & 0x8000U) ? 1 : 0);
    }
  }

  noTone(OUTPUT_PIN);
  digitalWrite(OUTPUT_PIN, LOW);
  Serial.println(F("# DONE. Save the full run. Send a or b to repeat."));
}

void setup() {
  pinMode(OUTPUT_PIN, OUTPUT);
  digitalWrite(OUTPUT_PIN, LOW);
  pinMode(CAPACITOR_PIN, INPUT);
  Serial.begin(115200);
  Serial.println(F("# Ready. Send a for 32 Hz or b for 60 Hz."));
}

void loop() {
  if (Serial.available() > 0) {
    const char command = Serial.read();
    if (command == 'a' || command == 'A') {
      recordSquareWave(32);
    } else if (command == 'b' || command == 'B') {
      recordSquareWave(60);
    }
  }
}
