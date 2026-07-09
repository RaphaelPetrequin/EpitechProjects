# Create a list of shared include directories
set(HITTABLE_INCLUDES
    ${PROJECT_SOURCE_DIR}/src/RayTracer
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Hittables
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Hittables/AABB
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Hittables/HittableList
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Hittables/HitRecord
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Hittables/BVH
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Ray
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Materials
    ${PROJECT_SOURCE_DIR}/src/Exceptions
    ${PROJECT_SOURCE_DIR}/src/Utils
    ${PROJECT_SOURCE_DIR}/src/Math
    ${PROJECT_SOURCE_DIR}/src/RayTracer/Plugins
)

# Export to child directories
set(HITTABLE_INCLUDES ${HITTABLE_INCLUDES} PARENT_SCOPE)

file(GLOB CHILDREN RELATIVE ${CMAKE_CURRENT_SOURCE_DIR} *)
foreach(child ${CHILDREN})
    if(IS_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/${child})
        add_subdirectory(${child})
    endif()
endforeach()
