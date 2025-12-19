#ifndef RushHour_CPP_
#define RushHour_CPP_
#include "util.h"
#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <fstream>
using namespace std;

class CITYELEMENTS {
    protected:
        int startX, startY, endX, endY;
        int h = 40; 
    
    public:
        CITYELEMENTS(int sx, int sy, int ex, int ey) {
            startX = sx;
            startY = sy;
            endX = ex;
            endY = ey;
            }
    
        int getStartX(){
            return startX;
            }
    
        int getStartY(){
            return startY;
            }
    
        int getEndX(){
            return endX;
            }
    
        int getEndY(){
            return endY;
            }
        };
    
    class Road : public CITYELEMENTS {
    public:
        Road(int sx, int sy, int ex, int ey) : CITYELEMENTS(sx, sy, ex, ey){
            }
    
        void Draw();
    
    private:
        void DrawDottedLine(int sx, int sy, int ex, int ey, int lineThickness = 3, int dashSize = 10, int gapSize = 10);
        };
    
    class RIver : public CITYELEMENTS {
    public:
        RIver(int x, int y) : CITYELEMENTS(x, y, x + 2 * 40, y + 10 * 40){
            }
    
        void Draw();
        };
    
    class Home : public CITYELEMENTS {
        string homeType;
    
    public:
        Home(int x, int y, string type) : CITYELEMENTS(x, y, 0, 0) {
            homeType = type;
            }
    
        void Draw();
        };
    
    class Building : public CITYELEMENTS {
        string type;
    
    public:
        Building(int hx, int hy, string buildingType) : CITYELEMENTS(hx, hy, 0, 0) {
            type = buildingType;
            }
    
        void Draw();
        };
    
    struct RoadSegment { //array of roads
        int startX, startY, endX, endY;
        bool isHorizontal;
    
        RoadSegment(int sx, int sy, int ex, int ey){
            startX = sx;
            startY = sy;
            endX = ex;
            endY = ey;
            isHorizontal = (sy == ey);
            }
    
        RoadSegment(){
            startX = 0;
            startY = 0;
            endX = 0;
            endY = 0;
            isHorizontal = false;
            }
        };
    
    struct BuildingSegment { //for the array of obstacles
        int startX, startY, width, height;
    
        BuildingSegment(int sx, int sy, int w, int h){
            startX = sx;
            startY = sy;
            width = w;
            height = h;
            }
    
        BuildingSegment(){
            startX = 0;
            startY = 0;
            width = 0;
            height = 0;
            }
        };
        const int MAX_ROADS = 30;
        const int MAX_BUILDINGS = 60;
        RoadSegment roadSegments[MAX_ROADS] = {
            RoadSegment(0, 0, 800, 0),
            RoadSegment(0, 760, 800, 760),
            RoadSegment(0, 0, 0, 760),
            RoadSegment(760, 0, 760, 760),
            RoadSegment(160, 0, 160, 780),
            RoadSegment(320, 0, 320, 780),
            RoadSegment(440, 0, 440, 780),
            RoadSegment(640, 0, 640, 640),
            RoadSegment(20, 600, 780, 600),
            RoadSegment(20, 440, 660, 440),
            RoadSegment(20, 320, 660, 320),
            RoadSegment(20, 240, 780, 240),
            RoadSegment(20, 120, 660, 120),
            RoadSegment(6 * 40, 1 * 40, 6 * 40, 3 * 40),
            RoadSegment(6 * 40, 4 * 40, 6 * 40, 9 * 40),
            RoadSegment(6 * 40, 9 * 40, 6 * 40, 11 * 40),
            RoadSegment(6 * 40, 12 * 40, 6 * 40, 15 * 40),
            RoadSegment(6 * 40, 17 * 40, 6 * 40, 19 * 40),
            RoadSegment(14 * 40, 1 * 40, 14 * 40, 3 * 40),
            RoadSegment(14 * 40, 13 * 40, 14 * 40, 15 * 40),
            RoadSegment(13 * 40, 7 * 40, 13 * 40, 11 * 40),
            RoadSegment(2 * 40, 16 * 40, 2 * 40, 19 * 40),
            RoadSegment(15 * 40, 16 * 40, 15 * 40, 19 * 40),
            RoadSegment(1 * 40, 17 * 40, 4 * 40, 17 * 40),
            RoadSegment(2 * 40, 13 * 40, 8 * 40, 13 * 40),
            RoadSegment(12 * 40, 17 * 40, 19 * 40, 17 * 40),
            RoadSegment(17 * 40, 6 * 40, 19 * 40, 6 * 40),
            RoadSegment(1 * 40, 13 * 40, 19 * 40, 13 * 40)
        };
        
        BuildingSegment buildingSegments[MAX_BUILDINGS] = {
            BuildingSegment(360, 360, 80, 80),
            BuildingSegment(40, 40, 120, 80),
            BuildingSegment(480, 160, 160, 80),
            BuildingSegment(360, 160, 80, 80),
            BuildingSegment(40, 160, 80, 80),
            BuildingSegment(120, 160, 40, 40),
            BuildingSegment(120, 200, 40, 40),
            BuildingSegment(80, 360, 80, 80),
            BuildingSegment(40, 360, 40, 40),
            BuildingSegment(40, 400, 40, 40),
            BuildingSegment(200, 40, 40, 40),
            BuildingSegment(280, 40, 40, 40),
            BuildingSegment(280, 80, 40, 40),
            BuildingSegment(360, 40, 80, 80),
            BuildingSegment(480, 40, 80, 80),
            BuildingSegment(200, 640, 40, 40),
            BuildingSegment(240, 640, 40, 40),
            BuildingSegment(280, 640, 40, 40),
            BuildingSegment(280, 680, 40, 40),
            BuildingSegment(280, 720, 40, 40),
            BuildingSegment(200, 720, 40, 40),
            BuildingSegment(200, 680, 40, 40),
            BuildingSegment(360, 680, 80, 80),
            BuildingSegment(360, 640, 40, 40),
            BuildingSegment(400, 640, 40, 40),
            BuildingSegment(480, 480, 40, 40),
            BuildingSegment(520, 480, 40, 40),
            BuildingSegment(560, 480, 40, 40),
            BuildingSegment(600, 480, 40, 40),
            BuildingSegment(1*40, 18*40, 40, 40),
            BuildingSegment(3*40, 18*40, 40, 40),
            BuildingSegment(1*40, 16*40, 40, 40),
            BuildingSegment(3*40, 16*40, 40, 40),
            BuildingSegment(12*40, 18*40, 120, 40),
            BuildingSegment(16*40, 18*40, 120, 40),
            BuildingSegment(12*40, 16*40, 120, 40),
            BuildingSegment(16*40, 16*40, 120, 40),
            BuildingSegment(9*40, 14*40, 80, 40),
            BuildingSegment(9*40, 12*40, 80, 40),
            BuildingSegment(5*40, 14*40, 40, 40),
            BuildingSegment(5*40, 12*40, 40, 40),
            BuildingSegment(7*40, 14*40, 40, 40),
            BuildingSegment(7*40, 12*40, 40, 40),
            BuildingSegment(14*40, 9*40, 80, 80),
            BuildingSegment(12*40, 9*40, 40, 40),
            BuildingSegment(12*40, 10*40, 40, 40),
            BuildingSegment(15*40, 14*40, 40, 40),
            BuildingSegment(5*40, 9*40, 40, 40),
            BuildingSegment(5*40, 10*40, 40, 40),
            BuildingSegment(7*40, 9*40, 40, 40),
            BuildingSegment(7*40, 10*40, 40, 40),
            BuildingSegment(5*40, 4*40, 40, 40),
            BuildingSegment(5*40, 5*40, 40, 40),
            BuildingSegment(7*40, 5*40, 40, 40),
            BuildingSegment(7*40, 4*40, 40, 40),
            BuildingSegment(1*40, 12*40, 40, 40),
            BuildingSegment(1*40, 14*40, 40, 40)
        };
        

