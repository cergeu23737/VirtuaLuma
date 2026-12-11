# Architecture Notes

**Status:** CIA-first application with an experimental AzaharPlus host bridge.

## 1. Product model

VirtuaLuma's user-facing deliverable is a standalone 3DS homebrew application packaged as a CIA and installed in AzaharPlus. The CIA is a convenient installable front end; it is not itself Luma3DS firmware.

VirtuaLuma is an independent implementation. It does not require or bundle the original Luma3DS archive, `boot.firm`, firmware, keys, or commercial content.

## 2. Application layers

### A. 3DS application
- Native homebrew entry point built with devkitPro/devkitARM and libctru.
- Application-owned menu, diagnostics, and About page.
- A guest-side IPC client that looks for the optional `vlu:U` service.
- CIA packaging with original metadata, icon, and banner assets.

### B. AzaharPlus host integration
- A small HLE service named `vlu:U`, registered after AzaharPlus initializes its emulated service manager.
- Protocol version, capability, and ping commands.
- Read-only reporting of the existing PLG_LDR plugin-loader state.
- A source patch and CMake integration instructions under `integrations/azaharplus/`.

The bridge is an experimental integration, not a stable public AzaharPlus plugin API. It must be compiled into a compatible AzaharPlus build. A standalone CIA cannot inspect emulator internals by itself.

### C. Diagnostics and permissions
- Guest-side checks must distinguish “host bridge not installed” from an IPC failure.
- Host-side reports must be read-only unless a future command is explicitly reviewed and documented.
- Do not claim a feature is available merely because its command exists; verify the underlying AzaharPlus capability.

## 3. Build pipeline

1. Compile the native app with devkitPro/devkitARM and libctru.
2. Produce ELF and 3DSX development artifacts.
3. Generate project-owned app metadata and banner assets.
4. Package the application as CIA.
5. Compile the optional AzaharPlus integration against the exact target revision.
6. Install and test the CIA in a matching AzaharPlus build.

## 4. Current milestone

The guest-to-host IPC handshake and PLG_LDR status query are implemented in source. The 3DS app/packaging pipeline has passed CI after the initial bridge changes. The host C++ integration has not yet been compiled against AzaharPlus, and the CIA has not yet been runtime-tested with the host patch.

## 5. Feature and permission boundaries

Luma3DS includes bare-metal bootloader, kernel extension, and system-module components. These cannot be loaded directly as an ordinary CIA. Selected user-facing outcomes must instead be implemented natively in AzaharPlus, using its existing subsystems where possible.

Features are classified as:
- **App-level:** possible within ordinary homebrew permissions.
- **Host-assisted:** require a deliberate AzaharPlus-side implementation and a guest-visible interface.
- **Not directly portable:** depend on physical-console boot or kernel behavior and require a separate emulator-native design.

## 6. Licensing and independence

VirtuaLuma is independent. Public documentation may be used to understand behavior, but source reuse requires file-by-file license review and compliance with applicable terms. No upstream Luma3DS source is included at this stage.
