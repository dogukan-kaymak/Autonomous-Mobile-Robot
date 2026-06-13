#include "DisplayManager.h"

DisplayManager::DisplayManager() {
  display = new Adafruit_SH1106G(128, 64, &Wire, -1);
}

void DisplayManager::init(uint8_t address) {
  display->begin(address, true);
  display->clearDisplay();
  display->display();

  display->setTextSize(1);
  display->setTextColor(SH110X_WHITE);
  display->setCursor(20, 28);
  display->println("GRAYS PRESEDENTS");
  display->display();
  delay(1000);
}

void DisplayManager::update(RobotMode mode, String statusMsg, String serverIP,
                            float temp, 
                            float left_sharp_distance,
                            float right_sharp_distance,
                            float front_ultrasonic_distance, 
                            float lipo_voltage,
                            float imuX, 
                            float imuY) {
  display->clearDisplay();

  display->setTextSize(1);
  display->setTextColor(SH110X_WHITE);
  display->setCursor(0, 0);

  String modeName = "STOPPING";
  if (mode == mode_manuel)
    modeName = "MANUEL";
  if (mode == mode_auto)
    modeName = "AUTO";

  display->print("MOD: ");
  display->println(modeName);
  display->drawLine(0, 10, 128, 10, SH110X_WHITE);

  display->setTextSize(1);
  display->setCursor(10, 14);
  display->println(statusMsg);

  // MANUEL modda IMU göster
  if (mode == mode_manuel) {
    display->setCursor(0, 26);
    display->print("X:");
    display->print(imuX, 1);
    display->print(" Y:");
    display->print(imuY, 1);
  }

  // Sensör verileri
  display->setCursor(0, 36);
  display->print("L:");
  display->print(left_sharp_distance, 1);
  display->print(" R:");
  display->print(right_sharp_distance, 1);
  display->print(" F:");
  display->print(front_ultrasonic_distance, 1);

  display->setCursor(0, 46);
  display->print("T:");
  display->print(temp, 1);
  display->print("C ");
  display->print("V:");
  display->print(lipo_voltage, 1);
  display->print("V");

  display->setCursor(0, 56);
  display->print(serverIP); 

  display->display();
}

// Helper methods for direct display control
void DisplayManager::clearDisplay() { display->clearDisplay(); }

void DisplayManager::setCursor(int x, int y) { display->setCursor(x, y); }

void DisplayManager::println(String text) { display->println(text); }

void DisplayManager::print(String text) { display->print(text); }

void DisplayManager::render() { display->display(); }

void DisplayManager::setTextSize(uint8_t size) { display->setTextSize(size); }
