cmake_minimum_required(VERSION 3.5)
project(traffic-simulator-8)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add source files
file(GLOB SOURCES "src/*.cpp")
add_executable(${PROJECT_NAME} ${SOURCES})

# Detect and add SFML
set(CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake_modules" ${CMAKE_MODULE_PATH})
# Find any version 2.X of SFML
# See the FindSFML.cmake file for additional details and instructions.
set(SFML_DIR "libs/SFML-2.6.1/lib/cmake/SFML")
find_package(SFML 2.6.1 COMPONENTS network audio graphics window system REQUIRED)
if(SFML_FOUND)
  include_directories(${SFML_INCLUDE_DIR})
  target_link_libraries(${PROJECT_NAME} sfml-network sfml-audio sfml-graphics sfml-window sfml-system)
endif()

# Include tinyxml2
include_directories("libs/tinyxml2")

# Enable testing
enable_testing()

# Add GoogleTest
add_subdirectory(libs/googletest)
include_directories(libs/googletest/googletest/include)

# Add test source files
file(GLOB TEST_SOURCES "tests/*.cpp")

# Create test executable
add_executable(${PROJECT_NAME}-tests ${TEST_SOURCES})

# Link test executable with GoogleTest and other necessary libraries
target_link_libraries(${PROJECT_NAME}-tests gtest gtest_main traffic-simulator-8-lib)

# Add tests
add_test(NAME ${PROJECT_NAME}-tests COMMAND ${PROJECT_NAME}-tests)