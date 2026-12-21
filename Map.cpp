#include "Map.h"
#include <algorithm>
#include "raymath.h"
#include "Models.h"


namespace {

// 5x5 block layout
const float LOT_SPACING = 40.0f;
const float FIRST_LOT = -80.0f;
const float SIDEWALK = 13.5f; // sidewalk pedestrian offset
const float LANE_OFFSET = 2.5f; // car offset

const Color GRASS = { 90, 140, 80, 255 };
const Color ASPHALT = { 60, 60, 65, 255 };
const Color SIDEWALK_GRAY = { 170, 170, 165, 255 };
const Color LANE_LINE = { 230, 200, 60, 255 };
const Color DOOR_BROWN = { 110, 70, 40, 255 };
const Color PORTAL_BLUE = { 40, 120, 160, 255 };

// fake random
struct SimpleRandom {
    unsigned int state;
    int range(int low, int high) {
        state = state * 1663525u + 1013923223u;
        return (low + (int)((state >> 8) % (unsigned int)(high-low+1)));
    }
};

} // namespace


void Map::loadCity() {
    buildCity();
    spawnPeople();
    spawnTraffic();
}

void Map::buildCity() {
    SimpleRandom rng{ 2026 };
    const Color palette[] = { LIGHTGRAY, Color{ 180, 140, 100, 255 }, Color{ 150, 90, 70, 255 },
                              Color{ 200, 190, 160, 255 }, Color{ 120, 130, 150, 255 }, Color{ 160, 160, 120, 255 } };

    ground.push_back({ { 0, 0.0f, 0 }, { 240, 240 }, GRASS });
    ground.push_back({ { 0, 0.02f, 0 }, { 210, 210 }, ASPHALT });

    // traffic road lines
    for (float road = -100.0f; road <= 100.0f; road += LOT_SPACING) {
        for (float t = -102.0f; t <= 102.0f; t += 6.0f) {
            ground.push_back({ { road, 0.06f, t }, { 0.25f, 3.0f }, LANE_LINE });
            ground.push_back({ { t, 0.06f, road }, { 3.0f, 0.25f }, LANE_LINE });
        }
    }

    // loop thru da blocks to ascertain the bomboclatt location
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            float cx = FIRST_LOT + i * LOT_SPACING;
            float cz = FIRST_LOT + j * LOT_SPACING;
            bool isPark = (i == 2 && j == 2);
            bool isPizza = (i == 3 && j == 2);
            bool isRange = (i == 1 && j == 2);
            bool isStore = (i == 2 && j == 3);

            ground.push_back({ { cx, 0.04f, cz }, { 30, 30 }, isPark ? GRASS : SIDEWALK_GRAY });

            if (isPark) {
                buildPark(cx, cz);
            } else if (isPizza) {
                addBuilding({ cx, 0, cz }, { 22, 8, 22 }, Color{ 200, 70, 55, 255 });
                doors.push_back({ { cx - 11, 0, cz }, -PI / 2, DoorKind::Decoration, "Tony's Pizza", ORANGE, {}, 0 });
                blocks.push_back(Block({cx-11.6f,3.2f,cz},{1.2f,0.4f,5.0f},BlockType::Decor,RAYWHITE));
            } else if (isRange) {
                addBuilding({ cx, 0, cz }, { 24, 10, 24 }, Color{ 90, 100, 60, 255 });
                buildShootingRange({ cx + 12, 0, cz }, PI / 2);
            } else if (isStore) {
                addBuilding({ cx, 0, cz }, { 20, 7, 20 }, Color{ 70, 130, 150, 255 });
                buildCornerStore({ cx, 0, cz - 10 }, PI);
            } else {
                // A random building with one delivery door on a random side
                Vector3 size = { (float)rng.range(16, 24), (float)rng.range(8, 40), (float)rng.range(16, 24) };
                addBuilding({ cx, 0, cz }, size, palette[rng.range(0, 5)]);
                addDelivery(cx, cz, size, rng.range(0, 3), (float)rng.range(-3, 3));
            }
        }
    }

    // city walls
    blocks.push_back(Block({ 0, 1.5f, 112 }, { 226, 3, 1 }, BlockType::Solid, DARKGRAY));
    blocks.push_back(Block({ 0, 1.5f, -112 }, { 226, 3, 1 }, BlockType::Solid, DARKGRAY));
    blocks.push_back(Block({ 112, 1.5f, 0 }, { 1, 3, 226 }, BlockType::Solid, DARKGRAY));
    blocks.push_back(Block({ -112, 1.5f, 0 }, { 1, 3, 226 }, BlockType::Solid, DARKGRAY));
}

