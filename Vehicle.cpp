#include "Vehicle.h"
#include "Globals.h"
#include "Map.h"
#include "raymath.h"
#include "rlgl.h" // ships with raylib; used to draw a rotated cube
#include <cmath>

Vehicle::Vehicle(Vector3 position , float heading , Color color , const Path *  aiPath)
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
      arcadeReverseSteering(true) {}

void Vehicle::update(float dt , const Map & map) {
    if (!playerControlled) input = computeAIInput();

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
    if (map.collidesWithSolid(getBoundingBox())) {
        position = oldPosition;
        speed = -speed *  0.3f;
    }
}

DriveInput Vehicle::computeAIInput() {
    DriveInput ai;
    if (aiTarget==nullptr) {
        ai.brake = true;
        return ai;
    }

    // incomplete
    ai.brake = true;
    return ai;
}

void Vehicle::draw() const {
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
void Vehicle::setPlayerControlled(bool controlled) { playerControlled = controlled; }
bool Vehicle::isPlayerControlled() const { return playerControlled; }
Vector3 Vehicle::getPosition() const { return position; }
float Vehicle::getHeading() const { return heading; }
float Vehicle::getSpeed() const { return speed; }
