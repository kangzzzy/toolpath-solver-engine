# Toolpath Solver Engine

C++20 hybrid SDK for Windows and Linux x64. This first release exposes module identity,
version and ABI discovery. Solver and geometry computations are still unimplemented.
The public C struct is borrowed from the library. Copy strings before releasing the module.

## Layout

- src/Core, ToolPath, Solver and Post build seven independent libraries.
- Each feature library compiles `src/Foundation/ModuleExports/PluginEntry.cpp` to export
  its direct metadata query and the versioned plugin entry point.
- `src/Foundation/PluginManager` builds a separate library that loads plugins from
  trusted absolute paths and checks the module name and ABI.
- Logging, Configuration, LicenseManager and UpdateManager under `src/Foundation/`
  are source-only CMake targets for IDE navigation. They provide no runtime behavior
  and add no libraries or files to the SDK packages.
  Close handles after use. Loading a library executes its initialization code before validation.
- include/toolpath/Interfaces defines the common ABI. Installed headers live under include/toolpath.
- bindings/python and bindings/csharp wrap the direct C API. They are optional for native builds.
- [Examples](examples/README.md) are grouped under `examples/cpp`, `examples/python`
  and `examples/csharp`. All tests are registered in `tests/CMakeLists.txt`.
  `tests/IntegrationTest` covers all seven native modules. `tests/Bindings` checks the
  installed Python and C# packages.

## Build, test and stage

Use CMake 3.20+ (3.21+ for VS 2022). On Windows, GenerateSolution.bat selects VS 2022
or 2019. The following commands use VS 2019. Replace vs2019-x64 with vs2022-x64
for VS 2022. Run from the repository root.

```powershell
cmake --preset vs2019-x64
cmake --build build/vs2019-x64 --config Release
ctest --test-dir build/vs2019-x64 -C Release --output-on-failure
cmake --install build/vs2019-x64 --config Release --prefix dist/win-x64
cpack --config build/vs2019-x64/CPackConfig.cmake -C Release -B dist/cpp
```

Linux x86-64 with GCC, Make and CMake:

```sh
cmake --preset linux-release
cmake --build --preset linux-release -j4
ctest --test-dir build/linux-release --output-on-failure
cmake --install build/linux-release --prefix dist/linux-x64
cpack --config build/linux-release/CPackConfig.cmake -B dist/cpp
```

## Native consumers

Set CMAKE_PREFIX_PATH to the absolute SDK installation directory. Build examples/ as
a separate project. Put the Windows bin directory on PATH when running examples.
The DirectLink example uses RoboticsSolver alone. PluginLoading accepts the absolute
library path and expected name, e.g. PluginLoading /opt/sdk/lib/libGeometry.so Geometry.

```cmake
find_package(ToolpathSolverEngine CONFIG REQUIRED COMPONENTS RoboticsSolver)
target_link_libraries(MyApp PRIVATE Toolpath::RoboticsSolver)
```

Use Toolpath::PluginManager instead for runtime selection. A host can keep a handle
from toolpath::load(path, name) and query tp_info(handle.get()). Deploy required shared
libraries and their runtime dependencies with the app. Restart before applying updates.
Automatic installation, dependency resolution and hot swapping are outside this release.

## Python 3.9+ and .NET 8

Use fresh Release staging folders under dist. The wheel packer needs the wheel package
(tested with 0.45.1). Run the command for each staged RID. The Linux wheel targets
compatible Linux x86-64 systems and carries no manylinux compatibility claim.

```sh
python packaging/python/build_wheel.py win-x64
python packaging/python/build_wheel.py linux-x64
python -m pip install --no-index --find-links dist/python toolpath==0.1.0
python tests/Bindings/Python/smoke.py
```

The NuGet package requires both native installation trees. Build it with the .NET 8 SDK.

```sh
dotnet pack bindings/csharp/Toolpath -c Release -o dist/nuget
dotnet restore tests/Bindings/CSharp/SmokeTest --source dist/nuget
dotnet run --no-restore --project tests/Bindings/CSharp/SmokeTest
```

Python: `import toolpath; print(toolpath.RoboticsSolver().version)`

C#: `using Toolpath; System.Console.WriteLine(new RoboticsSolver().Version);`

## Run all tests from the repository root

After installing the wheel and restoring the smoke project as above, enable the
package tests for the desired preset. Both are off by default for native-only builds.
Use the Python environment containing the wheel and put the .NET SDK on PATH.

```sh
cmake --preset vs2019-x64 -DTOOLPATH_TEST_PYTHON=ON -DTOOLPATH_TEST_CSHARP=ON
cmake --build build/vs2019-x64 --config Release
ctest --test-dir build/vs2019-x64 -C Release --output-on-failure
```

