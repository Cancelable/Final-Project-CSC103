#include "raylib.h"
#include "CameraController.h"
#include "DialogueManager.h"
#include "Globals.h"
#include "Map.h"
#include "User.h"
#include "Vehicle.h"

int main() {
    InitWindow(SCREEN_WIDTH , SCREEN_HEIGHT , "Final Project CSC103");
    SetTargetFPS(60);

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
                DrawText("W/S to walk. A/D turn. SHIFTto  run. E talk. F enter car" , 10 , SCREEN_HEIGHT - 25 , 16 , WHITE);
            }
            DrawFPS(10 , 10);

            EndDrawing();
        }
    }
    // clean up and end
    CloseWindow();
    return 0;
}
