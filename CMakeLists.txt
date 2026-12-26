cmake_minimum_required(VERSION 3.16)

project(SandSim
    VERSION 0.1
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Find SDL2 using the system package metadata
find_package(SDL2 REQUIRED)

# Debug
#if (CMAKE_BUILD_TYPE STREQUAL "Debug")
#    target_compile_options(main PRIVATE -Wall -Wextra -Wpedantic)
#endif()


# Automatically collect all cpp files
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/*.cpp"
)

list(FILTER SOURCES EXCLUDE REGEX "/build/")

add_executable(main ${SOURCES})

# Include directories for your own headers
target_include_directories(main PRIVATE
    ${PROJECT_SOURCE_DIR}
)

# Link SDL2
target_link_libraries(main PRIVATE SDL2::SDL2)

