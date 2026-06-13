#include <Arduino.h>
#include "Sensors.h"
#include "Communication.h"
#include "Motors.h"
#include "RightHandRule.h"

RobotSensors sensors;       
RobotCommunication comms;   
RobotMotors motors;
RightHandRule solver;

bool otonomMod = false;
unsigned long lastSensorTime = 0;

// Manual control settings
char lastKomut = 'S';
const uint8_t LINE_SPEED = 50;
const uint8_t TURN_SPEED = 35; // Fixed speed (0-255)

void setup() {
  comms.init(9600);
  motors.init();
  sensors.init();
  solver.init();
}

void loop() {
  // Read command from remote
  uint8_t dummy = 0;
  char komut = comms.readCommand(dummy);

  // Update stored command
  if (komut != 0) {
    lastKomut = komut;
  }

  // Process command
  if (lastKomut == 'A' && !otonomMod) {
    otonomMod = true;
    solver.init();
    delay(2000);
  } 
  else if (lastKomut == 'S' && otonomMod) {
    otonomMod = false;
    motors.coast();
  }
  else if (!otonomMod) {
    // Manual mode
    if (lastKomut == 'F') motors.drive(LINE_SPEED, LINE_SPEED);
    else if (lastKomut == 'B') motors.drive(-LINE_SPEED, -LINE_SPEED);
    else if (lastKomut == 'L') motors.drive(-TURN_SPEED, TURN_SPEED);
    else if (lastKomut == 'R') motors.drive(TURN_SPEED, -TURN_SPEED);
    else if (lastKomut == 'S') motors.brake();
  }

  // Her zaman sensör oku
  sensors.readAll();
  
  // Her zaman sensör verisi gönder (100ms aralıkla)
  if (millis() - lastSensorTime > 100) {
    comms.sendSensorData(sensors.temperature, sensors.distLeft, sensors.distRight, sensors.distFront, sensors.lipo_voltage );
    lastSensorTime = millis();
  }

  // Autonomous mode - Right Hand Rule
  if (otonomMod) {
    solver.run(motors, sensors);
  }

}