#include "Character.h"
#include "Globals.h"
#include "Map.h"
#include "Models.h"
#include "raymath.h"

// Small gap so standing on a block does not count as being inside it
static const float FOOT_SKIN = 0.01f;

Character::Character(Vector3 position, Color color)
    : position(position), heading(0.0f), radius(0.4f), height(1.8f), color(color),
      grounded(true), hitCeiling(false), blockedX(false), blockedZ(false) {}

void Character::setLook(const CharacterModel* model, Color newTint) {
    look = model;
    tint = newTint;
    animIndex = -1;
}

void Character::updateAnimation(float dt, float horizontalSpeed) {
    if (look == nullptr || look->animCount == 0) return;

    // animation speed
    int wanted = look->idle;
    float playRate = 1.0f;
    if (!grounded && look->jump != -1) {
        wanted = look->jump;
    } else if (horizontalSpeed > 6.5f) {
        wanted = look->run;
        playRate = Clamp(horizontalSpeed / 8.5f, 0.7f, 1.5f);
    } else if (horizontalSpeed > 0.3f) {
        wanted = look->walk;
        playRate = Clamp(horizontalSpeed / 4.0f, 0.5f, 1.5f);
    }
    if (wanted < 0) return;

    // restart ts
    if (wanted != animIndex) {
        animIndex = wanted;
        animFrame = 0.0f;
    }

    // Move to next anim frame
    float frames = (float)look->anims[animIndex].keyframeCount;
    animFrame += 60.0f * playRate * dt;
    if (animIndex == look->jump) {
        animFrame = fminf(animFrame, frames - 1.0f); // jump plays once and holds
    } else {
        animFrame = fmodf(animFrame, frames); // everything else loops
    }
}

void Character::draw() const {
    if (look != nullptr) {
        if (animIndex >= 0) UpdateModelAnimation(look->model, look->anims[animIndex], animFrame);

        // sliding scales down ur height
        float s = look->scale;
        float squash = height / 1.8f;
        Vector3 drawPos = { position.x, position.y + look->feetOffset * squash, position.z };
        DrawModelEx(look->model, drawPos, { 0.0f, 1.0f, 0.0f },
                    heading * RAD2DEG + ModelLibrary::PERSON_YAW_OFFSET, { s, s * squash, s }, tint);
        return;
    }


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

Color Character::getColor() const {
    return color;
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
            position.y = hit.max.y; // on top of the block
            grounded = true;
        }
        else {
            position.y = hit.min.y - height - 0.001f; // hit cieling
            hitCeiling = true;
        }
    }

    // hit ground
    if (position.y <= 0.0f) {
        position.y = 0.0f;
        grounded = true;
    }
}

bool Character::fitsAtHeight(float testHeight, const Map& map) const {
    BoundingBox box = getBoundingBox();
    box.max.y = position.y + testHeight;
    return !map.collidesWithSolid(box);
}
