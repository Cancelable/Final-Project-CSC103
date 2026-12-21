#include "Collision.h"
#include <cmath>

namespace {

// sticks with the car's angle
void cornersOf(const OrientedBox& box, Vector2 out[4]) {
    Vector2 f = { sinf(box.heading), cosf(box.heading) }; // forward (x, z)
    Vector2 r = { -cosf(box.heading), sinf(box.heading) }; // sideways
    float fx = f.x * box.halfLength, fz = f.y * box.halfLength;
    float rx = r.x * box.halfWidth, rz = r.y * box.halfWidth;
    float cx = box.center.x, cz = box.center.z;
    out[0] = { cx + fx + rx, cz + fz + rz };
    out[1] = { cx + fx - rx, cz + fz - rz };
    out[2] = { cx - fx - rx, cz - fz - rz };
    out[3] = { cx - fx + rx, cz - fz + rz };
}

// aligns only with Map
void cornersOf(const BoundingBox& box, Vector2 out[4]) {
    out[0] = { box.min.x , box.min.z };
    out[1] = { box.max.x , box.min.z };
    out[2] = { box.max.x , box.max.z };
    out[3] = { box.min.x , box.max.z };
}

// Project 4 corners onto an axis and get the shadow's
void project(const Vector2 c[4], Vector2 axis, float* lo, float* hi) {
    *lo = *hi = c[0].x * axis.x + c[0].y * axis.y;
    for (int i = 1; i < 4; i++) {
        float d = c[i].x * axis.x + c[i].y * axis.y;
        if (d < *lo) *lo = d;
        if (d > *hi) *hi = d;
    }
}

bool rectanglesOverlap(const Vector2 a[4], const Vector2 b[4]) {
    const Vector2* shapes[2] = { a, b };
    for (const Vector2* s : shapes) {
        for (int i=0;i<2;i++) {
            Vector2 edge = { s[i + 1].x - s[i].x, s[i + 1].y - s[i].y };
            Vector2 axis = { -edge.y, edge.x }; // perpendicular to the edge
            float aLo, aHi, bLo, bHi;
            project(a, axis, &aLo, &aHi);
            project(b, axis, &bLo, &bHi);
            if (aHi <= bLo || bHi <= aLo) return false; // no overlap
        }
    }
    return true;
}

} // namespace

bool overlaps(const OrientedBox& a, const BoundingBox& b) {
    if (a.yMax <= b.min.y || b.max.y <= a.yMin) return false; // one is above the other
    Vector2 ca[4], cb[4];
    cornersOf(a, ca);
    cornersOf(b, cb);
    return rectanglesOverlap(ca, cb);
}

bool overlaps(const OrientedBox& a, const OrientedBox& b) {
    if (a.yMax <= b.yMin || b.yMax <= a.yMin) return false;
    Vector2 ca[4], cb[4];
    cornersOf(a, ca);
    cornersOf(b, cb);
    return rectanglesOverlap(ca, cb); // base case
}
