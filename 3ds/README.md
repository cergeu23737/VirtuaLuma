# 3DS application

This directory contains the first navigable VirtuaLuma homebrew application.

## Requirements

Install devkitPro with the devkitARM and 3DS development packages, including libctru. Follow the official devkitPro setup instructions for your operating system.

## Build

From this directory:

```sh
make
```

The devkitPro rules generate development outputs (ELF and 3DSX) under `build/`. The current CI pipeline does not yet produce a CIA.

## Controls

- **A** — open Diagnostics
- **X** — open About
- **B** — return to the home screen
- **START** — exit

The diagnostics page reports only checks available to the application itself. It does not imply privileged system access.

## CIA packaging

CIA packaging is intentionally a separate milestone. It requires valid application metadata, an SMDH/icon, a banner, and a correctly built NCCH/CXI before the CIA container can be assembled. Do not rename a 3DSX file to `.cia`; that does not create an installable CIA. See [the packaging plan](../docs/CIA_APPLICATION_PLAN.md).
