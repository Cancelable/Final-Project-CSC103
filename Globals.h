#ifndef GLOBALS_H
#define GLOBALS_H

#include <cmath>
#include "raylib.h"

// Types of blocks in the map
// Decor blocks are visual only and have no collision
enum class BlockType { Solid, Water, Decor };

// Types of offers an NPC can give the player
// None means the NPC has no offer
enum class OfferType { None, PizzaJob, PackageJob, RangeChallenge, BuyEnergyDrink };

enum class PlayerState { OnFoot , Driving };

const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;

const float INTERACT_RANGE = 3.0f;
const float ENTER_CAR_RANGE = 4.0f;

inline float wrapAngle(float a) {
    while (a > PI) a -= 2.0f *  PI;
    while (a < -PI) a += 2.0f *  PI;
    return a;
}

// left is more positive
inline Vector3 forwardFromHeading(float heading) {
    return Vector3{ sinf(heading) , 0.0f , cosf(heading) }; // new obj from here
}

#endif // GLOBALS_H
