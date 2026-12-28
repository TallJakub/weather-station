#include <Arduino.h>
#include "wifi_connectivity.h"
#include "setup_website.h"

void setup(){
  Serial.begin(115200);
  delay(2500);

  Serial.println("Hello World z WEMOS ESP32 v1.0.0!");
}

void loop(){
  check_wifi_connectivity();
  setup_server();
  handle_server();
  //Serial.println("Dziala...");
  //delay(2000);
}
