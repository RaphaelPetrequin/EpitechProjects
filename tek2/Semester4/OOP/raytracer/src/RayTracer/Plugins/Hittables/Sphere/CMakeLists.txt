add_library(Sphere SHARED Sphere.cpp)

target_include_directories(Sphere PRIVATE ${HITTABLE_INCLUDES})

set_target_properties(Sphere PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Sphere"
    LIBRARY_OUTPUT_DIRECTORY ${HITTABLE_PLUGIN_OUTPUT_DIR}
)
