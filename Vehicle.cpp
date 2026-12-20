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
    // Traffic starts on its route, facing the next point
    if (aiPath != nullptr && !aiPath->isEmpty()) {
        const Path::Node* start = aiPath->getNode(startNode);
        this->position = start->point;
        aiTarget = start->next;
        Vector3 toNext = Vector3Subtract(aiTarget->point, this->position);
        this->heading = atan2f(toNext.x, toNext.z);
    }
}

void Vehicle::update(float dt , const Map & map) {
    if (!playerControlled) input = computeAIInput(map);

    speed += input.throttle *  acceleration *  dt;
    // slow
    speed -= speed *  drag *  dt;
    if (input.brake) {
        float slow = brakeStrength *  dt;
        if (fabsf(speed) <= slow) speed = 0.0f;
        else speed -= (speed > 0 ? slow : -slow);
    }
    speed = Clamp(speed , -maxReverseSpeed , maxSpeed);

    // Steering depends on speed: no turning while stopped
    float speedFactor = Clamp(speed / (maxSpeed *  0.4f) , -1.0f , 1.0f);
    // Arcade style: A always turns the nose left, even in reverse
    if (arcadeReverseSteering) speedFactor = fabsf(speedFactor);
    heading = wrapAngle(heading + input.steer *  turnRate *  speedFactor *  dt);

    Vector3 oldPosition = position;
    position = Vector3Add(position , Vector3Scale(forwardFromHeading(heading) , speed *  dt));
    if (map.collidesWithSolid(getBoundingBox()) || map.hitsOtherVehicle(getBoundingBox(), this)) {
        position = oldPosition;
        speed = -speed *  0.3f;
    }
}

DriveInput Vehicle::computeAIInput(const Map& map) {
    DriveInput ai;
    if (aiTarget==nullptr) {
        ai.brake = true;
        return ai;
    }

    // Drive like a player would: by setting input
    Vector3 toTarget = Vector3Subtract(aiTarget->point, position);
    toTarget.y = 0.0f;
    // Near the corner, so aim for the next one
    if (Vector3Length(toTarget) < 6.0f) {
        aiTarget = aiTarget->next;
        toTarget = Vector3Subtract(aiTarget->point, position);
        toTarget.y = 0.0f;
    }

    // Steer toward the target
    float desired = atan2f(toTarget.x, toTarget.z);
    float diff = wrapAngle(desired - heading);
    ai.steer = Clamp(diff * 2.0f, -1.0f, 1.0f);

    // Slow down for turns and stop for obstacles
    float targetSpeed = (fabsf(diff) > 0.3f) ? 7.0f : cruiseSpeed;
    if (map.isPathBlocked(position, forwardFromHeading(heading), 9.0f, this)) targetSpeed = 0.0f; // Something is in front

    // Gas or brake toward the target speed
    if (speed < targetSpeed - 0.5f) ai.throttle = 1.0f;
    // incomplete
    else if (speed > targetSpeed + 1.5f || targetSpeed == 0.0f) ai.brake = true;
    return ai;
}

// Set the car model
void Vehicle::setLook(const CarModel* model) { look = model; }

void Vehicle::draw() const {
    // Use the 3D model if available
    if (look != nullptr) {
        float s = look->scale; // Model size
        DrawModelEx(look->model, position, { 0.0f, 1.0f, 0.0f },
                    heading * RAD2DEG + ModelLibrary::CAR_YAW_OFFSET, { s, s, s }, WHITE);
        return;
    }

    rlPushMatrix();
    rlTranslatef(position.x , position.y , position.z);
    rlRotatef(heading *  RAD2DEG , 0.0f , 1.0f , 0.0f);

    // body
    DrawCube({ 0.0f , size.y / 2.0f , 0.0f } , size.x , size.y , size.z , color);
    // cabin
    DrawCube({ 0.0f , size.y + 0.3f , -0.3f } , size.x *  0.85f , 0.6f , size.z *  0.5f , DARKGRAY);
    // headlights (front)
    DrawCube({ 0.0f , size.y / 2.0f , size.z / 2.0f } , size.x *  0.8f , 0.3f , 0.05f , YELLOW);

    rlPopMatrix();
}

BoundingBox Vehicle::getBoundingBox() const {
    bool facingX = fabsf(sinf(heading)) > fabsf(cosf(heading));
    float halfX = (facingX ? size.z : size.x) / 2.0f;
    float halfZ = (facingX ? size.x : size.z) / 2.0f;

    BoundingBox box;
    box.min = { position.x - halfX , position.y + 0.1f , position.z - halfZ };
    box.max = { position.x + halfX , position.y + size.y , position.z + halfZ };
    return box;
}

// getters n setters type
void Vehicle::setInput(DriveInput newInput) { input = newInput; }
void Vehicle::setPlayerControlled(bool controlled) {
    playerControlled = controlled;
    // A car taken by the player leaves its route
    if (controlled) aiTarget = nullptr;
}

bool Vehicle::isPlayerControlled() const { return playerControlled; }
Vector3 Vehicle::getPosition() const { return position; }
float Vehicle::getHeading() const { return heading; }
float Vehicle::getSpeed() const { return speed; }