void Map::buildPark(float cx, float cz) {
    blocks.push_back(Block({ cx - 5, 0.15f, cz - 4 }, { 10, 0.3f, 8 }, BlockType::Water, Fade(BLUE, 0.6f))); // lake
    // parkour
    blocks.push_back(Block({ cx + 5, 0.5f, cz - 9 }, { 2, 1, 2 }, BlockType::Solid, Color{ 160, 110, 60, 255 }));
    blocks.push_back(Block({ cx + 7, 1.0f, cz - 9 }, { 2, 2, 2 }, BlockType::Solid, Color{ 140, 95, 50, 255 }));
    // trees
    Vector2 trees[] = { { cx - 9, cz + 8 }, { cx + 8, cz + 9 }, { cx + 9, cz + 1 }, { cx - 10, cz - 10 } };
    for (Vector2 t : trees) {
        blocks.push_back(Block({ t.x, 1.6f, t.y }, { 0.6f, 3.2f, 0.6f }, BlockType::Solid, BROWN));
        blocks.push_back(Block({ t.x, 4.5f, t.y }, { 3.4f, 3.0f, 3.4f }, BlockType::Decor, DARKGREEN));
    }
}

void Map::buildShootingRange(Vector3 outsideDoor, float outsideFacing) {
    Vector3 o = { 2000, 0, 0 };
    addRoom(o, 30, 50, 7, Color{ 80, 80, 85, 255 }, Color{ 120, 110, 100, 255 });

    // counter
    blocks.push_back(Block({ o.x, 0.55f, o.z - 8 }, { 30, 1.1f, 0.8f }, BlockType::Solid, BROWN));

    for (int k = 0; k < 6; k++) {
        ShootingTarget t;
        t.center = { o.x - 12.5f + k * 5.0f, 1.6f, o.z + 14.0f + (k % 2) * 6.0f };
        targets.push_back(t);
    }

    linkPortal(outsideDoor, outsideFacing, "Enter Shooting Range",
               { o.x - 6, 0, o.z - 25 }, 0.0f, "Leave Shooting Range");

    NPC* reyes = addNPC({ o.x + 9, 0, o.z - 16 }, DARKGREEN, "Sgt. Reyes",
                        { "Eyes and ears on at all times.", "Breathe out, then squeeze. Don't yank it." });
    reyes->setOffer(OfferType::RangeChallenge,
                    "Want to test your aim? Hit 10 targets in 30 seconds and the $50 is yours.");
}

void Map::buildCornerStore(Vector3 outsideDoor, float outsideFacing) {
    Vector3 o = { 2000, 0, 300 };
    addRoom(o, 20, 16, 5, Color{ 200, 195, 180, 255 }, Color{ 230, 220, 190, 255 });

    blocks.push_back(Block({ o.x, 0.55f, o.z + 4 }, { 8, 1.1f, 1 }, BlockType::Solid, BROWN)); // counter
    blocks.push_back(Block({ o.x - 8, 1, o.z }, { 1.5f, 2, 10 }, BlockType::Solid, Color{ 60, 120, 200, 255 })); // shelves
    blocks.push_back(Block({ o.x + 8, 1, o.z }, { 1.5f, 2, 10 }, BlockType::Solid, Color{ 220, 120, 40, 255 }));

    linkPortal(outsideDoor, outsideFacing, "Enter Corner Store",
               { o.x, 0, o.z - 8 }, 0.0f, "Leave Store");

    NPC* sam = addNPC({ o.x, 0, o.z + 5.3f }, MAROON, "Sam",
                      { "We're open 24/7. Well, 23/7.", "Don't touch the hot dogs, they're decorative." });
    sam->setOffer(OfferType::BuyEnergyDrink,
                  "Energy drink? $5. You'll sprint way faster for 10 seconds.");
}

