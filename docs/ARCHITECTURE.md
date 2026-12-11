# Architecture Notes

**Status:** Draft — feasibility research only.

## 1. Core principle

VirtuaLuma should be implemented as an emulator-native feature set, not as a physical-console firmware installer.

The emulator already owns the virtual CPU, memory, process lifecycle, storage model, input, graphics, and system-service emulation. VirtuaLuma should integrate at documented, maintainable boundaries exposed by AzaharPlus rather than assume that physical-console boot components can run unchanged.

## 2. Proposed layers

### A. Host Integration
- Entry point and lifecycle managed by the emulator.
- Version/capability detection.
- Feature enable/disable controls.
- Logging and diagnostics.

### B. Virtual Service Compatibility
- Inventory the services exposed by the target emulator.
- Map homebrew requirements to existing emulator services.
- Identify missing or incomplete behavior.
- Add narrowly scoped compatibility implementations only where the emulator architecture permits.

### C. Homebrew Compatibility Tests
Each test record should capture:
- Application name and version.
- Homebrew format and documented requirements.
- AzaharPlus version and platform.
- Expected behavior.
- Observed behavior and logs.
- Whether the issue is an emulator limitation, an application issue, or an unknown cause.

### D. Virtual Settings and Overlay
A separate settings/diagnostics interface may be developed after the host integration model is understood. Rosalina is a usability reference, not code to copy blindly.

## 3. Research questions

These questions must be answered from the exact AzaharPlus source revision before implementation:

1. What is the supported extension or integration boundary?
2. How are virtual system services registered and dispatched?
3. How are processes created, scheduled, and terminated?
4. How is the virtual filesystem represented and persisted?
5. Which input and overlay APIs are available?
6. How are emulator configuration options stored?
7. What automated test infrastructure already exists?

## 4. Compatibility workflow

1. Reproduce a homebrew issue on a known emulator build.
2. Record the exact application version and environment.
3. Identify the system interface the application expects.
4. Check whether AzaharPlus already implements that interface.
5. If behavior is missing, write a minimal test that demonstrates the gap.
6. Propose an emulator-native compatibility change.
7. Run regression tests and document the result.

## 5. Luma3DS relationship

Luma3DS includes multiple distinct components, including ARM9/ARM11 boot and firmware-loading code, kernel extensions, and system modules such as loader and Rosalina. Their responsibilities cannot be assumed to map one-to-one onto an emulator plugin.

VirtuaLuma will use public documentation to understand feature behavior. Any reuse of upstream source code requires a file-by-file license review and GPL-3.0 compliance where applicable. This document does not authorize copying upstream code.

## 6. Security and integrity boundaries

- Do not distribute console firmware, private keys, or copyrighted system files.
- Do not silently modify user data or emulator state.
- Keep diagnostics read-only by default.
- Make experimental features explicitly opt-in.
- Clearly label unsupported behavior and avoid claiming that an application is compatible until tested.
