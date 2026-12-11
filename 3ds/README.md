# 3DS application scaffold

This directory contains the first native 3DS homebrew application entry point.

## Requirements

- devkitPro with devkitARM
- libctru
- AzaharPlus for emulator testing

## Build

From this directory, run:

```sh
make
```

The devkitPro 3DS rules produce development artifacts such as the ELF and 3DSX. The installable CIA packaging step is being prepared separately; see [CIA_APPLICATION_PLAN.md](../docs/CIA_APPLICATION_PLAN.md).

The initial application is intentionally simple: it displays the VirtuaLuma title and exits when START is pressed. It does not need or load Luma3DS files.
