#include "IMUManager.h"

void IMUManager::init() {
    if (!mpu.begin()) {
        Serial.println("MPU6050 Not Found!");
       return;
    }
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
}


char IMUManager::getCommand(uint8_t &speed) {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);
    
    float ax = a.acceleration.x;
    float ay = a.acceleration.y;
    
    // Thresholds
    float threshold = 2.5;
    
    // Fixed speed
    const uint8_t FIXED_SPEED = 50;
    speed = FIXED_SPEED;
    
    float absX = abs(ax);
    float absY = abs(ay);
    
    // Check if any axis exceeds threshold
    bool xActive = absX > threshold;
    bool yActive = absY > threshold;
    
    // No movement if both below threshold
    if (!xActive && !yActive) {
        speed = 0;
        return 'S';
    }
    
    // If only X active OR X is significantly larger -> Left/Right
    if (xActive && (!yActive || absX > absY + 1.0)) {
        if (ax < 0) return 'L';
        else return 'R';
    }
    
    // Otherwise -> Forward/Backward
    if (ay > 0) return 'F';
    else return 'B';
}


void IMUManager::getReadings(float &x, float &y) {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);
    
    x = a.acceleration.x;
    y = a.acceleration.y;
}