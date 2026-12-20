#include "Models.h"
#include <algorithm>
#include <cctype>
#include "raymath.h"

namespace {
const float PERSON_HEIGHT = 1.8f;
const float CAR_LENGTH = 4.2f;

std::string toLower(std::string s) {
    for (char& c : s) c = (char)std::tolower((unsigned char)c);
    return s;
}

// Find an animation by keyword, since names differ by pack
int findAnimation(const ModelAnimation* anims, int count, std::vector<std::string> keywords,
                  const std::string& avoid = "") {
    for (const std::string& key : keywords) {
        for (int i = 0; i < count; i++) {
            std::string name = toLower(anims[i].name);
            if (name.find(key) != std::string::npos && (avoid.empty() || name.find(avoid) == std::string::npos)) {
                return i;
            }
        }
    }
    return -1;
}
}

std::vector<std::string> ModelLibrary::listModelFiles(const char* folder) {
    std::vector<std::string> files;
    if (!DirectoryExists(folder)) return files;
    FilePathList list = LoadDirectoryFilesEx(folder, ".glb;.gltf", false);
    for (unsigned int i = 0; i < list.count; i++) files.push_back(list.paths[i]);
    UnloadDirectoryFiles(list);
    std::sort(files.begin(), files.end()); // Same order everywhere
    return files;
}

void ModelLibrary::loadAll() {
    loadPeople();
    loadCars();
    TraceLog(LOG_INFO, "MODELS: loaded %d people and %d cars", (int)people.size(), (int)cars.size());
}

void ModelLibrary::loadPeople() {
    ModelAnimation* sharedAnims = nullptr;
    int sharedCount = 0;
    std::vector<std::string> animFiles = listModelFiles("assets/animations");
    // Optional shared animations
    if (!animFiles.empty()) sharedAnims = LoadModelAnimations(animFiles[0].c_str(), &sharedCount);

    for (const std::string& file : listModelFiles("assets/people")) {
        CharacterModel cm;
        cm.model = LoadModel(file.c_str());
        // Check the mesh count: raylib 6.0 IsModelValid() rejects animated models
        if (cm.model.meshCount == 0) continue;

        cm.anims = LoadModelAnimations(file.c_str(), &cm.animCount);
        // Use the shared animations if the model has none
        if (cm.animCount == 0 && sharedCount > 0) {
            cm.anims = sharedAnims;
            cm.animCount = sharedCount;
            cm.ownsAnims = false;
        }

        // Print animation names to the console
        for (int i = 0; i < cm.animCount; i++) {
            TraceLog(LOG_INFO, "MODELS: %s anim %d = %s", GetFileName(file.c_str()), i, cm.anims[i].name);
        }
        // Match animations by name
        cm.idle = findAnimation(cm.anims, cm.animCount, { "idle", "stand" });
        cm.walk = findAnimation(cm.anims, cm.animCount, { "walk" }, "jump");
        cm.run = findAnimation(cm.anims, cm.animCount, { "run", "jog", "sprint" });
        cm.jump = findAnimation(cm.anims, cm.animCount, { "jump" });
        if (cm.idle == -1 && cm.animCount > 0) cm.idle = 0;
        if (cm.walk == -1) cm.walk = cm.idle;
        if (cm.run == -1) cm.run = cm.walk;

        BoundingBox box = GetModelBoundingBox(cm.model);
        float height = box.max.y - box.min.y;
        // Scale to character height and put the feet on the ground
        cm.scale = (height > 0.0f) ? PERSON_HEIGHT / height : 1.0f;
        cm.feetOffset = -box.min.y * cm.scale;

        people.push_back(cm);
    }

    bool sharedUsed = false;
    for (const CharacterModel& cm : people) if (!cm.ownsAnims) sharedUsed = true;
    if (sharedAnims != nullptr && !sharedUsed) UnloadModelAnimations(sharedAnims, sharedCount);
}

void ModelLibrary::loadCars() {
    for (const std::string& file : listModelFiles("assets/cars")) {
        std::string name = toLower(GetFileName(file.c_str()));
        // Skip loose parts
        if (name.find("wheel") != std::string::npos || name.find("debris") != std::string::npos ||
            name.find("cone") != std::string::npos) {
            continue;
        }
        CarModel car;
        car.model = LoadModel(file.c_str());
        // Skip files that failed to load
        if (car.model.meshCount == 0) continue;

        BoundingBox box = GetModelBoundingBox(car.model);
        float length = fmaxf(box.max.z - box.min.z, box.max.x - box.min.x);
        // Scale to the car collision length
        car.scale = (length > 0.0f) ? CAR_LENGTH / length : 1.0f;
        cars.push_back(car);
    }
}

ModelLibrary::~ModelLibrary() {
    ModelAnimation* shared = nullptr;
    int sharedCount = 0;
    for (CharacterModel& cm : people) {
        // Shared animations are unloaded only once
        if (cm.ownsAnims) {
            if (cm.anims != nullptr) UnloadModelAnimations(cm.anims, cm.animCount);
        } else {
            shared = cm.anims;
            sharedCount = cm.animCount;
        }
        UnloadModel(cm.model);
    }
    if (shared != nullptr) UnloadModelAnimations(shared, sharedCount);
    for (CarModel& car : cars) UnloadModel(car.model);
}

const CharacterModel* ModelLibrary::getPerson(int index) const {
    if (people.empty()) return nullptr;
    return &people[index % people.size()]; // Wraps around
}

const CarModel* ModelLibrary::getCar(int index) const {
    if (cars.empty()) return nullptr;
    return &cars[index % cars.size()];
}
