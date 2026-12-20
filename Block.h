#ifndef BLOCK_H
#define BLOCK_H

#include "raylib.h"
#include "Globals.h"

class Block {
    public:
        // 0 ,0 is middle btw (putting this so u can see)
        Block(Vector3 center , Vector3 size , BlockType type , Color color);

        BoundingBox getBoundingBox() const;
        BlockType getType() const;
        bool isSolid() const;
        void draw() const;

    private:
        Vector3 center;
        Vector3 size;
        BlockType type;
        Color color;
};

#endif // BLOCK_H
