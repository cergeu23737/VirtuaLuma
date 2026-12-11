# VirtuaLuma

**An installable homebrew application for virtual Nintendo 3DS environments.**

VirtuaLuma is an independent project inspired by selected Luma3DS capabilities and usability. The chosen delivery format is a **CIA application installed in AzaharPlus**, launched from the emulated HOME Menu. It does not require the original Luma3DS archive, `boot.firm`, or CIA.

> **Project status: 0.0.1-alpha.** A minimal 3DS homebrew application shell and devkitPro build scaffold have been added. CIA packaging and emulator testing are not complete yet.

## Product direction

VirtuaLuma is being developed as its own application, not as a replacement firmware image or a drop-in Luma3DS binary. The first release target is a bootable app with its own title screen, menu, and diagnostics page.

A normal homebrew CIA runs with ordinary application permissions. Packaging code as CIA does not grant Luma3DS-level privileges or automatically add missing emulator services. Features requiring privileged host access may need optional AzaharPlus cooperation later.

## First prototype

- Native 3DS homebrew entry point in `3ds/source/main.c`.
- devkitPro/devkitARM + libctru build scaffold in `3ds/Makefile`.
- Initial screen and clean exit using START.
- Planned output: ELF/3DSX for development and CIA for installation.
- No Luma3DS files or Nintendo system files are required by the app.

See [the CIA application plan](docs/CIA_APPLICATION_PLAN.md), [3DS build notes](3ds/README.md), and [ROADMAP.md](ROADMAP.md).

## Research and optional emulator integration

The project retains a standalone diagnostic CLI and a read-only AzaharPlus adapter experiment. The adapter under `integrations/azaharplus/` is optional research code; it is not required to build or launch the CIA and is not yet wired into an emulator frontend. See [the AzaharPlus audit](docs/AZAHARPLUS_AUDIT.md) and [integration notes](docs/AZAHARPLUS_INTEGRATION.md).

## Goals

- Provide a useful in-emulator VirtuaLuma application.
- Display diagnostics available to an ordinary homebrew application.
- Build a reproducible homebrew compatibility test workflow.
- Add emulator-coordinated features only where the normal app permission model is insufficient and the integration can be documented and tested.

## Non-goals

- Modifying firmware on a physical Nintendo 3DS.
- Bundling Nintendo firmware, keys, or commercial content.
- Claiming Luma3DS feature parity without implementation and tests.
- Treating a CIA package as a privilege escalation mechanism.

## Licensing and independence

VirtuaLuma is independent and is not affiliated with or endorsed by the LumaTeam, Azahar developers, or Nintendo. No Luma3DS source code is included. Any future source reuse requires file-by-file license review and compliance with the applicable terms.
