#ifndef VEHICLE_H
#define VEHICLE_H

#include "raylib.h"
#include "Path.h"

class Map;

struct DriveInput {
    float throttle = 0.0f;
    float steer = 0.0f; // positive is lefter
    bool brake = false;
};

class Vehicle {
    public:
        Vehicle(Vector3 position , float heading , Color color , const Path *  aiPath = nullptr);

        void update(float dt , const Map & map);
        void draw() const;

        void setInput(DriveInput newInput);
        void setPlayerControlled(bool controlled);
        bool isPlayerControlled() const;

        Vector3 getPosition() const;
        float getHeading() const;
        float getSpeed() const;
        BoundingBox getBoundingBox() const;

    private:
        DriveInput computeAIInput();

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
};

#endif // VEHICLE_H
