#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Hello World z WEMOS ESP32 v1.0.0!");
}

void loop() {
  Serial.println("Dziala...");
  delay(2000);
}
