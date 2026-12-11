# Roadmap

**Current phase:** 3 — first native 3DS application shell.

## Phase 0 — Project foundation
- [x] Create repository overview and initial architecture notes.
- [x] Define project scope and non-goals.
- [x] Record the AzaharPlus feasibility research.
- [x] Define diagnostic report format and schema.

## Phase 1 — CIA application foundation
- [x] Decide on an installable CIA application as the primary user-facing product.
- [x] Add a minimal libctru application entry point.
- [x] Add a devkitPro Makefile scaffold.
- [ ] Verify ELF and 3DSX builds with devkitPro.
- [ ] Add original app icon, banner, and metadata.
- [ ] Add a reproducible CIA packaging step using bannertool and makerom.
- [ ] Install and launch the CIA in AzaharPlus.

**Exit criteria:** VirtuaLuma installs and launches from the emulated HOME Menu without requiring Luma3DS files.

## Phase 2 — First application features
- [ ] Build a simple VirtuaLuma menu.
- [ ] Add an in-app diagnostics page using ordinary homebrew-accessible interfaces.
- [ ] Add an About/version page.
- [ ] Add local preferences and clean exit behavior.
- [ ] Add screenshots and a reproducible test checklist.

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

No release date or compatibility percentage is promised. A feature is considered supported only after it has reproducible tests on a named AzaharPlus version and platform. A normal CIA app must not be described as having privileged Luma3DS capabilities unless those capabilities are separately implemented and verified.
