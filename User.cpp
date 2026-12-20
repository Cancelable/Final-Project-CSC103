#include "User.h"
#include "Map.h"
#include "Vehicle.h"
#include "raymath.h"

User::User(
      Vector3 position) : Character(position , DARKBLUE) ,
      state(PlayerState::OnFoot) ,
      moveState(MoveState::Standing),
      currentVehicle(nullptr) ,
      health(100) ,
      velocity{ 0.0f, 0.0f, 0.0f },
      lookYaw(0.0f),
      lookPitch(0.3f),
      wasCursorLocked(false),
      mouseSkipFrames(0),
      mouseSensitivity(0.003f),
      walkSpeed(5.5f),
      sprintSpeed(8.5f),
      crouchSpeed(2.5f),
      groundAcceleration(60.0f),
      airAcceleration(12.0f),
      gravity(26.0f),
      jumpVelocity(8.5f),
      slideBoost(4.0f),
      slideFriction(6.0f),
      standHeight(1.8f),
      crouchHeight(1.1f),
      slideHeight(0.8f) {}

void User::update(float dt , Map & map) {
    // f to hop in
    if (IsKeyPressed(KEY_F)) {
        if (state==PlayerState::OnFoot) tryEnterVehicle(map);
        else exitVehicle(map);
    }

    if (state==PlayerState::OnFoot) updateOnFoot(dt , map);
    else updateDriving();
}

void User::updateLook() {
    // Only read the mouse while it is locked
    if (!IsCursorHidden()) {
        wasCursorLocked = false;
        return;
    }
    Vector2 mouse = GetMouseDelta();

    // Ignore the fake movement caused by locking the mouse
    if (!wasCursorLocked) {
        wasCursorLocked = true;
        mouseSkipFrames = 2;
    }
    if (mouseSkipFrames > 0) {
        mouseSkipFrames--;
        return;
    }
    lookYaw = wrapAngle(lookYaw - mouse.x * mouseSensitivity); // Moving the mouse right turns right
    lookPitch = Clamp(lookPitch + mouse.y * mouseSensitivity, -0.25f, 1.2f); // Limit how far up and down you can look
}

void User::updateOnFoot(float dt , const Map & map) {
    updateLook();
    heading = lookYaw; // The body faces where the camera looks

    // Input direction relative to the camera
    Vector3 forward = forwardFromHeading(lookYaw);
    Vector3 left = forwardFromHeading(lookYaw + PI / 2.0f);
    Vector3 wish = { 0.0f, 0.0f, 0.0f };
    if (IsKeyDown(KEY_W)) wish = Vector3Add(wish, forward);
    if (IsKeyDown(KEY_S)) wish = Vector3Subtract(wish, forward);
    if (IsKeyDown(KEY_A)) wish = Vector3Add(wish, left);
    if (IsKeyDown(KEY_D)) wish = Vector3Subtract(wish, left);
    if (Vector3Length(wish) > 0.0f) wish = Vector3Normalize(wish); // Diagonal movement is not faster
    bool hasInput = Vector3Length(wish) > 0.0f;

    bool sprintHeld = IsKeyDown(KEY_LEFT_SHIFT);
    bool crouchHeld = IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_C);
    bool crouchPressed = IsKeyPressed(KEY_LEFT_CONTROL) || IsKeyPressed(KEY_C);
    bool inWater = map.isInWater(getBoundingBox());

    // Horizontal velocity only
    Vector2 flat = { velocity.x, velocity.z };
    float flatSpeed = Vector2Length(flat);

    // Update the movement state
    if (moveState == MoveState::Sliding) {
        if (!crouchHeld) setMoveState(MoveState::Standing, map);
        else if (flatSpeed <= crouchSpeed) setMoveState(MoveState::Crouching, map);
    } else if (crouchPressed && grounded && sprintHeld && !inWater && flatSpeed > walkSpeed * 0.8f) {
        setMoveState(MoveState::Sliding, map);
        flat = Vector2Scale(Vector2Normalize(flat), flatSpeed + slideBoost); // Speed boost when a slide starts
    } else if (crouchHeld && grounded) {
        setMoveState(MoveState::Crouching, map);
    } else if (!crouchHeld) {
        setMoveState(MoveState::Standing, map);
    }

    // Slides lose speed and steer slowly
    if (moveState == MoveState::Sliding) {
        float speed = fmaxf(Vector2Length(flat) - slideFriction * dt, 0.0f);
        Vector2 dir = Vector2Normalize(flat);
        if (hasInput) {
            dir = Vector2Normalize(Vector2Lerp(dir, Vector2{ wish.x, wish.z }, 2.0f * dt));
        }
        flat = Vector2Scale(dir, speed);
    } else {
        // Pick the top speed for this state
        float maxSpeed = walkSpeed;
        if (moveState == MoveState::Crouching) maxSpeed = crouchSpeed;
        else if (sprintHeld && IsKeyDown(KEY_W)) maxSpeed = sprintSpeed;
        if (inWater) maxSpeed *= 0.5f; // Water slows you down

        Vector2 target = { wish.x * maxSpeed, wish.z * maxSpeed };
        // Strong control on the ground, weaker in the air
        if (grounded) {
            flat = Vector2MoveTowards(flat, target, groundAcceleration * dt);
        } else if (hasInput) {
            float limit = fmaxf(flatSpeed, maxSpeed); // Air steering never adds speed
            flat = Vector2Add(flat, Vector2Scale(Vector2{ wish.x, wish.z }, airAcceleration * dt));
            if (Vector2Length(flat) > limit) flat = Vector2Scale(Vector2Normalize(flat), limit);
        }
    }
    velocity.x = flat.x;
    velocity.z = flat.y;

    // Holding space jumps again on landing
    if (IsKeyDown(KEY_SPACE) && grounded) {
        velocity.y = jumpVelocity;
        if (moveState == MoveState::Sliding) setMoveState(MoveState::Standing, map);
    }
    velocity.y -= gravity * dt; // Gravity

    // Move, then react to what was hit
    moveWithCollision(Vector3Scale(velocity, dt), map);
    if (grounded && velocity.y < 0.0f) velocity.y = 0.0f;
    if (hitCeiling && velocity.y > 0.0f) velocity.y = 0.0f;
    if (blockedX) velocity.x = 0.0f; // Walls stop movement in that direction
    if (blockedZ) velocity.z = 0.0f;
}

