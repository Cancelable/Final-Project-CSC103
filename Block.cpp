#include "Block.h"

Block::Block(Vector3 center , Vector3 size , BlockType type , Color color) : center(center) , size(size) , type(type) , color(color) {

}

BoundingBox Block::getBoundingBox() const {
    Vector3 half = { size.x / 2.0f , size.y / 2.0f , size.z / 2.0f };
    BoundingBox box;
    box.min = { center.x - half.x , center.y - half.y , center.z - half.z };
    box.max = { center.x + half.x , center.y + half.y , center.z + half.z };
    return box;
}

BlockType Block::getType() const {
    return type;
}

// might make non-solids do something important later
bool Block::isSolid() const {
    return (type==BlockType::Solid);
}

void Block::draw() const {
    DrawCube( center , size.x , size.y , size.z , color );
    if (isSolid()) {
        // outline edges
        DrawCubeWires(center , size.x , size.y , size.z , DARKGRAY); 
    }
}
