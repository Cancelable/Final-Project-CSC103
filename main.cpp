#include <string>
#include "raylib.h"
#include "CameraController.h"
#include "DialogueManager.h"
#include "Globals.h"
#include "Hud.h"
#include "JobManager.h"
#include "Map.h"
#include "User.h"

int main() {
    InitWindow(SCREEN_WIDTH , SCREEN_HEIGHT ,"Final Project CSC103");
    SetTargetFPS(60);
    DisableCursor(); // Lock the mouse for camera control

    // ik we didnt see ts in class but its for scoping
        // Scope to keep game objects inside this block
    {
        // Initialize the map and player
        Map map;
        map.loadCity();
        User player(map.getPlayerStart());
        player.teleport(map.getPlayerStart(), map.getPlayerStartYaw());

        // Initialize game managers
        CameraController cameraController;
        DialogueManager dialogue;
        JobManager jobs;
        Hud hud;

        // Main game loop
        while (!WindowShouldClose()) {
            // Keep movement speed independent of FPS
            float dt = GetFrameTime();
            if (dt > 0.05f) {dt = 0.05f;} // Limit large frame times

            // Update player movement
            player.update(dt, map);

            // Shooting uses the camera aim ray
            if (player.consumeShotRequest()) {
                Vector3 hitPoint;
                bool hitTarget = map.shoot(cameraController.getAimRay(), 150.0f, &hitPoint);

                // Draw the bullet trail
                map.addTracer(player.getMuzzlePosition(), hitPoint);

                // Notify the job manager if a target was hit
                if (hitTarget) jobs.onTargetHit(player);
            }

            // Update the map and active jobs
            map.update(dt, player.getPosition());
            jobs.update(dt, player);

            // Only allow E interactions while on foot
            bool onFoot = (player.getState() == PlayerState::OnFoot);
            bool interact = onFoot && IsKeyPressed(KEY_E);

            // Job interactions have first priority
            std::string prompt = jobs.getInteractPrompt(player);
            if (!prompt.empty() && interact) {
                jobs.interact(player);
                interact = false;
            }

            // Talking to NPCs has second priority
            if (dialogue.update(player, map, jobs, interact)) interact = false;
            if (prompt.empty()) prompt = dialogue.getPrompt();

            // Check for nearby doors if no other prompt is active
            if (onFoot && prompt.empty()) {
                int doorIndex = map.findNearestDoor(player.getPosition(), 2.5f, DoorKind::Portal);

                // Show the door prompt if a door is found
                if (doorIndex != -1) {
                    const Door& door = map.getDoor(doorIndex);
                    prompt = "Press E: " + door.label;

                    // Teleport the player through the door
                    if (interact) player.teleport(door.destination, door.destinationYaw);
                }
            }

            // Press J to quit the current job
            if (IsKeyPressed(KEY_J)) jobs.quitJob(player);

            // Press H to show or hide the help menu
            if (IsKeyPressed(KEY_H)) hud.toggleHelp();


            // Tab frees the mouse; clicking locks it again
            if (IsKeyPressed(KEY_TAB)) {
                if (IsCursorHidden()) EnableCursor();
                else DisableCursor();
            }
            if (!IsCursorHidden() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) DisableCursor();

            cameraController.update(player, map, dt); // Camera runs last

            // draw stuff
            BeginDrawing();
            ClearBackground(SKYBLUE);

            BeginMode3D(cameraController.getCamera());
            map.draw();
            player.draw();
            jobs.drawWorld(player.getPosition()); // see-through, so drawn last
            EndMode3D();

            // hud
            dialogue.draw();
            hud.draw(player, jobs, cameraController.getCamera(), prompt); // HUD on top

            EndDrawing();
        }
    }

    // clean up and end
    CloseWindow();
    return 0;
}
