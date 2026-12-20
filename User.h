#ifndef USER_H
#define USER_H

#include "Character.h"
#include "Globals.h"
#include "Inventory.h"

class Vehicle;
class Map;

// What the player is doing on foot
enum class MoveState { Standing, Crouching, Sliding };

class User : public Character {
    public:
        explicit User(Vector3 position);

        void update(float dt , Map & map); // reads the keyboard
        void draw() const override; // hidden while inside a car

        PlayerState getState() const;
        MoveState getMoveState() const;
        Vehicle *  getVehicle() const; // nullptr when on foot
        int getHealth() const;
        float getLookYaw() const; // Camera direction, left and right
        float getLookPitch() const; // Camera tilt. Positive looks down

        // Inventory and money
        Inventory& getInventory();
        const Inventory& getInventory() const;
        int getMoney() const;
        void addMoney(int amount);
        bool spendMoney(int amount); // False if the player cannot afford it
        float getEnergyTimer() const; // Seconds of energy drink boost left

        bool consumeShotRequest(); // True once per pistol click
        Vector3 getMuzzlePosition() const; // Where shots and held items appear
        void teleport(Vector3 newPosition, float yaw); // Used by portal doors

    private:
        void updateLook(); // Mouse look
        void updateItems(float dt); // Item keys and item use
        void updateOnFoot(float dt , const Map & map);
        void updateDriving();
        void tryEnterVehicle(Map & map);
        void exitVehicle(const Map & map);
        void setMoveState(MoveState newState, const Map& map); // Changes height safely

        PlayerState state;
        MoveState moveState;
        Vehicle *  currentVehicle;
        int health;

        Vector3 velocity; // Kept between frames for momentum
        float lookYaw; // radians
        float lookPitch;
        bool wasCursorLocked; // Used to skip the jump when the mouse locks
        int mouseSkipFrames;

        // Movement tuning values
        float mouseSensitivity;
        float walkSpeed;
        float sprintSpeed;
        float crouchSpeed;
        float groundAcceleration;
        float airAcceleration;
        float gravity;
        float jumpVelocity; // Jump height = v^2 / (2 * gravity)
        float slideBoost;
        float slideFriction; // How fast a slide slows down
        float standHeight;
        float crouchHeight;
        float slideHeight;

              // Items, money + timers
        Inventory inventory; // Player's items
        int money; // Current cash
        float energyTimer; // Speed boost time left
        float shootCooldown; // Time btwn shots
        bool shotRequested; // If player fired
        bool waitForCrouchRelease; // Avoid crouching right after slide
};

#endif // USER_H