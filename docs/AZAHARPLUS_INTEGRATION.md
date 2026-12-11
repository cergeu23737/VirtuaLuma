# AzaharPlus in-process integration and guest bridge

VirtuaLuma now has two separate integration pieces:

1. **Host-side HLE service** (`virtualuma_service.cpp`): registers a small guest-visible service named `vlu:U` inside the emulated system.
2. **Guest-side client** (`3ds/source/virtualuma_host.c`): the CIA asks `srv:` for `vlu:U` and performs a read-only protocol handshake.

This is the first actual app-to-emulator communication path. It is not a public AzaharPlus plugin API and it does not load or execute the original Luma3DS firmware.

## Protocol v1

The guest opens `vlu:U` through the normal 3DS service manager. The service exposes three IPC commands:

| Command | ID | Response |
|---|---:|---|
| GetProtocolVersion | 0x0001 | Result + major, minor, patch |
| GetCapabilities | 0x0002 | Result + capability bitmask |
| Ping | 0x0003 | Result + `VLUM` magic |

Current capability bit 0 means only that the VirtuaLuma handshake service is available. It does not imply kernel hooks, firmware patching, process memory access, or Luma3DS feature parity.

## Install into AzaharPlus

Use the exact AzaharPlus branch/revision being built. The integration must be compiled into AzaharPlus because an ordinary CIA cannot directly access the emulator process.

1. Clone/build AzaharPlus from its `AzaharPlus` branch.
2. Apply `patches/0001-install-virtualuma-service.patch` to AzaharPlus. The patch adds the service header to `src/core/core.cpp` and calls `VirtuaLuma::Install(*this)` immediately after `Service::Init(...)`.
3. In AzaharPlus `src/core/CMakeLists.txt`, after `citra_core` is declared, add:

   ```cmake
   add_subdirectory(/absolute/path/to/VirtuaLuma/integrations/azaharplus
                    ${CMAKE_BINARY_DIR}/virtualuma-azaharplus)
   ```

4. Reconfigure and rebuild AzaharPlus.
5. Build/install the latest VirtuaLuma CIA. Its RSF allows `srv:` and `vlu:U`.
6. Launch VirtuaLuma and open Diagnostics. A compatible host build should report **AzaharPlus bridge: CONNECTED** and protocol 1.0.0.

Without the host patch, the app should report **NOT DETECTED**. That is an expected fallback, not a crash.

## Important implementation notes

- The host service is registered after AzaharPlus initializes its normal HLE service manager.
- The service only answers version, capability, and ping requests.
- No guest memory is read or written; no emulator state is modified.
- No external process attachment or undocumented socket protocol is used.
- The old `AzaharPlusAdapter` remains a separate read-only internal diagnostic experiment.
- The integration has not yet been compiled against a complete AzaharPlus checkout or runtime-tested. Treat it as an integration prototype until that validation is completed.

## What this unlocks next

Once the handshake compiles and works, we can add narrowly scoped, documented host commands one at a time. The next sensible step is a read-only system profile (emulator build identifier and supported virtual hardware features), followed by an explicit design for any optional Luma-inspired user-facing feature.

This does not turn Luma3DS itself into a CIA or make its bare-metal/kernel components directly runnable in AzaharPlus. It provides an emulator-native implementation path for selected compatible behavior.
