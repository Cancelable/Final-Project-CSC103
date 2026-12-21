cmake_minimum_required(VERSION 3.20)
project(hackathon C CXX)
set(CMAKE_CXX_STANDARD 17)

include(FetchContent)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
  URL https://github.com/raysan5/raylib/archive/refs/tags/6.0.tar.gz)
FetchContent_MakeAvailable(raylib)

# ==========================================================
#  List every .cpp file here.
#  Made a new class? Add its .cpp file to this list.
#  (Don't list .h files, only .cpp files.)
# ==========================================================
add_executable(main
    main.cpp
    Block.cpp
    CameraController.cpp
    Character.cpp
    Collision.cpp
    DialogueManager.cpp
    Hud.cpp
    Inventory.cpp
    Job.cpp
    JobManager.cpp
    Map.cpp
    Models.cpp
    NPC.cpp
    Path.cpp
    User.cpp
    Vehicle.cpp
)
target_link_libraries(main PRIVATE raylib)

# copy the 3d models next to the game so it can find them
add_custom_command(TARGET main POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:main>/assets)
