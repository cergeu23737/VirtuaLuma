# Roadmap

**Current phase:** 3 — first CIA application prototype.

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

**Exit criteria:** VirtuaLuma installs and launches from the emulated HOME Menu without requiring Luma3DS files.

## Phase 2 — First application features
- [x] Add an in-app diagnostics page for basic application state.
- [x] Add an About page.
- [x] Add clean exit behavior.
- [ ] Add persistent local preferences.
- [ ] Add more useful, verifiable diagnostics.
- [ ] Add screenshots and a reproducible emulator test checklist.

**Exit criteria:** a user can launch the app, navigate its pages, view diagnostics, and exit cleanly.

## Phase 3 — Compatibility research
- [ ] Create a homebrew compatibility test format.
- [ ] Build a small reproducible test matrix.
- [ ] Separate app-level diagnostics from emulator-side capabilities.
- [ ] Identify which proposed features require AzaharPlus cooperation.
- [ ] Pin the AzaharPlus revision before testing the optional host adapter.

## Phase 4 — Expanded features
- [ ] Add carefully scoped compatibility checks.
- [ ] Evaluate optional emulator-side integration for features unavailable to ordinary apps.
- [ ] Design a settings interface inspired by the usability of Rosalina.
- [ ] Publish compatibility reports for tested homebrew.

## Release policy

No compatibility percentage is promised. A feature is considered supported only after it has reproducible tests on a named AzaharPlus version and platform. A normal CIA app must not be described as having privileged Luma3DS capabilities unless those capabilities are separately implemented and verified.
