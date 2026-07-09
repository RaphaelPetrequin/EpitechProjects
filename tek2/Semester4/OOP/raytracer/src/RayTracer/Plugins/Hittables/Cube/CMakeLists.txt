add_library(Cube SHARED Cube.cpp)

target_include_directories(Cube PRIVATE ${HITTABLE_INCLUDES})

set_target_properties(Cube PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Cube"
    LIBRARY_OUTPUT_DIRECTORY ${HITTABLE_PLUGIN_OUTPUT_DIR}
)