class PassengerManager;
class FuelStationManager;
int role = 0;

class Car {
    float x, y;
    float speed;
    int direction;
    bool isPlayer;
    bool active;
    ColorNames color;
    bool stopped;
    int stopTimer;
    int roadIndex;
    float fuelLevel;
public:
    Car() {
        x = 0;
        y = 0;
        speed = 0;
        direction = 0;
        isPlayer = false;
        active = false;
        color = BLACK;
        stopped = false;
        stopTimer = 0;
        roadIndex = -1;
        fuelLevel = 100.0f;
    }
    Car(float startX, float startY, bool player = false, int rIndex = -1) {
        x = startX;
        y = startY;
        isPlayer = player;
        active = true;
        stopped = false;
        stopTimer = 0;
        roadIndex = rIndex;
        fuelLevel = 100.0f;
        if (isPlayer) {
            speed = 0;
            direction = 0;
            if (role == 1) color = GOLDEN_ROD;
            else color = RED;
        } else {
            speed = 5.0;
            if (roadIndex != -1) {
                if (roadSegments[roadIndex].isHorizontal) {
                    direction = (rand() % 2 == 0) ? 0 : 2;
                } else {
                    direction = (rand() % 2 == 0) ? 1 : 3;
                }
            } else {
                direction = rand() % 4;
            }
            int colorChoice = rand() % 3;
            if (colorChoice == 0) color = BLUE;
            else if (colorChoice == 1) color = BLACK;
            else color = GREEN;
        }
    }
    void SetDirection(int dir) { direction = dir; }
    void Draw();
    bool IsOnRoad(float nextX, float nextY);
    bool IsCollidingWithBuilding(float nextX, float nextY);
    bool IsCollidingWithCar(float nextX, float nextY, Car& other);
    bool IsOutOfBounds();
    void Move();
    bool MovePlayer(int key, Car* npcCars, int numNPCs, PassengerManager* passengerManager, FuelStationManager* fuelManager);
    void UpdateStopTimer(int deltaTime);
    bool IsActive() { return active; }
    float GetX() { return x; }
    float GetY() { return y; }
    int GetRoadIndex() { return roadIndex; }
    float GetFuelLevel() { return fuelLevel; }
    void DecreaseFuel(float amount) { 
        if (fuelLevel - amount < 0) fuelLevel = 0.0f;
        else fuelLevel = fuelLevel - amount;
    }
    void Refuel() { fuelLevel = 100.0f; }
};



Car playerCar(20, 760, true);
const int MAX_NPC_CARS = 5;
Car npcCars[MAX_NPC_CARS];
int numNPCs = 0;
float gameTimer = 180.0f;
int score = 0;
bool gameOver = false;
int gameState = 0;
int selectedOption = 0;
bool winConditionMet = false;


void SpawnNPCCar();
void SetCanvasSize(int width, int height);
void GameDisplay();
void NonPrintableKeys(int key, int x, int y);
void PrintableKeys(unsigned char key, int x, int y);
void Timer(int m);
void MousePressedAndMoved(int x, int y);
void MouseMoved(int x, int y);
void MouseClicked(int button, int state, int x, int y);
void ResetGame();

class FuelStation {
    int x, y;
    bool active;
    Car* carRef;
public:
    FuelStation(int startX, int startY, Car* car) {
        x = startX;
        y = startY;
        active = true;
        carRef = car;
    }
    void Draw() {
        if (!active) return;
        DrawRoundRect(x - 7, y - 7, 27, 27, colors[RED], 5);
        DrawString(x-4, y-4, "F", colors[WHITE]);
    }
    bool isAt(int px, int py) {
        if (!active) return false;
        float dx = px - x;
        float dy = py - y;
        return (dx*dx + dy*dy) < 400;
    }
    bool isColliding(float nextX, float nextY) {
        if (!active) return false;
        if (nextX - x < 18 && x - nextX < 18 && nextY - y < 26 && y - nextY < 26) return true;
        return false;
    }
    int getX() {
         return x; 
        }
    int getY() { 
        return y;
     }
    void setActive(bool a) { 
        active = a; }
    bool isActive() { 
        return active; }
};

class FuelStationManager {
private:
    static const int MAX_FUEL_STATIONS = 5;
    static const int TARGET_FUEL_STATIONS = 3;
    FuelStation* fuelStations[MAX_FUEL_STATIONS];
    int activeFuelStationCount;
    Car* carRef;
public:
    FuelStationManager(Car* car) {
        activeFuelStationCount = 0;
        carRef = car;
        for (int i = 0; i < MAX_FUEL_STATIONS; i++) {
            fuelStations[i] = NULL;
        }
    }
    void SpawnFuelStation() {
        if (activeFuelStationCount >= TARGET_FUEL_STATIONS) return;
        int x, y;
        int tries = 0;
        bool valid = false;
        while (tries < 10 && !valid) {
            x = (rand() % 19) * 40 + 20;
            y = (rand() % 19) * 40 + 20;
            valid = carRef->IsOnRoad(x, y) && 
                    !carRef->IsCollidingWithBuilding(x, y) &&
                    !IsCollidingWithFuelStation(x, y);
            tries++;
        }
        if (valid) {
            for (int i = 0; i < MAX_FUEL_STATIONS; i++) {
                if (fuelStations[i] == NULL) {
                    fuelStations[i] = new FuelStation(x, y, carRef);
                    activeFuelStationCount++;
                    break;
                }
            }
        }
    }
    void DrawAll() {
        for (int i = 0; i < MAX_FUEL_STATIONS; i++) {
            if (fuelStations[i] != NULL && fuelStations[i]->isActive()) {
                fuelStations[i]->Draw();
            }
        }
    }
    bool TryRefuel(int carX, int carY) {
        if (!carRef->IsOnRoad(carX, carY) || carRef->IsCollidingWithBuilding(carX, carY)) {
            cout << "Cannot refuel: Car is not on a road" << endl;
            return false;
        }
        for (int i = 0; i < MAX_FUEL_STATIONS; i++) {
            if (fuelStations[i] != NULL && fuelStations[i]->isActive()) {
                if (fuelStations[i]->isAt(carX, carY)) {
                    carRef->Refuel();
                    delete fuelStations[i];
                    fuelStations[i] = NULL;
                    activeFuelStationCount--;
                    cout << "Refueled to max" << endl;
                    return true;
                }
            }
        }
        cout << "No fuel in range" << endl;
        return false;
    }
    bool IsCollidingWithFuelStation(float nextX, float nextY) {
        for (int i = 0; i < MAX_FUEL_STATIONS; i++) {
            if (fuelStations[i] != NULL && fuelStations[i]->isActive()) {
                if (fuelStations[i]->isColliding(nextX, nextY)) {
                    return true;
                }
            }
        }
        return false;
    }
    int GetActiveFuelStationCount() { return activeFuelStationCount; }
    ~FuelStationManager() {
        for (int i = 0; i < MAX_FUEL_STATIONS; i++) {
            if (fuelStations[i] != NULL) {
                delete fuelStations[i];
            }
        }
    }
};

