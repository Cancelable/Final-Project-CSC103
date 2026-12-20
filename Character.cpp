#include "Character.h"
#include "Globals.h"
#include "Map.h"
#include "raymath.h"

Character::Character(Vector3 position , Color color) : position(position) , heading(0.0f) , radius(0.4f) , height(1.8f) , color(color) {
    
}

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

BoundingBox Character::getBoundingBox() const {
    BoundingBox box;
    box.min = { position.x - radius , position.y          , position.z - radius };
    box.max = { position.x + radius , position.y + height , position.z + radius };
    return box;
}

// moves when u collide so u dont go inside shi
// so far no jumping in the game but later ima add y
void Character::moveWithCollision(Vector3 delta , const Map & map) {
    position.x += delta.x;
    if (map.collidesWithSolid(getBoundingBox())) position.x -= delta.x;
    position.z += delta.z;
    if (map.collidesWithSolid(getBoundingBox())) position.z -= delta.z;
}
