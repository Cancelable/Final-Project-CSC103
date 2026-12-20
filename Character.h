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
        BoundingBox getBoundingBox() const;

    protected:
        void moveWithCollision(Vector3 delta , const Map & map);

        Vector3 position; // points odwn at ur position
        float heading; // radians
        float radius;
        float height;
        Color color;
};

#endif // CHARACTER_H
