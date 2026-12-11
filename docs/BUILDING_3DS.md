# Building the VirtuaLuma 3DS application

## Toolchain

Use the official devkitPro environment with devkitARM and the 3DS development packages (including libctru). The CI workflow uses the published `devkitpro/devkitarm:20260610` container image.

## Local development build

From the repository root:

```sh
cd 3ds
make
```

Expected outputs in `3ds/`:

- `virtualuma.elf` — linked executable for debugging.
- `virtualuma.3dsx` — Homebrew Launcher development build.
- `virtualuma.smdh` — application metadata and icon.

## Local CIA build

The CIA target also needs Python 3, `makerom`, and `bannertool` available on PATH:

```sh
python3 meta/generate_assets.py
make cia
```

This creates `virtualuma.cia` and `virtualuma.bnr` alongside the development outputs.

The build pipeline pins makerom v0.18.3 and bannertool v1.2.2 and verifies the downloaded archives using SHA-256 before executing them. The generated artwork and short chime are original project assets, created by the standard-library script in `meta/`.

## CI build

Every push and pull request runs two jobs:
1. The standalone CMake diagnostics build and tests.
2. The native 3DS build and CIA packaging using devkitPro.

The 3DS job verifies the CIA, 3DSX, ELF, SMDH, and BNR files, then uploads them as the `virtualuma-3ds-homebrew` workflow artifact.

## Permission boundary

The CIA uses a project-owned RSF profile. It requests only the services needed for application lifecycle, graphics, and input. Privileged Backdoor and ControlProcessMemory SVCs are deliberately not requested. A successful CIA build does not demonstrate Luma3DS-level capabilities.

## Testing status

- [x] Build ELF, 3DSX, and SMDH in CI.
- [x] Generate banner and banner audio.
- [x] Package a CIA in CI.
- [ ] Install the CIA in AzaharPlus.
- [ ] Launch from the emulated HOME Menu.
- [ ] Verify both screens, controls, diagnostics page, and clean exit.

CIA installation and launch remain unverified until an emulator test is performed.
