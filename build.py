#!/usr/bin/env python3
"""Check the wiring data and build docs/index.html and WIRING.md.

    python build.py

Python 3 only. Sources:
    src/parts.json     parts and their pin names
    src/steps.json     build steps, each with its connections
    src/wires.json     wire runs: [id, from, to, cut mm, AWG, colors, conductors, end at from, end at to]
    src/template.html  the page
    firmware/          test sketches, inlined into the page
"""
import json
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
COLORS = {"red", "black", "orange", "yellow", "blue", "green", "white", "purple", "brown", "gray",
          "res", "cap", "usb", "ribbon"}


def load(name):
    return json.loads((ROOT / "src" / name).read_text(encoding="utf-8"))


def check(parts, data, wires, code, html):
    errors = []
    steps = data["steps"]
    ids = [s["id"] for s in steps]
    for i in set(ids):
        if ids.count(i) > 1:
            errors.append(f"step id {i} repeats")

    names = [w[0] for w in wires]
    used = {}
    for s in steps:
        for c in s["conn"]:
            if len(c) not in (6, 7):
                errors.append(f"{s['id']}: connection {c} needs 6 or 7 fields")
                continue
            for ref, pin in ((c[0], c[1]), (c[2], c[3])):
                if ref not in parts:
                    errors.append(f"{s['id']}: unknown part {ref}")
                elif pin not in parts[ref]["pins"]:
                    errors.append(f"{s['id']}: {ref} has no pin '{pin}'")
                elif parts[ref].get("opt") and not s.get("opt"):
                    errors.append(f"{s['id']}: optional part {ref} in a required step")
            if c[4] not in COLORS:
                errors.append(f"{s['id']}: unknown color {c[4]}")
            if c[4] in ("res", "cap") and len(c) != 7:
                errors.append(f"{s['id']}: {c[4]} needs a label")
            if c[5]:
                if c[5] not in names:
                    errors.append(f"{s['id']}: wire {c[5]} is not in wires.json")
                used.setdefault(c[5], set()).add(s["id"])
        for f in s.get("code", []):
            if f not in code:
                errors.append(f"{s['id']}: missing firmware/{f}")
        for m in s.get("meas", []):
            if not m[2] < m[3]:
                errors.append(f"{s['id']}: reading {m[0]} has limits out of order")
    keys = [m[0] for s in steps for m in s.get("meas", [])]
    for k in set(keys):
        if keys.count(k) > 1:
            errors.append(f"reading key {k} repeats")

    for n in names:
        if names.count(n) > 1:
            errors.append(f"wire {n} repeats in wires.json")
        if n not in used:
            errors.append(f"wire {n} is not used by any step")
        elif len(used[n]) > 1:
            errors.append(f"wire {n} is used by steps {sorted(used[n])}")
    for s in steps:
        for c in s["conn"]:
            if c[5] in names:
                w = wires[names.index(c[5])]
                n = sum(1 for x in s["conn"] if x[5] == c[5])
                if n != w[6] and c[4] not in ("usb", "ribbon", "res"):
                    errors.append(f"{s['id']}: wire {c[5]} has {n} rows but {w[6]} conductors")
                    break

    # every Teensy pin a step touches has a label on the pinout, and every labelled pin is used
    pinfn = set(re.findall(r'"([0-9A-Z.]+)":\["', html[html.index("var PINFN"):html.index("var GCOL")]))
    a1 = {c[1] for s in steps for c in s["conn"] if c[0] == "A1"} | {c[3] for s in steps for c in s["conn"] if c[2] == "A1"}
    a1 -= {"micro-USB"}
    for p in sorted(a1 - pinfn):
        errors.append(f"Teensy pin {p} is wired but has no pinout label")
    for p in sorted(pinfn - a1 - {"VIN", "13"}):
        errors.append(f"Teensy pin {p} has a pinout label but no connection")

    # pins.h agrees with the steps
    pins_h = code.get("pins.h", "")
    def arr(name):
        m = re.search(name + r"\[4\]\s*=\s*\{([^}]*)\}", pins_h)
        return [x.strip() for x in m.group(1).split(",")] if m else []
    expect = {"PIN_PWM": ["6", "9", "36", "37"], "PIN_DIR": ["8", "10", "35", "38"],
              "PIN_ENC_A": ["2", "4", "0", "30"], "PIN_ENC_B": ["3", "33", "1", "31"]}
    for k, v in expect.items():
        if arr(k) != v:
            errors.append(f"pins.h {k} is {arr(k)}, expected {v}")
    return errors


def main() -> int:
    parts, data, wires = load("parts.json"), load("steps.json"), load("wires.json")
    code = {p.name: p.read_text(encoding="utf-8") for p in sorted((ROOT / "firmware").iterdir())
            if p.suffix in (".ino", ".h")}
    html = (ROOT / "src/template.html").read_text(encoding="utf-8")

    errors = check(parts, data, wires, code, html)
    if errors:
        print("\n".join("build: " + e for e in errors))
        return 1

    def js(o):
        return json.dumps(o, ensure_ascii=False).replace("</", "<\\/")

    for mark, value in (("/*__PARTS__*/{}", js(parts)), ("/*__STEPS__*/{}", js(data)),
                        ("/*__WIRES__*/[]", js(wires)), ("/*__CODE__*/{}", js(code))):
        if html.count(mark) != 1:
            print("build: marker missing:", mark)
            return 1
        html = html.replace(mark, value)
    (ROOT / "docs").mkdir(exist_ok=True)
    (ROOT / "docs/index.html").write_text(html, encoding="utf-8")

    step_of = {c[5]: s for s in data["steps"] for c in s["conn"] if c[5]}
    md = ["# Robot Wiring Sheet", "",
          "Wiring Rev C, CAD Rev F. Generated by build.py from src/. Do not edit by hand.",
          "Design from datasheets, not yet built or tested. Lengths are CAD estimates with slack.", "",
          "## Wire runs", "",
          "| Wire | From | To | Cut (mm) | Conductors | AWG | Color | Ends | Step |", "|" + "---|" * 9]
    for w in wires:
        s = step_of[w[0]]
        md.append(f"| {w[0]} | {w[1]} | {w[2]} | {w[3]} | {w[6]} | {w[4] or 'n/a'} | {w[5]} | "
                  f"{w[7]} → {w[8]} | {s['title']}{' (optional)' if s.get('opt') else ''} |")
    md += ["", "## Steps", ""]
    for n, s in enumerate(data["steps"], 1):
        md.append(f"{n}. **{s['title']}**{' (optional)' if s.get('opt') else ''}. {s['do']}")
    md += ["", "## Parts", "", "| Ref | Part | Status |", "|---|---|---|"]
    md += [f"| {k} | {p['name']}: {p['part']} | {p['status']}{', optional' if p.get('opt') else ''} |" for k, p in parts.items()]
    (ROOT / "WIRING.md").write_text("\n".join(md) + "\n", encoding="utf-8")

    opt = sum(1 for s in data["steps"] if s.get("opt"))
    print(f"build: {len(data['steps'])} steps ({opt} optional), {len(wires)} wires, "
          f"{sum(len(s['conn']) for s in data['steps'])} connections, {len(code)} firmware files")
    return 0


if __name__ == "__main__":
    sys.exit(main())
