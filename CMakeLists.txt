cmake_minimum_required(VERSION 3.15)
project(game_engine LANGUAGES CXX)

# Tell CMake to use vcpkg toolchain
set(CMAKE_TOOLCHAIN_FILE "C:/Users/user/Desktop/Code/C/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
set(CMAKE_PREFIX_PATH "C:/Users/user/Desktop/Code/C/vcpkg/installed/x64-windows")
set(CMAKE_VERBOSE_MAKEFILE ON)

# Enable testing
enable_testing()

# Set C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Set the output directories for binaries and build files
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build)

# Include directories
include_directories(
    ${CMAKE_SOURCE_DIR}/include
)

# Find the libraries via vcpkg
find_package(assimp CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)
find_package(imgui CONFIG REQUIRED)
# find_package(GTest CONFIG REQUIRED)

# Add the source files
file(GLOB SRC_FILES 
    "src/*.cpp"
    "src/*.c"
)

# Add the executable for the engine itself
add_executable(game_engine ${SRC_FILES})

# Link the libraries
target_link_libraries(game_engine PRIVATE 
    glfw
    assimp::assimp
    imgui::imgui
)

# Copy the GLFW DLL to the output directory
add_custom_command(TARGET game_engine POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${CMAKE_SOURCE_DIR}/glfw3.dll
    ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}
)

# Add testing subdirectory
add_subdirectory(tests)
