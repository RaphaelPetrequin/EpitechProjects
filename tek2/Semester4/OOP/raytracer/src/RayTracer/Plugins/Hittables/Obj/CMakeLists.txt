find_package(SFML 2.5 COMPONENTS system window graphics REQUIRED)

add_library(Obj SHARED Obj.cpp ObjTexture.cpp)

target_include_directories(Obj PRIVATE ${HITTABLE_INCLUDES} ${SFML_INCLUDE_DIRS})

target_link_libraries(Obj PRIVATE sfml-system sfml-window sfml-graphics)

set_target_properties(Obj PROPERTIES
    PREFIX ""
    OUTPUT_NAME "Obj"
    LIBRARY_OUTPUT_DIRECTORY ${HITTABLE_PLUGIN_OUTPUT_DIR}
)
