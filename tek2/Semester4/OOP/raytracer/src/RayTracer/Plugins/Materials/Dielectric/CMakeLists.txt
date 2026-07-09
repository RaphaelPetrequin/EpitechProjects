add_library(Dielectric SHARED Dielectric.cpp)

target_include_directories(Dielectric PRIVATE ${MATERIAL_INCLUDES})

set_target_properties(Dielectric PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Dielectric"
    LIBRARY_OUTPUT_DIRECTORY ${MATERIAL_PLUGIN_OUTPUT_DIR}
)
