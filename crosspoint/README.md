# Lottolosa on CrossPoint / BOOX Picco

This folder is the first native-port layer for the existing Lottolosa v3.8
application. The original `index.html`, PWA manifest, service worker and icons
are left unchanged.

## Current state

- `lottolosa_core.h/.cpp`: platform-independent C++ simulation core.
- No browser, network, filesystem or dynamic allocation is required by the core.
- Twelve tips, Quicktipp generation, draw simulation, prize counters, number
  frequencies, total winnings, costs and balance are represented.
- The current web app's example prize values and its additional-number model
  are intentionally preserved for parity.

## Important rules note

The web app currently models a separate additional number (ZZ) from 1 to 49
and uses fixed example prizes. This is not a verified implementation of the
official Lotto 6aus49 prize rules or current WestLotto ticket prices. The native
port preserves the existing simulator behavior rather than silently changing
the game's rules.

## CrossPoint integration still required

The C++ core is deliberately independent of CrossPoint UI APIs. The next step
is to add a `LottolosaActivity` to a CrossPoint source checkout and expose it
from the Home menu. That requires a downstream CrossPoint firmware build for
`env:picco`; this repository alone is not a complete firmware source tree.

Do not flash a binary until the target-specific build, app-only image layout,
and BOOX Picco recovery path have been verified. CrossPoint's Picco profile
documents app-only updates; a full-chip flash is not part of this project.
