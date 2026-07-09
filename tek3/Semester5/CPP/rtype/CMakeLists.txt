# SPDX-License-Identifier: MIT
cmake_minimum_required(VERSION 3.20)
project(R-Type LANGUAGES CXX)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type (Debug or Release)" FORCE)
endif()
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_definitions(DEBUG)
elseif(CMAKE_BUILD_TYPE STREQUAL "Release")
    add_compile_definitions(NDEBUG)
endif()

if(WIN32)
    set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
    add_compile_definitions(
        _WIN32_WINNT=0x0601
        WIN32_LEAN_AND_MEAN
        NOGDI
        NOUSER
        NOMB
        NOMINMAX
    )
endif()

set(BUILD_SHARED_LIBS ON)

# Build toggles ---------------------------------------------------------------
option(RTYPE_BUILD_ENGINE "Build engine libraries" ON)
option(RTYPE_BUILD_RENDERER "Build renderer library" ON)
option(RTYPE_BUILD_NETWORK "Build networking support library" ON)
option(RTYPE_BUILD_GAME "Build game shared libraries" ON)
option(RTYPE_BUILD_CLIENT "Build client executable" ON)
option(RTYPE_BUILD_SERVER "Build server executable" ON)
option(RTYPE_BUILD_SNAKE "Build standalone Snake example" ON)

macro(rtype_require feature)
    foreach(dep ${ARGN})
        if(RTYPE_BUILD_${feature})
            if(NOT RTYPE_BUILD_${dep})
                message(STATUS "Enabling ${dep} because ${feature} requires it")
                set(RTYPE_BUILD_${dep} ON CACHE BOOL "" FORCE)
            endif()
        endif()
    endforeach()
endmacro()

rtype_require(GAME ENGINE RENDERER NETWORK)
rtype_require(CLIENT ENGINE RENDERER GAME NETWORK)
rtype_require(SERVER ENGINE RENDERER GAME NETWORK)
rtype_require(SNAKE ENGINE RENDERER)

# Dependencies ----------------------------------------------------------------
if(RTYPE_BUILD_RENDERER OR RTYPE_BUILD_ENGINE OR RTYPE_BUILD_GAME OR RTYPE_BUILD_CLIENT OR RTYPE_BUILD_SERVER)
    find_package(raylib REQUIRED)
    if(UNIX)
        find_package(glfw3 CONFIG REQUIRED)
    endif()
endif()

if(RTYPE_BUILD_NETWORK OR RTYPE_BUILD_CLIENT OR RTYPE_BUILD_SERVER OR RTYPE_BUILD_GAME)
    find_package(flatbuffers CONFIG REQUIRED)
endif()

# Shared libraries ------------------------------------------------------------
if(RTYPE_BUILD_RENDERER OR RTYPE_BUILD_GAME OR RTYPE_BUILD_CLIENT OR RTYPE_BUILD_SERVER)
    add_library(r-type_game_support STATIC
        game/src/config/ConfigLoader.cpp
        game/src/keybindings/KeyBindingsManager.cpp
    )
    target_include_directories(r-type_game_support
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/game/include>
            $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/renderer/include>
    )
    set_target_properties(r-type_game_support PROPERTIES POSITION_INDEPENDENT_CODE ON)

    add_library(r-type_audio SHARED game/src/audio/Audio.cpp)
    target_include_directories(r-type_audio
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/game/include>
    )
    target_link_libraries(r-type_audio
        PUBLIC
            r-type_game_support
            raylib
    )
    if(TARGET glfw)
        target_link_libraries(r-type_audio PUBLIC glfw)
    elseif(TARGET glfw3::glfw)
        target_link_libraries(r-type_audio PUBLIC glfw3::glfw)
    endif()
    if(APPLE)
        target_link_libraries(r-type_audio PUBLIC
            "-framework Cocoa"
            "-framework IOKit"
            "-framework CoreVideo"
            "-framework QuartzCore"
            "-framework Metal"
            "-framework MetalKit"
            "-framework CoreGraphics"
        )
    endif()
    set_target_properties(r-type_audio PROPERTIES POSITION_INDEPENDENT_CODE ON)

    add_library(r-type_audio_server SHARED game/src/audio/Audio.cpp)
    target_include_directories(r-type_audio_server
        PUBLIC
            $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/game/include>
    )
    target_compile_definitions(r-type_audio_server PRIVATE SERVER_MODE)
    target_link_libraries(r-type_audio_server
        PUBLIC
            r-type_game_support
    )
    set_target_properties(r-type_audio_server PROPERTIES POSITION_INDEPENDENT_CODE ON)
endif()

# Subdirectories --------------------------------------------------------------
if(RTYPE_BUILD_ENGINE)
    add_subdirectory(engine)
endif()

if(RTYPE_BUILD_NETWORK)
    add_subdirectory(network)
endif()

if(RTYPE_BUILD_RENDERER)
    add_subdirectory(renderer)
endif()

if(RTYPE_BUILD_GAME)
    add_subdirectory(R-TypeGame)
endif()

if(RTYPE_BUILD_SNAKE)
    add_subdirectory(SnakeGame)
    add_subdirectory(snake_client)
endif()

if(RTYPE_BUILD_CLIENT)
    add_subdirectory(client)
endif()

if(RTYPE_BUILD_SERVER)
    add_subdirectory(server)
endif()
