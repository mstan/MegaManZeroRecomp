# MegaManZeroRecomp — Mega Man Zero, recompiled

> _This recompilation is a **byproduct of developing
> [gbarecomp](https://github.com/mstan/gbarecomp)** — the games are the proving ground, the framework is the goal.
> **These are in-development previews, not finished ports — expect rough
> edges**, and depth will keep landing over months, not days. My time for any
> one title is limited, so I ask for your patience. Contributions are welcome —
> testing, issues, and PRs to the game or framework all help and will
> accelerate this game's polish. More on the why at:
> [Recomp + AI: 5 Months Later »](https://1379.tech/recomp-ai-5-months-later/)_

Static recompilation of **Mega Man Zero** (Game Boy Advance) to native PC,
built on the [`gbarecomp`](https://github.com/mstan/gbarecomp) framework.

> **Status — playable static-first bring-up (v0.0.2)**
>
> Mega Man Zero boots through the real GBA BIOS, reaches gameplay, has working
> controls, audio, and persistent SRAM, and is comfortable to play in the
> normal windowed runner. Tested routes through the opening mission have full
> static coverage. The entire game has not been exhaustively proven static:
> an uncovered target falls back to the instruction interpreter, is reported,
> and can be folded into a later static corpus.

## Screenshots

| Opening mission | Active gameplay |
|---|---|
| ![Zero and the Resistance in the opening mission](docs/screenshots/mmz-opening.png) | ![Zero fighting through the opening stage](docs/screenshots/mmz-gameplay.png) |

Both images were captured from strict native/LLE verification runs.

## What is recompiled

The original ROM's ARM7TDMI ARM/Thumb code is translated into native C++ ahead
of time. The real GBA BIOS is also recompiled and executed through the LLE path;
BIOS HLE is an optional convenience and is not used to establish correctness.
The `gbarecomp` runtime models the PPU, APU, DMA, timers, interrupts, cartridge
SRAM, input, and other hardware-facing behavior.

This is not a decompilation or a source port. No game source, ROM data, or BIOS
image is included in this repository or its releases.

## ROM identity

| Target | Game | Region/revision | SHA-1 |
|---|---|---|---|
| `MegaManZeroRecomp` | Mega Man Zero | USA, revision 0 | `193b14120119162518a73c70876f0b8bffdbd96e` |

The runtime hash-gates the ROM before execution.

## Quick start

1. Download `MegaManZeroRecomp-windows-x64-v0.0.6.zip` from
   [Releases](../../releases) and extract the whole folder.
2. Run `MegaManZeroRecomp.exe`.
3. Select your own legally obtained Mega Man Zero (USA) ROM and GBA BIOS dump
   when prompted. Their paths are cached for future launches.
4. Play. SRAM saves, save states, and native coverage caches stay beside the
   extracted runner.

The BIOS boot logo and chime are skipped by default so launching goes straight
into the game. This is the boot handoff only: SWIs are still serviced by the
recompiled real BIOS (LLE), which remains the correctness oracle. A GBA BIOS
dump is still required. To restore the authentic boot animation, set

```toml
[bios]
skip_intro = false
```

or launch with `MegaManZeroRecomp.exe --no-bios-skip-intro`.

## Mods

The launcher's **Mods** page lists game-owned enhancements. Mega Man Zero ships
one, enabled by default:

- **Adaptive Widescreen** (Display) — expand supported stage scenes from
  240x160 up to 480x160, following the live window or fullscreen aspect ratio.
  See [Experimental extended view](#experimental-extended-view) for exactly what
  this does and what it does not guarantee.

Enabling it there is authoritative over the `--resize-view` / `[video]` inputs.
User-installed `.gbamod` archives join the same catalog.

## Controls

| GBA input | Keyboard |
|---|---|
| D-Pad | Arrow keys |
| A | X |
| B | Z |
| L | C |
| R | V |
| Start | Enter |
| Select | Right Shift |
| Fast-forward | Hold Tab |

Save states use **Shift+F1–F9** to save and **F1–F9** to load.

## Experimental extended view

The **Adaptive Widescreen** mod is enabled by default; disable it on the
**Mods** page for the faithful 240x160 view. Widescreen supports two
policies: a fixed logical width, or an adaptive width that follows the live
window aspect ratio.

For a fixed width, create a `game.toml` beside the executable:

```toml
[video]
view_width = 288
```

For a one-off launch, use `MegaManZeroRecomp.exe --view-width 288`. The
`GBARECOMP_VIEW_WIDTH` environment variable is also supported and has the
highest priority. Set the width back to `240` to restore faithful presentation.

For adaptive resizing, use `MegaManZeroRecomp.exe --resize-view` or set:

```toml
[video]
resize_view = true
```

Without a fixed width, the window opens at the native 3:2 size. Combining
adaptive mode with `view_width` uses that width as the initial window aspect,
then live resizing continuously adjusts the logical framebuffer from 240 up to
480 pixels while retaining the 160-line height. The launcher Aspect ratio row
provides this initial width. Adaptive fullscreen instead follows the display
and ignores the saved fixed aspect for that launch.

Fixed widths from 240 through 480 are accepted; height remains 160 and a
resized window preserves the selected logical aspect ratio. Tile-aligned
288x160 remains the recommended fixed target.
The 384x160 view is a progressive-validation target, while exact-2x 480x160 is
a research mode that can reveal authored scenery and encounter assumptions far
beyond the original camera. Both still require whole-game route coverage.

The enhancement executes Mega Man Zero's original guest full-reload and
incremental background streamers at shifted margin positions and keeps their
generated tilemaps in presentation-only caches. It widens all twelve original
guest OAM clipping paths through reviewed ROM-literal overrides and extends OBJ
X interpretation only in the wide PPU path. The original stage spawn manager
also scans its original spawn table with tile-quantized horizontal activation
bounds extended by the selected view width; entity creation, flags, and culling
remain guest LLE. During active gameplay, Zero's authentic BG0 HUD is anchored
to the extended left content edge and a boss gauge is anchored to the right;
menus and faithful 240x160 presentation remain unchanged. The authentic live
maps, CPU state, timing state, and world-layer center are preserved: synthetic
guest writes are journaled and rolled back, device writes are suppressed, and
stack use is canary-checked.
Margin caches invalidate after save-state loads, authentic full reloads, and
coordinate discontinuities, then re-seed from subsequent guest streamers.
Unsupported PPU layouts, non-uniform window
effects, inactive stage scenes, stage-behavior transitions, camera bounds, and
authored outer-map edges fail closed to black margins.

This remains experimental rather than a whole-game widescreen guarantee.
The common stage activation window is extended, but entity-specific creation
and deletion rules, scripted encounters, and the 128-entry OAM budget remain
authentic and may still expose game-specific pop-in under wider or untested
routes. Use 240x160 for the faithful view and 288x160 for the recommended
enhanced view. Treat 384x160 as progressive validation and 480x160 as an
exact-2x diagnostic, not as whole-game-supported modes.

Known v0.0.2 limitation: loading a save state while widescreen is active can
temporarily leave the extended presentation caches out of sync. A normal room
reload (including dying and choosing Retry) rebuilds them correctly. SRAM saves
and faithful 240x160 presentation are unaffected.

## Native execution

Current source uses the shared engine's native default. The named `qa-stop`
build makes a missing execution target stop visibly; LLE is a separate named
build. The bring-up results below describe earlier route-specific checks and
do not establish whole-game coverage for every later build.

## Verified bring-up evidence

The committed corpus contains 10,885 ARM/Thumb functions, four observed
code-copy mappings, 33 bounded callback/jump-table declarations, and 92 exact
interior resume aliases (including three bounded, reviewed IRQ-resume spans).
These deterministic LLE campaigns pass with zero
dispatch misses, interpreted instructions, healed/cache code, unmapped bus
accesses, or unhandled I/O accesses:

| Profile | Frames | Route covered |
|---|---:|---|
| `campaign` | 30,000 | Reset through the opening mission |
| `campaign-combat` | 60,000 | Sustained movement, attacks, jumps, and dashes |
| `campaign-traverse` | 60,000 | Broad opening-stage traversal and callbacks |
| `campaign-safe` | 30,000 | Lower-risk route to the Golem sequence |
| `campaign-clear` | 30,000 | Golem trigger, Z-Saber grant, and weapon callback |

The cartridge SRAM model starts blank at `0xFF`, supports byte writes and
mirroring, and persists atomically. Strict verification uses a fresh
profile-specific save so previous play cannot hide missing initialization.

### Independent oracle checks

An isolated NanoBoyAdvance run with MP2K HLE disabled, a real BIOS, and blank
SRAM replays the same hardware input. Native frame 14,999 and oracle frame
15,000 are pixel-identical; the one-frame offset is a presentation-boundary
phase difference. The combat route remains exact through native frame 9,558,
after which nearby-frame matching isolates a late animated-sprite/projectile
timing residual. The world/background remains exact in the measured late
combat pair. Those residuals are documented rather than represented as full
all-frame visual parity.

The campaign also exercises a 0x24-byte position-independent routine copied
from ROM `0x080C8900` to overlapping IWRAM/stack placements. The recompiler's
`source_addr` metadata decodes that observed LLE pattern from its ROM source
while retaining runtime relocation; it is not a claim of arbitrary dynamic
code relocation.

## Building from source

Initialize the pinned engine, front end and their nested dependencies:

```sh
git clone --recurse-submodules https://github.com/mstan/MegaManZeroRecomp.git
cd MegaManZeroRecomp
```

Use Python 3.11+, CMake, Ninja, a C++20 compiler and SDL2/OpenGL development
libraries. Windows builds use the MSYS2 MinGW64 toolchain. The engine's shared
entry point validates the original inputs and pins, then generates guest code
inside the build tree and builds the title:

```sh
python gbarecomp/tools/consumer_build.py --project-root . --rom <original.gba> --bios <gba_bios.bin> --build-dir build --profile quick --jobs 2
```

Supply the supported original ROM listed in `baserom.md` or the title config.
The original file remains unchanged. The engine selects its native execution
and rendering paths by default; LLE is a separate named engine build.

To create a distributable from the default branch, use the shared release
build and packager:

```sh
python gbarecomp/tools/consumer_build.py --project-root . --rom <original.gba> --bios <gba_bios.bin> --build-dir build-release --profile release --package --jobs 2
```

Packaging checks the release profile and stages the shared runtime, front end,
licenses and title-owned data described by `release.json`. Original inputs,
ROM-derived source, saves, caches and local paths stay out of the package.



## License

For this project's code covered by the [PolyForm Noncommercial License](LICENSE),
[PERMISSIONS.md](PERMISSIONS.md) grants standing permission for voluntary
donations, sponsorships, and advertising revenue, including support for broader
development initiatives. Payment must not buy access to the software, games
built with it, or their updates, features, or game content, including early access.

Matthew Stanley has authority from the relevant copyright holders to grant
these permissions for the project's PolyForm-covered code. Third-party
components and code explicitly licensed under other terms retain those terms.

PolyForm Noncommercial 1.0.0 — see [`LICENSE`](LICENSE). Third-party
components retain their own licenses.

## Legal

Mega Man Zero and related names are trademarks of Capcom. This unaffiliated,
non-commercial preservation and research project contains no copyrighted ROM
or BIOS image. You must supply your own legally obtained dumps. The
`gbarecomp` framework is maintained and licensed separately in its own
repository; third-party components retain their respective licenses.

---

<p align="center">
  <sub><b>R.A.I.D. — Retro AI Development</b> · a Discord for AI-assisted retro reverse-engineering, decomp &amp; recomp</sub>
</p>

<p align="center">
  <a href="https://discord.gg/Ad9BwSzctP">Join the Retro AI Development (R.A.I.D.) Discord</a>
</p>
