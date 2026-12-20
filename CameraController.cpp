#include "CameraController.h"
#include "Globals.h"
#include "Map.h"
#include "User.h"
#include "Vehicle.h"
#include "raymath.h"

CameraController::CameraController()
    : smoothedYaw(0.0f), distance(5.0f), shoulderOffset(0.6f), pivotHeight(1.5f) {
    camera = {};
    camera.position = { 0.0f , 5.0f , -10.0f };
    camera.target = { 0.0f , 1.0f , 0.0f };
    camera.up = { 0.0f , 1.0f , 0.0f };
    camera.fovy = 60.0f;
    camera.projection = CAMERA_PERSPECTIVE;
}

void CameraController::update(const User& user, const Map& map, float dt) {
    bool driving = (user.getState()==PlayerState::Driving);

    Vector3 followPos;
    float yaw, pitch, targetDistance, targetShoulder, targetPivotHeight;

    // Driving follows the car; on foot follows the mouse
    if (driving) {
        followPos = user.getVehicle()->getPosition();
        // using turret logic to just snap no 360
        float diff = wrapAngle(user.getVehicle()->getHeading() - smoothedYaw); // bruh i had ts inversed for mad long ;-;
        smoothedYaw = wrapAngle(smoothedYaw + diff *  Clamp(6.0f *  dt , 0.0f , 1.0f));
        yaw = smoothedYaw;
        pitch = 0.35f;
        targetDistance = 11.0f;
        targetShoulder = 0.0f;
        targetPivotHeight = 1.5f;
    } else {
        followPos = user.getPosition();
        yaw = user.getLookYaw(); // Follows the mouse exactly
        smoothedYaw = yaw;
        pitch = user.getLookPitch();
        targetDistance = 5.0f;
        targetShoulder = 0.6f; // Keep the camera slightly right (like in fortnite)
        targetPivotHeight = user.getHeight() * 0.85f;
    }

    // Smooth out movement towards the target
    float ease = Clamp(8.0f * dt, 0.0f, 1.0f);
    distance = Lerp(distance, targetDistance, ease);
    shoulderOffset = Lerp(shoulderOffset, targetShoulder, ease);
    pivotHeight = Lerp(pivotHeight, targetPivotHeight, ease);

    Vector3 forward = forwardFromHeading(yaw);
    Vector3 right = forwardFromHeading(yaw - PI / 2.0f);
    
    // Pivot point near the head, shifted right
    Vector3 pivot = Vector3Add(followPos, Vector3{ 0.0f, pivotHeight, 0.0f });
    pivot = Vector3Add(pivot, Vector3Scale(right, shoulderOffset));

    // Place the camera behind the pivot using the pitch
    Vector3 back = Vector3Scale(forward, -cosf(pitch));
    Vector3 up = { 0.0f, sinf(pitch), 0.0f };
    Vector3 towardCamera = Vector3Normalize(Vector3Add(back, up));

    // Keep the camera in front of walls
    Ray ray = { pivot, towardCamera };
    float allowed = map.raycastSolid(ray, distance);
    float finalDistance = fmaxf(allowed - 0.3f, 0.5f);

    camera.position = Vector3Add(pivot, Vector3Scale(towardCamera, finalDistance));
    camera.target = pivot;
}

Ray CameraController::getAimRay() const {
    Ray ray;
    // The crosshair is the center of the view
    ray.position = camera.position;
    ray.direction = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    return ray;
}

const Camera3D & CameraController::getCamera() const {
    return camera;
}
