add_library(Lambertian SHARED Lambertian.cpp)

target_include_directories(Lambertian PRIVATE ${MATERIAL_INCLUDES})

set_target_properties(Lambertian PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Lambertian"
    LIBRARY_OUTPUT_DIRECTORY ${MATERIAL_PLUGIN_OUTPUT_DIR}
)
