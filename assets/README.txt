the game loads every .glb / .gltf in these folders when it starts , no code changes needed

people/      characters , the first one (alphabetically) is the player and npcs take turns with the rest
animations/  optional , one file of animations for people models that dont have their own
             (like quaternius's universal animation library with his universal base characters)
cars/        cars , each car takes the next model. files with wheel , debris or cone in the name get skipped

models get scaled to the game's sizes automatically (people 1.8 tall , cars 4.2 long)
animations get found by name: idle , walk , run/jog/sprint , jump (it prints the names in the console when it starts)
if a model faces the wrong way change PERSON_YAW_OFFSET or CAR_YAW_OFFSET in Models.h (try 180)
if a model needs a texture file (like cars/Textures/colormap.png) keep it in the same spot next to the model


credits (all CC0 so free to use , no credit needed but here it is anyway)

people/robot.glb
    "Animated Robot" by Quaternius (https://quaternius.com) , CC0 1.0
    from raylib's examples (examples/models/resources/models/gltf)

cars/vehicle-truck-*.glb and cars/Textures/colormap.png
    by Kenney (https://kenney.nl) , CC0 1.0
    from Kenney's Starter Kit Racing (https://github.com/KenneyNL/Starter-Kit-Racing) , its readme says the 3d models are CC0


more free models

people: quaternius universal base characters + universal animation library (gltf , CC0)
cars:   kenney car kit (https://kenney.nl/assets/car-kit) (gltf , CC0)
