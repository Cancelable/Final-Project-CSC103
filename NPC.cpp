#include "NPC.h"
#include "Globals.h"
#include "Map.h"
#include "raymath.h"

NPC::NPC(Vector3 position, Color color, std::string name,
         std::vector<std::string> lines, const Path* path)
    : Character(position, color),
      name(name),
      lines(lines),
      lineIndex(0),
      path(path),
      target(path ? path->getStart() : nullptr),
      walkSpeed(2.5f),
      talking(false),
      spawnPosition(position) {}

void NPC::update(float dt, const Map& map) {
    if (!active) {
        respawnTimer -= dt;
        if (respawnTimer <= 0.0f) respawn();
        return;
    }
    if (panicTimer > 0.0f) panicTimer -= dt;
    bool panicked = panicTimer > 0.0f;
    float speed = panicked ? walkSpeed * 1.8f : walkSpeed;
    // keep them jumping if they r panicked
    if (panicked && grounded) verticalSpeed = 7.0f;
    verticalSpeed -= 24.0f * dt;
    // regular walking
    Vector3 step = { 0.0f, 0.0f, 0.0f };
    bool walking = !talking && target != nullptr;
    if (walking) {
        Vector3 toTarget = Vector3Subtract(target->point, position);
        toTarget.y = 0.0f;
        if (Vector3Length(toTarget) < 0.5f) {
            target = target->next;
        } else {
            heading = atan2f(toTarget.x, toTarget.z);
            step = Vector3Scale(Vector3Normalize(toTarget), speed * dt);
        }
    }
    step.y = verticalSpeed * dt;
    moveWithCollision(step, map);
    if (grounded && verticalSpeed < 0.0f) verticalSpeed = 0.0f;
    if (hitCeiling && verticalSpeed > 0.0f) verticalSpeed = 0.0f;

    updateAnimation(dt, walking ? speed : 0.0f);
}

void NPC::draw() const {
    if (!active) return;
    Character::draw();

    // health bar if they have taken damage
    if (health < MAX_HEALTH) {
        float fraction = (float)health / MAX_HEALTH;
        Vector3 top = { position.x, position.y + height + 0.45f, position.z };
        DrawCube(top, 0.9f, 0.12f, 0.12f, DARKGRAY);
        Vector3 filled = { top.x - 0.45f * (1.0f - fraction), top.y, top.z };
        DrawCube(filled, 0.9f * fraction, 0.14f, 0.14f, fraction > 0.5f ? GREEN : RED);
    }
}

bool NPC::isActive() const { return active; }

void NPC::takeDamage(int amount) {
    if (!active) return;
    health -= amount;
    talking = false;
    panicTimer = 10.0f; // scared for 10 seconds after the last hit
    if (health <= 0) knockOut();
}

void NPC::knockOut() {
    active = false;
    talking = false;
    respawnTimer = 20.0f;
}

void NPC::respawn() {
    active = true;
    health = MAX_HEALTH;
    panicTimer = 0.0f;
    verticalSpeed = 0.0f;
    position = spawnPosition;
    target = path ? path->getStart() : nullptr;
}

const std::string& NPC::getName() const { return name; }

std::string NPC::getNextLine() {
    if (lines.empty()) return "...";
    std::string line = lines[lineIndex];
    lineIndex = (lineIndex + 1) % lines.size();
    return line;
}

void NPC::setTalking(bool isTalking) { talking = isTalking; }

void NPC::setOffer(OfferType type, std::string pitch) {
    offer = type;
    offerPitch = pitch;
}
bool NPC::hasOffer() const { return offer != OfferType::None; }
OfferType NPC::getOffer() const { return offer; }
const std::string& NPC::getOfferPitch() const { return offerPitch; }
