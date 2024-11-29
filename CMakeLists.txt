cmake_minimum_required(VERSION 3.5)
project(traffic-simulator-8)

# Set the name of the executable to be produced
set(EXECUTABLE_NAME traffic-simulator-8)

file(GLOB SOURCES "src/*.cpp")
add_executable(traffic-simulator-8 ${SOURCES})

# Detect and add SFML
set(CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake_modules" ${CMAKE_MODULE_PATH})
#Find any version 2.X of SFML
#See the FindSFML.cmake file for additional details and instructions.
set(SFML_DIR "libs/SFML-2.6.1/lib/cmake/SFML")
find_package(SFML 2.6.1 COMPONENTS network audio graphics window system REQUIRED)
if(SFML_FOUND)
  include_directories(${SFML_INCLUDE_DIR})
  target_link_libraries(${PROJECT_NAME} sfml-network sfml-audio sfml-graphics sfml-window sfml-system)
endif()

# Include tinyxml2
include_directories("libs/tinyxml2")

# For installing targets (not mandatory)
install (TARGETS ${EXECUTABLE_NAME} DESTINATION bin)