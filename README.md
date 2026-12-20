# Final Project CSC103

Edgar Novalis Ganahl
Jonatan Alfaro Cortez

Rewriting this file

Main idea:

Fake GTA VI. 

Structure:

Block
- 3d Rectangles that are either solid or not that let us make the buildings and stuff
CameraController
- Controls the camera which to be honest took me mad long to figure out
Character
- Deals with the figure / model of the NPC's and you when ur not in a Vehicle
DialogueManager
- manages the dialogue of the game and talking to NPC's as well asthe text that shows up 2d
Globals
- stores globals
Map
- stores pretty much everything involved in the block, vehicles, etc to make the world coheretn and here is where i have to very annoyingly run the whole thing to start over
NPC
- deals with random npcs
Path
- node / linked list structure that lets the npcs and npc vehicles move around the map
User
- manages your health and stuff and ur state
Vehicle
- cars

Windows:

cmake -B cmake-build -G "MinGW Makefiles" (once)

cmake --build cmake-build

cmake-build/main.exe

Mac / Linux:
cmake -B cmake-build (once)

cmake --build cmake-build

./cmake-build/main

```

Controls:

- mouse to look around
- WASD to move (A/D strafe now instead of turning)
- SHIFT to sprint
- SPACE to jump (hold it to keep jumping)
- CTRL or C to crouch (tap it while sprinting to slide , tap again to stop)
- E to talk to npcs
- F to get in/out of cars
- TAB frees the mouse , click to lock it again
- driving: W/S gas and reverse , A/D steer , SPACE brake (reversing with A goes back and to the right like in games)
- E also delivers stuff and goes through doors
- Y / N to accept or decline what npcs offer u
- 1-5 picks an item , left click uses it (shoot the pistol , drink the energy drink)
- J quits ur current job
- H shows all the controls in game

Whats in the city:

- the park is in the middle (pond , trees , crates to jump on)
- Tony next to the pizza place (east of the park) gives pizza delivery jobs
- Mrs. Chen in the park and Dev outside the range give package jobs
- shooting range is west of the park , Sgt. Reyes inside has a challenge
- corner store is north of the park , Sam sells energy drinks
- traffic drives around the outer ring and the middle loop and stops for u
