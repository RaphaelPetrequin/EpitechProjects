set(_renderer_sources
    src/RaylibRenderer.cpp
)

file(GLOB_RECURSE _renderer_headers "${CMAKE_CURRENT_SOURCE_DIR}/include/*.hpp")

add_library(r-type_renderer SHARED ${_renderer_sources} ${_renderer_headers})
target_include_directories(r-type_renderer
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/game/include>
)

target_link_libraries(r-type_renderer
    PUBLIC
        raylib
        r-type_audio
)
if(TARGET glfw)
    target_link_libraries(r-type_renderer PUBLIC glfw)
elseif(TARGET glfw3::glfw)
    target_link_libraries(r-type_renderer PUBLIC glfw3::glfw)
endif()

if(APPLE)
    target_link_libraries(r-type_renderer PUBLIC
        "-framework Cocoa"
        "-framework IOKit"
        "-framework CoreVideo"
        "-framework QuartzCore"
        "-framework Metal"
        "-framework MetalKit"
        "-framework CoreGraphics"
    )
endif()

set_target_properties(r-type_renderer PROPERTIES POSITION_INDEPENDENT_CODE ON)

add_library(r-type::renderer ALIAS r-type_renderer)
