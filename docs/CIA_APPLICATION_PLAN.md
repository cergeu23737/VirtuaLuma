# VirtuaLuma as an installable CIA application

**Architecture decision:** the primary user-facing VirtuaLuma prototype will be a standalone Nintendo 3DS homebrew application packaged as a `.cia` for installation in AzaharPlus. It will not require the original Luma3DS archive, `boot.firm`, or a Luma3DS CIA.

## What this means

- VirtuaLuma is launched from the emulated HOME Menu like a normal application.
- The application owns its interface, settings, diagnostics, and compatibility checks.
- The first milestone is a small bootable application with a clear VirtuaLuma title screen and a diagnostics page.
- A CIA is an installable application package. It does not automatically grant custom-firmware privileges or replace emulator system services.

## Important capability boundary

A normal homebrew CIA runs with the permissions and services made available to an ordinary 3DS application. It cannot automatically behave like Luma3DS' privileged system components.

Therefore, features are split into two groups:

### In-app features

These are appropriate for the first CIA prototype:
- VirtuaLuma title screen and navigation.
- Application and emulator information that can be queried through documented interfaces.
- Read-only diagnostics and compatibility report display.
- Local VirtuaLuma preferences and help/about pages.
- Safe tests of services available to an ordinary application.

### Emulator-side features (later, optional)

Some Luma3DS-inspired capabilities require emulator cooperation or privileged virtual-system integration. They cannot be implemented merely by putting more code into a normal CIA. If a feature needs host-side access, it must be designed as a documented AzaharPlus extension or emulator change, with the CIA acting as its user interface where appropriate.

## Build pipeline

The intended development toolchain is devkitPro/devkitARM with libctru for the 3DS application, plus bannertool and makerom for application metadata and CIA packaging.

The build should produce:
1. An ELF executable for debugging.
2. A `.3dsx` homebrew build for quick iteration.
3. An installable `.cia` package for AzaharPlus testing.

No Nintendo firmware, keys, or commercial content should be bundled. The project must create its own icon, banner, metadata, and application code.

## Existing host adapter experiment

The files under `integrations/azaharplus/` are retained as an optional research experiment. They are not required to build or launch the CIA and are not the primary product architecture. Their internal AzaharPlus API usage must be tested against a pinned emulator revision before being described as supported.

## First runnable milestone

The first CIA milestone is deliberately modest:
- Launch from HOME Menu.
- Display a VirtuaLuma splash/title and a simple menu.
- Show an in-app diagnostics page.
- Exit cleanly.
- Build reproducibly in CI once the 3DS toolchain and packaging assets are available.

This is a real application launch milestone, not a claim that the full Luma3DS feature set has been ported.
