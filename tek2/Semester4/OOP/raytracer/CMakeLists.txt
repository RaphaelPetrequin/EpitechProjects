cmake_minimum_required(VERSION 3.10)

project(raytracer)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

set(CMAKE_CXX_FLAGS_RELEASE "-O3 -march=native -DNDEBUG")
set(CMAKE_BUILD_TYPE Release)

# Define plugin output directories
set(HITTABLE_PLUGIN_OUTPUT_DIR ${PROJECT_SOURCE_DIR}/plugins/Hittables)
set(MATERIAL_PLUGIN_OUTPUT_DIR ${PROJECT_SOURCE_DIR}/plugins/Materials)

# Find SFML
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

# Find SDL2
find_package(SDL2 REQUIRED)
include_directories(${SDL2_INCLUDE_DIRS})

# Source files
set(SOURCES
    src/Main.cpp

    src/Display/DisplayFactory.cpp
    src/Display/Sfml/Sfml.cpp
    src/Display/Sdl2/Sdl2.cpp

    src/Math/Vector3D.cpp
    src/Math/Matrix.cpp

    src/Parser/ArgumentParser.cpp
    src/Parser/FileParser.cpp
    src/Parser/TomlParser.cpp

    src/Utils/StringUtils.cpp

    src/RayTracer/RayTracer.cpp
    src/RayTracer/Formatter/Formatter.cpp

    src/RayTracer/Ray/Ray.cpp

    src/RayTracer/Camera/Camera.cpp
    src/RayTracer/Camera/Rectangle/Rectangle.cpp

    src/RayTracer/Hittables/HittableFactory.cpp
    src/RayTracer/Hittables/HitRecord/HitRecord.cpp
    src/RayTracer/Hittables/AABB/AABB.cpp
    src/RayTracer/Hittables/BVH/BVH.cpp
    src/RayTracer/Hittables/HittableList/HittableList.cpp
)

set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -rdynamic")

add_executable(raytracer ${SOURCES})
add_subdirectory(src/RayTracer/Plugins)

# Include directories
target_include_directories(raytracer PRIVATE
    ${PROJECT_SOURCE_DIR}/src/Display
    ${PROJECT_SOURCE_DIR}/src/Display/Sfml
    ${PROJECT_SOURCE_DIR}/src/Display/Sdl2

    ${PROJECT_SOURCE_DIR}/src/Math

    ${PROJECT_SOURCE_DIR}/src/Exceptions

    ${PROJECT_SOURCE_DIR}/src/Parser

    ${PROJECT_SOURCE_DIR}/src/Utils

    ${PROJECT_SOURCE_DIR}/src/Usage

    ${PROJECT_SOURCE_DIR}/src/RayTracer

    ${PROJECT_SOURCE_DIR}/src/RayTracer/Ray
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Formatter

    ${PROJECT_SOURCE_DIR}/src/RayTracer/Camera
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Camera/Rectangle

    ${PROJECT_SOURCE_DIR}/src/RayTracer/Hittables
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Materials

    ${PROJECT_SOURCE_DIR}/src/RayTracer/Hittables/AABB
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Hittables/BVH

    ${PROJECT_SOURCE_DIR}/src/RayTracer/Hittables/HitRecord
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Hittables/HittableList

    ${SDL2_INCLUDE_DIRS}
)

# Link libraries
target_link_libraries(raytracer
    sfml-graphics
    sfml-window
    sfml-system
    ${SDL2_LIBRARIES}
)
