add_executable(r-type_client
    src/Main.cpp
    src/client.cpp
    src/clientHandler.cpp
)

target_include_directories(r-type_client
    PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/game/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/renderer/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/engine/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/network/azure/include>
)

target_link_libraries(r-type_client
    PRIVATE
        r-type_game
        r-type_renderer
        r-type_network
)

set_target_properties(r-type_client PROPERTIES
    BUILD_RPATH "${CMAKE_SOURCE_DIR}"
)

find_package(CURL REQUIRED)
target_link_libraries(r-type_client PRIVATE CURL::libcurl)

if(UNIX AND NOT APPLE)
    target_link_libraries(r-type_client PRIVATE pthread dl m)
endif()

add_dependencies(r-type_client r-type_generate_flatbuffers)