PassengerManager* passengerManager = NULL;
FuelStationManager* fuelStationManager = NULL;

void Road::Draw() {
    bool isHorizontal = (startY == endY);
    if (isHorizontal) {
        DrawRectangle(startX, startY, endX - startX, h, colors[SLATE_GRAY]);
    } else {
        DrawRectangle(startX, startY, h, endY - startY, colors[SLATE_GRAY]);
    }
    DrawDottedLine(startX, startY, endX, endY);
}

void Road::DrawDottedLine(int sx, int sy, int ex, int ey, int lineThickness, int dashSize, int gapSize) {
    bool isHorizontal = (sy == ey);
    int begin, finish;
    if (isHorizontal) 
    {
        if (sx < ex) begin = sx;
        else begin = ex;
        if (sx < ex) finish = ex;
        else finish = sx;
    } 
    else {
        if (sy < ey) begin = sy;
        else begin = ey;
        if (sy < ey) finish = ey;
        else finish = sy;
    }
    int fixedPosition = isHorizontal ? sy + h / 2 : sx + h / 2;
    for (int position = begin; position < finish; position += dashSize + gapSize) 
    {
        int dashEnd;
        if (position + dashSize < finish) dashEnd = position + dashSize;
        else dashEnd = finish;
        if (isHorizontal) {
            DrawLine(position, fixedPosition, dashEnd, fixedPosition, lineThickness, colors[ORANGE]);
        } else {
            DrawLine(fixedPosition, position, fixedPosition, dashEnd, lineThickness, colors[ORANGE]);
        }
    }
}

void RIver::Draw() {
    DrawRectangle(startX, startY, 2 * 40, 10 * 40, colors[SKY_BLUE]);
    DrawRectangle(startX, startY + 4.75 * 40, 2 * 40, 1.5 * 40, colors[BROWN]);
    DrawRectangle(startX, startY * 10, 2 * 40, 5 * 40, colors[LIGHT_GREEN]);
}

void Home::Draw() {
    if (homeType == "GARDEN") 
    {
        DrawSquare(startX, startY, 40, colors[GOLDEN_ROD]);
        DrawSquare(startX + 1, startY + 1, 36, colors[GREEN_YELLOW]);
    } 
    else if(homeType == "CHOTU") 
    {
        DrawSquare(startX, startY, 40, colors[RED]);
        DrawSquare(startX + 1, startY + 1, 36, colors[HOT_PINK]);
    } 
    else if (homeType == "10marla") 
    {
        DrawSquare(startX, startY, 40, colors[GOLDEN_ROD]);
        DrawSquare(startX + 1, startY + 1, 36, colors[SANDY_BROWN]);
    }
     else if (homeType == "2kanal" || homeType == "other2kanal") 
     {
        DrawSquare(startX, startY, 80, colors[BURLY_WOOD]);
        if (homeType == "2kanal") {
            DrawSquare(startX + 10, startY + 10, 60, colors[MAROON]);
        } 
        else{
            DrawSquare(startX + 10, startY + 10, 60, colors[GRAY]);
        }
    }
}

void Building::Draw() {
    if (type == "hospital") {

        DrawRectangle(startX, startY, 2 * 40, 3 * 40, colors[GRAY]);
        DrawRectangle(startX + 10, startY + 10, 2 * 40 - 20, 3 * 40 - 20, colors[LIGHT_SKY_BLUE]);
    } 
    else if (type == "center") 
    {
        DrawSquare(startX, startY, 80, colors[LIGHT_GREEN]);
        DrawCircle(startX + 40, startY + 40, 30, colors[RED]);
        DrawCircle(startX + 40, startY + 40, 20, colors[BLUE]);
    } 
    else if (type == "gender_change")
     {
        DrawRectangle(startX, startY, 80, 80, colors[BLUE]);
        DrawRectangle(startX + 80, startY, 40, 80, colors[LIGHT_SEA_GREEN]);
        DrawString(startX + 30, startY + 40 + 15, "CITY", colors[WHITE]);
        DrawString(startX , startY + 20, "HOSPITAL", colors[WHITE]);
    } 
    else if (type == "mall") 
    {
        DrawRectangle(startX, startY, 80, 80, colors[BLUE_VIOLET]);
        DrawCircle(startX + 40, startY + 40, 35, colors[LIGHT_GRAY]);
        DrawString(startX + 5, startY + 30, "MALL", colors[LIGHT_GOLDEN_ROD_YELLOW]);
    } 
    else if (type == "park") 
    {
        DrawRectangle(startX, startY, 4 * 40, 2 * 40, colors[DARK_OLIVE_GREEN]);
        DrawRoundRect(startX + 0.25 * 40, startY + 0.35 * 40, 60, 50, colors[SKY_BLUE], 7.5);
        DrawString(startX + 75, startY + 30, "PARK", colors[WHITE]);
    } 
    else {
        DrawRectangle(startX, startY, 40, 40, colors[RED]);
        DrawString(startX + 10, startY + 10, "UNKNOWN", colors[WHITE]);
    }
}

void Car::Draw()
 {
    if (!active) return;
    DrawRoundRect(x - 9, y - 13, 18, 26, colors[color], 3);
    DrawRoundRect(x - 6, y - 8.5, 12, 17, colors[BLACK], 3);
    DrawRoundRect(x - 4, y - 6.5, 8, 13, colors[GRAY], 3);
    DrawCircle(x - 7, y - 10, 1.8, colors[BLACK]);
    DrawCircle(x - 7, y + 10, 1.8, colors[BLACK]);
    DrawCircle(x + 7, y - 10, 1.8, colors[BLACK]);
    DrawCircle(x + 7, y + 10, 1.8, colors[BLACK]);
    DrawCircle(x - 4, y - 12, 1.2, colors[YELLOW]);
    DrawCircle(x + 4, y - 12, 1.2, colors[YELLOW]);
    DrawCircle(x - 4, y + 12, 1.2, colors[RED]);
    DrawCircle(x + 4, y + 12, 1.2, colors[RED]);
}

