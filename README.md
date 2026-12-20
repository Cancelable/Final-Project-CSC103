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

there might be problems running this on mac so im going to look into that for the next push

Forgot to put this before and I also forgot to push my CmakeLists.Txt but to run it you need:

Windows:
cmake -B cmake-build -G "MinGW Makefiles" (once)
cmake --build cmake-build
cmake-build/main.exe

Mac / Linux:
cmake -B cmake-build "MinGW Makefiles" (once)
cmake --build cmake-build
cmake-build/main.exe
