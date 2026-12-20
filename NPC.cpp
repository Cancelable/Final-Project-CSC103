#include "NPC.h"
#include "Globals.h"
#include "Map.h"
#include "raymath.h"

NPC::NPC(Vector3 position , Color color , std::string name ,
         std::vector<std::string> lines , const Path *  path) : Character(position , color),
      name(name) ,
      lines(lines) ,
      lineIndex(0) ,
      path(path) ,
      target(path ? path->getStart() : nullptr) ,
      walkSpeed(2.5f) ,
      talking(false) {}

void NPC::update(float dt , const Map & map) {
    if (talking || target==nullptr) return;

    // 3d vector to the waypoint from user position
    Vector3 toTarget = Vector3Subtract(target->point , position);
    toTarget.y = 0.0f;
    float distance = Vector3Length(toTarget);

    // move on from discovered waypoints
    if (distance < 0.5f) {
        target = target->next;
        return;
    }

    heading = atan2f(toTarget.x , toTarget.z);
    Vector3 step = Vector3Scale(Vector3Normalize(toTarget) , walkSpeed *  dt);
    moveWithCollision(step , map);
}

const std::string & NPC::getName() const {
    return name;
}

std::string NPC::getNextLine() {
    if (lines.empty()) return "...";
    std::string line = lines[lineIndex];
    lineIndex = (lineIndex + 1) % lines.size();
    return line;
}

void NPC::setTalking(bool isTalking) {
    talking = isTalking;
}

// Set the NPC's offer and dialogue
void NPC::setOffer(OfferType type, std::string pitch) {
    offer = type;
    offerPitch = pitch;
}

// Check if the NPC has an offer
bool NPC::hasOffer() const {
    return (offer != OfferType::None);
}

// Return the NPC's offer type
OfferType NPC::getOffer() const {
    return offer;
}

// Return the offer dialogue
const std::string& NPC::getOfferPitch() const {
    return offerPitch;
}