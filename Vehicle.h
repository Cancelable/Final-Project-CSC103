#ifndef VEHICLE_H
#define VEHICLE_H

#include "raylib.h"
#include "Path.h"

class Map;
struct CarModel;

struct DriveInput {
    float throttle = 0.0f;
    float steer = 0.0f; // positive is lefter
    bool brake = false;
};

class Vehicle {
    public:
        // Traffic cars take a route and a starting point on it
        Vehicle(Vector3 position, float heading, Color color, const Path* aiPath = nullptr, int startNode = 0);

        void update(float dt , const Map & map);
        void draw() const;

        void setInput(DriveInput newInput);
        void setPlayerControlled(bool controlled);
        bool isPlayerControlled() const;

        Vector3 getPosition() const;
        float getHeading() const;
        float getSpeed() const;
        BoundingBox getBoundingBox() const;
// Use a 3D model instead of boxes
void setLook(const CarModel* model);

private:
    const CarModel* look = nullptr; // Car model from ModelLibrary
        DriveInput computeAIInput(const Map& map); // Traffic driver

        Vector3 position;
        float heading; // radians
        float speed;
        Vector3 size;
        Color color;

        DriveInput input;
        bool playerControlled;
        const Path *  aiPath;
        const Path::Node *  aiTarget;

        // PID but not rlly
        float maxSpeed;
        float maxReverseSpeed;
        float acceleration;
        float brakeStrength;
        float drag;
        float turnRate;
        bool arcadeReverseSteering; // True: A backs up to the right
        float cruiseSpeed; // AI speed on straight roads
};

#endif // VEHICLE_H
