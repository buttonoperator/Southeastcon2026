# SoutheastCon 2027 Robot: Wiring Runner

An interactive, single-file wiring guide for the stock car robot: Teensy 4.1, Raspberry Pi 4, two
MDD10A drivers with four FIT0186 gearmotors, three servos, RPLIDAR C1 and a camera on a 3S LiPo.

### ▶ [Open the wiring runner](https://buttonoperator.github.io/Southeastcon2026/)

One HTML file, no run-time dependencies. To use it at the bench without a network, clone the repo and
open [`docs/index.html`](docs/index.html) directly.

- 26 steps in ten stages. Each stage ends in a measured check.
- Lights the pins for the current step. Selecting a pin traces its net across every part.
- Lists each wire with gauge, color, end connectors and cut length.
- Grades battery, 5 V, servo 5 V and 3.3 V readings against their limits.
- Shows a test sketch where a step needs one. Saves progress in the browser.

## Status

Wiring Rev C, CAD Rev F, 2026-12-18. Design from datasheets. Nothing has been built or tested.
The sketches pass a syntax check against stub headers and have not been run on hardware.

## Layout

| Path | Contents |
|---|---|
| `docs/index.html` | Built page. GitHub Pages serves the `docs` folder |
| `WIRING.md` | Plain-text wire list and pin map, generated |
| `firmware/` | Test sketches and `pins.h` |
| `src/template.html` | Page source: steps, parts and nets |
| `src/wires.json` | Wire runs |
| `build.py` | Checks the data and writes `docs/index.html` and `WIRING.md` |

Rebuild with `python build.py`. Python 3 only.

## License

MIT. See [LICENSE](LICENSE).
