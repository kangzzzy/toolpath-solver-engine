cmake_minimum_required(VERSION 3.20)
project(ToolpathExamples LANGUAGES CXX)

# Keep the original build entry point and executable location available.
if(NOT DEFINED CMAKE_RUNTIME_OUTPUT_DIRECTORY)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
endif()
add_subdirectory(cpp)