bool Car::IsOnRoad(float nextX, float nextY) {
    for (int i = 0; i < MAX_ROADS; i++) {
        if (roadSegments[i].startX == 0 && roadSegments[i].endX == 0 && 
            roadSegments[i].startY == 0 && roadSegments[i].endY == 0) continue;
        if (roadSegments[i].isHorizontal) {
            int minX, maxX;
            if (roadSegments[i].startX < roadSegments[i].endX) {
                minX = roadSegments[i].startX;
                maxX = roadSegments[i].endX;
            } else {
                minX = roadSegments[i].endX;
                maxX = roadSegments[i].startX;
            }
            if (nextY >= roadSegments[i].startY && nextY <= roadSegments[i].startY + 40 &&
                nextX >= minX && nextX <= maxX) {
                return true;
            }
        } else {
            int minY, maxY;
            if (roadSegments[i].startY < roadSegments[i].endY) {
                minY = roadSegments[i].startY;
                maxY = roadSegments[i].endY;
            } else {
                minY = roadSegments[i].endY;
                maxY = roadSegments[i].startY;
            }
            if (nextX >= roadSegments[i].startX && nextX <= roadSegments[i].startX + 40 &&
                nextY >= minY && nextY <= maxY) {
                return true;
            }
        }
    }
    return false;
}

bool Car::IsCollidingWithBuilding(float nextX, float nextY)
 {
    for (int i = 0; i < MAX_BUILDINGS; i++) {
        if (buildingSegments[i].width == 0) continue;
        if (nextX >= buildingSegments[i].startX - 9 && nextX <= buildingSegments[i].startX + buildingSegments[i].width + 9 &&
            nextY >= buildingSegments[i].startY - 13 && nextY <= buildingSegments[i].startY + buildingSegments[i].height + 13) {
            return true;
        }
    }
    return false;
}

bool Car::IsCollidingWithCar(float nextX, float nextY, Car& other) 
{
    if (!other.IsActive()) return false;
    float otherX = other.GetX(), otherY = other.GetY();
    if (nextX - otherX < 18 && otherX - nextX < 18 && nextY - otherY < 26 && otherY - nextY < 26) return true;
    return false;
}

bool Car::IsOutOfBounds() {
    return x < -10 || x > 800 || y < -10 || y > 800;
}

void Car::Move() {
    if (!active || isPlayer) return;
    float nextX = x, nextY = y;
    switch (direction) {
        case 0: nextX += speed; break;
        case 1: nextY += speed; break;
        case 2: nextX -= speed; break;
        case 3: nextY -= speed; break;
    }
    bool canMove = IsOnRoad(nextX, nextY) && !IsCollidingWithBuilding(nextX, nextY);
    if (canMove) {
        for (int i = 0; i < MAX_NPC_CARS; i++) {
            if (&npcCars[i] != this && npcCars[i].IsActive()) {
                if (IsCollidingWithCar(nextX, nextY, npcCars[i])) {
                    canMove = false;
                    break;
                }
            }
        }
    }
    if (canMove && !IsCollidingWithCar(nextX, nextY, playerCar)) {
        x = nextX;
        y = nextY;
    } else {
        active = false;
    }
    if (IsOutOfBounds()) {
        active = false;
    }
}

class Passenger {
    int x, y;
    float* color;
    bool active;
    int destX, destY;
    Car* carRef;
public:
    Passenger(int startX, int startY, float* col, Car* car) {
        x = startX;
        y = startY;
        color = col;
        active = true;
        carRef = car;
        do {
            destX = (rand() % 18) * 40 + 40;
            destY = (rand() % 18) * 40 + 40;
        } while (!carRef->IsOnRoad(destX, destY) || 
                (destX - x < 200 && x - destX < 200 && destY - y < 200 && y - destY < 200) ||
                carRef->IsCollidingWithBuilding(destX, destY));
    }
    void Draw() {
        if (!active) return;
        if (role == 2) {
            DrawSquare(x - 6, y - 6, 16, colors[SANDY_BROWN]);
            DrawString(x - 3, y - 3, "B", colors[BLACK]);
        } else {
            DrawCircle(x, y + 8, 4, colors[SANDY_BROWN]);
            DrawLine(x, y + 4, x, y - 4, 3, color);
            DrawLine(x, y, x - 6, y - 2, 3, color);
            DrawLine(x, y, x + 6, y - 2, 3, color);
            DrawLine(x, y - 4, x - 4, y - 12, 3, color);
            DrawLine(x, y - 4, x + 4, y - 12, 3, color);
        }
    }
    void DrawDestination() {
        DrawCircle(destX, destY, 10, colors[LIME_GREEN]);
        DrawLine(destX, destY, destX, destY - 20, 4, colors[BLACK]);
    }
    bool isAt(int px, int py) {
        if (!active) return false;
        float dx = px - x;
        float dy = py - y;
        return (dx*dx + dy*dy) < 400;
    }
    bool isAtDestination(int px, int py) {
        float dx = px - destX;
        float dy = py - destY;
        return (dx*dx + dy*dy) < 400;
    }
    bool isColliding(float nextX, float nextY) {
        if (!active){return false;}
        if (nextX - x < 18 && x - nextX < 18 && nextY - y < 26 && y - nextY < 26){return true;}
        return false;
    }
    int getX() { 
        return x; 
    }
    int getY() {
         return y;
         }
    int getDestX() {
         return destX; }
    int getDestY() { 
        return destY; }
    void setActive(bool a) { 
        active = a; }
    bool isActive() { 
        return active; }
};

