#ifndef MAP_H
#define MAP_H

#include <memory>
#include <vector>
#include "raylib.h"
#include "Block.h"
#include "NPC.h"
#include "Path.h"
#include "Vehicle.h"

class Map {
    public:
        void loadTestLevel();
        void update(float dt);
        void draw() const;

        bool collidesWithSolid(BoundingBox box) const;
        // Also returns the box that was hit
        bool findSolidCollision(BoundingBox box, BoundingBox* hit) const;
        bool isInWater(BoundingBox box) const;
        // Lookups
        Vehicle *  findNearestVehicle(Vector3 from , float maxDistance);
        NPC *  findNearestNPC(Vector3 from , float maxDistance);

    private:
        Path *  addPath(); // ts is empty

        std::vector<Block> blocks;

        // unique_ptr keeps addresses stable when the vectors grow
        std::vector<std::unique_ptr<Path>> paths;
        std::vector<std::unique_ptr<NPC>> npcs;
        std::vector<std::unique_ptr<Vehicle>> vehicles;
};

#endif // MAP_H
