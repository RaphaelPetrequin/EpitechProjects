add_library(Cone SHARED Cone.cpp)

target_include_directories(Cone PRIVATE ${HITTABLE_INCLUDES})

set_target_properties(Cone PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Cone"
    LIBRARY_OUTPUT_DIRECTORY ${HITTABLE_PLUGIN_OUTPUT_DIR}
)