void Map::spawnPeople() {
    // set npc's
    NPC* tony = addNPC({ 27.2f, 0, 2.5f }, ORANGE, "Tony",
                       { "Best pizza in the city, no contest.", "My last driver moved to Miami. Can you believe it?" });
    tony->setOffer(OfferType::PizzaJob, "Hey, you! Want to deliver pizzas? $12 a drop, plus tips if you're quick.");
    NPC* chen = addNPC({ -6, 0, 11 }, PURPLE, "Mrs. Chen",
                       { "I come to this park every morning.", "The ducks here are very rude." });
    chen->setOffer(OfferType::PackageJob, "Could you take a package to my nephew's place for me? I'll pay $25.");
    NPC* dev = addNPC({ -26.5f, 0, 5 }, DARKBLUE, "Dev",
                      { "This range is loud, man.", "Sgt. Reyes inside runs a shooting challenge." });
    dev->setOffer(OfferType::PackageJob, "I'm stuck waiting for a call. Can you drop this package off? $25.");
    // regular npc's / walkers (walking dead reference)
    struct Walker {
        const char* name;
        Color color;
        float cx, cz; // which lot they walk around
        bool reverse;
        std::vector<std::string> lines;
    };
    std::vector<Walker> walkers = {
        { "Rosa", MAROON, 40, -40, false, { "Nice day, huh?", "Tony's Pizza is always hiring drivers." } },
        { "Marcus", DARKGREEN, 0, 0, true, { "I'm just walking laps around the park.", "You again?" } },
        { "Keisha", PINK, -40, -40, false, { "The corner store is just north of the park.", "Energy drinks there are no joke." } },
        { "Luis", BROWN, -40, 40, true, { "Watch out for traffic on the ring road.", "Cars actually stop for you. Usually." } },
        { "Priya", VIOLET, 40, 40, false, { "I'm late for class!", "Have you tried the shooting range west of the park?" } },
        { "Frank", GRAY, 80, 0, true, { "Back in my day this was all parking lots.", "Kids these days and their sliding." } },
        { "Jamal", DARKPURPLE, -80, 0, false, { "You look like you need a job. Talk to Tony.", "Delivery tips go down the slower you are." } },
        { "Ana", RED, 0, -80, true, { "I love the food in this city.", "Did you know you can jump on the crates in the park?" } },
        { "Mike", LIME, 0, 80, false, { "My car got stolen yesterday. Was it you?", "Press F near a car. Not that I'd know." } },
        { "Grace", GOLD, 80, 80, true, { "Lovely weather.", "Mrs. Chen in the park always needs help with something." } },
        { "Tommy", BLUE, -80, -80, false, { "I'm training for a marathon.", "Hold space to keep jumping." } },
    };
    for (const Walker& w : walkers) {
        Path* loop = addLotLoop(w.cx, w.cz, w.reverse);
        addNPC(loop->getStart()->point, w.color, w.name, w.lines, loop);
    }
}

void Map::spawnTraffic() {
    // 2 lanes
    Path* ringA = addRoadLoop(100, true);
    Path* ringB = addRoadLoop(100, false);
    Path* midA = addRoadLoop(60, true);
    Path* midB = addRoadLoop(60, false);

    addTrafficCar(ringA, 0, Color{ 30, 110, 200, 255 });
    addTrafficCar(ringA, 2, Color{ 230, 230, 230, 255 });
    addTrafficCar(ringB, 1, Color{ 40, 40, 40, 255 });
    addTrafficCar(ringB, 3, Color{ 120, 30, 140, 255 });
    addTrafficCar(midA, 1, Color{ 200, 160, 30, 255 });
    addTrafficCar(midB, 3, Color{ 30, 150, 120, 255 });

    // free cars
    vehicles.push_back(std::make_unique<Vehicle>(Vector3{ 22.5f, 0, -14 }, 0.0f, RED));
    vehicles.push_back(std::make_unique<Vehicle>(Vector3{ -17.5f, 0, 30 }, PI, BLUE));
    vehicles.push_back(std::make_unique<Vehicle>(Vector3{ -22.5f, 0, -34 }, 0.0f, DARKGREEN));
    vehicles.push_back(std::make_unique<Vehicle>(Vector3{ 17.5f, 0, 85 }, PI, YELLOW));
}

void Map::addBuilding(Vector3 center, Vector3 size, Color color) { // center bottom
    blocks.push_back(Block({ center.x, size.y / 2.0f, center.z }, size, BlockType::Solid, color));
}