class PassengerManager {
private:
    static const int MAX_PASSENGERS = 10;
    static const int TARGET_PASSENGERS = 5;
    Passenger* passengers[MAX_PASSENGERS];
    int activePassengerCount;
    float* passengerColors[4];
    int currentPassengerIndex;
    Car* carRef;
public:
    PassengerManager(Car* car) {
        activePassengerCount = 0;
        currentPassengerIndex = -1;
        carRef = car;
        passengerColors[0] = colors[BLUE];
        passengerColors[1] = colors[GREEN];
        passengerColors[2] = colors[RED];
        passengerColors[3] = colors[PURPLE];
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            passengers[i] = NULL;
        }
    }
    int getMAXPASS() {
        return MAX_PASSENGERS;
    }
    void SpawnPassenger() {
        if (activePassengerCount >= TARGET_PASSENGERS) return;
        int x, y;
        int tries = 0;
        bool valid = false;
        while (tries < 10 && !valid) {
            x = (rand() % 19) * 40 + 20;
            y = (rand() % 19) * 40 + 20;
            valid = carRef->IsOnRoad(x, y) && 
                   !carRef->IsCollidingWithBuilding(x, y) &&
                   !IsCollidingWithPassenger(x, y);
            tries++;
        }
        if (valid) {
            for (int i = 0; i < MAX_PASSENGERS; i++) {
                if (passengers[i] == NULL) {
                    passengers[i] = new Passenger(x, y, passengerColors[rand() % 4], carRef);
                    activePassengerCount++;
                    break;
                }
            }
        }
    }
    void DrawAll() {
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i] != NULL && passengers[i]->isActive() && i != currentPassengerIndex) {
                passengers[i]->Draw();
            }
        }
    }
    void DrawDestination() {
        if (currentPassengerIndex != -1 && passengers[currentPassengerIndex] != NULL) {
            passengers[currentPassengerIndex]->DrawDestination();
        }
    }
    bool TryPickupPassenger(int carX, int carY) {
        if (currentPassengerIndex != -1) {
            cout << "Already carrying passenger!" << endl;
            return false;
        }
        if (!carRef->IsOnRoad(carX, carY) || carRef->IsCollidingWithBuilding(carX, carY)) {
            cout << "Cannot pick up passenger: Car is not on a road!" << endl;
            return false;
        }
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i] != NULL && passengers[i]->isActive()) {
                if (passengers[i]->isAt(carX, carY)) {
                    currentPassengerIndex = i;
                    passengers[i]->setActive(false);
                    cout << "Picked up! Destination: " << passengers[i]->getDestX() << "," << passengers[i]->getDestY() << endl;
                    return true;
                }
            }
        }
        cout << "No passenger in range" << endl;
        return false;
    }

    bool TryDropPassenger(int carX, int carY) {
        if (currentPassengerIndex == -1) {
            cout << "No passenger to drop off" << endl;
            return false;
        }
        if (!carRef->IsOnRoad(carX, carY) || carRef->IsCollidingWithBuilding(carX, carY)) {
            cout << "Cannot drop off passenger: Car is not on a road!" << endl;
            return false;
        }
        if (passengers[currentPassengerIndex]->isAtDestination(carX, carY)) {
            delete passengers[currentPassengerIndex];
            passengers[currentPassengerIndex] = NULL;
            activePassengerCount--;
            currentPassengerIndex = -1;
            if (role == 1) {
                score += 10;
            } else if (role == 2) {
                score += 20;
            }
            cout << "Passenger dropped off successfully" << endl;
            return true;
        }
        cout << "Not at destination" << endl;
        return false;
    }

    bool IsCollidingWithPassenger(float nextX, float nextY) {
        if (currentPassengerIndex == -1) {
            return false;
        }
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i] != NULL && passengers[i]->isActive() && i != currentPassengerIndex) {
                if (passengers[i]->isColliding(nextX, nextY)) {
                    return true;
                }
            }
        }
        return false;
    }

    int GetActivePassengerCount() { return activePassengerCount; }
    Passenger* GetPassenger(int index) { 
        if (index >= 0 && index < MAX_PASSENGERS) {
            return passengers[index];}
        return NULL;
    }

    bool IsPassengerActive(int index) {
        return (passengers[index] != NULL && passengers[index]->isActive());
    }

    ~PassengerManager() {
        for (int i = 0; i < MAX_PASSENGERS; i++) {
            if (passengers[i] != NULL) {
                delete passengers[i];
            }
        }
    }
};

bool Car::MovePlayer(int key, Car* npcCars, int numNPCs, PassengerManager* passengerManager, FuelStationManager* fuelManager) {
    if (!isPlayer || stopped) return false;
    float distance = 15;
    float nextX = x, nextY = y;
    switch (key) {
        case GLUT_KEY_LEFT:  
        nextX -= distance;
         break;
        case GLUT_KEY_RIGHT:
         nextX += distance; 
         break;
        case GLUT_KEY_UP:
            nextY += distance;
             break;
        case GLUT_KEY_DOWN: 
         nextY -= distance; 
         break;
        default: return false;
    }
    if (nextX < 0 || nextX > 800 || nextY < 0 || nextY > 800 || !IsOnRoad(nextX, nextY)) {
        return false;
    }
    if (IsCollidingWithBuilding(nextX, nextY)) {
        stopped = true;
        stopTimer = 5000;
        cout << "Collided wait 5 seconds";
        if (role == 1) {
            score = score - 2; 
        } else if (role == 2) {
            score = score - 4; 
        }
        return false;
    }
    for (int i = 0; i < numNPCs; i++) {
        if (IsCollidingWithCar(nextX, nextY, npcCars[i])) {
            stopped = true;
            stopTimer = 5000;
            if (role == 1) {
                score = score - 3;
            } else if (role == 2) {
                score = score - 5; 
            }
            cout << "Collided wait 5 seconds";
            return false;
        }
    }
    if (passengerManager->IsCollidingWithPassenger(nextX, nextY)) {
        stopped = true;
        if (role == 1) {
            score -= 5; 
        } else if (role == 2) {
            score -= 8; 
        }        
        cout << "Collided wait 5 seconds";
        return false;
    }
    x = nextX;
    y = nextY;
    return true;
}

void Car::UpdateStopTimer(int deltaTime) {
    if (stopped) {
        stopTimer -= deltaTime;
        if (stopTimer <= 0) {
            stopped = false;
            stopTimer = 0;
        }
    }
}

struct LeaderboardEntry {
    string name;
    int score;
    LeaderboardEntry(const string& n = "", int s = 0) {
        name = n;
        score = s;
    }
};

class Leaderboard {
private:
    static const int MAX_ENTRIES = 10;
    LeaderboardEntry entries[MAX_ENTRIES];
    int size;
    bool loaded;
    void bubbleSort() {
        for (int i = 0; i < size - 1; i++) {
            for (int j = 0; j < size - i - 1; j++) {
                if (entries[j].score < entries[j + 1].score) {
                    LeaderboardEntry temp = entries[j];
                    entries[j] = entries[j + 1];
                    entries[j + 1] = temp;
                }
            }
        }
    }
public:
    Leaderboard() {
        size = 0;
        loaded = false;
        for (int i = 0; i < MAX_ENTRIES; i++) {
            entries[i] = LeaderboardEntry("", 0);
        }
        reset();
    }
    void reset() 
    {
        remove("leaderboarddata.bin");
        ofstream outFile("leaderboarddata.bin", ios::binary | ios::trunc);
        if (outFile.is_open()) {
            outFile.close();
        }
        size = 0;
        loaded = false;
    }
    void load() {
        if (loaded) return;
        size = 0;
        ifstream inFile("leaderboarddata.bin", ios::binary);
        if (inFile.is_open()) {
            while (size < MAX_ENTRIES) {
                int nameLength;

                if (!inFile.read((char*)&nameLength, sizeof(int))) 
                break;

                if (nameLength < 0 || nameLength > 20) 
                break;

                string name;
                name.resize(nameLength);
                inFile.read(&name[0], nameLength);
                int score;
               
                if (!inFile.read((char*)&score, sizeof(int))) 
                break;

                entries[size] = LeaderboardEntry(name, score);
                size++;
            }
            inFile.close();
            bubbleSort();
            loaded = true;
        }
    }
    void save() {
        ofstream outFile("leaderboarddata.bin", ios::binary | ios::trunc);
        if (outFile.is_open()) {
            for (int i = 0; i < size; i++) {
                int nameLength;
                if (entries[i].name.length() < 19) nameLength = entries[i].name.length();
                else nameLength = 19;
                outFile.write((char*)&nameLength, sizeof(int));
                outFile.write(entries[i].name.c_str(), nameLength);
                outFile.write((char*)&entries[i].score, sizeof(int));
            }
            outFile.close();
        }
    }
    void addEntry(const string& name, int score) {
        string Name = name;
        if (Name.empty()) Name = "NaMaloom";
        if (size < MAX_ENTRIES) {
            entries[size] = LeaderboardEntry(Name, score);
            size++;
        } 
        else if (score > entries[MAX_ENTRIES - 1].score) {
            entries[MAX_ENTRIES - 1] = LeaderboardEntry(Name, score);
        }
        bubbleSort();
    }
    void draw() {
        DrawString(300, 600, "Leaderboard", colors[BLACK]);
        if (size == 0) {
            DrawString(300, 550, "No entries yet!", colors[BLACK]);
        } 
        else {
            for (int i = 0; i < size; i++) {
                string entry = to_string(i + 1) + ". " + entries[i].name + " : " + to_string(entries[i].score);
                DrawString(300, 550 - i * 30, entry, colors[BLACK]);
            }
        }
        DrawString(300, 200, "Press ESC to return", colors[BLACK]);
    }
};

