#include "FloodFill.h"

void FloodFill::init() {
    // Robot starting position (bottom-left corner)
    posX = 0;
    posY = 0;
    direction = DIR_NORTH;
    
    // Goal (center)
    goalX = MAZE_SIZE / 2;
    goalY = MAZE_SIZE / 2;
    
    // Movement parameters
    moveSpeed = 100;
    turnSpeed = 80;
    cellSize = 18.0;  // Each cell is 18cm
    
    // PID
    Kp = 5.0;
    Kd = 20.0;
    prevError = 0;
    
    // Clear all walls (unknown)
    for (uint8_t x = 0; x < MAZE_SIZE; x++) {
        for (uint8_t y = 0; y < MAZE_SIZE; y++) {
            walls[x][y] = 0;
            distance[x][y] = 255;  // Maximum distance
        }
    }
    
    // Add outer walls
    for (uint8_t i = 0; i < MAZE_SIZE; i++) {
        walls[i][0] |= WALL_SOUTH;           // Bottom edge
        walls[i][MAZE_SIZE-1] |= WALL_NORTH; // Top edge
        walls[0][i] |= WALL_WEST;            // Left edge
        walls[MAZE_SIZE-1][i] |= WALL_EAST;  // Right edge
    }
    
    // Initial flood fill
    floodFillUpdate();
}

void FloodFill::setGoal(uint8_t gx, uint8_t gy) {
    goalX = gx;
    goalY = gy;
    floodFillUpdate();
}

bool FloodFill::isAtGoal() {
    return (posX == goalX && posY == goalY);
}

// ==================== FLOOD FILL ALGORITHM ====================
void FloodFill::floodFillUpdate() {
    // Reset all distances
    for (uint8_t x = 0; x < MAZE_SIZE; x++) {
        for (uint8_t y = 0; y < MAZE_SIZE; y++) {
            distance[x][y] = 255;
        }
    }
    
    // Goal = 0
    distance[goalX][goalY] = 0;
    
    // Simple queue for BFS
    uint8_t queueX[MAZE_SIZE * MAZE_SIZE];
    uint8_t queueY[MAZE_SIZE * MAZE_SIZE];
    uint8_t front = 0, back = 0;
    
    queueX[back] = goalX;
    queueY[back] = goalY;
    back++;
    
    while (front < back) {
        uint8_t cx = queueX[front];
        uint8_t cy = queueY[front];
        front++;
        
        uint8_t newDist = distance[cx][cy] + 1;
        
        // North neighbor
        if (cy < MAZE_SIZE-1 && !hasWall(cx, cy, DIR_NORTH)) {
            if (distance[cx][cy+1] > newDist) {
                distance[cx][cy+1] = newDist;
                queueX[back] = cx;
                queueY[back] = cy + 1;
                back++;
            }
        }
        
        // East neighbor
        if (cx < MAZE_SIZE-1 && !hasWall(cx, cy, DIR_EAST)) {
            if (distance[cx+1][cy] > newDist) {
                distance[cx+1][cy] = newDist;
                queueX[back] = cx + 1;
                queueY[back] = cy;
                back++;
            }
        }
        
        // South neighbor
        if (cy > 0 && !hasWall(cx, cy, DIR_SOUTH)) {
            if (distance[cx][cy-1] > newDist) {
                distance[cx][cy-1] = newDist;
                queueX[back] = cx;
                queueY[back] = cy - 1;
                back++;
            }
        }
        
        // West neighbor
        if (cx > 0 && !hasWall(cx, cy, DIR_WEST)) {
            if (distance[cx-1][cy] > newDist) {
                distance[cx-1][cy] = newDist;
                queueX[back] = cx - 1;
                queueY[back] = cy;
                back++;
            }
        }
    }
}

bool FloodFill::hasWall(uint8_t x, uint8_t y, uint8_t dir) {
    switch (dir) {
        case DIR_NORTH: return walls[x][y] & WALL_NORTH;
        case DIR_EAST:  return walls[x][y] & WALL_EAST;
        case DIR_SOUTH: return walls[x][y] & WALL_SOUTH;
        case DIR_WEST:  return walls[x][y] & WALL_WEST;
    }
    return true;
}

uint8_t FloodFill::getDistance(uint8_t x, uint8_t y, uint8_t dir) {
    switch (dir) {
        case DIR_NORTH: return (y < MAZE_SIZE-1) ? distance[x][y+1] : 255;
        case DIR_EAST:  return (x < MAZE_SIZE-1) ? distance[x+1][y] : 255;
        case DIR_SOUTH: return (y > 0) ? distance[x][y-1] : 255;
        case DIR_WEST:  return (x > 0) ? distance[x-1][y] : 255;
    }
    return 255;
}