void Map::addRoom(Vector3 c, float width, float depth, float wallHeight, Color floor, Color wall) {
    blocks.push_back(Block({ c.x, -0.05f, c.z }, { width, 0.1f, depth }, BlockType::Decor, floor));
    float h = wallHeight;
    blocks.push_back(Block({ c.x, h / 2, c.z + depth / 2 + 0.5f }, { width + 2, h, 1 }, BlockType::Solid, wall));
    blocks.push_back(Block({ c.x, h / 2, c.z - depth / 2 - 0.5f }, { width + 2, h, 1 }, BlockType::Solid, wall));
    blocks.push_back(Block({ c.x + width / 2 + 0.5f, h / 2, c.z }, { 1, h, depth }, BlockType::Solid, wall));
    blocks.push_back(Block({ c.x - width / 2 - 0.5f, h / 2, c.z }, { 1, h, depth }, BlockType::Solid, wall));
}

void Map::addDelivery(float cx, float cz, Vector3 size, int side, float offset) {
    Vector3 pos;
    float facing;
    if (side == 0) { pos = { cx + offset, 0, cz - size.z / 2 }; facing = PI; }
    else if (side == 1) { pos = { cx + offset, 0, cz + size.z / 2 }; facing = 0.0f; }
    else if (side == 2) { pos = { cx + size.x / 2, 0, cz + offset }; facing = PI / 2; }
    else { pos = { cx - size.x / 2, 0, cz + offset }; facing = -PI / 2; }

    doors.push_back({ pos, facing, DoorKind::Delivery, "#" + std::to_string(nextAddress++), DOOR_BROWN, {}, 0 });
}

void Map::linkPortal(Vector3 outsidePos, float outsideFacing, const std::string& outsideLabel,
                     Vector3 insidePos, float insideFacing, const std::string& insideLabel) {
    Door outside = { outsidePos, outsideFacing, DoorKind::Portal, outsideLabel, PORTAL_BLUE, {}, 0 };
    Door inside = { insidePos, insideFacing, DoorKind::Portal, insideLabel, PORTAL_BLUE, {}, 0 };
    // Each door leads to the front of the other
    outside.destination = inside.stepPoint();
    outside.destinationYaw = insideFacing;
    inside.destination = outside.stepPoint();
    inside.destinationYaw = outsideFacing;
    doors.push_back(outside);
    doors.push_back(inside);
}

Path* Map::addPath() {
    paths.push_back(std::make_unique<Path>());
    return paths.back().get();
}

Path* Map::addLotLoop(float cx, float cz, bool reverse) {
    Path* p = addPath();
    float s = SIDEWALK;
    Vector3 corners[4] = { { cx - s, 0, cz - s }, { cx + s, 0, cz - s }, { cx + s, 0, cz + s }, { cx - s, 0, cz + s } };
    for (int k = 0; k < 4; k++) p->addPoint(corners[reverse ? 3 - k : k]);
    return p;
}

Path* Map::addRoadLoop(float half, bool leftTurns) {
    Path* p = addPath();
    if (leftTurns) {
        float s = half + LANE_OFFSET;
        p->addPoint({ -s, 0, -s });
        p->addPoint({ -s, 0, s });
        p->addPoint({ s, 0, s });
        p->addPoint({ s, 0, -s });
    } else {
        float s = half - LANE_OFFSET;
        p->addPoint({ -s, 0, -s });
        p->addPoint({ s, 0, -s });
        p->addPoint({ s, 0, s });
        p->addPoint({ -s, 0, s });
    }
    return p;
}

NPC* Map::addNPC(Vector3 position, Color color, const std::string& name,
                 std::vector<std::string> lines, const Path* path) {
    npcs.push_back(std::make_unique<NPC>(position, color, name, lines, path));
    return npcs.back().get();
}

void Map::addTrafficCar(const Path* route, int startNode, Color color) {
    vehicles.push_back(std::make_unique<Vehicle>(Vector3{ 0, 0, 0 }, 0.0f, color, route, startNode));
}

void Map::applyModels(const ModelLibrary& models) {
    // Model 0 is reserved for the player
    int i = 1;
    for (auto& npc : npcs) {
        npc->setLook(models.getPerson(i++), ColorLerp(WHITE, npc->getColor(), 0.35f));
    }
    int c = 0;
    for (auto& vehicle : vehicles) vehicle->setLook(models.getCar(c++));
}

