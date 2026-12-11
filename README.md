# VirtuaLuma

**A Luma3DS-inspired compatibility layer for virtual Nintendo 3DS environments.**

VirtuaLuma is an experimental project investigating how selected Luma3DS capabilities and homebrew compatibility features could be implemented natively for the **AzaharPlus** emulator environment.

> **Project status: Pre-alpha / research.** No working port or jailbreak implementation exists yet. The repository currently contains project documentation and an initial engineering plan.

## Why VirtuaLuma?

Luma3DS is custom firmware designed for physical Nintendo 3DS hardware and its boot environment. An emulator has a different architecture: it provides a virtual console and controls the emulated hardware and operating-system environment itself.

That means the original Luma3DS `boot.firm` cannot simply be installed as an ordinary emulator add-on. VirtuaLuma will investigate an emulator-native implementation of compatible features instead.

## Project goals

- Investigate AzaharPlus' virtual system architecture and extension points.
- Identify why selected homebrew applications fail or lack required services.
- Design a compatibility layer for documented 3DS system interfaces.
- Explore a virtual configuration and diagnostics interface inspired by the usability of Rosalina.
- Improve homebrew compatibility without requiring users to own or modify a physical 3DS.
- Keep the implementation modular, testable, and transparent.

## Non-goals

- Replacing or modifying firmware on a physical Nintendo 3DS.
- Distributing Nintendo system files, keys, copyrighted firmware, or commercial game content.
- Claiming compatibility before it has been tested.
- Treating the original Luma3DS firmware binary as a drop-in emulator plugin.

## Planned architecture

| Component | Responsibility | Status |
|---|---|---|
| Compatibility Core | Host-side layer for selected virtual system interfaces | Planned |
| Service Adapters | Map documented system services to emulator capabilities | Research |
| Homebrew Compatibility | Diagnose and address missing interfaces used by homebrew | Planned |
| Virtual Settings | Persistent VirtuaLuma configuration | Planned |
| Virtual Overlay | Optional diagnostics and settings UI inspired by Rosalina | Research |
| Test Suite | Reproducible compatibility tests and reports | Planned |

See [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) for the initial design and [ROADMAP.md](ROADMAP.md) for milestones.

## Current limitations

VirtuaLuma is at the documentation and feasibility stage. The exact AzaharPlus integration points have not yet been verified. No compatibility percentage, supported application list, or release date is claimed.

The first implementation milestone depends on inspecting the exact AzaharPlus source revision and identifying its system-service, process, storage, and UI boundaries.

## Upstream project and licensing

VirtuaLuma is inspired by the capabilities and architecture of [Luma3DS](https://github.com/LumaTeam/Luma3DS), but it is a separate project.

Luma3DS is licensed under GPL-3.0. Before copying or adapting any upstream code, the project must review the relevant source-file licenses and comply with their terms, including applicable attribution and source-distribution requirements. A clean-room implementation must not copy code.

No Luma3DS code is included in this repository at this stage.

## Contributing

Early contributions are welcome in the form of:
- AzaharPlus architecture research with links to exact source files and revisions.
- Homebrew compatibility reports with application version, emulator version, expected behavior, and observed behavior.
- Documentation, test design, and issue reports.

Do not include copyrighted system files, encryption keys, or commercial game files in issues or pull requests.

## Disclaimer

VirtuaLuma is an independent research project. It is not affiliated with, endorsed by, or an official port from the LumaTeam or the Azahar developers. Nintendo and Nintendo 3DS are trademarks of Nintendo.
