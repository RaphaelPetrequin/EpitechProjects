set(_snake_game_sources
    main.cpp
)

file(GLOB_RECURSE _snake_src_files "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
list(APPEND _snake_game_sources ${_snake_src_files})

file(GLOB_RECURSE _snake_headers
    "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp"
)

add_library(snake_game SHARED ${_snake_game_sources} ${_snake_headers})
target_include_directories(snake_game
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/game/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/engine/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/renderer/include>
)
target_link_libraries(snake_game
    PUBLIC
        r-type_engine
        r-type_renderer
        r-type_game_support
)
set_target_properties(snake_game PROPERTIES POSITION_INDEPENDENT_CODE ON)

add_library(snake::game ALIAS snake_game)
