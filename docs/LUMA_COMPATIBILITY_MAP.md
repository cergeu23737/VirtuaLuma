# Luma3DS compatibility map for AzaharPlus

This document separates features that already exist in AzaharPlus from features that need a new emulator-side UI/API, and from components that cannot be treated as ordinary CIA code.

## Findings from the inspected AzaharPlus branch

| Luma3DS area | AzaharPlus finding | VirtuaLuma direction |
|---|---|---|
| 3GX game plugins | AzaharPlus already contains the PLG_LDR HLE service and a 3GX loader. Its loader checks plugin compatibility and searches the SDMC `luma/plugins/` directory. | Reuse the existing loader. VirtuaLuma's `vlu:U` bridge now reports whether PLG_LDR exists, is enabled, allows game changes, and has a plugin loaded. |
| LayeredFS | AzaharPlus has a `FileSys::LayeredFS` implementation. It can replace/create RomFS files and supports `.stub` removals plus IPS/BPS patch files. | Reuse the existing implementation; audit the per-title path/configuration and test with legal homebrew/mod files. |
| Cheat engine | AzaharPlus owns a `CheatEngine` with APIs to list, add, remove, update, load, and save cheats. Its source explicitly uses the same 50,000,000-tick execution interval as Luma3DS. | Do not write a second cheat engine. Investigate a safe, title-scoped status/settings interface later. |
| GDB stub | AzaharPlus has a GDB stub behind the `ENABLE_GDBSTUB` build option, with enable/disable and connection-state APIs. | Surface availability and state when the host build enables it; do not duplicate the debugger. |
| Rosalina overlay | Luma's overlay is a privileged in-system UI that can pause/control other processes. The inspected AzaharPlus code does not establish a drop-in Rosalina overlay API. | A similar menu must be implemented in AzaharPlus' own frontend/input/rendering layers, not inside the CIA. |
| Screenshots and filters | Luma provides these through its privileged system integration. A matching host-side feature/API has not yet been verified in this audit. | Research existing AzaharPlus frontend and renderer capabilities before adding anything. |
| Locale overrides | The inspected sources do not yet prove exact parity with Luma's per-game language override feature. | Audit title configuration and loader behavior before implementation. |
| Bootloader, kernel extension, SVC hooks, chainloader | These are components of Luma's bare-metal custom firmware and depend on the physical console boot/kernel environment. | Not portable as a normal CIA. Recreate selected user-facing outcomes in AzaharPlus itself where technically appropriate. |

## Source references inspected

- Luma3DS README describes the project as custom firmware and separates `arm9`/`arm11`, `k11_extension`, and `sysmodules`.
- AzaharPlus `src/core/hle/service/plgldr/plgldr.cpp` registers the `plg:ldr` service and implements its IPC interface.
- AzaharPlus `src/core/file_sys/plugin_3gx.cpp` parses 3GX plugin files and checks compatibility flags.
- AzaharPlus `src/core/file_sys/layered_fs.h` and `.cpp` implement RomFS replacement and patch layers.
- AzaharPlus `src/core/cheats/cheats.cpp` documents the Luma-matching cheat execution interval; `cheats.h` exposes the engine API.
- AzaharPlus `src/core/gdbstub/gdbstub.h` exposes GDB server state and control functions when that build option is enabled.

## Development order

1. Finish and validate the `vlu:U` guest-to-host IPC handshake.
2. Add a read-only host capability report.
3. Test existing PLG_LDR and LayeredFS behavior before reimplementing it.
4. Audit cheat-engine and GDB APIs for safe, title-scoped integration.
5. Design any Rosalina-inspired overlay as an AzaharPlus frontend feature.

## Scope statement

VirtuaLuma is a compatibility layer inspired by selected Luma3DS functionality. It is not a bootable Luma3DS firmware image, and it does not claim that the complete Luma3DS custom-firmware stack can run inside AzaharPlus.