void Map::update(float dt, Vector3 playerPos) {
    playerPosition = playerPos;
    for (auto& npc : npcs) npc->update(dt, *this);
    for (auto& vehicle : vehicles) vehicle->update(dt, *this);

    for (ShootingTarget& t : targets) {
        if (t.down) {
            t.downTimer -= dt;
            if (t.downTimer <= 0.0f) t.down = false; // pop back up
        }
    }
    // running over sum1
    for (auto& vehicle : vehicles) {
        if (!vehicle->isPlayerControlled() || fabsf(vehicle->getSpeed()) < 2.0f) continue;
        OrientedBox footprint = vehicle->getFootprint();
        for (auto& npc : npcs) {
            if (npc->isActive() && overlaps(footprint, npc->getBoundingBox())) {
                npc->knockOut();
                puffs.push_back({ npc->getPosition(), 0.0f });
            }
        }
    }

    for (Puff& p : puffs) p.age += dt;
    puffs.erase(std::remove_if(puffs.begin(), puffs.end(), [](const Puff& p) { return p.age > 0.6f; }),
                puffs.end());

    for (Tracer& tr : tracers) tr.timeLeft -= dt;
    // clean up tracers
    tracers.erase(std::remove_if(tracers.begin(), tracers.end(),
                                 [](const Tracer& tr) { return tr.timeLeft <= 0.0f; }),
                  tracers.end());
}

void Map::draw() const {
    for (const GroundPatch& g : ground) DrawPlane(g.center, g.size, g.color);
    for (const Block& block : blocks) if (block.getType() != BlockType::Water) block.draw();
    for (const Door& door : doors) door.draw();

    for (const ShootingTarget& t : targets) {
        Vector3 c = t.center;
        DrawCube({ c.x, (c.y - 0.6f) / 2, c.z + 0.1f }, 0.1f, c.y - 0.6f, 0.1f, DARKGRAY); // post
        if (t.down) {
            DrawCube({ c.x, 0.08f, c.z + 0.7f }, 1.2f, 0.1f, 1.2f, LIGHTGRAY); // knocked flat
        } else {
            DrawCube(c, 1.2f, 1.2f, 0.1f, RAYWHITE);
            DrawCube({ c.x, c.y, c.z - 0.06f }, 0.7f, 0.7f, 0.05f, RED);
            DrawCube({ c.x, c.y, c.z - 0.09f }, 0.3f, 0.3f, 0.05f, RAYWHITE);
        }
    }

    for (const auto& npc : npcs) npc->draw();
    for (const auto& vehicle : vehicles) vehicle->draw();
    for (const Tracer& tr : tracers) DrawLine3D(tr.from, tr.to, YELLOW);

    for (const Block& block : blocks) if (block.getType() == BlockType::Water) block.draw();
    for (const Puff& p : puffs) {
        float t = p.age / 0.6f; // aumentar mientras exista
        DrawSphere({ p.position.x, p.position.y + 0.9f, p.position.z }, 0.4f + 1.2f * t, Fade(RAYWHITE, 0.8f * (1.0f - t)));
    }
}