Leaderboard leaderboard;
string playerName = "";
bool isEnteringName = true;

void SpawnNPCCar() {
    if (numNPCs >= MAX_NPC_CARS) return;
    int attempts = 0;
    const int maxAttempts = 10;
    while (attempts < maxAttempts) {
        int roadIndex = rand() % MAX_ROADS;
        while (roadSegments[roadIndex].startX == 0 && roadSegments[roadIndex].startY == 0) {
            roadIndex = rand() % MAX_ROADS;
        }
        float x, y;
        int direction;
        bool fromStart = rand() % 2 == 0;
        if (roadSegments[roadIndex].isHorizontal) 
        {
            if (fromStart) {
                x = roadSegments[roadIndex].startX;
                direction = 0;
            } else {
                x = roadSegments[roadIndex].endX;
                direction = 2;
            }
            y = roadSegments[roadIndex].startY + 20;
        }
         else {
            if (fromStart) {
                y = roadSegments[roadIndex].startY;
                direction = 1;
            } else {
                y = roadSegments[roadIndex].endY;
                direction = 3;
            }
            x = roadSegments[roadIndex].startX + 20;
        }
        Car tempCar(x, y, false, roadIndex);
        tempCar.SetDirection(direction);
        if (tempCar.IsOnRoad(x, y)) {
            bool collision = false;
            for (int i = 0; i < numNPCs; i++) {
                if (tempCar.IsCollidingWithCar(x, y, npcCars[i])) {
                    collision = true;
                    break;
                }
            }
            if (!collision && !tempCar.IsCollidingWithCar(x, y, playerCar) && !tempCar.IsCollidingWithBuilding(x, y)) {
                npcCars[numNPCs] = tempCar;
                numNPCs++;
                return;
            }
        }
        attempts++;
    }
}

void ResetGame() {
    playerCar = Car(20, 760, true);
    numNPCs = 0;
    for(int i = 0; i < MAX_NPC_CARS; i++) 
    {
        npcCars[i] = Car();
    }
    gameTimer = 180.0f;
    score = 0;
    gameOver = false;
    winConditionMet = false;
    if(passengerManager != NULL)
     {
        delete passengerManager;
        passengerManager = NULL;
    }
    if(fuelStationManager != NULL) {
        delete fuelStationManager;
        fuelStationManager = NULL;
    }
    playerName = "";
    isEnteringName = true;
}

