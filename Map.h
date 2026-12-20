#ifndef MAP_H
#define MAP_H

#include <memory>
#include <string>
#include <vector>
#include "raylib.h"
#include "Block.h"
#include "Door.h"
#include "NPC.h"
#include "Path.h"
#include "Vehicle.h"

// Flat colored rectangle on the ground
struct GroundPatch {
    Vector3 center;
    Vector2 size;
    Color color;
};

// Target at the shooting range
struct ShootingTarget {
    Vector3 center;
    bool down = false;
    float downTimer = 0.0f; // Time until the target pops back up
};

// Bullet trail shown after shooting
struct Tracer {
    Vector3 from;
    Vector3 to;
    float timeLeft;
};

class Map {
    public:
        // Load and update the city
        void loadCity();
        void update(float dt, Vector3 playerPosition);
        void draw() const;

        // Check collisions with objects in the map
        bool collidesWithSolid(BoundingBox box) const;
        bool findSolidCollision(BoundingBox box, BoundingBox* hit) const;
        bool collidesForCharacter(BoundingBox box) const; // Walls and cars
        bool hitsOtherVehicle(BoundingBox box, const Vehicle* self) const; // Car collisions
        bool isInWater(BoundingBox box) const;
        float raycastSolid(Ray ray, float maxDistance) const; // Distance to closest wall
        bool isPathBlocked(Vector3 from, Vector3 forward, float range, const Vehicle* self) const; // Check for traffic ahead

        // Find nearby objects
        Vehicle *  findNearestVehicle(Vector3 from , float maxDistance);
        NPC *  findNearestNPC(Vector3 from , float maxDistance);
        int findNearestDoor(Vector3 from, float maxDistance, DoorKind kind) const; // -1 if none
        const Door& getDoor(int index) const;
        std::vector<int> getDeliveryDoorIndices() const;

        // Shooting and bullet trails
        bool shoot(Ray ray, float maxDistance, Vector3* hitPoint);
        void addTracer(Vector3 from, Vector3 to);

        // Player starting position and direction
        Vector3 getPlayerStart() const;
        float getPlayerStartYaw() const;

    private:
        // Functions used to build the city
        void buildCity();
        void buildPark(float cx, float cz);
        void buildShootingRange(Vector3 outsideDoor, float outsideFacing);
        void buildCornerStore(Vector3 outsideDoor, float outsideFacing);
        void spawnPeople();
        void spawnTraffic();

        // Add buildings, rooms and doors
        void addBuilding(Vector3 center, Vector3 size, Color color);
        void addRoom(Vector3 center, float width, float depth, float wallHeight, Color floor, Color wall);
        void addDelivery(float cx, float cz, Vector3 size, int side, float offset);
        void linkPortal(Vector3 outsidePos, float outsideFacing, const std::string& outsideLabel,
                        Vector3 insidePos, float insideFacing, const std::string& insideLabel);

        // Create paths for NPCs and cars
        Path *  addPath();
        Path* addLotLoop(float cx, float cz, bool reverse);
        Path* addRoadLoop(float halfSize, bool leftTurns);

        // Add NPCs and traffic
        NPC* addNPC(Vector3 position, Color color, const std::string& name,
                    std::vector<std::string> lines, const Path* path = nullptr);
        void addTrafficCar(const Path* route, int startNode, Color color);

        // Store objects in the map
        std::vector<GroundPatch> ground;
        std::vector<Block> blocks;
        std::vector<Door> doors; // Doors are accessed by index
        std::vector<ShootingTarget> targets;
        std::vector<Tracer> tracers;

        // Store paths, NPCs and vehicles
        // unique_ptr keeps object addresses stable
        std::vector<std::unique_ptr<Path>> paths;
        std::vector<std::unique_ptr<NPC>> npcs;
        std::vector<std::unique_ptr<Vehicle>> vehicles;

        // Keep track of player position and delivery addresses
        Vector3 playerPosition = { 0.0f, 0.0f, 0.0f };
        int nextAddress = 1;
};

#endif // MAP_H