# Roadmap

**Current phase:** 3 — guest-to-host bridge prototype.

## Phase 0 — Project foundation
- [x] Create repository overview and initial architecture notes.
- [x] Define project scope and non-goals.
- [x] Record the AzaharPlus feasibility research.
- [x] Define diagnostic report format and schema.

## Phase 1 — CIA application foundation
- [x] Decide on an installable CIA application as the primary user-facing product.
- [x] Add a native libctru application entry point.
- [x] Add a dual-screen menu with Diagnostics and About pages.
- [x] Add a devkitPro Makefile and automated 3DS build.
- [x] Generate original icon, banner artwork, and banner audio.
- [x] Add a least-privilege RSF profile for the normal homebrew app.
- [x] Add pinned makerom and bannertool installation to CI with SHA-256 verification.
- [x] Produce and verify a CIA in GitHub Actions.
- [ ] Install and launch the CIA in AzaharPlus.
- [ ] Test menu controls and exit behavior in the emulator.

## Phase 2 — First application features
- [x] Add an in-app diagnostics page for basic application state.
- [x] Add an About page.
- [x] Add clean exit behavior.
- [x] Add guest-side detection of the optional AzaharPlus host bridge.
- [x] Display bridge protocol and capability information.
- [ ] Add persistent local preferences.
- [ ] Add screenshots and a reproducible emulator test checklist.

## Phase 3 — Guest-to-host bridge and compatibility research
- [x] Audit selected Luma3DS components against AzaharPlus source.
- [x] Identify the existing AzaharPlus PLG_LDR implementation.
- [x] Define a shared C/C++ IPC protocol.
- [x] Implement the guest-visible `vlu:U` HLE service.
- [x] Implement the CIA-side IPC client.
- [x] Expose read-only PLG_LDR status through the bridge.
- [x] Add a helper to apply the AzaharPlus source patch.
- [x] Add CI that checks the patch against the current AzaharPlus branch.
- [ ] Compile the host integration against a pinned AzaharPlus revision.
- [ ] Install and run the CIA in the patched AzaharPlus build.
- [ ] Test fallback behavior in an unpatched build.

## Phase 4 — Expanded Luma-inspired features
- [ ] Build a reproducible homebrew compatibility test matrix.
- [ ] Expose additional existing AzaharPlus capabilities through reviewed read-only commands.
- [ ] Evaluate host-side overlay UI inspired by Rosalina.
- [ ] Evaluate per-title settings and compatibility controls.
- [ ] Publish compatibility reports for tested homebrew.

## Release policy

No compatibility percentage is promised. A feature is considered supported only after it has reproducible tests on a named AzaharPlus version and platform. A normal CIA app must not be described as having privileged Luma3DS capabilities unless those capabilities are separately implemented and verified.
