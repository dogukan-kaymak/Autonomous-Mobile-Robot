#ifndef RIGHTHANDRULE_H
#define RIGHTHANDRULE_H

#include <Arduino.h>
#include "Motors.h"
#include "Sensors.h"

// State Machine States
enum RuleState {
    STATE_PID_DRIVE  = 0, // Normal PID Driving
    STATE_MOVE_FWD   = 1, // Move forward to center in intersection
    STATE_TURN_RIGHT = 2, // 90 Degree Right Turn
    STATE_TURN_LEFT  = 3, // 90 Degree Left Turn
    
    // --- Dead End Protocol States ---
    STATE_MOVE_BACK  = 4, // Reverse movement
    STATE_U_TURN_1   = 5, // First 90 degree turn of U-Turn
    STATE_U_TURN_2   = 6  // Second 90 degree turn of U-Turn
};

class RightHandRule {
private:
    // Speed Variables
    int base_speed;
    int turn_speed;
    
    // Distance Thresholds
    float wall_threshold;    
    float front_stop_dist;   
    float right_target_dist; 
    
    // PID Variables
    float Kp;
    float Kd;
    float prevError;

    // State Management
    RuleState state;             
    unsigned long turnStartTime; 

public:
    void init();
    void run(RobotMotors &motor, RobotSensors &sensor);
    
    // Helpers for Telemetry (Main.cpp compatibility)
    int getState() { return (int)state; }
    int getAngle() { return 0; } // Placeholder to prevent errors in main.cpp
};

#endif