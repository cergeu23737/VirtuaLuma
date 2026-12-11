# AzaharPlus in-process integration

This is the first native bridge implementation for VirtuaLuma. It is deliberately
read-only and is compiled into AzaharPlus; it is not an external-process plugin.

## What is implemented

- `AzaharPlusAdapter` receives a reference to the live `Core::System`.
- Runtime metadata identifies the host as AzaharPlus.
- The adapter probes a short allowlist of common named services through
  `Core::System::ServiceManager().GetServicePort(...)`.
- A successful lookup is reported as a registered HLE named port.
- The adapter does not connect to a service, send IPC, change emulator state,
  read guest memory, or modify emulated files.

The service manager's registry is private. The adapter therefore does not claim
to enumerate every service; it checks only the names listed in
`virtualuma_azaharplus.cpp`. A missing name is simply omitted from the report.

## Build integration

The standalone VirtuaLuma target remains independent of AzaharPlus and continues
to build without emulator source code.

For a local AzaharPlus source checkout, add the integration directory after the
`citra_core` target has been declared in AzaharPlus' `src/core/CMakeLists.txt`:

```cmake
add_subdirectory(/absolute/path/to/VirtuaLuma/integrations/azaharplus
                 ${CMAKE_BINARY_DIR}/virtualuma-azaharplus)
```

Use a local absolute path for the first prototype. The integration CMake file adds
one source file and the VirtuaLuma public include directory to `citra_core`.

The adapter is not yet called by the frontend. The next integration step is to
create it at a lifecycle point where the live `Core::System` is available and
expose its report through a developer-only diagnostic command or log entry.
That call site must be reviewed against the exact AzaharPlus frontend lifecycle
before adding it.

## Compatibility notes

- The adapter uses AzaharPlus internal C++ APIs, not a stable public plugin API.
- Build it against the exact AzaharPlus branch/revision being used.
- The build metadata macro `VIRTUALUMA_AZAHARPLUS_BUILD` is optional; without it,
  the reported version is `unknown`.
- No upstream AzaharPlus files are copied into this repository.
