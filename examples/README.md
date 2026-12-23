# Toolpath SDK examples

Run these commands from this directory. The native SDK, Python wheel and NuGet
package are distributed separately. Choose the package for your language.

## C++

With the installed SDK one level above this folder, use CMake 3.20 or newer.
For a source checkout, replace "$PWD/.." with the absolute SDK installation path.

```sh
cmake -S cpp -B build "-DCMAKE_PREFIX_PATH=$PWD/.." -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

DirectLink calls RoboticsSolver directly. PluginLoading accepts a trusted absolute
library path and its expected module name. The original `cmake -S .` also works.

Windows (PowerShell, Visual Studio generator):

```powershell
$env:Path = "$PWD/../bin;" + $env:Path
./build/Release/DirectLink.exe
./build/Release/PluginLoading.exe "$PWD/../bin/Geometry.dll" Geometry
```

Linux (Makefiles):

```sh
./build/DirectLink
./build/PluginLoading "$PWD/../lib/libGeometry.so" Geometry
```

## Python 3.9+

```sh
python -m pip install --no-index --find-links /path/to/wheels toolpath==0.1.0
python python/module_info.py
```

## C# (.NET 8 SDK)

```sh
dotnet restore csharp/ModuleInfo --source /path/to/nuget
dotnet run --no-restore --project csharp/ModuleInfo
```

The Python and C# examples print `RoboticsSolver 0.1.0 (ABI 1)`.
