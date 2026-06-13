#include "SwitchManager.h"

void SwitchManager::init(uint8_t pLeft, uint8_t pRight) {
    pinLeft = pLeft;
    pinRight = pRight;
    
    pinMode(pinLeft, INPUT_PULLUP);
    pinMode(pinRight, INPUT_PULLUP);
}

RobotMode SwitchManager::getMode() {
    //active low switches
    if (digitalRead(pinLeft) == LOW) {
        return mode_manuel;
    } 
    
    else if (digitalRead(pinRight) == LOW) {
        return mode_auto;
    } 
    
    else {
        return mode_ready;
    }
}