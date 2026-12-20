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
        bool isInWater(BoundingBox box) const;
        Vehicle * findNearestVehicle(Vector3 from , float maxDistance);
        NPC * findNearestNPC(Vector3 from , float maxDistance);

    private:
        Path * addPath(); // ts is empty

        std::vector<Block> blocks;

        std::vector<std::unique_ptr<Path>> paths;
        std::vector<std::unique_ptr<NPC>> npcs;
        std::vector<std::unique_ptr<Vehicle>> vehicles;
};

#endif // MAP_H
