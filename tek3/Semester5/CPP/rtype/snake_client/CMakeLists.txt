add_executable(snake_client
    src/main.cpp
)

target_include_directories(snake_client
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/engine/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/renderer/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/game/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/SnakeGame/include>
)

target_link_libraries(snake_client
    PRIVATE
        r-type_engine
        r-type_renderer
        r-type_game_support
        snake::game
)
