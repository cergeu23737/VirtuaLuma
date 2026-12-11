# Roadmap

**Current phase:** 3 — minimal prototype and first in-process adapter source.

## Phase 0 — Documentation
- [x] Create project repository overview.
- [x] Record initial architecture proposal.
- [x] Define project scope and non-goals.
- [ ] Add contribution and issue templates.
- [x] Record the exact AzaharPlus repository URL and source revision under review.

## Phase 1 — AzaharPlus feasibility audit
- [x] Inspect the target emulator source tree.
- [x] Identify system-service dispatch and registration.
- [x] Identify process and filesystem abstractions.
- [x] Identify configuration and UI extension points.
- [x] Publish a source-linked feasibility report (`docs/AZAHARPLUS_AUDIT.md`).

**Exit criteria:** the team can name the exact integration points and explain which proposed features are technically feasible.

## Phase 2 — Compatibility specification
- [ ] Create a homebrew compatibility test format.
- [ ] Build a small, reproducible test matrix.
- [ ] Separate missing services from unrelated application failures.
- [ ] Define the first narrowly scoped compatibility target.

**Exit criteria:** one documented compatibility gap can be reproduced with a test.

## Phase 3 — Minimal prototype
- [x] Create a standalone C++17 diagnostic CLI scaffold.
- [x] Add JSON report output and version/help commands.
- [x] Add a built-in self-test and CTest registration.
- [x] Define a read-only runtime adapter contract.
- [x] Add a standalone adapter that explicitly reports no emulator connection.
- [x] Add a GitHub Actions CMake build and CTest workflow.
- [x] Define a versioned JSON diagnostic report contract, schema, and example.
- [x] Implement the first AzaharPlus in-process adapter source using read-only named-port lookups.
- [x] Add an optional CMake integration fragment for `citra_core`.
- [ ] Wire adapter initialization into a verified AzaharPlus frontend lifecycle point.
- [ ] Build and test the integrated adapter inside AzaharPlus on desktop and Android.

**Exit criteria:** a prototype demonstrates a measurable, repeatable improvement.

## Phase 4 — Expanded features
- [ ] Evaluate additional service adapters.
- [ ] Design a virtual settings interface.
- [ ] Evaluate a diagnostics overlay.
- [ ] Publish compatibility reports for tested homebrew.

## Release policy

No release date or compatibility percentage is promised. A feature is considered supported only after it has reproducible tests on a named AzaharPlus version and platform.
