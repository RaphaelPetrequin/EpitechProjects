add_library(Triangle SHARED Triangle.cpp)

target_include_directories(Triangle PRIVATE ${HITTABLE_INCLUDES})

set_target_properties(Triangle PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Triangle"
    LIBRARY_OUTPUT_DIRECTORY ${HITTABLE_PLUGIN_OUTPUT_DIR}
)
