# VirtuaLuma as an installable CIA application

**Architecture decision:** VirtuaLuma is a standalone Nintendo 3DS homebrew application packaged as a `.cia` for installation in AzaharPlus. CIA is the convenient install format, not the host integration itself.

## What is implemented in source

- Native libctru application entry point.
- Dual-screen menu with Main Menu, Diagnostics, and About pages.
- Diagnostics page that attempts the optional `vlu:U` host handshake.
- Guest-side IPC client using `srv:` to request `vlu:U`.
- Host-side HLE service source with protocol version, capabilities, ping, and PLG_LDR status commands.
- AzaharPlus source patch that installs the HLE service after `Service::Init()`.
- Original project-generated icon, banner, and short banner chime.
- CIA profile that allows only ordinary app services plus the optional `srv:` / `vlu:U` bridge access.

## Capability boundary

A CIA is an installable application package. It does not automatically grant custom-firmware privileges or replace emulator system services.

The optional bridge must be compiled into AzaharPlus. Without the host patch, VirtuaLuma reports that the bridge is not detected. With the patch, the app can perform a read-only handshake and query whether PLG_LDR is present, enabled, allows game changes, and currently has a plugin loaded.

No privileged Backdoor or ControlProcessMemory SVCs are requested. The bridge does not modify guest memory or change PLG_LDR settings.

## Build and test status

The guest app and CIA packaging pipeline passed CI after the first IPC implementation. The latest plugin-loader status extension is being rebuilt in CI. The AzaharPlus C++ integration has not yet been compiled against a complete AzaharPlus checkout, and the CIA has not been installed and runtime-tested with the patched emulator.

## Remaining acceptance tests

- Confirm the AzaharPlus integration patch applies to the intended branch.
- Compile the host integration against that exact AzaharPlus revision.
- Build/install the latest CIA.
- Confirm it appears in the emulated HOME Menu and launches.
- Verify the diagnostics page reports bridge connection and PLG_LDR status accurately.
- Test the fallback behavior with an unpatched AzaharPlus build.
