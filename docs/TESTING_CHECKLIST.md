# VirtuaLuma integration test checklist

Use this checklist only after the patched AzaharPlus Android APK and VirtuaLuma CIA are available from successful GitHub Actions runs.

## Install the emulator build

1. Download the `azaharplus-android-virtualuma` artifact from the AzaharPlus Android integration workflow.
2. Extract the APK and install it. It uses the `relWithDebInfo` build type with the `.debug` application ID suffix, so it is intended to install alongside an existing AzaharPlus app.
3. Launch the patched AzaharPlus build once and confirm it opens normally.

## Install and launch VirtuaLuma

1. Download `virtualuma-3ds-homebrew` from a successful `build` workflow run.
2. Extract the archive and locate `virtualuma.cia`.
3. In the patched AzaharPlus build, use its CIA installation flow to install the app.
4. Launch VirtuaLuma from the emulated HOME Menu.
5. Open Diagnostics.

## Expected diagnostic results

- AzaharPlus bridge: CONNECTED.
- Protocol: 1.0.0.
- LayeredFS: available.
- Cheat engine: available.
- PLG_LDR: availability and runtime flags should match the host build state.

These capability labels indicate that the corresponding AzaharPlus subsystem is present in the host build. They do not mean that a mod or cheat is currently active for a specific title.

## Fallback test

Launch the same CIA in an unpatched AzaharPlus build. Diagnostics should show `AzaharPlus bridge: NOT DETECTED`; the app should remain usable as a standalone homebrew application.

## Report a test result

Record:
- AzaharPlus Android build/run identifier;
- Android device and OS version;
- whether the CIA installed and launched;
- the exact Diagnostics output;
- any crash or error text.

Do not report the host integration as runtime-verified until the patched emulator and CIA have both been launched successfully on a real test device.
