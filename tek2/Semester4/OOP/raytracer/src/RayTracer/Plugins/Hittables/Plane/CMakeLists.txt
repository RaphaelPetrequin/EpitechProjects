add_library(Plane SHARED Plane.cpp)

target_include_directories(Plane PRIVATE ${HITTABLE_INCLUDES})

set_target_properties(Plane PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Plane"
    LIBRARY_OUTPUT_DIRECTORY ${HITTABLE_PLUGIN_OUTPUT_DIR}
)
