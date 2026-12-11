# VirtuaLuma

**An installable homebrew application for virtual Nintendo 3DS environments.**

VirtuaLuma is an independent project inspired by selected Luma3DS capabilities and usability. The chosen delivery format is a **CIA application installed in AzaharPlus**, launched from the emulated HOME Menu. It does not require the original Luma3DS archive, `boot.firm`, or CIA.

> **Project status: 0.0.1-alpha.** The native 3DS app now builds reproducibly in CI, and CI successfully packages a CIA. The CIA has not yet been installed and launch-tested in AzaharPlus.

## First prototype

- Native 3DS homebrew app built with devkitPro/devkitARM and libctru.
- Dual-screen interface with Main Menu, Diagnostics, and About pages.
- Controls: **A** opens Diagnostics, **X** opens About, **B** returns, **START** exits.
- Original generated icon, banner artwork, and short banner chime.
- CI builds `.cia`, `.3dsx`, `.elf`, `.smdh`, and `.bnr`.
- The CIA packaging workflow uses pinned makerom and bannertool downloads with SHA-256 verification.

## Get the latest build

Open the [successful CI run](https://github.com/cergeu23737/VirtuaLuma/actions/runs/48860981635) and download the `virtualuma-3ds-homebrew` artifact. It contains the CIA installer and development files. GitHub Actions artifacts expire after their retention period.

**Important:** the CIA is a normal homebrew application, not a custom firmware installer. Its RSF requests a narrow set of ordinary application services and deliberately excludes privileged Backdoor and ControlProcessMemory SVCs. Packaging code as CIA does not grant Luma3DS-level privileges.

## Project architecture

VirtuaLuma is its own implementation, not a repackaged Luma3DS binary. A normal CIA runs with ordinary application permissions. Any feature that needs emulator-internal access must be implemented separately through a documented AzaharPlus integration.

The optional read-only AzaharPlus adapter under `integrations/azaharplus/` remains a research experiment; it is not required to build or launch the CIA.

See:
- [CIA application plan](docs/CIA_APPLICATION_PLAN.md)
- [3DS build guide](docs/BUILDING_3DS.md)
- [Architecture](docs/ARCHITECTURE.md)
- [AzaharPlus feasibility audit](docs/AZAHARPLUS_AUDIT.md)
- [AzaharPlus integration notes](docs/AZAHARPLUS_INTEGRATION.md)
- [Roadmap](ROADMAP.md)

## Non-goals

- Modifying firmware on a physical Nintendo 3DS.
- Bundling Nintendo firmware, keys, or commercial content.
- Claiming Luma3DS feature parity without implementation and tests.
- Treating a CIA package as a privilege escalation mechanism.

## Licensing and independence

VirtuaLuma is independent and is not affiliated with or endorsed by the LumaTeam, Azahar developers, or Nintendo. No Luma3DS source code is included. Any future source reuse requires file-by-file license review and compliance with applicable terms.
