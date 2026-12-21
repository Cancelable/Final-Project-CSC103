#include "Hud.h"
#include "Globals.h"
#include "JobManager.h"
#include "User.h"
#include "Vehicle.h"
#include "raymath.h"

// Draws text centered on x
static void drawCentered(const std::string& text, int centerX, int y, int size, Color color) {
    DrawText(text.c_str(), centerX - MeasureText(text.c_str(), size) / 2, y, size, color);
}

// Text on a dark background
static void drawBanner(const std::string& text, int y, int size, Color color) {
    int w = MeasureText(text.c_str(), size) + 24;
    DrawRectangle(SCREEN_WIDTH / 2 - w / 2, y - 6, w, size + 12, Fade(BLACK, 0.6f));
    drawCentered(text, SCREEN_WIDTH / 2, y, size, color);
}

void Hud::toggleHelp() { showHelp = !showHelp; }

void Hud::draw(const User& user, const JobManager& jobs, const Camera3D& camera, const std::string& prompt) const {
    // top left of screen
    DrawFPS(10, 10);
    DrawText(TextFormat("Health: %d", user.getHealth()), 10, 36, 20, WHITE);
    if (user.getEnergyTimer() > 0.0f) {
        DrawText(TextFormat("Energy boost: %.0fs", ceilf(user.getEnergyTimer())), 10, 60, 20, SKYBLUE);
    }
    if (user.getState() == PlayerState::Driving) {
        DrawText(TextFormat("Speed: %.0f", fabsf(user.getVehicle()->getSpeed())), 10, 84, 20, WHITE);
    }

    // top right
    const char* money = TextFormat("$%d", user.getMoney());
    DrawText(money, SCREEN_WIDTH - MeasureText(money, 32) - 16, 12, 32, Color{ 120, 230, 120, 255 });

    // top middle
    std::string objective = jobs.getObjective();
    if (!objective.empty()) {
        drawBanner(objective, 16, 22, GOLD);
        drawCentered("(J to quit job)", SCREEN_WIDTH / 2, 48, 14, LIGHTGRAY);
    }
    if (!jobs.getMessage().empty()) drawBanner(jobs.getMessage(), 78, 26, WHITE);

    drawWaypoint(jobs, camera);

    // middle
    if (user.getState() == PlayerState::OnFoot) DrawCircle(SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2, 3, WHITE);
    if (!prompt.empty()) drawBanner(prompt, SCREEN_HEIGHT - 130, 22, WHITE);

    // bottom
    drawInventory(user);
    DrawText("H: controls", 10, SCREEN_HEIGHT - 22, 16, LIGHTGRAY);
    if (showHelp) drawHelp();
}

void Hud::drawInventory(const User& user) const {
    const Inventory& inv = user.getInventory();
    const int slotW = 76, slotH = 56, gap = 8;
    int totalW = Inventory::SLOTS * slotW + (Inventory::SLOTS - 1) * gap;
    int x0 = SCREEN_WIDTH / 2 - totalW / 2;
    int y = SCREEN_HEIGHT - slotH - 16;

    for (int i = 0; i < Inventory::SLOTS; i++) {
        int x = x0 + i * (slotW + gap);
        bool selected = (i == inv.getSelectedSlot());
        DrawRectangle(x, y, slotW, slotH, Fade(BLACK, 0.55f));
        DrawRectangleLinesEx({ (float)x, (float)y, (float)slotW, (float)slotH }, selected ? 3.0f : 1.0f,
                             selected ? GOLD : GRAY);
        DrawText(TextFormat("%d", i + 1), x + 5, y + 4, 14, LIGHTGRAY);

        const ItemStack& stack = inv.getSlot(i);
        if (stack.type == ItemType::None) continue;
        drawCentered(Inventory::itemName(stack.type), x + slotW / 2, y + 20, 16, WHITE);
        if (Inventory::isStackable(stack.type)) {
            const char* count = TextFormat("x%d", stack.count);
            DrawText(count, x + slotW - MeasureText(count, 14) - 5, y + slotH - 18, 14, LIGHTGRAY);
        }
    }
}

void Hud::drawWaypoint(const JobManager& jobs, const Camera3D& camera) const {
    Vector3 point;
    if (!jobs.getWaypoint(&point)) return;

    int distance = (int)Vector3Distance(camera.target, point);
    if (distance < 6) return; // you're already there

    Vector3 marker = Vector3Add(point, Vector3{ 0.0f, 2.5f, 0.0f });
    Vector3 cameraForward = Vector3Normalize(Vector3Subtract(camera.target, camera.position));
    bool behind = Vector3DotProduct(cameraForward, Vector3Subtract(marker, camera.position)) < 0.0f;

    Vector2 screen = GetWorldToScreen(marker, camera);
    // Points behind the camera come out mirrored
    if (behind) {
        // Points behind you come out mirrored, so flip them and pin to the bottom edge
        screen.x = SCREEN_WIDTH - screen.x;
        screen.y = SCREEN_HEIGHT;
    }
    // Keep the marker on screen
    screen.x = Clamp(screen.x, 40.0f, SCREEN_WIDTH - 40.0f);
    screen.y = Clamp(screen.y, 40.0f, SCREEN_HEIGHT - 150.0f);

    DrawCircle((int)screen.x, (int)screen.y, 12, GOLD);
    DrawCircleLines((int)screen.x, (int)screen.y, 12, BLACK);
    drawCentered(TextFormat("%dm", distance), (int)screen.x, (int)screen.y + 16, 18, GOLD);
}

void Hud::drawHelp() const {
    const char* lines[] = {
        "ON FOOT",
        "  Mouse: look      WASD: move      Shift: sprint      Space: jump (hold to keep jumping)",
        "  Ctrl or C: crouch      Sprint + tap crouch: slide (tap again to stop)",
        "  E: talk / deliver / use doors      Y / N: accept / decline offers      F: get in a car",
        "  1-5: pick item      Left click: use item (shoot pistol, drink energy drink)",
        "DRIVING",
        "  W/S: gas/reverse      A/D: steer      Space: brake      F: get out",
        "OTHER",
        "  J: quit current job      Tab: free the mouse (click to lock again)      H: close this",
    };
    int x = 120, y = 150, lineH = 28;
    int count = (int)(sizeof(lines) / sizeof(lines[0]));
    DrawRectangle(x - 20, y - 20, SCREEN_WIDTH - 2 * (x - 20), count * lineH + 40, Fade(BLACK, 0.85f));
    for (int i = 0; i < count; i++) {
        bool header = lines[i][0] != ' ';
        DrawText(lines[i], x, y + i * lineH, header ? 22 : 18, header ? GOLD : WHITE);
    }
}
