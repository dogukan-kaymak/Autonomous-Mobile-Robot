#include <ESP8266WiFi.h>

// WiFi Credentials
const char *ssid = "YOUR_WIFI_NAME";
const char *password = "YOUR_WIFI_PASSWORD";

// TCP Server (NodeMCU) Configuration
// NOTE: Update this IP after NodeMCU server starts and displays its IP!
IPAddress serverIP(192, 168, 1, 46); // NodeMCU server IP
const uint16_t serverPort = 5000;

// TCP Client
WiFiClient client;

// Connection status
bool connected = false;
unsigned long lastReconnectAttempt = 0;
const unsigned long reconnectInterval = 5000; // 5 seconds

// Data structures (same as before for compatibility)
typedef struct struct_command_package {
  char command;
  uint8_t speed;
  } struct_command_package;

typedef struct struct_sensor_package {
  float temperature;
  float left_sharp_distance;
  float right_sharp_distance;
  float front_ultrasonic_distance;
  float lipo_voltage;
} struct_sensor_package;

struct_command_package incoming_command = {'S', 0};
struct_sensor_package outgoing_sensor;

// Function to connect to TCP server
bool connectToServer() {
  Serial.println("Connecting to server...");

  if (client.connect(serverIP, serverPort)) {
    Serial.println("Connected to NodeMCU server!");
    connected = true;
    return true;
  } else {
    Serial.println("Connection failed");
    connected = false;
    return false;
  }
}

void setup() {
  Serial.begin(9600); // Match Arduino Nano baud rate

  // Connect to WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connected!");
  Serial.println(WiFi.localIP());

  // First connection attempt
  connectToServer();
}

void loop() {
  // Check connection status
  if (!client.connected()) {
    connected = false;

    // Reconnect logic
    unsigned long now = millis();
    if (now - lastReconnectAttempt > reconnectInterval) {
      lastReconnectAttempt = now;
      connectToServer();
    }

    // If not connected, just read/discard serial data to prevent buffer
    // overflow
    while (Serial.available()) {
      Serial.read();
    }
    return;
  }

  // Connection is active
  connected = true;

if (client.available()) {
  String cmdLine = client.readStringUntil('\n');
  cmdLine.trim();
  
  if (cmdLine.length() > 0) {
    // Parse "F,120" formatı
    int commaIndex = cmdLine.indexOf(',');
    incoming_command.command = cmdLine.charAt(0);
    
    if (commaIndex > 0) {
      incoming_command.speed = cmdLine.substring(commaIndex + 1).toInt();
    } else {
      incoming_command.speed = 100; // Varsayılan
    }
    
    // Arduino'ya gönder
    Serial.print(incoming_command.command);
    Serial.print(',');
    Serial.println(incoming_command.speed);
  }
}

  // === Send sensor data to NodeMCU (Serial → TCP) ===
  static String sensorBuffer = "";
  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '\n') {
      // Complete line received, send to NodeMCU
      if (sensorBuffer.length() > 0) {
        client.println(sensorBuffer); // Send CSV line
        sensorBuffer = "";
      }
    } else if (sensorBuffer.length() < 100) {
      sensorBuffer += c;
    }
  }

  // Small delay to prevent overwhelming the connection
  delay(10);
}