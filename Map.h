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

struct GroundPatch {
    Vector3 center;
    Vector2 size;
    Color color;
};

struct ShootingTarget {
    Vector3 center;
    bool down = false;
    float downTimer = 0.0f; // pops back up when this reaches 0
};

// death puff
struct Puff {
    Vector3 position;
    float age;
};

enum class ShotResult { Missed, HitTarget, HitPerson }; // What a bullet hit

// light from da blasta (tracer from the bullet)
struct Tracer {
    Vector3 from;
    Vector3 to;
    float timeLeft;
};

class Map {
    public:
        void loadCity();
        void applyModels(const ModelLibrary& models);
        void update(float dt, Vector3 playerPosition);
        void draw() const;

        // collision
        bool collidesWithSolid(BoundingBox box) const;
        bool findSolidCollision(BoundingBox box, BoundingBox* hit) const;
        bool collidesForCharacter(BoundingBox box) const; // walls AND cars
        bool carCollides(const OrientedBox& footprint, const Vehicle* self) const; // walls or other cars
        bool isInWater(BoundingBox box) const;
        // distance along the ray to the first solid block (or maxDistance if nothing)
        float raycastSolid(Ray ray, float maxDistance) const;
        bool isPathBlocked(Vector3 from, Vector3 forward, float range, const Vehicle* self) const;

        // nearest
        Vehicle* findNearestVehicle(Vector3 from, float maxDistance);
        NPC* findNearestNPC(Vector3 from, float maxDistance);
        int findNearestDoor(Vector3 from, float maxDistance, DoorKind kind) const; // -1 if none
        const Door& getDoor(int index) const;
        std::vector<int> getDeliveryDoorIndices() const;

        // shooting
        ShotResult shoot(Ray ray, float maxDistance, int damage, Vector3* hitPoint);
        void addTracer(Vector3 from, Vector3 to);

        Vector3 getPlayerStart() const;
        float getPlayerStartYaw() const;

    private:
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
        Path* addPath();
        Path* addLotLoop(float cx, float cz, bool reverse); // sidewalk loop around a city block
        Path* addRoadLoop(float halfSize, bool leftTurns); // driving loop on the roads
        NPC* addNPC(Vector3 position, Color color, const std::string& name,
                    std::vector<std::string> lines, const Path* path = nullptr);
        void addTrafficCar(const Path* route, int startNode, Color color);

        std::vector<GroundPatch> ground;
        std::vector<Block> blocks;
        std::vector<Door> doors;
        std::vector<ShootingTarget> targets;
        std::vector<Tracer> tracers;
        std::vector<Puff> puffs;
        std::vector<std::unique_ptr<Path>> paths;
        std::vector<std::unique_ptr<NPC>> npcs;
        std::vector<std::unique_ptr<Vehicle>> vehicles;
        Vector3 playerPosition = { 0.0f, 0.0f, 0.0f };
        int nextAddress = 1;
};

#endif // MAP_H
