#ifndef MOTORS_H
#define MOTORS_H

#include <Arduino.h>

class RobotMotors{
public:
    void init();
    void drive(int left_speed, int right_speed);
    void brake();
    void coast();
    void rotateClockwise(int speed);

};

#endif 

