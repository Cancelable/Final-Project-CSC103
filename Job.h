#ifndef JOB_H
#define JOB_H

#include <string>
#include <vector>
#include "raylib.h"
#include "Inventory.h"

class User;
class Map;
class JobManager;


class Job {
public:
    virtual ~Job() = default;

    virtual void update(float dt, User& user, JobManager& jobs) { (void)dt; (void)user; (void)jobs; }
    virtual std::string getObjective() const = 0; // Required in every job
    virtual bool isFinished() const = 0;


    virtual bool getWaypoint(Vector3* out) const { (void)out; return false; }
    // Optional E action at the right spot
    virtual std::string getInteractPrompt(const User& user) const { (void)user; return ""; }
    virtual void interact(User& user, JobManager& jobs) { (void)user; (void)jobs; }
    virtual void onTargetHit(User& user, JobManager& jobs) { (void)user; (void)jobs; }
    virtual void onQuit(User& user) { (void)user; } // Clean up job items
};

// Deliver items to one or more doors
class DeliveryJob : public Job {
public:
    struct Stop {
        Vector3 point;
        std::string label;
    };
     DeliveryJob(ItemType item, std::string itemName, std::vector<Stop> stops, int payPerStop, bool tips);
    void update(float dt, User& user, JobManager& jobs) override;
    std::string getObjective() const override;
    bool isFinished() const override;
    bool getWaypoint(Vector3* out) const override;
    std::string getInteractPrompt(const User& user) const override;
    void interact(User& user, JobManager& jobs) override;
    void onQuit(User& user) override;

private:
    ItemType item;
    std::string itemName;
    std::vector<Stop> stops;
    size_t current = 0;
    int payPerStop;
    bool tips; // Faster delivery, bigger tip
    float timeOnStop = 0; // Time since the last delivery
    int totalEarned = 0;
};

// Hit targets before time runs out
class RangeChallengeJob : public Job {
public:
    RangeChallengeJob(int targetsNeeded, float timeLimit, int reward);

    void update(float dt, User& user, JobManager& jobs) override;
    std::string getObjective() const override;
    bool isFinished() const override;
    void onTargetHit(User&user,JobManager&jobs) override;

private:
    int hits = 0;
    int targetsNeeded;
    float timeLeft;
    int reward;
    bool finished = false;
};

#endif // JOB_H
