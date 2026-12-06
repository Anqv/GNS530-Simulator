# AGENT.md

Instructions for AI coding agents working on the **GNS530 Simulator Panel**
project. Read this before changing anything.

## What this project is

A hardware Garmin GNS530 replica for flight simulation:

- **Firmware** (Arduino Mega Pro Mini / ATmega2560) reads physical buttons,
  dual rotary encoders and volume knobs, and talks to Air Manager over USB using
  Sim Innovations' `si_message_port`.
- **Air Manager 5.3** runs two Lua scripts:
  - an **instrument** that displays the simulator's GNS530 as a video stream
    (X-Plane 12: `xpl/GNS530_1|2`, MSFS 2024: `fs2024/WT530`);
  - a **hardware function** that maps incoming firmware messages to
    `xpl_command` / `msfs_event` calls.
- **Raspberry Pi 4 + Air Manager Player 5.3** runs the instrument and the
  hardware function, owns the Arduino over USB, and drives the 5" display.

## Repository layout

```
arduino/
  GNS530/                       Reference copy of the Arduino sketch
    GNS530_SwitchBoard.ino      setup(), Timer1 1 ms tick, object wiring
    AirManagerMessage.cpp/.h    si_message_port wrapper (device: MEGA_2560, channel A)
    AMCodeDefinitions.h         message IDs sent to Air Manager  <-- contract
    buttonDefinitions.h         Arduino pin assignments
    dualRotaryEncoder.cpp/.h    dual/single rotary encoder + push button wrapper
    MyButton.cpp/.h             button table (14 buttons) + pin mapping
    timerSetup.h                Timer1 interval config
air-manager/
  instrument-logic.lua        video stream instrument (UUID d54d0d6f-...)
  hw-function-logic.lua       message -> simulator command mapping (UUID 1a0f1c97-...)
README.md                     User guide (Swedish)
```

The copies here mirror the real sources. The live sources are:

| Artifact | Live path |
| --- | --- |
| Instrument | `C:\Users\ander\Air Manager\instruments\OPEN_DIRECTORY\d54d0d6f-f1bf-4e12-0d3f-d787292fbb36\` |
| Hardware function | `C:\Users\ander\Air Manager\hw_functions\OPEN_DIRECTORY\1a0f1c97-7b4f-4d64-b818-b60d6a3dc895\` |
| Firmware | `C:\Users\ander\OneDrive\Documents\Arduino\GNS530_SwitchBoard\` |

If you change a live source, update the mirror here (and vice versa) so they do
not drift. Do not add the proprietary Air Manager `resources/` images to this
repo; only Lua and firmware text belong here.

## Data flow (do not break these contracts)

1. **Firmware -> Air Manager**: `message_id` (`uint16_t`) + `payload`
   (`uint8_t`). Buttons send `1` on press and `0` on release. Encoders send
   `1` clockwise and `-1` (as `uint8_t`) counter-clockwise.
2. **Air Manager -> simulator**: `xpl_command(...)` for X-Plane,
   `msfs_event(...)` for both MSFS 2020/2024.
3. **Simulator -> display**: `video_stream_add(key, 0, 0, 640, 480)`.

The **message ID contract** is the single most important invariant. IDs are
defined in `arduino/GNS530/AMCodeDefinitions.h` and consumed in
`air-manager/hw-function-logic.lua` (`new_message`). Any change must be made in
both places, and the README mapping tables must be updated.

| ID | Owner | Meaning |
| --- | --- | --- |
| 100 | COM/NAV | large/coarse knob step |
| 110 | COM/NAV | small/fine knob step |
| 120 | COM/NAV | knob push |
| 200 | GPS | right large knob step |
| 210 | GPS | right small knob step |
| 220 | GPS | right knob push |
| 300/310 | front | COM flip / NAV flip |
| 400-450 | front | CDI, OBS, MSG, FPL, VNAV, PROC |
| 500/510 | front | range up / range down |
| 520/530 | front | direct-to / menu |
| 540/550 | front | CLR (with long press) / ENT |
| 600/610 | volume | COM volume / NAV volume step |
| 620/630 | volume | COM volume push / NAV volume push |

Note: `AMCodeDefinitions.h` names the GPS IDs `..._INNER` (200) and
`..._OUTER` (210), but the Lua treats 200 as the **outer/large** knob and 210 as
the **inner/small** knob. This deliberate swap is documented around
`hw-function-logic.lua` line 51. Preserve current behaviour unless you
intentionally fix and re-test the wiring, and update docs if you do.

## Build / flash / verify

There is no automated test suite. Verify by compiling and by exercising the
panel.

### Firmware

1. Open `arduino/GNS530/GNS530_SwitchBoard.ino` in Arduino IDE 2.x.
2. Board: **Arduino Mega or Mega 2560** (ATmega2560).
3. Required libraries: `si_message_port`, `TimerInterrupt`, `Button`,
   `RotaryEncoder`, `Adafruit_TLC59711`, `Vector`.
4. Compile (Verify) before uploading. Upload to the Pro Mini over USB.
5. Serial debug runs at 115200 (see `GNS530_SwitchBoard.ino`).

### Air Manager

1. Copy the Lua back to the matching `OPEN_DIRECTORY` folder, or edit there.
2. Watch the Air Manager **console/log**; `new_message` prints `id` and
   `payload` for every event.
3. Confirm the instrument stream under **Development -> Video streams**.
4. Test each control in both simulators where applicable.

### Quick regression checklist

- [ ] Firmware compiles with no warnings that indicate overflow.
- [ ] Every button prints the expected ID and triggers the sim action.
- [ ] Knobs turn the right way and step the right field.
- [ ] Knob pushes work (COM/NAV, GPS cursor).
- [ ] CLR short press clears; long press (MSFS) clears whole entry.
- [ ] Video stream shows on the Pi for the active simulator.
- [ ] Backlight lights up at boot.

## Conventions

- Firmware: C++/Arduino. Match the existing style (2-space indent in `.ino`,
  tabs in some classes). Keep `#define`-based pin/code tables.
