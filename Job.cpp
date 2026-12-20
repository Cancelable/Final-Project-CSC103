#include "Job.h"
#include "JobManager.h"
#include "User.h"
#include "raymath.h"

// Delivery job
DeliveryJob::DeliveryJob(ItemType item, std::string itemName, std::vector<Stop> stops, int payPerStop, bool tips)
    : item(item), itemName(itemName), stops(stops), payPerStop(payPerStop), tips(tips) {}

void DeliveryJob::update(float dt, User& user, JobManager& jobs) {
    (void)user;
    (void)jobs;
    timeOnStop += dt;
}

std::string DeliveryJob::getObjective() const {
    if (isFinished()) return "";
    return "Deliver the " + itemName + " to " + stops[current].label + "  (" +
           std::to_string(current + 1) + " of " + std::to_string(stops.size()) + ")";
}

bool DeliveryJob::isFinished() const { return current >= stops.size(); }

bool DeliveryJob::getWaypoint(Vector3* out) const {
    if (isFinished()) return false;
    *out = stops[current].point;
    return true;
}

std::string DeliveryJob::getInteractPrompt(const User& user) const {
    if (isFinished() || user.getState() != PlayerState::OnFoot) return "";
    if (Vector3Distance(user.getPosition(), stops[current].point) > 2.5f) return ""; // Too far from the door
    return "Press E to deliver the " + itemName + " to " + stops[current].label;
}

void DeliveryJob::interact(User& user, JobManager& jobs) {
    user.getInventory().remove(item, 1);

    // up to 10 dollars - 1/6 seconds
    int tip = 0;
    if (tips) tip = (int)Clamp(10.0f - timeOnStop / 6.0f, 0.0f, 10.0f);
    int pay = payPerStop + tip;
    user.addMoney(pay);
    totalEarned += pay;

    // Move on to the next stop
    current++;
    timeOnStop = 0;
    if (isFinished()) {
        jobs.showMessage("Job complete! You earned $" + std::to_string(totalEarned));
    } else {
        std::string text = "Delivered! +$" + std::to_string(pay);
        if (tips) text += " (tip $" + std::to_string(tip) + ")";
        jobs.showMessage(text);
    }
}

void DeliveryJob::onQuit(User& user) {
    // Take back undelivered items
    user.getInventory().remove(item, user.getInventory().count(item));
}

// Shooting range challenge
RangeChallengeJob::RangeChallengeJob(int targetsNeeded, float timeLimit, int reward)
    : targetsNeeded(targetsNeeded), timeLeft(timeLimit), reward(reward) {}

void RangeChallengeJob::update(float dt, User& user, JobManager& jobs) {
    (void)user;
    if (finished) return;
    timeLeft -= dt;
    if (timeLeft <= 0.0f) {
        finished = true;
        jobs.showMessage("Time's up! " + std::to_string(hits) + "/" + std::to_string(targetsNeeded) +
                         ". Talk to Sgt. Reyes to try again.");
    }
}

std::string RangeChallengeJob::getObjective() const {
    return "Shooting challenge: " + std::to_string(hits) + "/" + std::to_string(targetsNeeded) +
           " targets, " + std::to_string((int)ceilf(timeLeft)) + "s left";
}

bool RangeChallengeJob::isFinished() const { return finished; }

void RangeChallengeJob::onTargetHit(User& user, JobManager& jobs) {
    if (finished) return;
    hits++;
    if (hits >= targetsNeeded) { // Challenge complete
        finished = true;
        user.addMoney(reward);
        jobs.showMessage("Challenge complete! +$" + std::to_string(reward));
    }
}