void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void GameDisplay() {
    glClearColor(1, 1, 1, 1);
    leaderboard.load();
    glClear(GL_COLOR_BUFFER_BIT);

    if (gameState == 0) { // Start Menu
        if(isEnteringName) {
            DrawString(300, 500, "Enter Your Name:", colors[BLACK]);
            DrawString(300, 450, playerName + "_", colors[BLACK]);
        } 
        else{
            DrawString(300, 500, "BRAIN ROT RUSH", colors[BLACK]);
            DrawString(300, 450, "1. Start Game", colors[selectedOption == 0 ? RED : BLACK]);
            DrawString(300, 400, "2. Leaderboard", colors[selectedOption == 1 ? RED : BLACK]);
            DrawString(300, 350, "3. Reset Leaderboard", colors[selectedOption == 2 ? RED : BLACK]);
            DrawString(300, 300, "4. Exit", colors[selectedOption == 3 ? RED : BLACK]);
        }
    }else if(gameState == 1) 
    { // Role Selection
        DrawString(300, 500, "Select Role", colors[BLACK]);
        DrawString(300, 450, "1. Taxi Driver", colors[selectedOption == 0 ? RED : BLACK]);
        DrawString(300, 400, "2. Delivery ", colors[selectedOption == 1 ? RED : BLACK]);
        DrawString(300, 350, "3. Back", colors[selectedOption == 2 ? RED : BLACK]);
    } 
    else if(gameState == 2){ // GAMING MODE
        DrawRectangle(1*40, 7*40, 15*40, 40, colors[LIME_GREEN]);
        DrawRectangle(1*40+5, 7*40+5, 15*40-10, 40-10, colors[GREEN]);

        RIver river2(17 * 40, 40); river2.Draw();

        Road horizontalRoadBottom(0, 0, 800, 0); 
        horizontalRoadBottom.Draw();
        Road verticalRoadLeft(0, 40, 20, 760); 
        verticalRoadLeft.Draw();
        Road horizontalRoadTop(0, 760, 800, 760); 
        horizontalRoadTop.Draw();
        Road verticalRoadRight(760, 40, 760, 760); 
        verticalRoadRight.Draw();
        Road vertical1(160, 20, 160, 780);
         vertical1.Draw();
        Road vertical2(320, 20, 320, 780);
         vertical2.Draw();
        Road vertical3(440, 20, 440, 780);
         vertical3.Draw();
        Road vertical4(640, 20, 640, 640);
         vertical4.Draw();
        Road horizon1(20, 600, 780, 600);
         horizon1.Draw();
        Road horizon2(20, 440, 660, 440);
         horizon2.Draw();
        Road horizon3(20, 320, 660, 320);
         horizon3.Draw();
        Road horizon4(20, 240, 780, 240); 
        horizon4.Draw();
        Road horizon5(20, 120, 660, 120); 
        horizon5.Draw();
        Road vertical5(6 * 40, 17 * 40, 6 * 40, 19 * 40);
         vertical5.Draw();
        Road vertical6(14 * 40, 13 * 40, 14 * 40, 15 * 40);
         vertical6.Draw();
        Road vertical8(6 * 40, 1 * 40, 6 * 40, 3 * 40); 
        vertical8.Draw();
        Road vertical9(14 * 40, 1 * 40, 14 * 40, 3 * 40);
         vertical9.Draw();
        Road vertical10(6 * 40, 12 * 40, 6 * 40, 15 * 40); 
        vertical10.Draw();
        Road vertical11(6 * 40, 9 * 40, 6 * 40, 11 * 40);
         vertical11.Draw();
        Road vertical13(15 * 40, 16 * 40, 15 * 40, 19 * 40);
         vertical13.Draw();
        Road vertical14(2 * 40, 16 * 40, 2 * 40, 19 * 40);
         vertical14.Draw();
        Road horizon8(1 * 40, 17 * 40, 4 * 40, 17 * 40);
         horizon8.Draw();
        Road vertical15(6 * 40, 4 * 40, 6 * 40, 9 * 40); 
        vertical15.Draw();
        Road vertical16(13 * 40, 7 * 40, 13 * 40, 11 * 40);
         vertical16.Draw();
        Road horizonriv(17 * 40, 6 * 40, 19 * 40, 6 * 40);
         horizonriv.Draw();
        Road horizonpark(12*40,17*40,19*40,17*40);
         horizonpark.Draw();
        Building center(360, 360, "center");
         center.Draw();
        Building gender(40, 40, "gender_change");
         gender.Draw();
        Building p1(480, 160, "park");
         p1.Draw();
        Building m1(360, 160, "mall");
         m1.Draw();

        Home h1(40, 160, "other2kanal");
         h1.Draw();
        Home h1ga(120, 160, "GARDEN"); 
        h1ga.Draw();
        Home h1gb(120, 200, "GARDEN"); 
        h1gb.Draw();
        Home h2(80, 360, "other2kanal");
         h2.Draw();
        Home h2ga(40, 360, "GARDEN"); 
        h2ga.Draw();
        Home h2gb(40, 400, "GARDEN");
         h2gb.Draw();

        Home h3a(200, 40, "CHOTU"); 
        Home h3b(280, 40, "GARDEN");
         Home h3c(280, 80, "CHOTU");
          Home h3d(360, 40, "other2kanal"); 
          Home h3e(480, 40, "2kanal");
        h3a.Draw(); h3b.Draw(); h3c.Draw(); h3d.Draw(); h3e.Draw();

        Home h4a(200, 640, "CHOTU"); 
        Home h4b(240, 640, "GARDEN"); 
        Home h4c(280, 640, "CHOTU"); 
        Home h4d(280, 680, "CHOTU"); 
        Home h4e(280, 720, "GARDEN"); 
        Home h4f(200, 720, "CHOTU"); 
        Home h4g(200, 680, "10marla");
        h4a.Draw(); h4b.Draw(); h4c.Draw(); h4d.Draw(); h4e.Draw(); h4f.Draw(); h4g.Draw();

        Home h5a(360, 680, "other2kanal"); 
        Home h5b(360, 640, "GARDEN");
         Home h5c(400, 640, "GARDEN");
        h5a.Draw(); h5b.Draw(); h5c.Draw();

        Home h6a(480, 520, "2kanal"); 
        Home h6b(480, 480, "GARDEN");
        Home h6c(520, 480, "GARDEN");
        Home h6d(560, 480, "CHOTU"); 
        Home h6e(600, 480, "10marla");
        h6a.Draw(); h6b.Draw(); h6c.Draw(); h6d.Draw(); h6e.Draw();

        Home h8a(1*40, 18*40, "GARDEN"); 
        Home h8b(3*40, 18*40, "GARDEN"); 
        Home h8c(1*40, 16*40, "GARDEN");
         Home h8d(3*40, 16*40, "GARDEN");
        h8a.Draw(); h8b.Draw(); h8c.Draw(); h8d.Draw();

        Home h9a(5*40, 14*40, "GARDEN");
         Home h9b(5*40, 12*40, "GARDEN"); 
         Home h9c(7*40, 14*40, "GARDEN"); 
         Home h9d(7*40, 12*40, "GARDEN");
        h9a.Draw(); h9b.Draw(); h9c.Draw(); h9d.Draw();

        Home h10(14*40, 9*40, "2kanal");
        Home h10a(12*40, 9*40, "10marla");
        Home h10b(12*40, 10*40, "CHOTU");
        Home h10c(15*40, 13*40, "10marla"); 
        Home h10d(15*40, 14*40, "CHOTU");
        h10.Draw(); h10a.Draw(); h10b.Draw(); h10c.Draw(); h10d.Draw();

        Home h11a(5*40, 9*40, "10marla");
        Home h11b(5*40, 10*40, "CHOTU"); 
        Home h11c(7*40, 9*40, "10marla");
         Home h11d(7*40, 10*40, "CHOTU");
        h11a.Draw(); h11b.Draw(); h11c.Draw(); h11d.Draw();
        Home h12a(5*40, 4*40, "10marla");
         Home h12b(5*40, 5*40, "CHOTU"); 
         Home h12c(7*40, 5*40, "10marla"); Home h12d(7*40, 4*40, "CHOTU");
        h12a.Draw(); h12b.Draw(); h12c.Draw(); h12d.Draw();
        Home h13a(15*40, 2*40, "GARDEN"); Home h13b(15*40, 1*40, "CHOTU"); 
        Home h13c(5*40, 2*40, "10marla");
        h13a.Draw(); h13b.Draw(); h13c.Draw();
        Home h14(1*40, 12*40, "CHOTU"); 
        Home h14a(1*40, 13*40, "GARDEN"); 
        Home h14b(1*40, 14*40, "10marla"); 
        Home h14c(2*40, 14*40, "CHOTU"); 
        Home h14d(3*40, 14*40, "10marla"); 
        Home h14e(2*40, 12*40, "CHOTU");
         Home h14f(3*40, 12*40, "10marla");
        h14.Draw(); h14a.Draw(); h14b.Draw(); h14c.Draw(); h14d.Draw(); h14e.Draw(); h14f.Draw();

        DrawRectangle(12*40, 18*40, 120, 40, colors[LIME_GREEN]);
        DrawRectangle(16*40, 18*40, 120, 40, colors[LIME_GREEN]);
        DrawRectangle(12*40, 16*40, 120, 40, colors[LIME_GREEN]);
        DrawRectangle(16*40, 16*40, 120, 40, colors[LIME_GREEN]);
        DrawRectangle(12*40+5, 18*40+5, 110, 30, colors[GREEN]);
        DrawRectangle(16*40+5, 18*40+5, 110, 30, colors[GREEN]);
        DrawRectangle(12*40+5, 16*40+5, 110, 30, colors[GREEN]);
        DrawRectangle(16*40+5, 16*40+5, 110, 30, colors[GREEN]);
        
        DrawRectangle(9*40, 12 * 40, 80, 40, colors[BLUE]);
        DrawRectangle(9*40+5, 12*40+5, 70, 30, colors[GOLDEN_ROD]);
        DrawString(9*40+25, 12*40+10, "LC", colors[BLUE]);

        DrawRectangle(9*40, 14 * 40, 80, 40, colors[LIGHT_SKY_BLUE]);
        DrawRectangle(9*40+5, 14*40+5, 70, 30, colors[BLUE]);
        DrawString(9*40+15, 14*40+10, "Fast", colors[LIGHT_SKY_BLUE]);

        Road horizon6(2 * 40, 13 * 40, 8 * 40, 13 * 40); 
        horizon6.Draw();

        Road horizonfinal(20,13*40,760,13*40); 
        horizonfinal.Draw();

        if (passengerManager != NULL) {
            passengerManager->DrawAll();
            passengerManager->DrawDestination();
        }

        if (fuelStationManager != NULL) {
            fuelStationManager->DrawAll();
        }

        playerCar.Draw();
        for (int i = 0; i < numNPCs; i++) {
            if (npcCars[i].IsActive()) {
                npcCars[i].Draw();
            }
        }

        // Draw timer, fuel level, score, and role at the top
        DrawString(10, 820, "Time: " + to_string((int)gameTimer) + "s", colors[BLACK]);
        DrawString(250, 820, "Fuel: " + to_string((int)playerCar.GetFuelLevel()), colors[BLACK]);
        DrawString(450, 820, "Score: " + to_string(score), colors[BLACK]);
        
        // Add Role Display
       
        string roleText;
        if (role == 1) {
            roleText = "Taxi";
        } else if (role == 2) {
            roleText = "Delivery";
        } else {
            roleText = "None";
        }
        DrawString(680, 820, "Role: " + roleText, colors[BLACK]);

    } else if (gameState == 3) { // Game Over
        if (winConditionMet) {
            DrawString(300, 500, "You Win!", colors[GREEN]);
            DrawString(300, 450, "Score: " + to_string(score), colors[BLACK]);
        } else {
            DrawString(300, 500, "Game Over & YOU LOST!", colors[RED]);
            DrawString(300, 450, "Score: " + to_string(score), colors[BLACK]);
        }
        DrawString(300, 400, "1. Main Menu", colors[selectedOption == 0 ? RED : BLACK]);
        DrawString(300, 350, "2. Exit", colors[selectedOption == 1 ? RED : BLACK]);
    } else if (gameState == 4) { // Leaderboard
        leaderboard.draw();
    }
    glutSwapBuffers();
}

