#include "CameraController.h"
#include "Globals.h"
#include "User.h"
#include "Vehicle.h"
#include "raymath.h"

CameraController::CameraController() : smoothedYaw(0.0f) {
    camera = {};
    camera.position = { 0.0f , 5.0f , -10.0f };
    camera.target = { 0.0f , 1.0f , 0.0f };
    camera.up = { 0.0f , 1.0f , 0.0f };
    camera.fovy = 60.0f ;
    camera.projection = CAMERA_PERSPECTIVE;
}

void CameraController::update(const User & user , float dt) {
    bool driving = (user.getState()==PlayerState::Driving);
    Vector3 followPos = driving ? user.getVehicle()->getPosition() : user.getPosition();
    float followYaw = driving ? user.getVehicle()->getHeading() : user.getHeading();
    float distance = driving ? 11.0f : 6.0f;
    float height = driving ? 4.5f : 3.0f;

    // using turret logic to just snap no 360
    float diff = wrapAngle(followYaw - smoothedYaw); // bruh i had ts inversed for mad long ;-;
    smoothedYaw = wrapAngle(smoothedYaw + diff *  Clamp(6.0f *  dt , 0.0f , 1.0f));

    Vector3 back = Vector3Scale(forwardFromHeading(smoothedYaw) , -distance);
    camera.position = Vector3Add(followPos , Vector3{ back.x , height , back.z });
    camera.target = Vector3Add(followPos , Vector3{ 0.0f , 1.5f , 0.0f });
}

const Camera3D & CameraController::getCamera() const {
    return camera;
}
