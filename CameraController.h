#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include "raylib.h"

class User;
class Map;

class CameraController {
    public:
        CameraController();
        void update(const User& user, const Map& map, float dt);
        const Camera3D & getCamera() const;
        Ray getAimRay() const; // For the crosshair

    private:
        Camera3D camera;
        float smoothedYaw;
        float distance;
        float shoulderOffset;
        float pivotHeight;
};

#endif // CAMERACONTROLLER_H
