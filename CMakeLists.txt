cmake_minimum_required(VERSION 3.20)
file(STRINGS VERSION sdk_version LIMIT_COUNT 1)
project(ToolpathSolverEngine VERSION ${sdk_version} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")

function(add_engine_dll name group)
    add_library(${name} SHARED src/${name}.cpp include/${name}.h)
    add_library(Toolpath::${name} ALIAS ${name})
    if(NOT name STREQUAL "PluginManager")
        target_sources(${name} PRIVATE "${PROJECT_SOURCE_DIR}/src/Foundation/ModuleExports/PluginEntry.cpp")
        target_compile_definitions(${name} PRIVATE TP_NAME="${name}"
            TP_VERSION="${PROJECT_VERSION}" TP_QUERY=tp_${name}_info)
        set_property(GLOBAL APPEND PROPERTY TOOLPATH_MODULES ${name})
    endif()
    target_include_directories(${name} PUBLIC
        "$<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>"
        "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
        "$<INSTALL_INTERFACE:include>")
    target_compile_features(${name} PUBLIC cxx_std_17)
    install(TARGETS ${name} EXPORT ToolpathTargets
        RUNTIME DESTINATION bin LIBRARY DESTINATION lib ARCHIVE DESTINATION lib)
    install(FILES include/${name}.h DESTINATION include/toolpath)
    set_target_properties(${name} PROPERTIES FOLDER "${group}")
endfunction()

add_subdirectory(src/Foundation/PluginManager)
add_subdirectory(src/Foundation/Logging)
add_subdirectory(src/Foundation/Configuration)
add_subdirectory(src/Foundation/LicenseManager)
add_subdirectory(src/Foundation/UpdateManager)
add_subdirectory(src/Core/Geometry)
add_subdirectory(src/Core/CollisionChecker)
add_subdirectory(src/ToolPath/ToolpathGenerator)
add_subdirectory(src/ToolPath/PathOptimizer)
add_subdirectory(src/Solver/RoboticsSolver)
add_subdirectory(src/Solver/MachineSolver)
add_subdirectory(src/Post/PostProcessor)

include(cmake/InstallSDK.cmake)
include(CTest)
if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
