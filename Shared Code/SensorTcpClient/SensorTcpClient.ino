#include <ESP8266WiFi.h>

const char* ssid     = "RasPiSpot";
const char* password = "Mechatronics402";

IPAddress server(192,168,1,37);

WiFiClient client;

void setup() {
  Serial.begin(9600);
  delay(10);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void loop() {
  
  
  if(!client.connected())
  {
    client.connect(server,5000);
  }

  if(Serial.available()){
    size_t len = Serial.available();
    uint8_t sbuf[len];
    Serial.readBytes(sbuf, len);
    //bello is a broadcast to all clients
    if (client.connected()){
      client.write(sbuf, len);
    }
  }

  if(client.available() && client.connected()){
    while(client.available()) Serial.write(client.read());
    //you can reply to the client here
  }
}
