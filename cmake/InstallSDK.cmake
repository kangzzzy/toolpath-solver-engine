include(CMakePackageConfigHelpers)
set(package_dir lib/cmake/ToolpathSolverEngine)
install(DIRECTORY include/ DESTINATION include)
install(EXPORT ToolpathTargets NAMESPACE Toolpath:: DESTINATION ${package_dir})
configure_package_config_file(cmake/ToolpathSolverEngineConfig.cmake.in
    ToolpathSolverEngineConfig.cmake INSTALL_DESTINATION ${package_dir})
write_basic_package_version_file(ToolpathSolverEngineConfigVersion.cmake
    COMPATIBILITY SameMajorVersion)
install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/ToolpathSolverEngineConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/ToolpathSolverEngineConfigVersion.cmake"
    DESTINATION ${package_dir})
install(DIRECTORY examples/ DESTINATION examples
    PATTERN "bin" EXCLUDE
    PATTERN "obj" EXCLUDE
    PATTERN "build" EXCLUDE
    PATTERN "__pycache__" EXCLUDE)
install(FILES README.md DESTINATION docs)
if(WIN32)
    set(CPACK_GENERATOR ZIP)
else()
    set(CPACK_GENERATOR TGZ)
endif()
set(CPACK_PACKAGE_FILE_NAME "ToolpathSDK-${PROJECT_VERSION}-${CMAKE_SYSTEM_NAME}-${CMAKE_SYSTEM_PROCESSOR}")
include(CPack)
