#ifndef CHARACTER_H
#define CHARACTER_H

#include "raylib.h"

class Map; // forward declaration: we only use Map by reference here, so no #include needed
struct CharacterModel;

// Base class for anything that WALKS: the player (User) and pedestrian NPCs.
// It's the "body". Who controls it (keyboard vs AI) lives in the subclasses.
class Character {
public:
    Character(Vector3 position, Color color);
    virtual ~Character() = default; // always virtual when a class has subclasses

    virtual void draw() const;

    Vector3 getPosition() const;
    void setPosition(Vector3 newPosition);
    float getHeading() const;
    void setHeading(float newHeading);
    float getHeight() const;
    Color getColor() const;
    bool isGrounded() const;
    BoundingBox getBoundingBox() const;

    // Use a 3D model instead of the placeholder shapes (nullptr = placeholder).
    // The model is NOT owned: the ModelLibrary in main.cpp owns it.
    void setLook(const CharacterModel* model, Color tint);

protected:
    // Picks idle / walk / run / jump from how fast we're moving, and advances it
    void updateAnimation(float dt, float horizontalSpeed);

    // Moves by "delta" but refuses to go into solid blocks.
    // Each axis is tried separately: X and Z let you slide along walls,
    // Y lets you land on top of blocks (or bump your head on them).
    // Afterwards, check the flags below to see what happened.
    void moveWithCollision(Vector3 delta, const Map& map);

    // Would a box of this height fit here? (Used before standing up from a crouch.)
    bool fitsAtHeight(float testHeight, const Map& map) const;

    Vector3 position; // point under the character's feet
    float heading; // radians, 0 = facing +Z
    float radius;
    float height; // current height (shrinks when crouching or sliding)
    Color color;

    // Results of the last moveWithCollision call
    bool grounded; // standing on the ground or on top of a block
    bool hitCeiling; // bumped head while moving up
    bool blockedX; // a wall stopped X movement
    bool blockedZ; // a wall stopped Z movement

    // 3D model and animation
    const CharacterModel* look = nullptr;
    Color tint = WHITE;
    int animIndex = -1;
    float animFrame = 0.0f;
};

#endif // CHARACTER_H
