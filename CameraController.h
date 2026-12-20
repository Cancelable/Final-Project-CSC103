#ifndef CAMERACONTROLLER_H
#define CAMERACONTROLLER_H

#include "raylib.h"

class User;

class CameraController {
    public:
        CameraController();
        void update(const User & user , float dt);
        const Camera3D & getCamera() const;

    private:
        Camera3D camera;
        float smoothedYaw;
        float distance;
        float shoulderOffset;
        float pivotHeight;
};

#endif // CAMERACONTROLLER_H
