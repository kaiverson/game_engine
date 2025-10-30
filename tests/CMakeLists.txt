# cmake_minimum_required(VERSION 3.15)
# project(ObjectTests LANGUAGES CXX)

# # vcpkg toolchain
# set(CMAKE_TOOLCHAIN_FILE "C:/Users/user/Desktop/Code/C/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")

# # Use C++20
# set(CMAKE_CXX_STANDARD 20)
# set(CMAKE_CXX_STANDARD_REQUIRED ON)

# # Include engine headers
# include_directories(${CMAKE_SOURCE_DIR}/../include)

# # Add Object sources + test file
# add_executable(test_object_only
#     ../src/object.cpp
#     test_object_only.cpp
# )

# # Link GTest from vcpkg
# find_package(GTest CONFIG REQUIRED)
# target_link_libraries(test_object_only PRIVATE GTest::gtest GTest::gtest_main)

# # Enable test discovery
# enable_testing()
# include(GoogleTest)
# gtest_discover_tests(test_object_only)
