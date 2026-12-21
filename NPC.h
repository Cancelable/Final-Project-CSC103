#ifndef NPC_H
#define NPC_H

#include <string>
#include <vector>
#include "Character.h"
#include "Globals.h"
#include "Path.h"

class Map;

class NPC : public Character {
public:
    NPC(Vector3 position, Color color, std::string name,
        std::vector<std::string> lines, const Path* path = nullptr);

    void update(float dt, const Map& map);
    void draw() const override; // also draws a health bar when hurt

    // hp
    bool isActive() const;
    void takeDamage(int amount);
    void knockOut(); // unaliving

    const std::string& getName() const;
    std::string getNextLine();
    void setTalking(bool talking);
    void setOffer(OfferType type, std::string pitch);
    bool hasOffer() const;
    OfferType getOffer() const;
    const std::string& getOfferPitch() const;

private:
    OfferType offer = OfferType::None;
    std::string offerPitch;
    std::string name;
    std::vector<std::string> lines;
    size_t lineIndex;

    const Path* path;
    const Path::Node* target; // current waypoiint
    float walkSpeed;
    bool talking;

    void respawn();
    Vector3 spawnPosition;
    int health = 100;
    static const int MAX_HEALTH = 100;
    bool active = true;
    float respawnTimer = 0.0f;
    float panicTimer = 0.0f;
    float verticalSpeed = 0.0f;
};

#endif // NPC_H
