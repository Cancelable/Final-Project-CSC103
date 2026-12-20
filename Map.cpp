#include "Map.h"
#include "raymath.h"

Path *  Map::addPath() {
    paths.push_back(std::make_unique<Path>());
    return paths.back().get();
}

void Map::loadTestLevel() {
    blocks.push_back(Block({ 20 , 12.5f , 20 } , { 16 , 25 , 16 } , BlockType::Solid , LIGHTGRAY));
    blocks.push_back(Block({ -20 , 7.5f , 20 } , { 16 , 15 , 16 } , BlockType::Solid , BROWN));
    blocks.push_back(Block({ 20 , 9.0f , -20 } , { 16 , 18 , 16 } , BlockType::Solid , Color{ 180 , 140 , 100 , 255 }));

    // water test (doesnt do anything yet)
    blocks.push_back(Block({ -20 , 0.15f , -20 } , { 14 , 0.3f , 14 } , BlockType::Water , Fade(BLUE , 0.6f)));

    // Crates for jumping practice
    blocks.push_back(Block({ -6, 0.5f, -8 }, { 2, 1, 2 }, BlockType::Solid, Color{ 160, 110, 60, 255 }));
    blocks.push_back(Block({ -8, 1.0f, -8 }, { 2, 2, 2 }, BlockType::Solid, Color{ 140, 95, 50, 255 }));

    // walls
    blocks.push_back(Block({ 0 , 1 , 60 } , { 120 , 2 , 1 } , BlockType::Solid , DARKGRAY));
    blocks.push_back(Block({ 0 , 1 , -60 } , { 120 , 2 , 1 } , BlockType::Solid , DARKGRAY));
    blocks.push_back(Block({ 60 , 1 , 0 } , { 1 , 2 , 120 } , BlockType::Solid , DARKGRAY));
    blocks.push_back(Block({ -60 , 1 , 0 } , { 1 , 2 , 120 } , BlockType::Solid , DARKGRAY));

    // around highway ring
    Path *  sidewalk = addPath();
    sidewalk->addPoint({ 10 , 0 , 10 });
    sidewalk->addPoint({ 30 , 0 , 10 });
    sidewalk->addPoint({ 30 , 0 , 30 });
    sidewalk->addPoint({ 10 , 0 , 30 });

    // points to drive around
    Path *  ringRoad = addPath();
    ringRoad->addPoint({ -40 , 0 , -40 });
    ringRoad->addPoint({ 40 , 0 , -40 });
    ringRoad->addPoint({ 40 , 0 , 40 });
    ringRoad->addPoint({ -40 , 0 , 40 });

    npcs.push_back(std::make_unique<NPC>(
        Vector3{ 10, 0, 10 }, MAROON, "Rosa",
        std::vector<std::string>{ "Nice day , huh?" ,
                                  "I heard the pizza place is hiring delivery drivers." ,
                                  "Watch out for the traffic around here" },
        sidewalk));

    npcs.push_back(std::make_unique<NPC>(
        Vector3{ -6 , 0 , 6 } , DARKGREEN ,"Marcus" ,
        std::vector<std::string>{ "I'm just waiting for the bus." ,"You again?" }));

    vehicles.push_back(std::make_unique<Vehicle>(Vector3{ 5 , 0 , 4 } , 0.0f , RED)); // parked
    vehicles.push_back(std::make_unique<Vehicle>(Vector3{ -40 , 0 , -36 } , PI / 2.0f , ORANGE , ringRoad)); // npc one
}

void Map::update(float dt) {
    for (auto & npc : npcs) npc->update(dt , * this);
    for (auto & vehicle : vehicles) vehicle->update(dt , * this);
}

void Map::draw() const {
    DrawPlane({ 0 , 0 , 0 } , { 120 , 120 } , Color{ 90 , 140 , 80 , 255 }); // green
    // roads
    DrawPlane({ 0 , 0.01f , 0 } , { 8 , 120 } , Color{ 60 , 60 , 65 , 255 });
    DrawPlane({ 0 , 0.01f , 0 } , { 120 , 8 } , Color{ 60 , 60 , 65 , 255 });

    for (const Block & block : blocks) if (block.isSolid()) block.draw();
    for (const auto & npc : npcs) npc->draw();
    for (const auto & vehicle : vehicles) vehicle->draw();
    for (const Block & block : blocks) if (!block.isSolid()) block.draw();
}

bool Map::collidesWithSolid(BoundingBox box) const {
    for (const Block & block : blocks) {
        if (block.isSolid() && CheckCollisionBoxes(box , block.getBoundingBox())) return true;
    }
    return false;
}

// Returns the first solid block hit
bool Map::findSolidCollision(BoundingBox box, BoundingBox* hit) const {
    for (const Block& block : blocks) {
        if (!block.isSolid()) continue;
        BoundingBox other = block.getBoundingBox();
        if (CheckCollisionBoxes(box, other)) {
            *hit = other;
            return true;
        }
    }
    return false;
}

bool Map::isInWater(BoundingBox box) const {
    for (const Block & block : blocks) {
        if (block.getType()==BlockType::Water && CheckCollisionBoxes(box , block.getBoundingBox())) return true;
    }
    return false;
}

Vehicle *  Map::findNearestVehicle(Vector3 from , float maxDistance) {
    Vehicle *  nearest = nullptr;
    float bestDistance = maxDistance;
    for (auto & vehicle : vehicles) {
        if (vehicle->isPlayerControlled()) continue; // Skip the car the player is in
        float d = Vector3Distance(from , vehicle->getPosition());
        if (d <= bestDistance) {
            bestDistance = d;
            nearest = vehicle.get();
        }
    }
    return nearest;
}

NPC *  Map::findNearestNPC(Vector3 from , float maxDistance) {
    NPC *  nearest = nullptr;
    float bestDistance = maxDistance;
    for (auto & npc : npcs) {
        float d = Vector3Distance(from , npc->getPosition());
        if (d <= bestDistance) {
            bestDistance = d;
            nearest = npc.get();
        }
    }
    return nearest;
}
