# AzaharPlus in-process integration and guest bridge

VirtuaLuma has two integration pieces:

1. **Host-side HLE service** (`virtualuma_service.cpp`): registers a guest-visible service named `vlu:U` inside the emulated system.
2. **Guest-side client** (`3ds/source/virtualuma_host.c`): the CIA obtains `vlu:U` through `srv:` and performs a read-only IPC handshake.

This is the first app-to-emulator communication path. It is not a public AzaharPlus plugin API and it does not load or execute the original Luma3DS firmware.

## Protocol v1

| Command | ID | Response |
|---|---:|---|
| GetProtocolVersion | 0x0001 | Result + major, minor, patch |
| GetCapabilities | 0x0002 | Result + capability bitmask |
| Ping | 0x0003 | Result + `VLUM` magic |
| GetPluginLoaderStatus | 0x0004 | Result + plugin-loader status flags |

Capability bit 0 means the bridge handshake is available. Bit 1 means PLG_LDR status is exposed. Bit 2 reports the existing LayeredFS implementation, and bit 3 reports the existing cheat engine. These last two bits mean the subsystem is compiled into the host; they do not mean a particular game's mods or cheats are active. Plugin-loader status bits: bit 0 available, bit 1 enabled, bit 2 game changes allowed, bit 3 a plugin is currently loaded. These are read-only status values; VirtuaLuma does not change plugin-loader settings.

## Install into AzaharPlus

Use the exact AzaharPlus branch/revision being built. The integration must be compiled into AzaharPlus because an ordinary CIA cannot directly access the emulator process.

1. Clone/build AzaharPlus from its `AzaharPlus` branch.
2. Apply the integration hook with `sh /path/to/VirtuaLuma/integrations/azaharplus/apply_patch.sh /path/to/AzaharPlus`. The script checks the patch before applying it. It guards the `src/core/core.cpp` include and installation call behind `VIRTUALUMA_ENABLED`; the integration CMake file defines that macro only when the VirtuaLuma source path is supplied. It also adds the optional CMake and Android Gradle source-path hooks.
3. For desktop builds, configure AzaharPlus with `-DVIRTUALUMA_SOURCE_DIR=/absolute/path/to/VirtuaLuma`. For Android Gradle builds, set the `VIRTUALUMA_SOURCE_DIR` environment variable to the VirtuaLuma repository path; the patch forwards it to CMake.
4. Reconfigure and rebuild AzaharPlus.
5. Build/install the latest VirtuaLuma CIA. Its RSF allows `srv:` and `vlu:U`.
6. Launch VirtuaLuma and open Diagnostics. A compatible host build should report **AzaharPlus bridge: CONNECTED**, protocol 1.0.0, and PLG_LDR state if that service is available.

Without the host patch, the app should report **NOT DETECTED**. That is an expected fallback, not a crash.

## Implementation boundaries

- The host service is registered after AzaharPlus initializes its normal HLE service manager.
- The service reports protocol version, capability flags, a ping response, and existing PLG_LDR state.
- It does not connect to PLG_LDR, send commands to it, alter emulator state, read guest memory, or write emulated files.
- No external process attachment or undocumented socket protocol is used.
- The old `AzaharPlusAdapter` remains a separate read-only internal diagnostic experiment.
- The integration has not yet been compiled against a complete AzaharPlus checkout or runtime-tested. Treat it as an integration prototype until that validation is completed.

## What this unlocks next

Once the handshake compiles and works, we can add narrowly scoped, documented host commands one at a time. The next step is to audit existing AzaharPlus features (PLG_LDR, cheat engine, GDB stub) and expose status or settings only after reviewing their exact APIs and permissions.

This does not turn Luma3DS itself into a CIA or make its bare-metal/kernel components directly runnable in AzaharPlus. It provides an emulator-native implementation path for selected compatible behavior.
