# Final Project CSC103

Edgar Novalis Ganahl
Jonatan Alfaro Cortez

HOW TO RUN:

Windows:

cmake -B cmake-build -G "MinGW Makefiles" (once)

cmake --build cmake-build

cmake-build/main.exe

Mac / Linux:
cmake -B cmake-build (once)

cmake --build cmake-build

./cmake-build/main

Fake GTA VI. 

Structure:

Globals - stores globals, and specifically shared enums, const values, and helpers
BLock - Stores a class that represents a box in the world (3d rectangle). The entire map is built with these objects
Door - Struct that stores door positions, type, and vectors for TPing, etc...
Path - Contains linked list node structure similar to what we saw in class that allows for NPC and car movement
Character - Base class for NPC's and your character, stores position, response to collision, drawing, etc...
User - Deals with the player states, has update functions for everything involving the player, as well as helper functions, etc...
NPC - Stores NPC data and functions including position, joboffers, Path's, and update functions, etc...
Vehicle - Stores the values and functions of the cars/vehicles, including their position, color, path/target, etc...
Inventory - The cpp/h files contain an enum class, a struct and a main class, and store items, as well as involves logic for selecting/adding/removing an item and prevents stacking
Collision - Manages the oriented (can face any direction) and bounding (aligned with the world) boxes, specifically of cars, in order to fix collision. I just recently added this. 
Job - There are several classes in here: Job, DeliveryJob, RangeChallengeJob, and the last 2 extend from the first. They represent the tasks, and store values as well as helper and update/other public methods. 
JobManager - Stores objects and methods involving jobs and their interaction w the user (visibility, etc)
Map - Contains several structs, as well as a Map class to store NPC's, Vehicle's, Path's, Blocks, etc, as well as load the world, etc...
DialogueManager - Stores values and methods for showing dialogue / 2d speech
CameraController - Stores values and the methods for dealing with the camera for the user using raylib's god blessed Camera. I coded some games in Processing and Java that were 3d and made a graphics engine in java and I rlly hate working with cameras in 3d space, it's off topic but raylib makes it a lot easier. 
Hud - Draws all Hud/inventory/waypoint stuff and contains a class for it. 
Models - Contains 2 structs and a class. We load all the models in here once, and then just reference them with pointers later for drawing in Character + the cars
Main - Deals with loading everythng, updating the map, job manager, camera controller, and manages input that isn't handled inside of class methods. 

Controls:

- mouse to look around
- WASD to move (A/D strafe now instead of turning)
- SHIFT to sprint
- SPACE to jump (hold it to keep jumping)
- CTRL or C to crouch (tap it while sprinting to slide, tap again to stop) - (i got it close to how it is in fortnite but fortnite feels smoother)
- E to talk to npcs
- F to get in/out of cars
- TAB to toggle mouse
- driving: WASD (space is brake)
- E also delivers stuff and goes through doors
- Y / N to accept or decline what npcs offer u
- 1-5 picks an item, left click uses it (shoot the pistol, drink the energy drink)
- J quits ur current job
- H shows all the controls in game

Whats in the city:
- Discover for yourself

CREDITS

People/robot.glb
- "Animated Robot" by Quaternius (https://quaternius.com)
- From raylib's official examples (examples/models/resources/models/gltf)

Cars/vehicle-truck-*.glb and cars/textures/colormap.png
- by Kenney (https://kenney.nl)
- From Kenney's Starter Kit Racing (https://github.com/KenneyNL/Starter-Kit-Racing)

The rest of the textures are just built into the code using raylib's draw functions

What Edgar contributed:
- Initial logic and class structure including
Globals
Block
Path
Character
User
NPC
Vehicle
Map
DialogueManager
CameraController
main
ModelLibrary (but it was Jon's idea)
OrientedBox (just got it to work)

What Jonatan contributed:
Door
Inventory
DeliveryJob
RangeChallengeJob
JobManager
Hud
ModelLibrary / dealing with models
as well as changed Block, Path, added y movement/logic and improved sliding, User, NPC, Vehicle, Map, etc... logic as well as most of the gameplay ideas

What was shared:
- We generally worked on all of it in call doing it together in liveshare in VSCode, so all of the features have some code from each of us/changes developed later. 