void NonPrintableKeys(int key, int x, int y) {
    if (gameState == 2) {
        if (passengerManager != NULL && fuelStationManager != NULL && playerCar.MovePlayer(key, npcCars, numNPCs, passengerManager, fuelStationManager)) {
            glutPostRedisplay();
        }
    }
}

void PrintableKeys(unsigned char key, int x, int y) {
    if (gameState == 0) {
        if (isEnteringName) {
            if (key >= 32 && key <= 126 && playerName.length() < 19) {
                playerName += key;
            } 
            else if (key == 8 && !playerName.empty()) {
                playerName.pop_back();
                cout << "Removed from name: " << playerName << endl;
            } 
            else if (key == 13) 
            {
                if (playerName.empty()) {
                    playerName = "NaMaloom";
                }
                isEnteringName = false;
                selectedOption = 0;
                cout << "Name finalized: " << playerName << endl;
            }
        } 
        else{
            if (key == '1') {
                gameState = 1;
                selectedOption = 0;
            } 
            else if (key == '2') {
                gameState = 4;
                selectedOption = 0;
            } 
            else if (key == '3') {
                leaderboard.reset();
                cout << "Leaderboard reset!" << endl;
            } 
            else if (key == '4') {
                exit(1);
            }
            selectedOption = (key == '1') ? 0 : (key == '2') ? 1 : (key == '3') ? 2 : (key == '4') ? 3 : selectedOption;
        }
    }
     else if (gameState == 1) {
        if (key == '1') {
            role = 1;
            gameState = 2;
        } 
        else if (key == '2') {
            role = 2;
            gameState = 2;
        } 
        else if (key == '3') {
            gameState = 0;
            selectedOption = 0;
        }
        selectedOption = (key == '1') ? 0 : (key == '2') ? 1 : (key == '3') ? 2 : selectedOption;
    } 
    else if (gameState == 2) {
        if (key == 27) {
            gameState = 3;
            gameOver = true;
            selectedOption = 0;
        }
        if (key == 'p' || key == 'P') {
            passengerManager->TryPickupPassenger(playerCar.GetX(), playerCar.GetY());
        }
        if (key == 'd' || key == 'D') {
            passengerManager->TryDropPassenger(playerCar.GetX(), playerCar.GetY());
        }
        if (key == 'f' || key == 'F') {
            fuelStationManager->TryRefuel(playerCar.GetX(), playerCar.GetY());
        }
    }
     else if (gameState == 3) {
        if (key == '1') {
            gameState = 0;
            selectedOption = 0;
            playerName = "";
            isEnteringName = true;
            ResetGame();
        } else if (key == '2') {
            exit(1);
        }
        selectedOption = (key == '1') ? 0 : (key == '2') ? 1 : selectedOption;
    } 
    else if (gameState == 4) {
        if (key == 27) {
            gameState = 0;
            isEnteringName = false;
            selectedOption = 0;
        }
    }
    glutPostRedisplay();
}

void Timer(int m) {
    static bool initialized = false;
    if (gameState == 2) {
        if (!initialized) {
            passengerManager = new PassengerManager(&playerCar);
            fuelStationManager = new FuelStationManager(&playerCar);
            for (int i = 0; i < 5; i++) {
                passengerManager->SpawnPassenger();
            }
            for (int i = 0; i < 3; i++) {
                fuelStationManager->SpawnFuelStation();
            }
            initialized = true;
        }
        gameTimer = gameTimer - 0.1f < 0.0f ? 0.0f : gameTimer - 0.1f;
        playerCar.DecreaseFuel(0.2f);
        if (score > 100) 
        {
            winConditionMet = true;
            gameOver = true;
            gameState = 3;
            selectedOption = 0;
            initialized = false;
            string nameToSave = playerName.empty() ? "NaMaloom" : playerName;
            leaderboard.addEntry(nameToSave, score);
            leaderboard.save();
        }

        if (playerCar.GetFuelLevel() <= 0 || gameTimer <= 0) 
        {
            gameOver = true;
            gameState = 3;
            selectedOption = 0;
            initialized = false;
            cout << "Game Over! Fuel: " << playerCar.GetFuelLevel() << ", Time: " << gameTimer << endl;
            string nameToSave = playerName.empty() ? "NaMaloom" : playerName;
            leaderboard.addEntry(nameToSave, score);
            leaderboard.save();
        }
        playerCar.UpdateStopTimer(100);

        for (int i = 0; i < numNPCs; i++) 
        {
            if (npcCars[i].IsActive()) {
                npcCars[i].Move();
            }
        }

        for (int i = 0; i < numNPCs; i++) {
            if (!npcCars[i].IsActive()) {
                for (int j = i; j < numNPCs - 1; j++) {
                    npcCars[j] = npcCars[j + 1];
                }
                numNPCs--;
                i--;
                SpawnNPCCar();
            }
        }

        while (numNPCs < MAX_NPC_CARS) {
            SpawnNPCCar();
        }

        if (passengerManager != NULL) 
        {
            while (passengerManager->GetActivePassengerCount() < 5)
             {
                passengerManager->SpawnPassenger();
            }
        }
        if (fuelStationManager != NULL) 
        {
            while (fuelStationManager->GetActiveFuelStationCount() < 3) 
            {
                fuelStationManager->SpawnFuelStation();
            }
        }
    }
    glutPostRedisplay();
    glutTimerFunc(100, Timer, 0);
}

void MousePressedAndMoved(int x, int y) {
    glutPostRedisplay();
}

void MouseMoved(int x, int y) {
    glutPostRedisplay();
}

void MouseClicked(int button, int state, int x, int y) {
    glutPostRedisplay();
}

int main(int argc, char* argv[]) {
    srand(time(0));
    int width = 800, height = 860;
    InitRandomizer();
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(width, height);
    glutCreateWindow("BRAIN ROT RUSH");
    SetCanvasSize(width, height);
    glutDisplayFunc(GameDisplay);
    glutSpecialFunc(NonPrintableKeys);
    glutKeyboardFunc(PrintableKeys);
    glutTimerFunc(1000.0, Timer, 0);
    glutMouseFunc(MouseClicked);
    glutPassiveMotionFunc(MouseMoved);
    glutMotionFunc(MousePressedAndMoved);
    glutMainLoop();
    return 1;
}
#endif 