- Lua: Air Manager API, 4-space indent. Keep each `if id == ...` block explicit
  and symmetric between press and release.
- Do not add code comments beyond what already exists unless they explain a
  non-obvious contract. The user prefers minimal comments.
- Language: user-facing docs are **Swedish**; code identifiers are English.
- Never commit secrets, tokens or passwords. `.gitignore` covers the common
  cases.

## Known issues (fix these carefully, then update README)

1. **`Unit` is forced to 1**: `g_unit = 1` at the bottom of
   `air-manager/hw-function-logic.lua` overrides the `Unit` user property.
   Removing it enables unit 2 for X-Plane; MSFS events still lack unit numbers.
2. **CLR long press in MSFS 2024 uses `fs2020_event`**: change to
   `msfs_event` in the CLR timer (around `hw-function-logic.lua` line 234).
3. **Buffer overflow in `MyButton`**: `Button *sw[10]` but 14 buttons
   (`c_noOfButton = 14`, `buttonList[15]`). `sw` must be at least 15.
   This is a real memory-corruption bug; fix before adding more buttons.
4. **MSFS COM volume not implemented** (commented out). Implement with a
   `K:` event or RPN if required.
5. **`info.xml` metadata wrong** for the hardware function: it declares
   `compatibleXPL`/`compatibleFS2020` as `false` while the code supports both.
6. **Outdated on-screen warning** in the instrument says streaming only works
   in X-Plane 12. AM/AP 5.3 supports FS2024 texture streaming; update or gate
   the message correctly.
7. **RNG direction** maps `RNG_UP` -> `AS530_RNG_Dezoom` and `RNG_DOWN` ->
   `AS530_RNG_Zoom`. Verify against the aircraft before changing.

## Git / release

- Default branch: `main`.
- Commit messages: short, imperative, e.g. `Fix MSFS CLR long press event`.
- Only commit when explicitly asked. Never force-push or rewrite history.
- Do not commit `resources/`, build output, `.hex`/`.bin`, or credentials.

## Reference

- Air Manager 5 docs: <https://docs.siminnovations.com/air_manager_5/>
- Video streams API: <https://docs.siminnovations.com/development/api/nodes/video_stream/video_stream_add/>
- `msfs_event`: <https://docs.siminnovations.com/development/api/msfs/msfs_event/>
- Flight Sim plugins: <https://wiki.siminnovations.com/index.php/Flight_Simulator_Plugins_Installation>
