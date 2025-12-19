cmake_minimum_required(VERSION 3.10)
project(aquarium_ecs_v3 C)

set(CMAKE_C_STANDARD 11)

find_package(raylib REQUIRED)
include_directories(include)

add_executable(aquarium
    src/main.c
    src/core/assets.c
    src/ecs/world.c
    src/ecs/ecs.c
    src/ecs/command_buffer.c
    src/ecs/serialize.c
    src/systems/scheduler.c
    src/systems/game_systems.c
)

target_link_libraries(aquarium raylib m pthread dl)
