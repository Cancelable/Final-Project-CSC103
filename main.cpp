#include "raylib.h"
#include "CameraController.h"
#include "DialogueManager.h"
#include "Globals.h"
#include "Map.h"
#include "User.h"
#include "Vehicle.h"

int main() {
    InitWindow(SCREEN_WIDTH , SCREEN_HEIGHT ,"Final Project CSC103");
    SetTargetFPS(60);
    DisableCursor(); // Lock the mouse for camera control

    // ik we didnt see ts in class but its for scoping
    {
        Map map;
        map.loadTestLevel();
        User player({ 0.0f , 0.0f , -5.0f });
        CameraController cameraController;
        DialogueManager dialogue;

        while (!WindowShouldClose()) {
            // so later when fps differs speed will be based on time not fps
            float dt = GetFrameTime();
            if (dt > 0.05f) {dt = 0.05f;}

            // Tab frees the mouse; clicking locks it again
            if (IsKeyPressed(KEY_TAB)) {
                if (IsCursorHidden()) EnableCursor();
                else DisableCursor();
            }
            if (!IsCursorHidden() && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) DisableCursor();

            // update stuff
            player.update(dt , map);
            map.update(dt);
            dialogue.update(player , map);
            cameraController.update(player , dt);

            // draw stuff
            BeginDrawing();
            ClearBackground(SKYBLUE);

            BeginMode3D(cameraController.getCamera());
            map.draw();
            player.draw();
            EndMode3D();

            // hud
            dialogue.draw();
            DrawText(TextFormat("Health: %d" , player.getHealth()) , 10 , 40 , 20 , WHITE);
            if (player.getState()==PlayerState::Driving) {
                DrawText(TextFormat("Speed: %.0f" , fabsf(player.getVehicle()->getSpeed())) , 10 , 65 , 20 , WHITE);
                DrawText("W/S for gas/reverse. A/D to steer. SPACE to brake. F to exit" , 10 , SCREEN_HEIGHT - 25 , 16 , WHITE);
            } else {
                DrawCircle(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, 3, WHITE); // Crosshair
                DrawText("MOUSE to look. WASD to move. SHIFT to sprint. SPACE to jump. CTRL/C to crouch (slide while sprinting). E to talk. F for car. TAB to free mouse",
                         10, SCREEN_HEIGHT - 25, 16, WHITE);
            }
            DrawFPS(10 , 10);

            EndDrawing();
        }
    }

    // clean up and end
    CloseWindow();
    return 0;
}
