cmake_minimum_required(VERSION 3.11)
project(space_invaders)

# Require modern C++
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#### Setup Directories ####

set(OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin/")
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${OUTPUT_DIRECTORY})

#### Add External Dependencies ####

add_subdirectory("lib/SFML")
set(SFML_INCS "lib/SFML/include")
link_directories("${CMAKE_BINARY_DIR}/lib/SFML/lib")

#### Space Invaders ####

add_executable(space_invaders
    main.cpp
    game_parameters.hpp
    game_system.hpp
    game_system.cpp
    ship.hpp
    ship.cpp
    bullet.hpp
    bullet.cpp
)

target_include_directories(space_invaders PRIVATE ${SFML_INCS})
target_link_libraries(space_invaders sfml-graphics)

#### Copy Runtime Resources ####

add_custom_target(copy_resources ALL
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${PROJECT_SOURCE_DIR}/res"
    "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/res"
)

add_dependencies(space_invaders copy_resources)

#### Working Directory ####

set_target_properties(space_invaders PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
)