#include "User.h"
#include "Map.h"
#include "Vehicle.h"
#include "raymath.h"

User::User(
      Vector3 position) : Character(position , DARKBLUE) ,
      state(PlayerState::OnFoot) ,
      currentVehicle(nullptr) ,
      health(100) ,
      walkSpeed(4.0f) ,
      runSpeed(9.0f) ,
      turnSpeed(2.8f) {}

void User::update(float dt , Map & map) {
    // f to hop in
    if (IsKeyPressed(KEY_F)) {
        if (state==PlayerState::OnFoot) tryEnterVehicle(map);
        else exitVehicle(map);
    }
    if (state==PlayerState::OnFoot) updateOnFoot(dt , map);
    else updateDriving();
}

void User::updateOnFoot(float dt , const Map & map) {
    if (IsKeyDown(KEY_A)) heading += turnSpeed *  dt;
    if (IsKeyDown(KEY_D)) heading -= turnSpeed *  dt;
    heading = wrapAngle(heading);
    float move = 0.0f;
    if (IsKeyDown(KEY_W)) move += 1.0f;
    if (IsKeyDown(KEY_S)) move -= 0.5f;
    float speed = IsKeyDown(KEY_LEFT_SHIFT) ? runSpeed : walkSpeed;
    if (map.isInWater(getBoundingBox())) speed * = 0.4f;
    Vector3 delta = Vector3Scale(forwardFromHeading(heading) , move *  speed *  dt);
    moveWithCollision(delta , map);
}

void User::updateDriving() {
    DriveInput input;
    if (IsKeyDown(KEY_W)) input.throttle += 1.0f;
    if (IsKeyDown(KEY_S)) input.throttle -= 1.0f;
    if (IsKeyDown(KEY_A)) input.steer += 1.0f;
    if (IsKeyDown(KEY_D)) input.steer -= 1.0f;
    input.brake = IsKeyDown(KEY_SPACE);
    currentVehicle->setInput(input);
    position = currentVehicle->getPosition();
    heading = currentVehicle->getHeading();
}

void User::tryEnterVehicle(Map & map) {
    Vehicle * car = map.findNearestVehicle(position , ENTER_CAR_RANGE);
    if (car==nullptr) return;
    currentVehicle = car;
    currentVehicle->setPlayerControlled(true);
    state = PlayerState::Driving;
}

void User::exitVehicle(const Map & map) {
    if (currentVehicle==nullptr) return;
    // if u cant leave on the left leave on the right
    float carHeading = currentVehicle->getHeading();
    Vector3 carPos = currentVehicle->getPosition();
    Vector3 left = forwardFromHeading(carHeading + PI / 2.0f);
    Vector3 sides[2] = { left , Vector3Scale(left , -1.0f) };
    position = spot; // spot to get out the car (left for rn)
        if (!map.collidesWithSolid(getBoundingBox())) {
            heading = carHeading;
            currentVehicle->setInput(DriveInput{}); // car realizes ur out
            currentVehicle->setPlayerControlled(false);
            currentVehicle = nullptr;
            state = PlayerState::OnFoot;
            return;
        }
}

void User::draw() const {
    if (state==PlayerState::OnFoot) Character::draw();
}

PlayerState User::getState() const {
    return state;
}

Vehicle *  User::getVehicle() const {
    return currentVehicle;
}

int User::getHealth() const {
    return health;
}
