add_subdirectory(IntegrationTest)

# These tests consume installed packages, independently of the native build.
option(TOOLPATH_TEST_PYTHON "Test the installed Python wheel" OFF)
option(TOOLPATH_TEST_CSHARP "Test the restored .NET package" OFF)

if(TOOLPATH_TEST_PYTHON)
    find_package(Python3 3.9 REQUIRED COMPONENTS Interpreter)
    add_test(NAME bindings_python COMMAND Python3::Interpreter
        "${CMAKE_CURRENT_SOURCE_DIR}/Bindings/Python/smoke.py")
endif()

if(TOOLPATH_TEST_CSHARP)
    find_program(DOTNET_EXECUTABLE dotnet REQUIRED)
    add_test(NAME bindings_csharp COMMAND "${DOTNET_EXECUTABLE}" run
        --no-restore --configuration $<IF:$<BOOL:$<CONFIG>>,$<CONFIG>,Release>
        --project "${CMAKE_CURRENT_SOURCE_DIR}/Bindings/CSharp/SmokeTest/SmokeTest.csproj")
endif()
