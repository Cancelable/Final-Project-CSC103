#ifndef COLLISION_H
#define COLLISION_H

#include "raylib.h"

struct OrientedBox {
    Vector3 center; // x, z bottom
    float halfWidth; // half the size sideways
    float halfLength; // half the size front-to-back
    float heading;
    float yMin;
    float yMax;
};

// Do they overlap? Uses the "separating axis test" (see Collision.cpp)
bool overlaps(const OrientedBox& a, const BoundingBox& b);
bool overlaps(const OrientedBox& a, const OrientedBox& b);

#endif // COLLISION_H
