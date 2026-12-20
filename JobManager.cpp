#include "JobManager.h"
#include "Map.h"
#include "User.h"
#include "raymath.h"

std::string JobManager::acceptOffer(OfferType offer, User& user, const Map& map) {
    // Buying works even with a job active
    if (offer == OfferType::BuyEnergyDrink) {
        const int price = 5;
        if (user.getMoney() < price) return "That's $5. Come back when you've got cash. Tony's always hiring.";
        if (!user.getInventory().add(ItemType::EnergyDrink, 1)) return "Your hands are full! (inventory full)";
        user.spendMoney(price);
        return "Here you go. Pick it with its number key, then click to drink it.";
    }

    // Only one job at a time
    if (job) return "Finish the job you already have first. (Press J to quit it.)";

    if (offer == OfferType::PizzaJob || offer == OfferType::PackageJob) {
        return startDelivery(offer, user, map);
    }

    if (offer == OfferType::RangeChallenge) {
        Inventory& inv = user.getInventory();
        // Lend a pistol if needed
        if (inv.count(ItemType::Pistol) == 0 && !inv.add(ItemType::Pistol, 1)) {
            return "Make some room in your inventory first.";
        }
        inv.select(inv.findSlot(ItemType::Pistol));
        job = std::make_unique<RangeChallengeJob>(10, 30.0f, 50);
        showMessage("GO! Hit 10 targets!");
        return "Hit 10 targets in 30 seconds and the $50 is yours. Click to shoot. Go!";
    }
    return "..."; // 
}

std::string JobManager::startDelivery(OfferType offer, User& user, const Map& map) {
    bool pizza = (offer == OfferType::PizzaJob);
    int stopCount = pizza ? 3 : 1;
    ItemType item = pizza ? ItemType::PizzaBox : ItemType::Package;

    // Pick random, different addresses
    std::vector<int> doors = map.getDeliveryDoorIndices();
    std::vector<DeliveryJob::Stop> stops;
    for (int i = 0; i < stopCount && !doors.empty(); i++) {
        int pick = GetRandomValue(0, (int)doors.size() - 1);
        const Door& door = map.getDoor(doors[pick]);
        stops.push_back({ door.stepPoint(), door.label });
        doors.erase(doors.begin() + pick);
    }

    // Give the player the items
    if (!user.getInventory().add(item, stopCount)) return "Your hands are full! (inventory full)";
    user.getInventory().select(user.getInventory().findSlot(item));

    if (pizza) {
        job = std::make_unique<DeliveryJob>(item, "pizza", stops, 12, true);
        return "Great! Here are 3 pizzas. Follow the yellow marker. Faster = bigger tips!";
    }
    job = std::make_unique<DeliveryJob>(item, "package", stops, 25, false);
    return "Thank you! Please take this package to " + stops[0].label + ". I'll pay $25.";
}

void JobManager::update(float dt, User& user) {
    if (job) {
        job->update(dt, user, *this);
        if (job->isFinished()) job.reset(); // Delete finished jobs
    }
    if (messageTime > 0.0f) {
        messageTime -= dt;
        if (messageTime <= 0.0f) message.clear();
    }
}

void JobManager::quitJob(User& user) {
    if (!job) return;
    job->onQuit(user); // Let the job clean up
    job.reset();
    showMessage("Job cancelled.");
}

bool JobManager::hasJob() const { return job != nullptr; }

std::string JobManager::getObjective() const { return job ? job->getObjective() : ""; }

bool JobManager::getWaypoint(Vector3* out) const { return job && job->getWaypoint(out); }

std::string JobManager::getInteractPrompt(const User& user) const {
    return job ? job->getInteractPrompt(user) : "";
}

void JobManager::interact(User& user) {
    if (job) job->interact(user, *this);
}

void JobManager::onTargetHit(User& user) {
    if (job) job->onTargetHit(user, *this);
}

void JobManager::drawWorld(Vector3 playerPosition) const {
    Vector3 point;
    if (!getWaypoint(&point)) return;
    // Hide the beam when close
    if (Vector3Distance(point, playerPosition) < 6.0f) return;
    // Tall see through beam and ground ring
    DrawCylinder(point, 0.6f, 0.6f, 60.0f, 10, Fade(YELLOW, 0.35f));
    DrawCylinderWires(point, 1.5f, 1.5f, 0.1f, 16, GOLD);
}

void JobManager::showMessage(const std::string& text, float seconds) {
    message = text;
    messageTime = seconds;
}

const std::string& JobManager::getMessage() const {return message;}
