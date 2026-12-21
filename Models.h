#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>
#include "raylib.h"

struct CharacterModel {
    Model model;
    ModelAnimation* anims = nullptr;
    int animCount = 0;
    bool ownsAnims = true; // false if the animations are shared from assets/animations/

    int idle = -1, walk = -1, run = -1, jump = -1;

    float scale = 1.0f; // makes the model the same height as the collision box
    float feetOffset = 0.0f; // lifts/lowers it so its feet touch the ground
};

// One loaded car model.
struct CarModel {
    Model model;
    float scale = 1.0f; // makes it as long as our car collision box
};

class ModelLibrary {
public:
    ModelLibrary() = default;
    ~ModelLibrary(); // unloads everything (must happen before CloseWindow)

    // clean up
    ModelLibrary(const ModelLibrary&) = delete;
    ModelLibrary& operator=(const ModelLibrary&) = delete;

    void loadAll();

    const CharacterModel* getPerson(int index) const;
    const CarModel* getCar(int index) const;

    // Change if models face the wrong way (try 180)
    static constexpr float PERSON_YAW_OFFSET = 0.0f;
    static constexpr float CAR_YAW_OFFSET = 0.0f;

private:
    void loadPeople();
    void loadCars();
    static std::vector<std::string> listModelFiles(const char* folder);

    // only filled once
    std::vector<CharacterModel> people;
    std::vector<CarModel> cars;
};

#endif // MODELS_H
