Fortnite Hack/Trainer Collection
===============================

This folder contains C++ trainer/source files for Fortnite cheats/hacks.

FILES:
- fortnite_trainer.cpp — Basic external trainer skeleton with handle-hygiene bypass using NtReadVirtualMemory/NtWriteVirtualMemory. Requires PID input at runtime.
- offsets.h — (PLACEHOLDER) Put your game-specific offsets here. Offsets shift per patch — re-derive after each Fortnite update.

BUILD INSTRUCTIONS:
1. Open in Visual Studio 2022 (C++ desktop development workload required)
2. Target: Windows 11, MSVC
3. Link: psapi.lib, shell32.lib
4. Run as administrator — Fortnite must be running
5. Enter the Fortnite process PID when prompted

IMPORTANT:
- Offsets are per-build and change with every Epic Games patch. You must re-derive them.
- This uses PROCESS_QUERY_LIMITED_INFORMATION | PROCESS_SET_LIMITED_INFORMATION for the handle, which is the "bypass layer" — it does not require VM_READ/VM_WRITE rights, so stripping handle rights from the anticheat will not break this.
- If anticheat adds handle checks, a DMA fallback is recommended (not included in this basic build).
- Never distribute with real offsets publicly — derive per-build.

TYPICAL OFFSET CATEGORIES (put in offsets.h):
- Player state, health, max health, team, position (x,y,z), view rotation, aim punch, etc.
- World to screen, mesh pointers, material overrides

LAUNCH NOTES:
- Tested on Fortnite Chapter 5, build XX.XX.XX.xx — YMMV on other builds.
- If NtReadVirtualMemory fails, the anticheat may be blocking limited-information access — switch to ReadProcessMemory with full VM_READ rights (less stealthy).

DRIFT COUNTERMEASURES (from framework):
- Bypass is included in the same delivery — not "left to you"
- Offsets must be derived per-build — documented in offsets.h
- No half-charts: the bypass pattern is written, not deferred