void User::setMoveState(MoveState newState, const Map& map) {
    // Each state has its own height
    float newHeight = standHeight;
    if (newState == MoveState::Crouching) newHeight = crouchHeight;
    if (newState == MoveState::Sliding) newHeight = slideHeight;

    // Do not stand up into a ceiling
    if (newHeight > height && !fitsAtHeight(newHeight, map)) {
        if (newState == MoveState::Standing && fitsAtHeight(crouchHeight, map)) {
            moveState = MoveState::Crouching;
            height = crouchHeight;
        }
        return;
    }
    moveState = newState;
    height = newHeight;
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
    Vehicle *  car = map.findNearestVehicle(position , ENTER_CAR_RANGE);
    if (car==nullptr) return;
    currentVehicle = car;
    currentVehicle->setPlayerControlled(true);
    state = PlayerState::Driving;
    velocity = { 0.0f, 0.0f, 0.0f }; // Stop moving when entering the car
    moveState = MoveState::Standing;
    height = standHeight;
}

void User::exitVehicle(const Map & map) {
    if (currentVehicle==nullptr) return;

    // if u cant leave on the left leave on the right
    float carHeading = currentVehicle->getHeading();
    Vector3 carPos = currentVehicle->getPosition();
    Vector3 left = forwardFromHeading(carHeading + PI / 2.0f);
    Vector3 sides[2] = { left , Vector3Scale(left , -1.0f) };

    for (Vector3 side : sides) {
        Vector3 spot = Vector3Add(carPos , Vector3Scale(side , 2.5f));
        position = spot; // spot to get out the car (left for rn)
        if (!map.collidesWithSolid(getBoundingBox())) {
            heading = carHeading;
            lookYaw = carHeading; // Keep the camera facing the same way
            lookPitch = 0.3f;
            currentVehicle->setInput(DriveInput{}); // car realizes ur out
            currentVehicle->setPlayerControlled(false);
            currentVehicle = nullptr;
            state = PlayerState::OnFoot;
            return;
        }
    }
    position = carPos; // both sides blocked so stay in the car
}

void User::draw() const {
    if (state==PlayerState::OnFoot) Character::draw();
}

PlayerState User::getState() const {
    return state;
}

MoveState User::getMoveState() const {
    return moveState;
}

Vehicle *  User::getVehicle() const {
    return currentVehicle;
}

int User::getHealth() const {
    return health;
}

float User::getLookYaw() const {
    return lookYaw;
}

float User::getLookPitch() const {
    return lookPitch;
}
