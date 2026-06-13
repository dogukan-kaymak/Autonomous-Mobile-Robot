#ifndef DISPLAYMANAGER_H
#define DISPLAYMANAGER_H
#include "DataTypes.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <Wire.h>

class DisplayManager {
private:
  Adafruit_SH1106G *display;

public:
  DisplayManager();
  void init(uint8_t address);
  void update(RobotMode mode, String statusMsg, String serverIP, float temp,
              float left_sharp_distance, float right_sharp_distance,
              float front_ultrasonic_distance, float lipo_voltage, float imuX,
              float imuY);

  // Helper methods for direct display control (for setup messages)
  void clearDisplay();
  void setCursor(int x, int y);
  void println(String text);
  void print(String text);
  void render();
  void setTextSize(uint8_t size);
};
#endif