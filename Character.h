#ifndef CHARACTER_H
#define CHARACTER_H

#include "raylib.h"

class Map;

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
        bool isGrounded() const; // True when standing on something
        BoundingBox getBoundingBox() const;

    protected:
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
};

#endif // CHARACTER_H
