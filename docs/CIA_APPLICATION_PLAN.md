# VirtuaLuma as an installable CIA application

**Architecture decision:** the primary user-facing VirtuaLuma prototype is a standalone Nintendo 3DS homebrew application packaged as a `.cia` for installation in AzaharPlus. It does not require the original Luma3DS archive, `boot.firm`, or a Luma3DS CIA.

## What is now implemented

- Native libctru application entry point.
- Dual-screen menu with Main Menu, Diagnostics, and About pages.
- Button navigation and clean exit.
- Original project-generated 48×48 icon, 256×128 banner, and short banner chime.
- Project-owned RSF package profile with a narrow ordinary-app service and SVC set.
- Reproducible CI build of ELF, 3DSX, SMDH, BNR, and CIA.
- Pinned makerom and bannertool downloads with SHA-256 verification.

The successful CIA build is available from the [GitHub Actions run](https://github.com/cergeu23737/VirtuaLuma/actions/runs/48861384924) as the `virtualuma-3ds-homebrew` artifact.

## Capability boundary

A CIA is an installable application package. It does not automatically grant custom-firmware privileges or replace emulator system services.

A normal homebrew CIA runs with ordinary application permissions. VirtuaLuma's current package profile requests only application lifecycle, graphics, and input services. It deliberately does not request privileged Backdoor or ControlProcessMemory SVCs.

### In-app features

- VirtuaLuma title screen and navigation.
- Basic application-level diagnostics.
- About and version information.
- Future local preferences and compatibility reports.

### Emulator-side features (later, optional)

Some Luma3DS-inspired capabilities require emulator cooperation or privileged virtual-system integration. They cannot be implemented merely by putting more code into a normal CIA. If a feature needs host-side access, it must be designed as a documented AzaharPlus extension or emulator change, with the CIA acting as its user interface where appropriate.

The existing `integrations/azaharplus/` adapter remains an optional read-only research experiment. It is not required to build or launch the CIA and is not yet a working app-to-emulator bridge.

## Remaining acceptance tests

- Install the generated CIA in AzaharPlus.
- Confirm it appears in the emulated HOME Menu.
- Launch the application.
- Verify both screens, controls, diagnostics page, and clean exit.
- Record AzaharPlus version, platform, and test result.

The CIA has been generated and verified by CI, but installation and runtime behavior in AzaharPlus are not yet confirmed.
