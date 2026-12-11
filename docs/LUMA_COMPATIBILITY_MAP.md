# Luma3DS compatibility map for AzaharPlus

This document separates features that can be reused from AzaharPlus' existing implementation, features that need an emulator-side UI/API, and components that cannot be treated as ordinary CIA code.

## Findings from the inspected AzaharPlus branch

| Luma3DS area | AzaharPlus finding | VirtuaLuma direction |
|---|---|---|
| 3GX game plugins | AzaharPlus already contains the PLG_LDR HLE service and a 3GX loader. Its loader checks plugin compatibility and supports an SDMC path under `luma/plugins/`. | Do not reimplement this blindly. First test existing plugin support and expose its status/settings through a documented bridge if needed. |
| Cheat engine | `Core::System` owns a `CheatEngine` with APIs to list, add, remove, update, load, and save cheats. | Integrate with the existing engine instead of writing a second cheat engine. Any guest-facing control should be permission-limited and title-scoped. |
| GDB stub | AzaharPlus has a GDB stub behind the `ENABLE_GDBSTUB` build option, with enable/disable and connection-state APIs. | Surface availability and state; do not duplicate the debugger. |
| Rosalina overlay | Luma's overlay is a privileged in-system UI that can pause/control other processes. The inspected AzaharPlus code does not establish a drop-in Rosalina overlay API. | A similar menu must be implemented in AzaharPlus' own frontend/input/rendering layers, not inside the CIA. |
| Screenshots and filters | Luma provides these through its privileged system integration. A matching host-side feature/API has not yet been verified in this audit. | Research existing AzaharPlus frontend and renderer capabilities before adding anything. |
| LayeredFS and locale overrides | Luma performs loader/filesystem patches. The inspected sources so far do not prove exact feature parity in this AzaharPlus branch. | Audit loader/mod support and title configuration before implementation. |
| Bootloader, kernel extension, SVC hooks, chainloader | These are components of Luma's bare-metal custom firmware and depend on the physical console boot/kernel environment. | Not portable as a normal CIA. Recreate selected user-facing outcomes in AzaharPlus itself where technically appropriate. |

## Source references inspected

- Luma3DS README describes the project as custom firmware and separates `arm9`/`arm11`, `k11_extension`, and `sysmodules`.
- AzaharPlus `src/core/hle/service/plgldr/plgldr.cpp` registers the `plg:ldr` service and implements its IPC interface.
- AzaharPlus `src/core/file_sys/plugin_3gx.cpp` parses 3GX plugin files and checks compatibility flags.
- AzaharPlus `src/core/cheats/cheats.h` exposes the existing cheat engine API.
- AzaharPlus `src/core/gdbstub/gdbstub.h` exposes GDB server state and control functions when that build option is enabled.

## Development order

1. Finish and validate the `vlu:U` guest-to-host IPC handshake.
2. Add a read-only host capability report.
3. Detect existing PLG_LDR, cheat-engine, and GDB-stub availability without duplicating their implementation.
4. Choose one feature for a controlled integration test.
5. Only then design an AzaharPlus frontend overlay or additional host-side controls.

## Scope statement

VirtuaLuma is a compatibility layer inspired by selected Luma3DS functionality. It is not a bootable Luma3DS firmware image, and it does not claim that the complete Luma3DS custom-firmware stack can run inside AzaharPlus.
