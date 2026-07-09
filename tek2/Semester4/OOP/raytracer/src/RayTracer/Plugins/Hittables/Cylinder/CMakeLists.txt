add_library(Cylinder SHARED Cylinder.cpp)

target_include_directories(Cylinder PRIVATE ${HITTABLE_INCLUDES})

set_target_properties(Cylinder PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Cylinder"
    LIBRARY_OUTPUT_DIRECTORY ${HITTABLE_PLUGIN_OUTPUT_DIR}
)
