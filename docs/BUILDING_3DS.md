# Building the VirtuaLuma 3DS application

## Toolchain

Use the official devkitPro environment with devkitARM and the 3DS development packages (including libctru). The CI workflow uses the published `devkitpro/devkitarm` container image.

## Local build

From the repository root:

```sh
cd 3ds
make
```

Expected outputs in `3ds/`:

- `virtualuma.elf` — linked executable for debugging.
- `virtualuma.3dsx` — Homebrew Launcher development build.
- `virtualuma.smdh` — application metadata/icon data.

The build directory contains intermediate object files and dependency files.

## CI build

Every push and pull request runs two jobs:
1. The standalone CMake diagnostics build and tests.
2. The native 3DS homebrew build using devkitPro.

The 3DS job verifies that all three output files exist and uploads them as the `virtualuma-3ds-homebrew` workflow artifact. This artifact is a development build, **not a CIA installer**.

## CIA status

The CIA packaging stage is not enabled yet. A correct CIA needs an application NCCH/CXI, valid metadata, and banner assets; a 3DSX file must not simply be renamed to `.cia`. The packaging process will be added only after the build inputs and packaging tools are pinned and validated.

## Testing

The current build can be tested as a 3DSX in a compatible homebrew environment. CIA installation and launch from AzaharPlus remain separate acceptance tests and are not yet claimed as working.
