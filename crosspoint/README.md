# Lottolosa on CrossPoint / BOOX Picco

This folder contains a native C++ simulation core and a CrossPoint downstream
integration patch. The original Lottolosa PWA files remain untouched.

## Native menu integration

The workflow checks out the CrossPoint `develop` branch with submodules,
copies the native Lottolosa activity into `src/activities/lottolosa`, adds a
"Lottolosa" entry after Settings in the Home menu, and builds the Picco profile
(`pio run -e picco`).

Controls in this first native screen:
- Up: generate twelve new Quicktipp rows.
- Down: cycle 1, 10, 20 or 50 years (52 draws/year).
- Confirm: run the selected offline simulation.
- Back: return to CrossPoint.

## Current limitations

This is an initial native port, not feature parity with every element of the
web UI. The web app's current prize values and cost model are carried over.
The first screen shows the twelve tips and aggregate results; the frequent
number display and the "until six" mode still need a later UI pass.

The build workflow is configured but has not yet been run. No firmware image
is considered tested or safe to flash until GitHub Actions succeeds and the
Picco-specific app-only update image and recovery procedure are checked.
Do not flash a full-chip image or overwrite the vendor bootloader/NVS.
