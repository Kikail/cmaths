cmake_minimum_required(VERSION 3.10)
project(cmaths C)

set(CMAKE_C_STANDARD 11)

set(PROJECT_SOURCES
        src/Vector3.h
        src/Vector3.c
        src/Vector2.c
        src/Vector2.c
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
target_link_libraries(Vector3 PRIVATE cmaths)
target_link_libraries(Vector2 PRIVATE cmaths)