add_executable(r-type_server
    src/Main.cpp
    src/server.cpp
)

target_include_directories(r-type_server
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/game/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/renderer/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/engine/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/network/azure/include>
)

target_link_libraries(r-type_server
    PRIVATE
        r-type_game_server
        r-type_renderer
        r-type_network
        r-type_engine_server
        r-type_audio
        raylib
)

set_target_properties(r-type_server PROPERTIES
    BUILD_RPATH "${CMAKE_SOURCE_DIR}"
)

find_package(CURL REQUIRED)
target_link_libraries(r-type_server PRIVATE CURL::libcurl)

if(UNIX AND NOT APPLE)
    target_link_libraries(r-type_server PRIVATE pthread dl m)
endif()

if(TARGET glfw)
    target_link_libraries(r-type_server PRIVATE glfw)
elseif(TARGET glfw3::glfw)
    target_link_libraries(r-type_server PRIVATE glfw3::glfw)
elseif(TARGET glfw3)
    target_link_libraries(r-type_server PRIVATE glfw3)
endif()

add_dependencies(r-type_server r-type_generate_flatbuffers)
