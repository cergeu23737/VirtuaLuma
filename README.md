# VirtuaLuma

**An installable homebrew application with an optional AzaharPlus-native host bridge.**

VirtuaLuma is an independent project inspired by selected Luma3DS capabilities and usability. Its user interface is a **CIA application installed in AzaharPlus**. A compatible AzaharPlus build can expose a small HLE service to the CIA through the emulated 3DS service manager.

> **Project status: 0.0.1-alpha.** The standalone CIA packaging pipeline has succeeded previously. A first guest-to-host IPC handshake is now implemented in source, but the new host integration has not yet been compiled against AzaharPlus or runtime-tested.

## Current implementation

- Native 3DS homebrew app built with devkitPro/devkitARM and libctru.
- Dual-screen interface with Main Menu, Diagnostics, and About pages.
- Diagnostics attempts to contact the optional AzaharPlus bridge and displays its protocol version/capability flags when available.
- Host-side HLE service named `vlu:U`, with version, capabilities, and ping commands.
- Guest-side client obtains `vlu:U` through `srv:` and performs a read-only handshake.
- CIA profile allows only the ordinary services needed for the UI and optional bridge; no privileged firmware/kernel SVCs are requested.
- CI builds `.cia`, `.3dsx`, `.elf`, `.smdh`, and `.bnr` using pinned packaging tools.

## Get the latest build

Open the [GitHub Actions runs](https://github.com/cergeu23737/VirtuaLuma/actions) and download the `virtualuma-3ds-homebrew` artifact from the latest successful run. Artifacts expire after their retention period.

**Important:** the CIA is an installable application package, not a custom firmware installer. The host bridge requires a compatible AzaharPlus build with the integration patch applied. Without it, the app should report that the bridge was not detected.

## Project architecture

VirtuaLuma is its own implementation, not a repackaged Luma3DS binary. The original Luma3DS bare-metal bootloader, kernel extension, and system modules are not directly executable as an ordinary CIA. Instead, selected compatible ideas must be implemented natively inside AzaharPlus and exposed through a documented IPC interface.

See:
- [CIA application plan](docs/CIA_APPLICATION_PLAN.md)
- [3DS build guide](docs/BUILDING_3DS.md)
- [Architecture](docs/ARCHITECTURE.md)
- [AzaharPlus feasibility audit](docs/AZAHARPLUS_AUDIT.md)
- [AzaharPlus integration and guest bridge](docs/AZAHARPLUS_INTEGRATION.md)
- [Luma3DS compatibility map](docs/LUMA_COMPATIBILITY_MAP.md)
- [Runtime testing checklist](docs/TESTING_CHECKLIST.md)
- [Second creator guide](docs/SECOND_CREATOR_GUIDE.md)
- [Roadmap](ROADMAP.md)

## Non-goals

- Modifying firmware on a physical Nintendo 3DS.
- Bundling Nintendo firmware, keys, or commercial content.
- Claiming Luma3DS feature parity without implementation and tests.
- Treating a CIA package as a privilege escalation mechanism.

## Licensing and independence

VirtuaLuma is independent and is not affiliated with or endorsed by the LumaTeam, Azahar developers, or Nintendo. No Luma3DS source code is included. Any future source reuse requires file-by-file license review and compliance with applicable terms.
