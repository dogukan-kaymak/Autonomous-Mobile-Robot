#ifndef COMMUNICATION_H
#define COMMUNICATION_H

#include <Arduino.h>

class RobotCommunication {
public:
  uint8_t lastSpeed; // Son alınan hız değeri

  void init(long baudRate);

  char readCommand(uint8_t &speed); // Komut + hız okuma

  void sendSensorData(float temp, float left_sharp_distance,
                      float right_sharp_distance,
                      float front_ultrasonic_distance, float lipo_voltage);
};

#endif