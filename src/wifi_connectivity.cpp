#include "wifi_connectivity.h"

ulong last_wifi_connection_attempt = 0;

void check_wifi_connectivity()
{
  if(WiFi.status() == WL_CONNECTED)
  {
    return;
  }

  if(millis() - last_wifi_connection_attempt < 60000 && last_wifi_connection_attempt != 0)
  {
    return;
  }

  last_wifi_connection_attempt = millis();

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("\nConnecting");

  for(int i = 0; i < 10; i++)
  {
    if(WiFi.status() != WL_CONNECTED)
    {
      Serial.print(".");
      delay(1000);
    }
  }
  if(WiFi.status() == WL_CONNECTED)
  {
    Serial.print("\nSuccesfully connected!");
    Serial.print("Local ip: ");
    Serial.println(WiFi.localIP());
    Serial.print("Mac address: ");
    Serial.println(WiFi.macAddress());
  }
  else
  {
    WiFi.disconnect();
    Serial.println("WiFi connection attempt failed, retrying in 60 seconds...");
  }
}