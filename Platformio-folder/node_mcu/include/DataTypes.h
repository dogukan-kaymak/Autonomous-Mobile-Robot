#ifndef DATATYPES_H
#define DATATYPES_H

#include <Arduino.h>

enum RobotMode { mode_ready = 0, mode_manuel = 1, mode_auto = 2 };

// NodeMCU to ESP-01 command package
typedef struct struct_command_package {
  char command;
  uint8_t speed; // 0-255 hız değeri (eğime göre)
} struct_command_package;

//  ESP-01 to NodeMCU sensor package
typedef struct struct_sensor_package {
  float temperature;
  float left_sharp_distance;
  float right_sharp_distance;
  float front_ultrasonic_distance;
  float lipo_voltage;
} struct_sensor_package;

#endif