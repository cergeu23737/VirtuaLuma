# Building VirtuaLuma 0.0.1-alpha

## Requirements

- CMake 3.16 or newer
- A C++17 compiler (GCC, Clang, or MSVC)

## Build

From the repository root:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
```

## Run

The executable is named `virtualuma` (on Windows: `virtualuma.exe`).

```sh
./build/virtualuma --version
./build/virtualuma --report
./build/virtualuma --self-test
```

On a multi-configuration generator such as Visual Studio, the executable may be under `build/Release/`.

## Run tests

```sh
ctest --test-dir build --output-on-failure
```

## Scope of this prototype

This is a standalone diagnostic scaffold. It does not load firmware, access console secrets, patch an emulator, or communicate with AzaharPlus. The JSON report labels emulator-dependent checks as `not-tested` rather than guessing. A future integration must use a reviewed and documented emulator-side boundary.
