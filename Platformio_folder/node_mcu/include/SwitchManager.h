#ifndef SWITCHMANAGER_H
#define SWITCHMANAGER_H
#include <Arduino.h>
#include "DataTypes.h"

class SwitchManager {
private:
    uint8_t pinLeft;
    uint8_t pinRight;
public:
    void init(uint8_t pLeft, uint8_t pRight);
    RobotMode getMode();
};
#endif