#ifndef IMUMANAGER_H
#define IMUMANAGER_H

#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Wire.h>

class IMUManager {
private:
    Adafruit_MPU6050 mpu;
public:
    void init();
    char getCommand(uint8_t &speed);  // Komut + eğime göre hız
    void getReadings(float &x, float &y);
};
#endif