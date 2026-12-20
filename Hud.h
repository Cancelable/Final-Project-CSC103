#ifndef HUD_H
#define HUD_H

#include <string>
#include "raylib.h"

class User;
class JobManager;

// 2D overlay: stats, objective, waypoint, inventory, help
class Hud {
public:
    void toggleHelp();
    void draw(const User& user, const JobManager& jobs, const Camera3D& camera, const std::string& prompt) const;

private:
    void drawInventory(const User& user) const;
    void drawWaypoint(const JobManager& jobs, const Camera3D& camera) const;
    void drawHelp() const;

    bool showHelp = false;
};

#endif // HUD_H
