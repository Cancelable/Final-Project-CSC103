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
        // this is unecessary and im thinking of removing it later (smoothedYaw)
        float smoothedYaw;
};

#endif // CAMERACONTROLLER_H
