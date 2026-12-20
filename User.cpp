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
      slideHeight(0.8f),
      money(0),
      energyTimer(0.0f),
      shootCooldown(0.0f),
      shotRequested(false),
      waitForCrouchRelease(false) {}

void User::update(float dt , Map & map) {
    // f to hop in
    if (IsKeyPressed(KEY_F)) {
        if (state==PlayerState::OnFoot) tryEnterVehicle(map);
        else exitVehicle(map);
    }

    // Update items and player movement
    updateItems(dt);
    if (state == PlayerState::OnFoot) updateOnFoot(dt, map);
    else updateDriving();
}

void User::updateItems(float dt) {
    // Number keys select an inventory slot
    for (int i = 0; i < Inventory::SLOTS; i++) {
        if (IsKeyPressed(KEY_ONE + i)) inventory.select(i);
    }

    // Update item timers
    if (energyTimer > 0.0f) energyTimer -= dt;
    if (shootCooldown > 0.0f) shootCooldown -= dt;

    // Only use items while on foot and clicking
    if (state != PlayerState::OnFoot || !IsCursorHidden() || !IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) return;

    // Use the selected item
    switch (inventory.getSelectedType()) {
        case ItemType::Pistol:
            if (shootCooldown <= 0.0f) {
                shotRequested = true; // Shot is aimed using the camera
                shootCooldown = 0.3f; // Delay between shots
            }
            break;

        case ItemType::EnergyDrink:
            inventory.remove(ItemType::EnergyDrink, 1);
            energyTimer = 10.0f; // Faster sprinting for 10 seconds
            break;

        default:
            break;
    }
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
    if (!crouchHeld) waitForCrouchRelease = false;

    // Horizontal velocity only
    Vector2 flat = { velocity.x, velocity.z };
    float flatSpeed = Vector2Length(flat);

    // Update the movement state
    if (moveState == MoveState::Sliding) {
        // A second tap cancels the slide
        if (crouchPressed) {
            setMoveState(MoveState::Standing, map);
            waitForCrouchRelease = true;
        } else if (flatSpeed <= crouchSpeed + 0.5f) {
            setMoveState(crouchHeld ? MoveState::Crouching : MoveState::Standing, map);
        }
    } else if (crouchPressed && grounded && sprintHeld && !inWater && flatSpeed > walkSpeed * 0.8f) {
        setMoveState(MoveState::Sliding, map);
        flat = Vector2Scale(Vector2Normalize(flat), flatSpeed + slideBoost); // Speed boost when a slide starts
    } else if (crouchHeld && grounded && !waitForCrouchRelease) {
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
        if (energyTimer > 0.0f) maxSpeed *= 1.35f; // Energy drink boost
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
        if (!map.collidesForCharacter(getBoundingBox())) {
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
    // Only draw the player when on foot
    if (state != PlayerState::OnFoot) return;
    Character::draw();

    // Draw the selected item in the player's hand
    Vector3 hand = getMuzzlePosition();
    switch (inventory.getSelectedType()) {
        case ItemType::Pistol: DrawCube(hand, 0.15f, 0.18f, 0.15f, BLACK); break;
        case ItemType::PizzaBox: DrawCube(hand, 0.6f, 0.1f, 0.6f, BEIGE); break;
        case ItemType::Package: DrawCube(hand, 0.45f, 0.4f, 0.45f, Color{ 170, 120, 70, 255 }); break;
        case ItemType::EnergyDrink: DrawCylinder(hand, 0.08f, 0.08f, 0.25f, 8, SKYBLUE); break;
        default: break;
    }
}

// Get the position of the item in the player's hand
Vector3 User::getMuzzlePosition() const {
    // Right side of the body, at chest height
    Vector3 right = forwardFromHeading(heading - PI / 2.0f);
    Vector3 p = Vector3Add(position, Vector3Scale(forwardFromHeading(heading), 0.45f));
    p = Vector3Add(p, Vector3Scale(right, 0.35f));
    p.y += height * 0.6f;
    return p;
}

// Check if the player requested a shot
bool User::consumeShotRequest() {
    bool requested = shotRequested;
    shotRequested = false; // Reset after checking
    return requested;
}

// Move the player to a new position
void User::teleport(Vector3 newPosition, float yaw) {
    position = newPosition;
    velocity = { 0.0f, 0.0f, 0.0f }; // Stop movement
    lookYaw = yaw;
    heading = yaw;
    moveState = MoveState::Standing;
    height = standHeight;
}

// Get the player's inventory
Inventory& User::getInventory() {
    return inventory;
}

const Inventory& User::getInventory() const {
    return inventory;
}

// Get the player's money
int User::getMoney() const {
    return money;
}

// Add money to the player
void User::addMoney(int amount) {
    money += amount;
}

// Spend money if the player has enough
bool User::spendMoney(int amount) {
    if (money < amount) return false;
    money -= amount;
    return true;
}

// Get the remaining energy drink time
float User::getEnergyTimer() const {
    return energyTimer;
}

// Get the current player state
PlayerState User::getState() const {
    return state;
}

// Get the player's movement state
MoveState User::getMoveState() const {
    return moveState;
}

// Get the vehicle the player is using
Vehicle *  User::getVehicle() const {
    return currentVehicle;
}

// Get the player's health
int User::getHealth() const {
    return health;
}

// Get the player's horizontal look angle
float User::getLookYaw() const {
    return lookYaw;
}

// Get the player's vertical look angle
float User::getLookPitch() const {
    return lookPitch;
}