bool Map::collidesWithSolid(BoundingBox box) const {
    for (const Block& block : blocks) {
        if (block.isSolid() && CheckCollisionBoxes(box, block.getBoundingBox())) return true;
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

bool Map::collidesForCharacter(BoundingBox box) const {
    if (collidesWithSolid(box)) return true;
    for (const auto& vehicle : vehicles) {
        if (overlaps(vehicle->getFootprint(), box)) return true;
    }
    return false;
}

bool Map::carCollides(const OrientedBox& footprint, const Vehicle* self) const {
    for (const Block& block : blocks) {
        if (block.isSolid() && overlaps(footprint, block.getBoundingBox())) return true;
    }
    for (const auto& vehicle : vehicles) {
        if (vehicle.get() != self && overlaps(footprint, vehicle->getFootprint())) return true;
    }
    return false;
}

bool Map::isInWater(BoundingBox box) const {
    for (const Block& block : blocks) {
        if (block.getType() == BlockType::Water && CheckCollisionBoxes(box, block.getBoundingBox())) return true;
    }
    return false;
}

float Map::raycastSolid(Ray ray, float maxDistance) const {
    float best = maxDistance;
    for (const Block& block : blocks) {
        if (!block.isSolid()) continue;
        RayCollision hit = GetRayCollisionBox(ray, block.getBoundingBox());
        if (hit.hit && hit.distance < best) best = hit.distance;
    }
    return best;
}

bool Map::isPathBlocked(Vector3 from, Vector3 forward, float range, const Vehicle* self) const {
    // Is p ahead of us and within about a lane?
    auto inFront = [&](Vector3 p) {
        Vector3 toP = Vector3Subtract(p, from);
        toP.y = 0.0f;
        float ahead = Vector3DotProduct(toP, forward); // distance along our direction
        if (ahead <= 0.0f || ahead > range) return false;
        float sideways = Vector3Length(Vector3Subtract(toP, Vector3Scale(forward, ahead)));
        return sideways < 2.2f;
    };

    for (const auto& vehicle : vehicles) {
        if (vehicle.get() != self && inFront(vehicle->getPosition())) return true;
    }
    for (const auto& npc : npcs) {
        if (npc->isActive() && inFront(npc->getPosition())) return true;
    }
    return inFront(playerPosition);
}

Vehicle* Map::findNearestVehicle(Vector3 from, float maxDistance) {
    Vehicle* nearest = nullptr;
    float bestDistance = maxDistance;
    for (auto& vehicle : vehicles) {
        if (vehicle->isPlayerControlled()) continue;
        float d = Vector3Distance(from, vehicle->getPosition());
        if (d <= bestDistance) {
            bestDistance = d;
            nearest = vehicle.get();
        }
    }
    return nearest;
}

NPC* Map::findNearestNPC(Vector3 from, float maxDistance) {
    NPC* nearest = nullptr;
    float bestDistance = maxDistance;
    for (auto& npc : npcs) {
        if (!npc->isActive()) continue;
        float d = Vector3Distance(from, npc->getPosition());
        if (d <= bestDistance) {
            bestDistance = d;
            nearest = npc.get();
        }
    }
    return nearest;
}

int Map::findNearestDoor(Vector3 from, float maxDistance, DoorKind kind) const {
    int nearest = -1;
    float bestDistance = maxDistance;
    for (size_t i = 0; i < doors.size(); i++) {
        if (doors[i].kind != kind) continue;
        float d = Vector3Distance(from, doors[i].stepPoint());
        if (d <= bestDistance) {
            bestDistance = d;
            nearest = (int)i;
        }
    }
    return nearest;
}

const Door& Map::getDoor(int index) const { return doors[index]; }

std::vector<int> Map::getDeliveryDoorIndices() const {
    std::vector<int> result;
    for (size_t i = 0; i < doors.size(); i++) {
        if (doors[i].kind == DoorKind::Delivery) result.push_back((int)i);
    }
    return result;
}

ShotResult Map::shoot(Ray ray, float maxDistance, int damage, Vector3* hitPoint) {
    float best = maxDistance;
    int hitTarget = -1;
    NPC* hitPerson = nullptr;
    for (const Block& block : blocks) {
        if (!block.isSolid()) continue;
        RayCollision hit = GetRayCollisionBox(ray, block.getBoundingBox());
        if (hit.hit && hit.distance < best) best = hit.distance;
    }
    for (size_t i = 0; i < targets.size(); i++) {
        if (targets[i].down) continue;
        Vector3 c = targets[i].center;
        BoundingBox box = { { c.x - 0.6f, c.y - 0.6f, c.z - 0.1f }, { c.x + 0.6f, c.y + 0.6f, c.z + 0.1f } };
        RayCollision hit = GetRayCollisionBox(ray, box);
        if (hit.hit && hit.distance < best) {
            best = hit.distance;
            hitTarget = (int)i;
            hitPerson = nullptr;
        }
    }
    for (auto& npc : npcs) {
        if (!npc->isActive()) continue;
        RayCollision hit = GetRayCollisionBox(ray, npc->getBoundingBox());
        if (hit.hit && hit.distance < best) {
            best = hit.distance;
            hitPerson = npc.get();
            hitTarget = -1;
        }
    }

    *hitPoint = Vector3Add(ray.position, Vector3Scale(ray.direction, best));
    if (hitPerson != nullptr) {
        hitPerson->takeDamage(damage);
        if (!hitPerson->isActive()) puffs.push_back({ hitPerson->getPosition(), 0.0f });
        return ShotResult::HitPerson;
    }
    if (hitTarget != -1) {
        targets[hitTarget].down = true;
        targets[hitTarget].downTimer = 2.5f;
        return ShotResult::HitTarget;
    }
    return ShotResult::Missed;
}

void Map::addTracer(Vector3 from, Vector3 to) { tracers.push_back({ from, to, 0.08f }); }

Vector3 Map::getPlayerStart() const { return { 26.5f, 0.0f, -8.0f }; }
float Map::getPlayerStartYaw() const { return 0.0f; }
