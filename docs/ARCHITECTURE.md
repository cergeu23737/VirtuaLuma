# Architecture Notes

**Status:** Draft — CIA application direction selected.

## 1. Product model

VirtuaLuma's primary user-facing deliverable is a standalone 3DS homebrew application packaged as a CIA and installed into AzaharPlus. It launches from the emulated HOME Menu like an ordinary application.

The project does not require the original Luma3DS archive, `boot.firm`, or CIA. VirtuaLuma is its own application and implementation.

## 2. Application layers

### A. 3DS application
- Native homebrew entry point built with devkitPro/devkitARM and libctru.
- Application-owned menu, diagnostics, settings, and About page.
- Clean lifecycle and exit behavior.
- CIA packaging with original metadata, icon, and banner assets.

### B. In-app diagnostics
- Query only interfaces available to an ordinary homebrew application.
- Clearly distinguish unavailable information from failed checks.
- Keep initial checks read-only.
- Export or display a compact diagnostic report where supported.

### C. Optional AzaharPlus cooperation
A normal CIA cannot automatically access emulator internals or gain privileged system permissions. Features requiring host-side access must be implemented through a separate, documented AzaharPlus integration and exposed to the app through a deliberate interface. This is optional and must not be confused with the app's own permissions.

The existing `integrations/azaharplus/` adapter is an early read-only research experiment, not a working app-to-emulator bridge.

## 3. Build pipeline

1. Compile the native app with devkitPro/devkitARM and libctru.
2. Produce ELF and 3DSX development artifacts.
3. Generate app metadata and banner assets with project-owned artwork.
4. Package the application as CIA with the appropriate homebrew tooling.
5. Install and test in AzaharPlus.
6. Keep toolchain versions and build steps reproducible.

No Nintendo firmware, keys, or commercial content are bundled.

## 4. First milestone

The first runnable milestone is a CIA that:
- installs in AzaharPlus;
- launches from HOME Menu;
- displays a VirtuaLuma title screen;
- offers a basic menu and diagnostics page;
- exits cleanly.

This milestone demonstrates an application launch, not Luma3DS feature parity.

## 5. Feature and permission boundaries

Luma3DS includes privileged firmware and system components. A normal homebrew CIA runs with ordinary application permissions and cannot reproduce all such behavior simply by being packaged as CIA.

Features will therefore be classified as:
- **App-level:** possible within ordinary homebrew permissions.
- **Host-assisted:** require a deliberate AzaharPlus-side implementation.
- **Out of scope:** require modifying physical-console firmware or distributing protected system material.

## 6. Licensing and independence

VirtuaLuma is an independent project. Public documentation may be used to understand behavior, but source reuse requires file-by-file license review and compliance with applicable terms. No upstream Luma3DS source is included at this stage.
