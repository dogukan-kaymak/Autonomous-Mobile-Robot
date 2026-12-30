#include <Arduino.h>
#include <ESP8266WiFi.h>

#include "DataTypes.h"
#include "DisplayManager.h"
#include "IMUManager.h"
#include "SwitchManager.h"

// Pin Definitions
#define pin_switch_up 14   // D5 (Manuel Mod)
#define pin_switch_down 12 // D6 (Oto Mod)
#define I2C_adress 0x3C

// WiFi Credentials
const char *ssid = "YOUR_WIFI_NAME";
const char *password = "YOUR_WIFI_PASSWORD";

// TCP Server
WiFiServer server(5000);
WiFiClient client;

// Managers
DisplayManager display;
IMUManager sensor;
SwitchManager buton;

// Data Packages
struct_command_package outgoing_package;
struct_sensor_package incoming_package;

// Connection status
bool clientConnected = false;
String serverIP = "";

// IMU readings
float imu_x = 0;
float imu_y = 0;

void setup() {
  Serial.begin(115200);
  Wire.begin(); // D1=SCL, D2=SDA

  display.init(I2C_adress);
  sensor.init();
  buton.init(pin_switch_up, pin_switch_down);

  // Connect to WiFi
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  // Show connecting message on display
  display.clearDisplay();
  display.setCursor(0, 0);
  display.println("Connecting WiFi...");
  display.render();

  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  serverIP = WiFi.localIP().toString();

  // Start TCP Server
  server.begin();
  Serial.println("TCP Server started on port 5000");

  // Display server IP on OLED (for 3 seconds)
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Server Started!");
  display.setCursor(0, 16);
  display.print("IP: ");
  display.println(serverIP);
  display.setCursor(0, 32);
  display.println("Waiting for robot");
  display.setCursor(0, 48);
  display.println("to connect...");
  display.render();
  delay(3000);

  Serial.println("SETUP COMPLETE");
}

void loop() {
  // Check for new client connections
  if (!client || !client.connected()) {
    client = server.accept(); // Updated from deprecated available()
    if (client) {
      Serial.println("Client connected!");
      clientConnected = true;
    } else {
      clientConnected = false;
    }
  } else {
    clientConnected = true;
  }

  // Get current mode from switches
  RobotMode currentMode = buton.getMode();
  char commandToSend = 'S';
  uint8_t speedToSend = 0;
  String statusMsg = "STOPPING";

  // Read IMU
  sensor.getReadings(imu_x, imu_y);

  // Determine command based on mode
  switch (currentMode) {
  case mode_ready:
    commandToSend = 'S';
    speedToSend = 0;
    statusMsg = "STOPPING";
    break;

  case mode_manuel:
    commandToSend = sensor.getCommand(speedToSend);

    if (commandToSend == 'F')
      statusMsg = "FORWARD ";
    else if (commandToSend == 'B')
      statusMsg = "BACKWARD";
    else if (commandToSend == 'L')
      statusMsg = "LEFT    ";
    else if (commandToSend == 'R')
      statusMsg = "RIGHT   ";
    else if (commandToSend == 'S')
      statusMsg = "STOPPING";
    break;

  case mode_auto:
    commandToSend = 'A';
    statusMsg = "MAZE SOLVING";
    break;
  }

  // Send command to robot via TCP (if connected)
  if (clientConnected && client.connected()) {
    String cmd = String(commandToSend) + "\n";
    client.print(cmd);

    // Receive sensor data from robot
    if (client.available()) {
      String sensorLine = client.readStringUntil('\n');

      // Parse CSV: "temp,left,right,front,voltage"
      int idx1 = sensorLine.indexOf(',');
      int idx2 = sensorLine.indexOf(',', idx1 + 1);
      int idx3 = sensorLine.indexOf(',', idx2 + 1);
      int idx4 = sensorLine.indexOf(',', idx3 + 1);

      if (idx1 > 0 && idx2 > 0 && idx3 > 0 && idx4 > 0) {
        incoming_package.temperature = sensorLine.substring(0, idx1).toFloat();
        incoming_package.left_sharp_distance =
            sensorLine.substring(idx1 + 1, idx2).toFloat();
        incoming_package.right_sharp_distance =
            sensorLine.substring(idx2 + 1, idx3).toFloat();
        incoming_package.front_ultrasonic_distance =
            sensorLine.substring(idx3 + 1, idx4).toFloat();
        incoming_package.lipo_voltage =
            sensorLine.substring(idx4 + 1).toFloat();
      }
    }
  }

  // Update display
  display.update(currentMode, statusMsg, serverIP, incoming_package.temperature,
                 incoming_package.left_sharp_distance,
                 incoming_package.right_sharp_distance,
                 incoming_package.front_ultrasonic_distance,
                 incoming_package.lipo_voltage, imu_x, imu_y);

  delay(20); // 20ms loop time for better response
}
