#ifndef GLOBALS_H
#define GLOBALS_H

#include <cmath>
#include "raylib.h"

enum class BlockType { Solid , Water };

enum class PlayerState { OnFoot , Driving };

const int SCREEN_WIDTH = 1280;
const int SCREEN_HEIGHT = 720;

const float INTERACT_RANGE = 3.0f;
const float ENTER_CAR_RANGE = 4.0f;

inline float wrapAngle(float a) { / * in radians * /
    while (a > PI) a -= 2.0f *  PI;
    while (a < -PI) a += 2.0f *  PI;
    return a;
}

// left is more positive
inline Vector3 forwardFromHeading(float heading) {
    return Vector3{ sinf(heading) , 0.0f , cosf(heading) } ; // new obj from here
}

#endif // GLOBALS_H
