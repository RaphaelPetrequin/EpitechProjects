set(_engine_sources
    src/Assets.cpp
    src/engine_dummy.cpp
)

file(GLOB_RECURSE _engine_headers "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp")

add_library(r-type_engine SHARED ${_engine_sources} ${_engine_headers})
target_include_directories(r-type_engine
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/renderer/include>
)
target_link_libraries(r-type_engine PUBLIC raylib)
set_target_properties(r-type_engine PROPERTIES POSITION_INDEPENDENT_CODE ON)

add_library(r-type_engine_server SHARED ${_engine_sources} ${_engine_headers})
target_include_directories(r-type_engine_server
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/renderer/include>
)
target_link_libraries(r-type_engine_server PUBLIC raylib)
target_compile_definitions(r-type_engine_server PRIVATE SERVER_MODE)
set_target_properties(r-type_engine_server PROPERTIES POSITION_INDEPENDENT_CODE ON)

add_library(r-type::engine ALIAS r-type_engine)
add_library(r-type::engine_server ALIAS r-type_engine_server)
