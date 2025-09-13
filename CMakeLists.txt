cmake_minimum_required(VERSION 3.14 FATAL_ERROR)
project(powerbreakout C)
add_executable(powerbreakout src/main.c src/brick.c)

include(CMakeOptions.txt)

set_property(TARGET powerbreakout PROPERTY C_STANDARD 17)
set_property(TARGET powerbreakout PROPERTY C_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

include_directories("src")

if(NOT CMAKE_BUILD_TYPE)
   set(CMAKE_BUILD_TYPE "DEBUG")
endif()

if(DEMO_MODE)
   add_compile_definitions(DEMO_BUILD)
endif()

# add dependencies
include(cmake/CPM.cmake)

CPMAddPackage(
   URI "gh:raysan5/raylib#5.5"
   OPTIONS "BUILD_SHARED_LIBS OFF"
           "PLATFORM Desktop"
           "GRAPHICS GRAPHICS_API_OPENGL_33"
)

# link dependencies
target_link_libraries(powerbreakout PRIVATE raylib)

