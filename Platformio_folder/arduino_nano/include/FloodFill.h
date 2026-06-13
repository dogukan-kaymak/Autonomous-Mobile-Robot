#ifndef FLOODFILL_H
#define FLOODFILL_H

#include <Arduino.h>
#include "Motors.h"
#include "Sensors.h"

// Labirent boyutu (8x8 = 64 hücre, RAM tasarrufu)
#define MAZE_SIZE 8

// Yön sabitleri
#define DIR_NORTH 0
#define DIR_EAST  1
#define DIR_SOUTH 2
#define DIR_WEST  3

// Duvar bitmask
#define WALL_NORTH 0b0001
#define WALL_EAST  0b0010
#define WALL_SOUTH 0b0100
#define WALL_WEST  0b1000

class FloodFill {
private:
    // --- Labirent Haritası ---
    uint8_t distance[MAZE_SIZE][MAZE_SIZE];  // Hedefe uzaklık
    uint8_t walls[MAZE_SIZE][MAZE_SIZE];     // Duvar bilgisi
    
    // --- Robot Durumu ---
    uint8_t posX, posY;       // Robot pozisyonu (hücre)
    uint8_t direction;        // Robot yönü (0=N, 1=E, 2=S, 3=W)
    
    // --- Hedef ---
    uint8_t goalX, goalY;
    
    // --- Hareket Parametreleri ---
    int moveSpeed;
    int turnSpeed;
    float cellSize;           // Bir hücre boyutu (cm)
    
    // --- PID için ---
    float Kp, Kd;
    float prevError;
    
    // --- Yardımcı Fonksiyonlar ---
    void floodFillUpdate();                    // Mesafeleri güncelle
    void updateWalls(RobotSensors &sensor);    // Sensörlerden duvar oku
    uint8_t getLowestNeighbor();               // En düşük komşu yönü
    void moveForward(RobotMotors &motor, RobotSensors &sensor);
    void turnLeft(RobotMotors &motor);
    void turnRight(RobotMotors &motor);
    void turnBack(RobotMotors &motor);
    bool hasWall(uint8_t x, uint8_t y, uint8_t dir);
    uint8_t getDistance(uint8_t x, uint8_t y, uint8_t dir);

public:
    void init();
    void setGoal(uint8_t gx, uint8_t gy);
    void run(RobotMotors &motor, RobotSensors &sensor);
    bool isAtGoal();
    
    // Debug
    void printMaze();
};

#endif
