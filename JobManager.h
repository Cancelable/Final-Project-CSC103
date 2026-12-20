#ifndef JOBMANAGER_H
#define JOBMANAGER_H

#include <memory>
#include <string>
#include "raylib.h"
#include "Globals.h"
#include "Job.h"

class User;
class Map;

// Holds the current job and on-screen messages
class JobManager {
public:
    // Called when the player presses Y. Returns the NPC reply
    std::string acceptOffer(OfferType offer, User& user, const Map& map);

    void update(float dt, User& user);
    void quitJob(User& user);
    bool hasJob() const;

    std::string getObjective() const;
    bool getWaypoint(Vector3* out) const;
    std::string getInteractPrompt(const User& user) const;
    void interact(User& user);
    void onTargetHit(User& user);

    void drawWorld(Vector3 playerPosition) const;

    void showMessage(const std::string& text, float seconds = 3.0f);
    const std::string& getMessage() const;

private:
    std::string startDelivery(OfferType offer, User& user, const Map& map);

    std::unique_ptr<Job> job; // Can hold any kind of Job
    std::string message;
    float messageTime = 0.0f;
};

#endif // JOBMANAGER_H
