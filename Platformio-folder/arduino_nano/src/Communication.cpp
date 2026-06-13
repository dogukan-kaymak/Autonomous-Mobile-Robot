#include "Communication.h"

void RobotCommunication::init(long baudRate) {
  // Start UART
  Serial.begin(baudRate);
}

// Static buffer for line reading
static char rxBuffer[16];
static uint8_t rxIndex = 0;

char RobotCommunication::readCommand(uint8_t &speed) {
  // Format: "command,speed\n" e.g.: "F,120\n"

  char lastCmd = 0;
  uint8_t lastSpd = 0;

  // Read all available data into buffer, process complete lines
  while (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '\n' || c == '\r') {
      // End of line - process buffer
      if (rxIndex >= 3) {
        rxBuffer[rxIndex] = '\0';

        // Parse: "F,120"
        if (rxBuffer[1] == ',') {
          lastCmd = rxBuffer[0];
          lastSpd = 0;

          // Parse number after comma
          for (uint8_t i = 2; i < rxIndex; i++) {
            if (rxBuffer[i] >= '0' && rxBuffer[i] <= '9') {
              lastSpd = lastSpd * 10 + (rxBuffer[i] - '0');
            }
          }
        }
      }
      rxIndex = 0; // Reset for next line
    } else if (rxIndex < 15) {
      rxBuffer[rxIndex++] = c;
    }
  }

  if (lastCmd != 0) {
    speed = lastSpd;
    lastSpeed = lastSpd;
    return lastCmd;
  }

  return 0;
}

void RobotCommunication::sendSensorData(float temp, float left_sharp_distance,
                                        float right_sharp_distance,
                                        float front_ultrasonic_distance,
                                        float lipo_voltage) {
  // Format: "temp,left,right,front,voltage\n"
  Serial.print(temp);
  Serial.print(",");
  Serial.print(left_sharp_distance);
  Serial.print(",");
  Serial.print(right_sharp_distance);
  Serial.print(",");
  Serial.print(front_ultrasonic_distance);
  Serial.print(",");
  Serial.println(lipo_voltage);
}