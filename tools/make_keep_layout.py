#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0-only
# SPDX-FileCopyrightText: 2026 Dr.-Ing. Simon Wunderlich Systementwicklung & Beratung
"""
Writes source/wlanscout/keep_layout.h: KEEP_LAYOUT_<SECTION>, one hash
per section of the data the firmware keeps across a planned restart
(41_keep.ino).

The sensor writes its tables to flash as they are in memory and loads
them back after the restart. A firmware that lays out a table
differently must not load it: each section carries its hash, and a
section whose hash differs from the firmware's own is skipped. The
other tables are kept, so an update that adds a field to the networks
still keeps the stations, BLE, the graphs and so on.

A section's hash covers, without comments and with whitespace
collapsed, the definitions of its structures and constants and of
every structure, enum and #define they use, followed through to the
end.

Usage:
    python3 tools/make_keep_layout.py

Run it after changing a saved structure; tests/test_keep_layout.py
fails while keep_layout.h is stale. A change to the meaning of a field
without a change to its declaration, or to how 41_keep.ino writes or
reads a section, is not seen: raise KEEP_FORMAT in 41_keep.ino then.
"""

import hashlib
import pathlib
import re
import sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
SKETCH = ROOT / "source" / "wlanscout"
OUT = SKETCH / "keep_layout.h"

# Section -> the structures and constants it is made of
SECTIONS = {
    "SCALARS":       ["KeepScalars"],
    "CHANNELS":      ["TOTAL_CHANNELS"],
    "NETWORKS":      ["WiFiNetwork", "MAX_NETWORKS"],
    "NET_TIMELINE":  ["TIMELINE_BYTES", "TIMELINE_MINUTES", "MAX_NETWORKS"],
    "CHAN_TIMELINE": ["TIMELINE_BYTES", "TIMELINE_MINUTES",
                      "TOTAL_CHANNELS"],
    "CLIENTS":       ["ClientEntry", "MAX_CLIENTS"],
    "ASSOC_HISTORY": ["AssocHistory", "MAX_ASSOC_HISTORY"],
    "BSS_NAMES":     ["BssName", "MAX_BSS_NAMES"],
    "IBSS":          ["IbssMember", "IBSS_MEMBERS"],
    "AWDL":          ["AwdlEntry", "MAX_AWDL"],
    "SIXGHZ":        ["SixGhzBss", "MAX_SIXG_BSS"],
    "SIXNETS":       ["WiFiNetwork", "MAX_SIXG_BSS"],
    "MLBEACONS":     ["MlBeacon", "ML_BEACON_CACHE"],
    "MLPROBE":       ["MlProbeResult"],
    "CFG_EVENTS":    ["CfgEvent", "CFG_EVENTS"],
    "BEACON_SLOTS":  ["BeaconSlot", "MAX_BEACON_SLOTS"],
    "MEASUREMENT":   ["ChannelMeasurement", "TOTAL_CHANNELS"],
    "BLE_DEVICES":   ["BleDevice", "MAX_BLE_DEVICES"],
    "BLE_HIT_HEARD": ["BLE_HITS_MAX"],
    "ZB_NODES":      ["ZbNode", "ZB_MAX_NODES"],
    "ZB_CHANNELS":   ["ZbChannelStats", "ZB_NUM_CHANNELS"],
    "ED_HISTORY":    ["EdEntry", "ED_HISTORY_SIZE"],
    "HISTORY":       ["WaterfallEntry", "HistoryRing"],
    "WATCH":         ["BssWatch", "WatchSample", "WATCH_SAMPLES"],
    "BEACON_TRACKS": ["BeaconTrack", "MAX_BEACON_SLOTS"],
    "LOG":           ["FrameHead", "FrameChunk", "FrameLog",
                      "FRAME_CHUNK_BYTES", "FRAME_CHUNKS_MAX",
                      "KeepLogHead", "KeepChunkHead"],
}


def strip_comments(text):
    text = re.sub(r"/\*.*?\*/", " ", text, flags=re.S)
    return re.sub(r"//[^\n]*", " ", text)


def collapse(text):
    return re.sub(r"\s+", " ", text).strip()


def sources():
    files = sorted(SKETCH.glob("*.ino")) + [SKETCH / "config.h"]
    return {f.name: strip_comments(f.read_text(encoding="utf-8"))
            for f in files}


def block_at(text, start):
    """From start to the brace that closes the first one after it"""
    depth = 0
    i = text.index("{", start)

    while True:
        c = text[i]

        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1

            if depth == 0:
                return text[start:i + 1]

        i += 1


def definitions(srcs):
    defs = {}

    for name, text in srcs.items():
        for m in re.finditer(r"\b(struct|enum)\s+(?:class\s+)?(\w+)"
                             r"\s*(?::[^{;]*)?\{", text):
            defs.setdefault(m.group(2), collapse(block_at(text, m.start())))

        for m in re.finditer(r"^[ \t]*#define[ \t]+(\w+)([^\n]*)", text,
                             re.M):
            defs.setdefault(m.group(1), collapse(m.group(0)))

    return defs


def section_text(defs, roots):
    seen = set()
    todo = list(roots)

    while todo:
        name = todo.pop()

        if name in seen or name not in defs:
            continue

        seen.add(name)
        todo.extend(re.findall(r"\b[A-Za-z_]\w*\b", defs[name]))

    missing = [r for r in roots if r not in defs]

    if missing:
        sys.exit("make_keep_layout: not found: " + ", ".join(missing))

    return "\n".join(name + "=" + defs[name] for name in sorted(seen))


def layouts():
    """{section: (text hashed, hash)}"""
    defs = definitions(sources())
    out = {}

    for section, roots in SECTIONS.items():
        text = section_text(defs, roots)
        out[section] = (text,
                        hashlib.sha256(text.encode("utf-8")).hexdigest()[:8])

    return out


def header():
    lines = ["// Generated by tools/make_keep_layout.py, do not edit.",
             "// Per kept section a hash of the definitions it depends on,",
             "// see there and 41_keep.ino.",
             "#pragma once"]

    for section, (_, digest) in layouts().items():
        lines.append("#define KEEP_LAYOUT_%-14s 0x%su" % (section, digest))

    return "\n".join(lines) + "\n"


def main():
    OUT.write_text(header())
    print("wrote", OUT.relative_to(ROOT))


if __name__ == "__main__":
    main()
