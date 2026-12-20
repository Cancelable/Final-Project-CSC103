#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>
#include "raylib.h"

// A person model and its animations
struct CharacterModel {
    Model model;
    ModelAnimation* anims = nullptr;
    int animCount = 0;
    bool ownsAnims = true;

    int idle = -1, walk = -1, run = -1, jump = -1;

    float scale = 1.0f;
    float feetOffset = 0.0f;
};

// A car model
struct CarModel {
    Model model;
    float scale = 1.0f;
};

// Loads each model once; characters and cars point at them
class ModelLibrary {
public:
    ModelLibrary() = default;
    ~ModelLibrary();

    // No copies: they would unload the models twice
    ModelLibrary(const ModelLibrary&) = delete;
    ModelLibrary& operator=(const ModelLibrary&) = delete;

    void loadAll(); // Call after InitWindow

    const CharacterModel* getPerson(int index) const;
    const CarModel* getCar(int index) const;

    // Change if models face the wrong way (try 180)
    static constexpr float PERSON_YAW_OFFSET = 0.0f;
    static constexpr float CAR_YAW_OFFSET = 0.0f;

private:
    void loadPeople();
    void loadCars();
    static std::vector<std::string> listModelFiles(const char* folder);

    // Filled once, so pointers stay valid
    std::vector<CharacterModel> people;
    std::vector<CarModel> cars;
};

#endif // MODELS_H