// ==================== SENSOR READING ====================
void FloodFill::updateWalls(RobotSensors &sensor) {
    float front = sensor.distFront;
    float right = sensor.distRight;
    float left = sensor.distLeft;
    
    float wallThreshold = 12.0;  // Wall detected if closer than 12cm
    
    // Mark walls based on robot direction
    uint8_t frontDir = direction;
    uint8_t rightDir = (direction + 1) % 4;
    uint8_t leftDir = (direction + 3) % 4;
    
    // Front wall
    if (front < wallThreshold) {
        switch (frontDir) {
            case DIR_NORTH: walls[posX][posY] |= WALL_NORTH; break;
            case DIR_EAST:  walls[posX][posY] |= WALL_EAST;  break;
            case DIR_SOUTH: walls[posX][posY] |= WALL_SOUTH; break;
            case DIR_WEST:  walls[posX][posY] |= WALL_WEST;  break;
        }
    }
    
    // Right wall
    if (right < wallThreshold) {
        switch (rightDir) {
            case DIR_NORTH: walls[posX][posY] |= WALL_NORTH; break;
            case DIR_EAST:  walls[posX][posY] |= WALL_EAST;  break;
            case DIR_SOUTH: walls[posX][posY] |= WALL_SOUTH; break;
            case DIR_WEST:  walls[posX][posY] |= WALL_WEST;  break;
        }
    }
    
    // Left wall
    if (left < wallThreshold) {
        switch (leftDir) {
            case DIR_NORTH: walls[posX][posY] |= WALL_NORTH; break;
            case DIR_EAST:  walls[posX][posY] |= WALL_EAST;  break;
            case DIR_SOUTH: walls[posX][posY] |= WALL_SOUTH; break;
            case DIR_WEST:  walls[posX][posY] |= WALL_WEST;  break;
        }
    }
}

// ==================== LOWEST NEIGHBOR ====================
uint8_t FloodFill::getLowestNeighbor() {
    uint8_t bestDir = direction;  // Default: go straight
    uint8_t bestDist = 255;
    
    // Check all 4 directions
    for (uint8_t d = 0; d < 4; d++) {
        if (!hasWall(posX, posY, d)) {
            uint8_t dist = getDistance(posX, posY, d);
            if (dist < bestDist) {
                bestDist = dist;
                bestDir = d;
            }
        }
    }
    
    return bestDir;
}

// ==================== MOVEMENT FUNCTIONS ====================
void FloodFill::turnLeft(RobotMotors &motor) {
    motor.drive(-turnSpeed, turnSpeed);
    delay(3200);  // 90° turn (Timer0 compensation)
    motor.brake();
    delay(400);
    
    direction = (direction + 3) % 4;  // Turn left
}

void FloodFill::turnRight(RobotMotors &motor) {
    motor.drive(turnSpeed, -turnSpeed);
    delay(3200);
    motor.brake();
    delay(400);
    
    direction = (direction + 1) % 4;  // Turn right
}

void FloodFill::turnBack(RobotMotors &motor) {
    motor.drive(turnSpeed, -turnSpeed);
    delay(6400);  // 180° turn
    motor.brake();
    delay(400);
    
    direction = (direction + 2) % 4;
}

void FloodFill::moveForward(RobotMotors &motor, RobotSensors &sensor) {
    // Move one cell forward (with PID wall following)
    unsigned long startTime = millis();
    unsigned long moveTime = (cellSize / 10.0) * 800;  // Approximate time (Timer0 compensation)
    
    while (millis() - startTime < moveTime) {
        sensor.readAll();
        
        // Front obstacle check
        if (sensor.distFront < 8.0) {
            break;
        }
        
        // Simple PID to go straight
        float error = 8.0 - sensor.distRight;
        float pidValue = Kp * error + Kd * (error - prevError);
        prevError = error;
        
        int leftSpeed = moveSpeed + pidValue;
        int rightSpeed = moveSpeed - pidValue;
        
        leftSpeed = constrain(leftSpeed, 50, 150);
        rightSpeed = constrain(rightSpeed, 50, 150);
        
        motor.drive(leftSpeed, rightSpeed);
    }
    
    motor.brake();
    delay(200);
    
    // Update position
    switch (direction) {
        case DIR_NORTH: posY++; break;
        case DIR_EAST:  posX++; break;
        case DIR_SOUTH: posY--; break;
        case DIR_WEST:  posX--; break;
    }
    
    // Boundary check
    posX = constrain(posX, 0, MAZE_SIZE - 1);
    posY = constrain(posY, 0, MAZE_SIZE - 1);
}

// ==================== MAIN RUN LOOP ====================
void FloodFill::run(RobotMotors &motor, RobotSensors &sensor) {
    
    // Stop if goal reached
    if (isAtGoal()) {
        motor.brake();
        return;
    }
    
    // 1. Read walls from sensors
    sensor.readAll();
    updateWalls(sensor);
    
    // 2. Update flood fill
    floodFillUpdate();
    
    // 3. Find lowest distance neighbor
    uint8_t targetDir = getLowestNeighbor();
    
    // 4. Make required turn
    int8_t turnAmount = targetDir - direction;
    if (turnAmount < 0) turnAmount += 4;
    
    switch (turnAmount) {
        case 0:  // Go straight
            break;
        case 1:  // Turn right
            turnRight(motor);
            break;
        case 2:  // Turn back
            turnBack(motor);
            break;
        case 3:  // Turn left
            turnLeft(motor);
            break;
    }
    
    // 5. Move forward
    moveForward(motor, sensor);
}

// ==================== DEBUG ====================
void FloodFill::printMaze() {
    Serial.println("=== MAZE ===");
    for (int8_t y = MAZE_SIZE - 1; y >= 0; y--) {
        for (uint8_t x = 0; x < MAZE_SIZE; x++) {
            if (x == posX && y == posY) {
                Serial.print(" R ");
            } else if (x == goalX && y == goalY) {
                Serial.print(" G ");
            } else {
                if (distance[x][y] < 10) Serial.print(" ");
                Serial.print(distance[x][y]);
                Serial.print(" ");
            }
        }
        Serial.println();
    }
    Serial.println("============");
}
