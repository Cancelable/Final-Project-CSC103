#include "Character.h"
#include "Globals.h"
#include "Map.h"
#include "raymath.h"

// Small gap so standing on a block does not count as being inside it
static const float FOOT_SKIN = 0.01f;

Character::Character(Vector3 position, Color color)
    : position(position), heading(0.0f), radius(0.4f), height(1.8f), color(color),
      grounded(true), hitCeiling(false), blockedX(false), blockedZ(false) {}

void Character::draw() const {
    // make the current character models for u when ur not in the car and random npcs
    DrawCylinder(position , radius , radius , height *  0.75f , 12 , color);
    Vector3 head = { position.x , position.y + height *  0.85f , position.z };
    DrawSphere(head , radius *  0.7f , BEIGE);

    Vector3 nose = Vector3Add(head , Vector3Scale(forwardFromHeading(heading) , radius *  0.7f));
    DrawSphere(nose , radius *  0.2f , BLACK);
}

Vector3 Character::getPosition() const {
    return position;
}

void Character::setPosition(Vector3 newPosition) {
    position = newPosition;
}

float Character::getHeading() const {
    return heading;
}

void Character::setHeading(float newHeading) {
    heading = newHeading;
}

float Character::getHeight() const {
    return height;
}

bool Character::isGrounded() const {
    return grounded;
}

BoundingBox Character::getBoundingBox() const {
    BoundingBox box;
    box.min = { position.x - radius, position.y + FOOT_SKIN, position.z - radius };
    box.max = { position.x + radius , position.y + height , position.z + radius };
    return box;
}

// moves when u collide so u dont go inside shi
void Character::moveWithCollision(Vector3 delta , const Map & map) {
    // Let the character walk out if something moved into it
    bool startedInside = map.collidesForCharacter(getBoundingBox());

    position.x += delta.x;
    blockedX = !startedInside && map.collidesForCharacter(getBoundingBox());
    if (blockedX) position.x -= delta.x;

    position.z += delta.z;
    blockedZ = !startedInside && map.collidesForCharacter(getBoundingBox());
    if (blockedZ) position.z -= delta.z;

    // added y so u can jump and land on top of stuff
    grounded = false;
    hitCeiling = false;
    position.y += delta.y;

    // Use the real feet position for vertical checks
    BoundingBox feetBox = getBoundingBox();
    feetBox.min.y = position.y;

    BoundingBox hit;
    if (map.findSolidCollision(feetBox, &hit)) {
        if (delta.y <= 0.0f) {
            position.y = hit.max.y; // Land on top of the block
            grounded = true;
        }
        else {
            position.y = hit.min.y - height - 0.001f; // Stop just under the ceiling
            hitCeiling = true;
        }
    }

    // The ground is a flat plane at y = 0
    if (position.y <= 0.0f) {
        position.y = 0.0f;
        grounded = true;
    }
}

bool Character::fitsAtHeight(float testHeight, const Map& map) const {
    BoundingBox box = getBoundingBox();
    // Test a taller box at the same position
    box.max.y = position.y + testHeight;
    return !map.collidesWithSolid(box);
}
