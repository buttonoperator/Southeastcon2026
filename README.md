# SoutheastCon 2027 Robot: Wiring Guide

A step-by-step wiring guide for the stock car robot: Teensy 4.1, Raspberry Pi 4, two
MDD10A drivers with four FIT0186 gearmotors, three servos, RPLIDAR C1 and a camera on a 3S LiPo.

### ▶ [Open the wiring guide](https://buttonoperator.github.io/Southeastcon2026/)

One HTML file, no run-time dependencies. To use it at the bench without a network, clone the repo and
open [`docs/index.html`](docs/index.html) directly.

- **Build:** 26 steps in order, five of them optional (start button, battery sense, tire sensors, IMU).
  Each step lists its connections as from → to rows in the real wire colors, with the cut length and gauge,
  a box to tick per wire, and a pass/fail check with the readings to take.
- **Pinout:** Teensy 4.1, 74LVC245, MDD10A and Pi header, every used pin labelled.
- **Wires:** all 44 runs in build order, with totals per gauge.
- **Parts, Power, Code, Help:** order status, the power tree with rail limits, the test sketches, and fixes for common faults.

Progress, ticks and readings are saved in your browser.

## Status

Wiring Rev C, CAD Rev F, 2026-12-18. Design from datasheets. Nothing has been built or tested.
The sketches pass a syntax check against stub headers and have not been run on hardware.

## Layout

| Path | Contents |
|---|---|
| `docs/index.html` | Built page. GitHub Pages serves the `docs` folder |
| `WIRING.md` | Plain-text wire list, steps and parts, generated |
| `firmware/` | Test sketches and `pins.h` |
| `src/steps.json` | Build steps and every connection |
| `src/parts.json` | Parts and their pin names |
| `src/wires.json` | Wire runs: length, gauge, colors, ends |
| `src/template.html` | The page |
| `build.py` | Checks every wire, pin and pins.h against the steps, then writes `docs/index.html` and `WIRING.md` |

Rebuild with `python build.py`. Python 3 only.

## License

MIT. See [LICENSE](LICENSE).
