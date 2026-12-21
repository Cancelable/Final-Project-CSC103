#ifndef JOBMANAGER_H
#define JOBMANAGER_H

#include <memory>
#include <string>
#include "raylib.h"
#include "Globals.h"
#include "Job.h"

class User;
class Map;

class JobManager {
public:
    std::string acceptOffer(OfferType offer, User& user, const Map& map);

    void update(float dt, User& user);
    void quitJob(User& user);
    bool hasJob() const;

    std::string getObjective() const;
    bool getWaypoint(Vector3* out) const;
    std::string getInteractPrompt(const User& user) const;
    void interact(User& user);
    void onTargetHit(User& user);

    void drawWorld(Vector3 playerPosition) const; // waypoint beam

    void showMessage(const std::string& text, float seconds = 3.0f);
    const std::string& getMessage() const; // empty when no message is showing

private:
    std::string startDelivery(OfferType offer, User& user, const Map& map);

    std::unique_ptr<Job> job; // Can hold any kind of Job
    std::string message;
    float messageTime = 0.0f;
};

#endif // JOBMANAGER_H
