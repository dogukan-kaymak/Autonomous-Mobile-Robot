#include "Sensors.h"


// Ultrasonic HC-SR04
#define bit_trig 3       // PC3 (Arduino A3)
#define bit_echo 2       // PC2 (Arduino A2)
#define pin_echo A2      // for pulseIn function

// Sharp IR Sensors
#define bit_sharp_right 1  // ADC1 (Arduino A1)
#define bit_sharp_left  4  // ADC4 (Arduino A4)

// DHT11
#define bit_DHT    0   // PC0 (Arduino A0)
#define pin_DHT    A0  // for DHT library
#define DHT_type   DHT11

#define bit_voltage_control 5 // PC5 (Arduino A5) 

//Readig ADC with Register so that mean pinmode(analog pin, INPUT).
uint16_t readADC_Register(uint8_t channel) {
    ADMUX = (ADMUX & 0xF0) | (channel & 0x0F); 
    ADCSRA |= (1 << ADSC);           
    while (ADCSRA & (1 << ADSC));   
    return ADC; 
}

void RobotSensors::init() {
 
    // Ultrasonic: Trig=Output, Echo=Input (PORTC)
    DDRC |= (1 << bit_trig);    // A3 Output
    DDRC &= ~((1 << bit_echo) |
            (1 << bit_voltage_control));   // A2 Input
    

    // Sharp sensors and DHT as Input (ADC pins)
    DDRC &= ~((1 << bit_sharp_right) | (1 << bit_sharp_left) | (1 << bit_DHT));

    //ADC configuration 
    ADMUX = (1 << REFS0);  // Referans voltage AVCC (5V) 

    //ADC Prescaler = 128    16MHz / 128 = 125kHz
    ADCSRA |= (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);
    ADCSRA |= (1 << ADEN);  // Enable ADC

    //starting DHT11
    dht = new DHT(pin_DHT, DHT_type);
    dht->begin();
}

float RobotSensors::readLipoVoltage(int channel) {
    // Take average of multiple readings for stability
    long total = 0;
    for (int i = 0; i < 10; i++) {
        total += readADC_Register(channel);
        delayMicroseconds(100);
    }
    uint16_t raw = total / 10;
    
    // Voltage divider: R1=2.2k, R2=2.2k → Vout = Vin * (R2/(R1+R2)) = Vin * 0.5
    // Therefore, Vin = Vout * 2
    float volts = raw * (5.0 / 1024.0); // ADC to voltage
    float battery_volts = volts * 2.0;   // Compensate for voltage divider
    return battery_volts;
}

float RobotSensors::readSharp(int channel) {
    // Take multiple readings, sort, and use median (more stable)
    int readings[10];
    for (int i = 0; i < 10; i++) {
        readings[i] = readADC_Register(channel);
        delayMicroseconds(50);
    }
    
    // Simple bubble sort for median
    for (int i = 0; i < 9; i++) {
        for (int j = i + 1; j < 10; j++) {
            if (readings[i] > readings[j]) {
                int temp = readings[i];
                readings[i] = readings[j];
                readings[j] = temp;
            }
        }
    }
    
    // Median of middle 4 values (ignore extremes)
    int value = (readings[3] + readings[4] + readings[5] + readings[6]) / 4;

    // GP2Y0A41SK0F: Low voltage when far (ADC < 80 ≈ 0.4V ≈ >30cm)
    if (value < 80) return 30.0;
    
    // GP2Y0A41SK0F: Voltage drops when too close (ADC > 600 ≈ 3V ≈ <4cm)  
    if (value > 600) return 4.0;

    // Convert ADC value to voltage
    float volts = value * (5.0 / 1024.0);
    
    // GP2Y0A41SK0F (4-30cm) Formula - based on datasheet
    // distance = 13.0 / (volts - 0.1) or polynomial fit
    float distance = 12.08 * pow(volts, -1.058);

    // Constrain
    distance = constrain(distance, 4.0, 30.0);

    return distance;
}

float RobotSensors::readUltrasonic(int trigBit, int echoPin) {

    PORTC &= ~(1 << trigBit); delayMicroseconds(2);
    PORTC |= (1 << trigBit);  delayMicroseconds(10);
    PORTC &= ~(1 << trigBit);
    
    // Sound speed = 340 m/s = 0.034 cm/us
    // Distance = duration * 0.034 / 2 = duration * 0.017

    // Timeout ~30000us = ~250 cm max range
    long duration = pulseIn(echoPin, HIGH, 30000);
    if (duration == 0) return 999.0; 
    
    // Standard formula: distance(cm) = duration(us) * 0.017
    return duration * 0.017; 
}

void RobotSensors::readAll() {

    distFront = readUltrasonic(bit_trig, pin_echo);

    lipo_voltage = readLipoVoltage(bit_voltage_control);    
    

    float rawRight = readSharp(bit_sharp_right); 
    distRight    = rawRight ; 

    float rawLeft  = readSharp(bit_sharp_left); 
    distLeft     = rawLeft ; 

    // DHT11 reading - temporarily restore Timer0 prescaler
    uint8_t oldTCCR0B = TCCR0B;
    TCCR0B = (TCCR0B & 0xF8) | 0x03;  // Prescaler = 64 (normal Arduino)
    
    float t = dht->readTemperature();
    
    TCCR0B = oldTCCR0B;  // Restore prescaler = 8
    
    if (!isnan(t)) {
        temperature = t;
    } else {
        // Keep last valid temperature if read fails
    }
}