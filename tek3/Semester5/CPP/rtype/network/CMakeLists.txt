set(_network_sources
    asioWrapper/src/asioWrapper.cpp
)

set(_schema_dir "${CMAKE_CURRENT_SOURCE_DIR}/flatbuffers/include/flatbuffersGenerated/schemas")
set(_generated_dir "${CMAKE_CURRENT_SOURCE_DIR}/flatbuffers/include/flatbuffersGenerated")

file(GLOB _flatbuffers_schemas "${_schema_dir}/*.fbs")

if(_flatbuffers_schemas)
    find_program(FLATC_EXECUTABLE flatc REQUIRED)

    set(_generated_headers "")
    foreach(schema ${_flatbuffers_schemas})
        get_filename_component(_schema_name "${schema}" NAME_WE)
        set(_generated_header "${_generated_dir}/${_schema_name}_generated.h")
        add_custom_command(
            OUTPUT "${_generated_header}"
            COMMAND "${FLATC_EXECUTABLE}" --cpp -o "${_generated_dir}" "${schema}"
            DEPENDS "${schema}"
            COMMENT "Generating FlatBuffers header: ${_schema_name}_generated.h"
            VERBATIM
        )
        list(APPEND _generated_headers "${_generated_header}")
    endforeach()

    add_custom_target(r-type_generate_flatbuffers DEPENDS ${_generated_headers})
else()
    add_custom_target(r-type_generate_flatbuffers)
endif()

add_library(r-type_network STATIC ${_network_sources})
if(_generated_headers)
    target_sources(r-type_network PRIVATE ${_generated_headers})
    add_dependencies(r-type_network r-type_generate_flatbuffers)
endif()

target_include_directories(r-type_network
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/asioWrapper/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/flatbuffers/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/protocol/include>
)

target_link_libraries(r-type_network PUBLIC flatbuffers::flatbuffers)
set_target_properties(r-type_network PROPERTIES POSITION_INDEPENDENT_CODE ON)

add_library(r-type::network ALIAS r-type_network)
