#include <string>
#include "raylib.h"
#include "CameraController.h"
#include "DialogueManager.h"
#include "Globals.h"
#include "Hud.h"
#include "JobManager.h"
#include "Map.h"
#include "Models.h"
#include "User.h"

int main() {
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Final Project CSC103");
    SetTargetFPS(60);
    DisableCursor(); // Lock the mouse for camera control

    // Find assets/ next to the executable
    ChangeDirectory(GetApplicationDirectory());

    // ik we didnt see ts in class but its for scoping
    {
        ModelLibrary models;
        models.loadAll();

        Map map;
        map.loadCity();
        map.applyModels(models);
        User player(map.getPlayerStart());
        player.teleport(map.getPlayerStart(), map.getPlayerStartYaw());
        player.setLook(models.getPerson(0), WHITE);
        CameraController cameraController;
        DialogueManager dialogue;
        JobManager jobs;
        Hud hud;

        while (!WindowShouldClose()) {
            // so later when fps differs speed will be based on time not fps
            float dt = GetFrameTime();
            if (dt > 0.05f) {dt = 0.05f;}

            // update stuff
            player.update(dt , map);

            // Shooting uses the camera aim ray
            if (player.consumeShotRequest()) {
                Vector3 hitPoint;
                const int pistolDamage = 34; // 3 hits to slime them out
                ShotResult result = map.shoot(cameraController.getAimRay(), 150.0f, pistolDamage, &hitPoint);
                map.addTracer(player.getMuzzlePosition(), hitPoint);
                if (result == ShotResult::HitTarget) jobs.onTargetHit(player);
            }

            // update
            map.update(dt, player.getPosition());
            jobs.update(dt, player);

            // manage certain keys
            bool onFoot = (player.getState() == PlayerState::OnFoot);
            bool interact = onFoot && IsKeyPressed(KEY_E);
            std::string prompt = jobs.getInteractPrompt(player);
            if (!prompt.empty() && interact) {
                jobs.interact(player);
                interact = false;
            }

            if (dialogue.update(player, map, jobs, interact)) interact = false;
            if (prompt.empty()) prompt = dialogue.getPrompt();

            if (onFoot && prompt.empty()) {
                int doorIndex = map.findNearestDoor(player.getPosition(), 2.5f, DoorKind::Portal);
                if (doorIndex != -1) {
                    const Door& door = map.getDoor(doorIndex);
                    prompt = "Press E: " + door.label;
                    if (interact) player.teleport(door.destination, door.destinationYaw);
                }
            }
            if (IsKeyPressed(KEY_J)) jobs.quitJob(player);
            if (IsKeyPressed(KEY_H)) hud.toggleHelp();
            // tab toggles mouse freeing
            if (IsKeyPressed(KEY_TAB)) {
                if (IsCursorHidden()) EnableCursor();
                else DisableCursor();
            }
            if (!IsCursorHidden() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) DisableCursor();

            cameraController.update(player, map, dt);

            // draw
            BeginDrawing();
            ClearBackground(SKYBLUE);

            BeginMode3D(cameraController.getCamera());
            map.draw();
            player.draw();
            jobs.drawWorld(player.getPosition()); // waypoint from job
            EndMode3D();

            // hud
            dialogue.draw();
            hud.draw(player, jobs, cameraController.getCamera(), prompt);

            EndDrawing();
        }
    }

    CloseWindow();
    return 0;
}
