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

class ModelLibrary;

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
    float downTimer = 0.0f; // Pops back up at 0
};

// Short line drawn when a shot is fired
struct Tracer {
    Vector3 from;
    Vector3 to;
    float timeLeft;
};

class Map {
    public:
        void loadCity(); // Builds the whole world
        void applyModels(const ModelLibrary& models); // Gives every NPC and car a model
        void update(float dt, Vector3 playerPosition); // Used by traffic to avoid the player
        void draw() const;

        bool collidesWithSolid(BoundingBox box) const;
        // Also returns the box that was hit
        bool findSolidCollision(BoundingBox box, BoundingBox* hit) const;
        bool collidesForCharacter(BoundingBox box) const; // Walls and cars
        bool hitsOtherVehicle(BoundingBox box, const Vehicle* self) const; // Car-to-car collision
        bool isInWater(BoundingBox box) const;
        float raycastSolid(Ray ray, float maxDistance) const; // Distance to the first wall
        bool isPathBlocked(Vector3 from, Vector3 forward, float range, const Vehicle* self) const; // Anything ahead? (traffic AI)

        // Lookups
        Vehicle *  findNearestVehicle(Vector3 from , float maxDistance);
        NPC *  findNearestNPC(Vector3 from , float maxDistance);
        int findNearestDoor(Vector3 from, float maxDistance, DoorKind kind) const; // -1 if none
        const Door& getDoor(int index) const;
        std::vector<int> getDeliveryDoorIndices() const;

        // True if a target was hit. hitPoint is where the shot stopped
        bool shoot(Ray ray, float maxDistance, Vector3* hitPoint);
        void addTracer(Vector3 from, Vector3 to);

        Vector3 getPlayerStart() const;
        float getPlayerStartYaw() const;

    private:
        // World building helpers
        void buildCity();
        void buildPark(float cx, float cz);
        void buildShootingRange(Vector3 outsideDoor, float outsideFacing);
        void buildCornerStore(Vector3 outsideDoor, float outsideFacing);
        void spawnPeople();
        void spawnTraffic();

        void addBuilding(Vector3 center, Vector3 size, Color color);
        void addRoom(Vector3 center, float width, float depth, float wallHeight, Color floor, Color wall);
        void addDelivery(float cx, float cz, Vector3 size, int side, float offset);
        void linkPortal(Vector3 outsidePos, float outsideFacing, const std::string& outsideLabel,
                        Vector3 insidePos, float insideFacing, const std::string& insideLabel);
        Path *  addPath(); // ts is empty
        Path* addLotLoop(float cx, float cz, bool reverse);
        Path* addRoadLoop(float halfSize, bool leftTurns);
        NPC* addNPC(Vector3 position, Color color, const std::string& name,
                    std::vector<std::string> lines, const Path* path = nullptr);
        void addTrafficCar(const Path* route, int startNode, Color color);

        std::vector<GroundPatch> ground;
        std::vector<Block> blocks;
        std::vector<Door> doors; // Referenced by index, not pointer
        std::vector<ShootingTarget> targets;
        std::vector<Tracer> tracers;

        // unique_ptr keeps addresses stable when the vectors grow
        std::vector<std::unique_ptr<Path>> paths;
        std::vector<std::unique_ptr<NPC>> npcs;
        std::vector<std::unique_ptr<Vehicle>> vehicles;

        Vector3 playerPosition = { 0.0f, 0.0f, 0.0f };
        int nextAddress = 1;
};

#endif // MAP_H
