#include "RightHandRule.h"
#include <Arduino.h>

const unsigned long TURN_90_DURATION = 400;     // 90 Degree turn
const unsigned long BACKWARD_DURATION = 300;    // Reverse time
const unsigned long PAUSE_DURATION = 100;       // Pause time
const unsigned long CELL_CENTER_DURATION = 250; // Time to move to cell center

void RightHandRule::init() {
        base_speed = 50;  
    turn_speed = 50;
    
    wall_threshold = 20.0;    
    front_stop_dist = 8.0;    
    right_target_dist = 5.0;  
    
    // --- PID SETTINGS ---
    Kp = 5.0;
    Kd = 3.0;
    prevError = 0;
    
    state = STATE_PID_DRIVE;
    turnStartTime = 0;
}

void RightHandRule::run(RobotMotors &motor, RobotSensors &sensor) {
    sensor.readAll();
    float front = sensor.distFront;   
    float left = sensor.distLeft;  
    float right = sensor.distRight;  


    if (state != STATE_PID_DRIVE) {
        unsigned long elapsed = millis() - turnStartTime;

        // MOVE FORWARD
        if (state == STATE_MOVE_FWD) {
            if (elapsed < CELL_CENTER_DURATION) {
                motor.drive(base_speed, base_speed);
                return;
            }
            state = STATE_TURN_RIGHT; 
            turnStartTime = millis();
            return;
        }

        // TURN RIGHT
        if (state == STATE_TURN_RIGHT) {
            if (elapsed < TURN_90_DURATION) {
                motor.drive(turn_speed, -turn_speed);
                return;
            }
            state = STATE_PID_DRIVE;
            prevError = 0;
            motor.brake(); delay(50);
            return;
        }

        // TURN LEFT
        if (state == STATE_TURN_LEFT) {
            if (elapsed < TURN_90_DURATION) {
                motor.drive(-turn_speed, turn_speed);
                return;
            }
            state = STATE_PID_DRIVE;
            prevError = 0;
            motor.brake(); delay(50);
            return;
        }

        // DEAD END MOVE
        if (state == STATE_MOVE_BACK) {
            if (elapsed < BACKWARD_DURATION) {
                motor.drive(-base_speed, -base_speed); 
                return;
            }
            motor.brake(); delay(PAUSE_DURATION);
            state = STATE_U_TURN_1;
            turnStartTime = millis();
            return;
        }

        if (state == STATE_U_TURN_1) {
            if (elapsed < TURN_90_DURATION) {
                motor.drive(turn_speed, -turn_speed);
                return;
            }
            motor.brake(); delay(PAUSE_DURATION);
            state = STATE_U_TURN_2;
            turnStartTime = millis();
            return;
        }

        if (state == STATE_U_TURN_2) {
            if (elapsed < TURN_90_DURATION) {
                motor.drive(turn_speed, -turn_speed);
                return;
            }
            state = STATE_PID_DRIVE;
            prevError = 0;
            motor.brake(); delay(50);
            return;
        }
    }

    // RULE 1: Right Open?
    if (right > wall_threshold) {
        state = STATE_MOVE_FWD; 
        turnStartTime = millis();
        return;
    }

    // RULE 2: Front Blocked?
    if (front < front_stop_dist) {
        if (left > wall_threshold  && right<wall_threshold) {
            state = STATE_TURN_LEFT;
            turnStartTime = millis();
        } else {
            state = STATE_MOVE_BACK;
            turnStartTime = millis();
        }
        motor.brake(); delay(50);
        return;
    }

    // PID WALL FOLLOWING
    float error = right - right_target_dist;
    
    if (error > 5.0) {
        error = 0;       
        prevError = 0;   
    }

    // PID Calculation
    float correction = (Kp * error) + (Kd * (error - prevError));
    prevError = error;
    correction = constrain(correction, -15, 15);

    int leftSpeed = base_speed + correction;
    int rightSpeed = base_speed - correction;
    
    // Safety Limits (20-60)
    leftSpeed = constrain(leftSpeed, 20, 60);
    rightSpeed = constrain(rightSpeed, 20, 60);
    
    motor.drive(leftSpeed, rightSpeed);
}