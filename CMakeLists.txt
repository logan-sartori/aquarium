cmake_minimum_required(VERSION 3.10)
project(aquarium_ecs_v3 C)

set(CMAKE_C_STANDARD 11)

find_package(raylib REQUIRED)
include_directories(include)

file(GLOB_RECURSE SOURCES "src/*.c")

add_executable(aquarium ${SOURCES})

target_link_libraries(aquarium raylib m pthread dl)

add_custom_command(TARGET aquarium POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:aquarium>/assets
)
