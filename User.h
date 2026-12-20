#ifndef USER_H
#define USER_H

#include "Character.h"
#include "Globals.h"

class Vehicle;
class Map;

class User : public Character {
    public:
        explicit User(Vector3 position);
        void update(float dt , Map & map); // reads the keyboard
        void draw() const override; // hidden while inside a car
        PlayerState getState() const;
        Vehicle *  getVehicle() const; // nullptr when on foot
        int getHealth() const;

    private:
        void updateOnFoot(float dt , const Map & map);
        void updateDriving();
        void tryEnterVehicle(Map & map);
        void exitVehicle(const Map & map);
        PlayerState state;
        Vehicle *  currentVehicle;
        int health;
        float walkSpeed;
        float runSpeed;
        float turnSpeed; // radians
};

#endif // USER_H
