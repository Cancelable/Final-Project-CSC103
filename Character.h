#ifndef CHARACTER_H
#define CHARACTER_H

#include "raylib.h"

class Map;
struct CharacterModel;

class Character {
    public:
        Character(Vector3 position , Color color);
        // easiest way for clean up
        virtual ~Character() = default;

        virtual void draw() const;

        Vector3 getPosition() const;
        void setPosition(Vector3 newPosition);
        float getHeading() const;
        void setHeading(float newHeading);
        float getHeight() const;// diff when crouching
        Color getColor() const;
        bool isGrounded() const; // True when standing on something
        BoundingBox getBoundingBox() const;

     // Use a 3D model instead of basic shapes
void setLook(const CharacterModel* model, Color tint);

protected:
    // Picks ur anim based on how fast ur moving
    void updateAnimation(float dt, float horizontalSpeed);

        // Moves on each axis separately and stops at walls
        void moveWithCollision(Vector3 delta , const Map & map);

        // Checks for room above before standing up
        bool fitsAtHeight(float testHeight, const Map& map) const;

        Vector3 position; // points odwn at ur position
        float heading; // radians
        float radius;
        float height;
        Color color;

        // Results of the last move
        bool grounded;
        bool hitCeiling; // Hit something while moving up
        bool blockedX; // A wall stopped X movement
        bool blockedZ; // A wall stopped Z movement

        
 // Character looks + anims
const CharacterModel* look = nullptr; // Model ur using
Color tint = WHITE; // Model color
int animIndex = -1; // Anim ur on
float animFrame = 0.0f; // Frame ur at
};
#endif // CHARACTER_H
