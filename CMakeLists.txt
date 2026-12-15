cmake_minimum_required(VERSION 3.10)
project(cmaths C)

set(CMAKE_C_STANDARD 11)

set(PROJECT_SOURCES
        src/core/Vector3.h
        src/core/Vector3.c
        src/core/Vector2.c
        src/core/Vector2.c
        src/core/Matrix4.c
        src/core/Matrix4.h
        src/core/Matrix3.c
        src/core/Matrix3.h
        src/core/Quaternion.c
        src/core/Quaternion.h
        src/core/Transform.c
        src/core/Transform.h
        src/core/MathUtils.c
        src/core/MathUtils.h
        src/geo/Ray.c
        src/geo/Ray.h
        src/geo/AABB.c
        src/geo/AABB.h
        src/geo/Sphere.c
        src/geo/Sphere.h
        src/geo/Box2D.c
        src/geo/Box2D.h
        src/geo/Circle.c
        src/geo/Circle.h
        src/geo/Ray2D.c
        src/geo/Ray2D.h
)

find_library(MATH_LIBRARY m)

add_library(cmaths STATIC ${PROJECT_SOURCES})
if(MATH_LIBRARY)
    target_link_libraries(cmaths PUBLIC ${MATH_LIBRARY})
endif()

target_include_directories(cmaths PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/src>
        $<INSTALL_INTERFACE:include>
)

add_executable(Vector3 testing/test_Vector3.c)
add_executable(Vector2 testing/test_Vector2.c)
add_executable(Matrix4 testing/test_Matrix4.c)
add_executable(Matrix3 testing/test_Matrix3.c)
add_executable(Quaternion testing/test_Quaternion.c)
add_executable(MathUtils testing/test_MathUtils.c)
add_executable(Transform testing/test_Transform.c)
add_executable(Ray testing/test_Ray.c)
add_executable(AABB testing/test_AABB.c)
add_executable(Sphere testing/test_Sphere.c)
add_executable(Shapes2D testing/test_2d.c)

target_link_libraries(Shapes2D PRIVATE cmaths)
target_link_libraries(Sphere PRIVATE cmaths)
target_link_libraries(Vector3 PRIVATE cmaths)
target_link_libraries(Vector2 PRIVATE cmaths)
target_link_libraries(Matrix4 PRIVATE cmaths)
target_link_libraries(Matrix3 PRIVATE cmaths)
target_link_libraries(Quaternion PRIVATE cmaths)
target_link_libraries(MathUtils PRIVATE cmaths)
target_link_libraries(Transform PRIVATE cmaths)
target_link_libraries(Ray PRIVATE cmaths)
target_link_libraries(AABB PRIVATE cmaths)