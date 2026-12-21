#ifndef BLOCK_H
#define BLOCK_H

#include "raylib.h"
#include "Globals.h"

// 3d box w properties
class Block {
public:
    // 0, 0 is middle / center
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
