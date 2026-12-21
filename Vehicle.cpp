#include "Vehicle.h"
#include "Globals.h"
#include "Map.h"
#include "Models.h"
#include "raymath.h"
#include "rlgl.h" // ships with raylib; used to draw a rotated cube
#include <cmath>

Vehicle::Vehicle(Vector3 position, float heading, Color color, const Path* aiPath, int startNode)
    : position(position) ,
      heading(heading) ,
      speed(0.0f) ,
      size{ 2.0f , 1.4f , 4.2f } ,
      color(color) ,
      playerControlled(false) ,
      aiPath(aiPath) ,
      aiTarget(aiPath ? aiPath->getStart() : nullptr) ,
      maxSpeed(28.0f) ,
      maxReverseSpeed(8.0f) ,
      acceleration(14.0f) ,
      brakeStrength(30.0f) ,
      drag(0.6f) ,
      turnRate(2.2f),
      arcadeReverseSteering(true),
      cruiseSpeed(13.0f) {
    // starts route w heading already set to next point
    if (aiPath != nullptr && !aiPath->isEmpty()) {
        const Path::Node* start = aiPath->getNode(startNode);
        this->position = start->point;
        aiTarget = start->next;
        Vector3 toNext = Vector3Subtract(aiTarget->point, this->position);
        this->heading = atan2f(toNext.x, toNext.z);
    }
}

void Vehicle::update(float dt, const Map& map) {
    if (!playerControlled) input = computeAIInput(map);

    // --- Speed ---
    speed += input.throttle * acceleration * dt;
    speed -= speed * drag * dt; // drag
    if (input.brake) {
        float slow = brakeStrength * dt;
        if (fabsf(speed) <= slow) speed = 0.0f;
        else speed -= (speed > 0 ? slow : -slow);
    }
    speed = Clamp(speed, -maxReverseSpeed, maxSpeed);


    float speedFactor = Clamp(speed / (maxSpeed * 0.4f), -1.0f, 1.0f);
    if (arcadeReverseSteering) speedFactor = fabsf(speedFactor);
    float oldHeading = heading;
    heading = wrapAngle(heading + input.steer * turnRate * speedFactor * dt);

    // bounce back in cases of vehicle collision
    Vector3 oldPosition = position;
    position = Vector3Add(position, Vector3Scale(forwardFromHeading(heading), speed * dt));
    if (map.carCollides(getFootprint(), this)) {
        position = oldPosition;
        heading = oldHeading;
        speed = -speed * 0.3f; // small bounce back
    }
}

DriveInput Vehicle::computeAIInput(const Map& map) {
    DriveInput ai;
    if (aiTarget == nullptr) {
        ai.brake = true;
        return ai;
    }

    Vector3 toTarget = Vector3Subtract(aiTarget->point, position);
    toTarget.y = 0.0f;
    if (Vector3Length(toTarget) < 6.0f) {
        aiTarget = aiTarget->next;
        toTarget = Vector3Subtract(aiTarget->point, position);
        toTarget.y = 0.0f;
    }

    float desired = atan2f(toTarget.x, toTarget.z);
    float diff = wrapAngle(desired - heading);
    ai.steer = Clamp(diff * 2.0f, -1.0f, 1.0f);

    // adjust to meet target
    float targetSpeed = (fabsf(diff) > 0.3f) ? 7.0f : cruiseSpeed;
    if (map.isPathBlocked(position, forwardFromHeading(heading), 9.0f, this)) targetSpeed = 0.0f;
    if (speed < targetSpeed - 0.5f) ai.throttle = 1.0f;
    else if (speed > targetSpeed + 1.5f || targetSpeed == 0.0f) ai.brake = true;
    return ai;
}

void Vehicle::setLook(const CarModel* model) {
    look = model;
    if (model == nullptr) return;
    BoundingBox b = GetModelBoundingBox(model->model);
    size = { (b.max.x - b.min.x) * model->scale, (b.max.y - b.min.y) * model->scale,
             (b.max.z - b.min.z) * model->scale };
}

void Vehicle::draw() const {
    if (look != nullptr) {
        float s = look->scale;
        DrawModelEx(look->model, position, { 0.0f, 1.0f, 0.0f },
                    heading * RAD2DEG + ModelLibrary::CAR_YAW_OFFSET, { s, s, s }, WHITE);
        return;
    }

    
    rlPushMatrix();
    rlTranslatef(position.x, position.y, position.z);
    rlRotatef(heading * RAD2DEG, 0.0f, 1.0f, 0.0f);

    // body
    DrawCube({ 0.0f , size.y / 2.0f , 0.0f } , size.x , size.y , size.z , color);
    // cabin
    DrawCube({ 0.0f , size.y + 0.3f , -0.3f } , size.x *  0.85f , 0.6f , size.z *  0.5f , DARKGRAY);
    // headlights (front)
    DrawCube({ 0.0f , size.y / 2.0f , size.z / 2.0f } , size.x *  0.8f , 0.3f , 0.05f , YELLOW);

    rlPopMatrix();
}

OrientedBox Vehicle::getFootprint() const { // car oriented box
    OrientedBox box;
    box.center = position;
    box.halfWidth = size.x / 2.0f;
    box.halfLength = size.z / 2.0f;
    box.heading = heading;
    box.yMin = position.y + 0.1f;
    box.yMax = position.y + size.y;
    return box;
}

void Vehicle::setInput(DriveInput newInput) { input = newInput; }
void Vehicle::setPlayerControlled(bool controlled) {
    playerControlled = controlled;
    // if you get in it get rid of the car's regular ai
    if (controlled) aiTarget = nullptr;
}
bool Vehicle::isPlayerControlled() const { return playerControlled; }
Vector3 Vehicle::getPosition() const { return position; }
float Vehicle::getHeading() const { return heading; }
float Vehicle::getSpeed() const { return speed; }
