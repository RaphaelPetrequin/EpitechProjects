set(_game_sources
    main.cpp
)

file(GLOB_RECURSE _game_src_files "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
list(APPEND _game_sources ${_game_src_files})

file(GLOB_RECURSE _game_headers
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/**/*.hpp"
)

find_package(CURL REQUIRED)

# ==========================================================
# Client-side shared library
# ==========================================================
add_library(r-type_game SHARED ${_game_sources} ${_game_headers})
target_include_directories(r-type_game
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/game/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/engine/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/renderer/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/network/asioWrapper/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/network/flatbuffers/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/network/azure/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/network/protocol/include>
        ${CURL_INCLUDE_DIRS}
)
target_link_libraries(r-type_game
    PUBLIC
        r-type_engine
        r-type_renderer
        r-type_game_support
        r-type_audio
        ${CURL_LIBRARIES}
)
set_target_properties(r-type_game PROPERTIES POSITION_INDEPENDENT_CODE ON)

# ==========================================================
# Server-side shared library
# ==========================================================
add_library(r-type_game_server SHARED ${_game_sources} ${_game_headers})

target_include_directories(r-type_game_server
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/game/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/engine/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/renderer/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/network/asioWrapper/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/network/flatbuffers/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/network/azure/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/network/protocol/include>
        ${CURL_INCLUDE_DIRS}
)

target_compile_definitions(r-type_game_server PRIVATE SERVER_MODE)

target_link_libraries(r-type_game_server
    PUBLIC
        r-type_engine_server
        r-type_renderer
        r-type_game_support
        r-type_audio_server
        ${CURL_LIBRARIES}
)

set_target_properties(r-type_game_server PROPERTIES POSITION_INDEPENDENT_CODE ON)

# ==========================================================
# Aliases
# ==========================================================
add_library(r-type::game ALIAS r-type_game)
add_library(r-type::game_server ALIAS r-type_game_server)
