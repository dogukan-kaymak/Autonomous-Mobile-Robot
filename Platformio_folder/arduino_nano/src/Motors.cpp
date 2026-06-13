#include <Arduino.h>
#include "Motors.h"

#define speed_control_right_wheel 5 //PD5 -D5 (PWM) OC0B (Tİmer0 channel B) //pwmA
#define speed_control_left_wheel 3 //PB3 -D11 (PWM) OC2A (Timer2 channel A) // pwmB

#define right_wheel_forward 1 //PB1-D9 (Digital)  INB1
#define right_wheel_backward 2 //PB2-D10 (Digital) INB2
#define stndby 0 //PB0-D8 (Digital)
#define left_wheel_forward 7 //PD7-D7(Digital) InA1
#define left_wheel_backward 6 //PD6-D6 (Digital) InA2


void RobotMotors::init(){
     DDRD|=  (1 << speed_control_right_wheel)|
            (1 << left_wheel_forward )|
            (1 << left_wheel_backward );

    DDRB |= (1 << speed_control_left_wheel)|
            (1 << right_wheel_forward)|
            (1 << right_wheel_backward)|
            (1 << stndby); 

   
    TCCR0A |= (1 << WGM00) | (1 << WGM01); // Timer0 Fast PWM Mode (WGM00=1, WGM01=1, WGM02=0)
    TCCR0A |= (1 << COM0B1);  // Non-inverting PWM on OC0A (Pin 6) and OC0B (Pin 5)
    
    // Timer0: Prescaler = 8 → PWM Frequency = 7.8 kHz
    // NOTE: This setting affects millis()/delay() functions (runs 8x faster)
    TCCR0B = (1 << CS01) | (1 << CS00); // First clear CS bits, then set CS01

    TCCR2A |= (1 << WGM20) | (1 << WGM21); // Fast PWM Mode (WGM20=1, WGM21=1, WGM22=0)
    TCCR2A |= (1 << COM2A1); // Non-inverting PWM on OC2A (Pin 11)


    // Timer2: Prescaler = 8 → PWM Frequency = 7.8 kHz
    TCCR2B = (1 << CS22);  // First clear CS bits, then set CS21

    PORTB |= (1 << stndby);

   coast();
}

void RobotMotors::drive(int left_speed,int right_speed){

    left_speed = constrain(left_speed,-255,255);
    right_speed = constrain(right_speed,-255,255);

    if (left_speed > 0 ){
        // Forward
        PORTD |= (1 << left_wheel_forward);
        PORTD  &= ~(1 << left_wheel_backward);
        left_speed = abs(left_speed); 
    } 
    else if (left_speed < 0) {
        // Backward
        PORTD |= (1 << left_wheel_backward);
        PORTD &= ~(1 << left_wheel_forward);
        left_speed = abs(left_speed);
    }
    else {
        // Stop (speed = 0)
        PORTD &= ~(1 << left_wheel_forward);
        PORTD &= ~(1 << left_wheel_backward);
    }

   
    
    // Right Wheel
    if (right_speed > 0){
        // Forward
        PORTB |= (1 << right_wheel_forward);
        PORTB &= ~(1<< right_wheel_backward);
        right_speed = abs(right_speed);
    }
    else if (right_speed < 0) {
        // Backward
        PORTB |= (1 << right_wheel_backward);
        PORTB &= ~(1<< right_wheel_forward);
        right_speed = abs(right_speed);
    }
    else {
        // Stop (speed = 0)
        PORTB &= ~((1 << right_wheel_forward) | (1 << right_wheel_backward));
    }

    // PWM Duty Cycle configuration
    // OCR2A → Pin 11 (speed_control_left_wheel)
    // OCR0B → Pin 5 (speed_control_right_wheel)
    
    
    int calibrated_left = abs(left_speed)  ; 
    int calibrated_right = abs(right_speed) ;
    
    OCR2A = calibrated_left;
    OCR0B = calibrated_right;
    
}
 

void RobotMotors::coast(){
    PORTB &= ~((1 << right_wheel_forward) | 
            (1 << right_wheel_backward));

    PORTD &= ~((1 << left_wheel_backward)|
            (1 << left_wheel_forward));

    OCR2A = 0;
    OCR0B = 0;
}

void RobotMotors::brake(){
    PORTB |= (1 << right_wheel_forward) |
            (1 << right_wheel_backward) ;

    PORTD |= (1 << left_wheel_forward)|
            (1 << left_wheel_backward);
    
    OCR2A = 0;
    OCR0B = 0;
}

void RobotMotors::rotateClockwise(int delayTime){
    int speed = 50;
    drive(speed, -speed);
    delay(delayTime);
    coast();
    delay(50);

}