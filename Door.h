#ifndef DOOR_H
#define DOOR_H

#include <string>
#include "raylib.h"
#include "raymath.h"
#include "Globals.h"

// Delivery address, teleport door, or decoration
enum class DoorKind { Delivery, Portal, Decoration };

// Plain data, so a struct
struct Door {
    Vector3 position; // Bottom center of the door
    float facing; // Points out of the wall
    DoorKind kind;
    std::string label; // Address or destination name
    Color color;
    Vector3 destination; // Portals only
    float destinationYaw;

    // Where you stand to use the door
    Vector3 stepPoint() const {
        return Vector3Add(position, Vector3Scale(forwardFromHeading(facing), 1.2f));
    }

    void draw() const {
        // Thin along whichever axis it faces
        bool facesX = fabsf(sinf(facing)) > fabsf(cosf(facing));
        Vector3 center = Vector3Add(position, Vector3Scale(forwardFromHeading(facing), 0.06f));
        center.y = 1.2f + position.y;
        float w = facesX ? 0.12f : 1.4f;
        float d = facesX ? 1.4f : 0.12f;
        DrawCube(center, w, 2.4f, d, color);
        DrawCubeWires(center, w, 2.4f, d, BLACK);
        // Sign above portal doors
        if (kind == DoorKind::Portal) {
            Vector3 sign = { center.x, position.y + 2.9f, center.z };
            DrawCube(sign, facesX ? 0.15f : 2.6f, 0.6f, facesX ? 2.6f : 0.15f, GOLD);
        }
    }
};

#endif // DOOR_H
