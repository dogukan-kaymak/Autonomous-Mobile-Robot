#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>
#include <DHT.h>

class RobotSensors {
private:
    DHT* dht; // DHT object pointer
    
    // helpers
    float readSharp(int channel);
    float readUltrasonic(int trigBit, int echoPin);
    float readLipoVoltage(int channel);
    
public:
    // sensors data
    float distFront;
    float distRight;
    float distLeft;
    float temperature;
    float lipo_voltage;
    

    void init();
    void readAll();
};

#endif