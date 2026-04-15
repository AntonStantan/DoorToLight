void setup() {
  Serial.begin(115200);
  // INPUT_PULLUP prevents the pin from "floating" and giving random readings
  pinMode(4, INPUT_PULLUP);
}

void loop() {
  int proximity = digitalRead(REED_PIN);

  if (proximity == LOW) {
    Serial.println("🧲 Magnet Detected! (Switch Closed)");
  } else {
    Serial.println("... No magnet. (Switch Open)");
  }

  delay(100); // Small delay to keep the serial monitor readable
}