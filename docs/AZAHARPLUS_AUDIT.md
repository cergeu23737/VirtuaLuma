# AzaharPlus Source Audit

**Audit date:** 2026-12-11  
**Target repository:** [AzaharPlus/AzaharPlus](https://github.com/AzaharPlus/AzaharPlus)  
**Inspected branch:** `AzaharPlus`  
**Audit status:** Initial source-level reconnaissance; not a complete code audit.

## 1. Repository identity

The target is the public repository `AzaharPlus/AzaharPlus`, not the similarly named personal fork `f4mrfaux/AzaharPlus`.

The repository default branch is `AzaharPlus`. Its README describes AzaharPlus as a fork of Azahar with additional compatibility and convenience features, including downloading system files from official servers without requiring a physical 3DS.

Useful links:
- Repository: https://github.com/AzaharPlus/AzaharPlus
- Branch: https://github.com/AzaharPlus/AzaharPlus/tree/AzaharPlus
- Upstream Azahar: https://github.com/azahar-emu/azahar

## 2. Confirmed integration-relevant areas

The following paths were fetched from the inspected branch:

| Area | Source path | Initial finding |
|---|---|---|
| HLE service registry | `src/core/hle/service/service.cpp` | Contains a service-module map and installation callbacks for emulated system services. |
| HLE service framework | `src/core/hle/service/service.h` | Defines service framework abstractions and service installation helpers. |
| Service manager | `src/core/hle/service/sm/sm.cpp`, `sm.h` | Registers named services and creates virtual kernel port pairs. |
| Kernel | `src/core/hle/kernel/kernel.cpp` | Owns virtual kernel state, memory initialization, thread managers, timers, and other kernel subsystems. |
| Process model | `src/core/hle/kernel/process.cpp` | Implements emulated process state, mappings, resource limits, and process-related behavior. |
| Main system object | `src/core/core.h`, `core.cpp` | Exposes the emulator's central `Core::System` object and coordinates emulation subsystems. |
| SDMC filesystem | `src/core/file_sys/archive_sdmc.cpp` | Implements the emulated SDMC archive backend. |
| Core build inventory | `src/core/CMakeLists.txt` | Enumerates core source files, including HLE, kernel, filesystem, and frontend components. |

## 3. What this means for VirtuaLuma

The source confirms that AzaharPlus already models important parts of the 3DS software environment internally:

- A virtual kernel and process model exist.
- HLE services are registered through an internal service manager.
- Service implementations are installed through `InstallInterfaces(Core::System&)` callbacks.
- The emulator has a distinct emulated SDMC filesystem implementation.
- The emulator's central `Core::System` coordinates these systems.

This makes an emulator-native compatibility layer a more plausible direction than attempting to load the physical-console Luma3DS boot image as an ordinary add-on.

It does **not** prove that all Luma3DS features can be reproduced, nor does it establish a supported plugin API. The inspected files show internal implementation boundaries, not a stable public extension interface.

## 4. Important distinction: HLE, LLE, and firmware

AzaharPlus' README notes that some functionality (for example, its ZipPass workflow) requires system files and LLE modules. This is a reminder that the emulator supports more than one implementation path for parts of the system.

VirtuaLuma must distinguish:
- behavior already implemented by HLE service handlers;
- behavior delegated to low-level emulation modules;
- behavior that depends on system files;
- behavior that is not implemented or is only partially implemented.

A failed homebrew application should not automatically be classified as needing a jailbreak. The missing behavior may instead be a service implementation, an LLE module, a system-file dependency, an application bug, or an unrelated emulator limitation.

## 5. First implementation milestone

Do not begin by attempting to reproduce a full custom firmware boot chain.

The first milestone is now implemented in source: the optional `vlu:U` guest/host IPC bridge reports protocol capabilities and the existing PLG_LDR state. The standalone CIA queries it through the normal emulated service manager. This remains an integration prototype until the host C++ build and runtime tests pass.

The initial read-only compatibility diagnostics module reports:
- emulator version/build;
- detected virtual system capabilities;
- relevant service availability where observable;
- whether a requested capability is HLE-backed, LLE-backed, file-dependent, or unknown;
- diagnostic logs for a selected homebrew compatibility test.

This gives VirtuaLuma a testable foundation before any behavior-changing compatibility work.

## 6. Open questions requiring deeper inspection

- How and when does AzaharPlus initialize the full service-module map?
- Which HLE services and command handlers are incomplete?
- Which LLE modules are available, and how are they selected?
- What exact system-file download/install path does this AzaharPlus branch use?
- Which APIs can a frontend extension use without invasive changes to the emulator?
- What is the cleanest way to add tests without changing existing emulator behavior?

## 7. License and source-reuse note

The repository advertises GPL-3.0 at the repository level, while individual source files inspected during this audit contain different notices such as GPLv2-or-later and GPLv3-or-later. Any code reuse must be reviewed at the individual file and dependency level and comply with the applicable license terms.

This audit contains descriptions and file references only; it does not copy AzaharPlus source code.

## 8. Audit conclusion

**Feasibility: promising for an emulator-native compatibility/diagnostics layer; unproven for a full Luma3DS port.**

The next engineering task is to trace service initialization and identify one reproducible homebrew compatibility gap. No jailbreak, exploit, or firmware-loading implementation is claimed or included at this stage.
