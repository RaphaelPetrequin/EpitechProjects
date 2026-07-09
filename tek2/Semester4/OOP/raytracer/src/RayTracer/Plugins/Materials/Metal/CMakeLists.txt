add_library(Metal SHARED Metal.cpp)

target_include_directories(Metal PRIVATE ${MATERIAL_INCLUDES})

set_target_properties(Metal PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Metal"
    LIBRARY_OUTPUT_DIRECTORY ${MATERIAL_PLUGIN_OUTPUT_DIR}
)
