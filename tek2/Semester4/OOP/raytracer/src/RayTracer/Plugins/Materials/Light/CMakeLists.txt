add_library(Light SHARED Light.cpp)

target_include_directories(Light PRIVATE ${MATERIAL_INCLUDES})

set_target_properties(Light PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Light"
    LIBRARY_OUTPUT_DIRECTORY ${MATERIAL_PLUGIN_OUTPUT_DIR}
)
