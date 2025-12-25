cmake_minimum_required(VERSION 3.11)
project(NeoRace VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable Raylib
include(FetchContent)
FetchContent_Declare(
    raylib
    URL https://github.com/raysan5/raylib/archive/master.tar.gz
)
FetchContent_MakeAvailable(raylib)

# Source files
file(GLOB_RECURSE SOURCES 
    "src/*.cpp" 
    "src/*.c"
)

# Executable
add_executable(${PROJECT_NAME} ${SOURCES})

# Include directories
target_include_directories(${PROJECT_NAME} PUBLIC 
    src 
    src/core 
    src/game 
    src/graphics
)

# Link Raylib
target_link_libraries(${PROJECT_NAME} PRIVATE raylib)

# Copy assets to build directory (Post-build event)
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:${PROJECT_NAME}>/assets
    COMMENT "Copying assets to build directory"
)
