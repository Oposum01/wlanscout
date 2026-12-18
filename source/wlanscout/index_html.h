// SPDX-License-Identifier: GPL-2.0-only WITH AdditionRef-wlanscout-linking-exception
// SPDX-FileCopyrightText: 2026 Dr.-Ing. Simon Wunderlich Systementwicklung & Beratung
// SPDX-FileContributor: Jan Fuchs <jf [at] simonwunderlich . de>

/*
 * index_html.h
 *
 * The web interface, kept out of the sketch on purpose.
 *
 * The Arduino builder generates function prototypes from the
 * .ino file and inserts them before the first function it
 * finds. With a raw string this large it eventually picked an
 * insertion point inside the string, split it in two and left
 * the compiler parsing JavaScript as C++. A header is never
 * processed that way, so the problem cannot come back.
 *
 * Generated as part of ESP32-C5 wlanscout+, see
 * wlanscout.ino.
 */

#ifndef INDEX_HTML_H
#define INDEX_HTML_H

#include <pgmspace.h>

/*
 * Favicon: a Wi-Fi fan in white on a light blue disc, in the
 * same blue the interface uses for links and the current
 * channel. SVG rather than ICO because it stays sharp at any
 * size and costs a few hundred bytes.
 */
const char FAVICON_SVG[] PROGMEM = R"SVG(<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 64 64" width="64" height="64">
<circle cx="32" cy="32" r="32" fill="#4ea3d8"/>
<g fill="none" stroke="#ffffff" stroke-width="6" stroke-linecap="round">
<path d="M7.4 29.8A30 30 0 0 1 56.6 29.8"/>
<path d="M14.8 35.0A21 21 0 0 1 49.2 35.0"/>
<path d="M22.2 40.1A12 12 0 0 1 41.8 40.1"/>
</g>
<circle cx="32" cy="47" r="4.5" fill="#ffffff"/>
</svg>
)SVG";

const char INDEX_HTML[] PROGMEM = R"HTML(

<!DOCTYPE html>

<html>

<head>

<meta charset="UTF-8">

<meta name="viewport"
      content="width=device-width,initial-scale=1">

<title>ESP32-C5 wlanscout+</title>
<link rel="icon" type="image/svg+xml" href="/favicon.svg">


<style>

* {
    box-sizing: border-box;
}

body {
    margin: 0;
    background: #111;
    color: #ddd;
    font-family: Arial, sans-serif;
}

header {
    padding: 15px 20px;
    background: #1c1c1c;
    border-bottom: 1px solid #333;
    display: flex;
    align-items: center;
    gap: 15px;
    flex-wrap: wrap;
}

h1 {
    margin: 0;
    font-size: 21px;
}

.version {
    color: #7a7a7a;
    font-size: 12px;
    border: 1px solid #3a3a3a;
    border-radius: 3px;
    padding: 2px 6px;

    /* Padded fields only hold their width in a fixed pitch
       font with the spaces preserved */
    font-family: "DejaVu Sans Mono", "Liberation Mono",
                 Consolas, monospace;
    white-space: pre;
}

/* The header buttons as one group, right-aligned: when they do
   not fit beside the title they move to the next line together
   instead of breaking up */
.headerButtons {
    display: flex;
    flex-wrap: nowrap;
    justify-content: flex-end;
    align-items: center;
    gap: 8px;
    margin-left: auto;
}

/* Short messages ("Connection lost", a refused command) on a line
   of their own under the header, so they never squeeze it; the
   padded fields are in the version badge */
#status {
    margin: 8px 15px 0 15px;
    color: #aaa;
    font-size: 13px;
    font-family: "DejaVu Sans Mono", "Liberation Mono",
                 Consolas, monospace;
    overflow-wrap: anywhere;
}

#status:empty {
    display: none;
}

/* Shown while the page reads a snapshot instead of the sensor */
#snapshotBar {
    display: none;
    margin: 8px 15px 0 15px;
    padding: 6px 10px;
    border: 1px solid #8a6d2a;
    border-radius: 4px;
    background: #2a2210;
    color: #e0c080;
    font-size: 13px;
}

#snapshotBar.on {
    display: block;
}

#snapshotBar button {
    margin-left: 8px;
}

.section {
    margin: 15px;
    background: #181818;
    border: 1px solid #333;
    border-radius: 6px;
    padding: 12px;
}

.tabs {
    display: flex;
    gap: 5px;
    margin-bottom: 12px;
    flex-wrap: wrap;
}

.tab {
    background: #222;
    border: 1px solid #444;
    color: #bbb;
    padding: 8px 15px;
    border-radius: 4px;
    cursor: pointer;
}

/* A label with a short form for phones */
.narrowLabel {
    display: none;
}

.tab.active {
    background: #444;
    color: white;
}

.view {
    display: none;
}

/* Station tables: one at a time, so a growing table above does
   not push the one under the pointer down */
.subTabs {
    display: flex;
    gap: 5px;
    margin-bottom: 10px;
    flex-wrap: wrap;
}

.subTab {
    background: #1c1c1c;
    border: 1px solid #3a3a3a;
    color: #aaa;
    padding: 5px 12px;
    border-radius: 4px;
    cursor: pointer;
    font-size: 13px;
}

.subTab.active {
    background: #3a3a3a;
    color: white;
}

.stationPane {
    display: none;
}

.stationPane.active {
    display: block;
}

.view.active {
    display: block;
}

.title {
    font-size: 15px;
    font-weight: bold;
    margin-bottom: 10px;
}

.title.collapsible {
    cursor: pointer;
    user-select: none;
}

.title.collapsible:hover {
    color: #fff;
}

.title .small {
    font-weight: normal;
    margin-left: 10px;
}

/* Settings: label and value, one label width in every table */
table.kv td {
    white-space: normal;
}

table.kv td:first-child {
    color: #888;
    width: 190px;
}

/* Settings in tabs: on the left, on a phone on top */
.setLayout {
    display: flex;
    align-items: flex-start;
}

.setTabs {
    display: flex;
    flex-direction: column;
    gap: 2px;
    min-width: 190px;
    padding: 15px 0 15px 15px;
    position: sticky;
    top: 0;
}

.setTabs button {
    display: flex;
    justify-content: space-between;
    align-items: baseline;
    gap: 10px;
    text-align: left;
    background: none;
    color: #aaa;
    border: none;
    border-left: 3px solid transparent;
    border-radius: 0;
    padding: 9px 12px;
    font-size: 14px;
}

.setTabs button:hover {
    color: #fff;
    background: #1c1c1c;
}

.setTabs button.active {
    color: #fff;
    background: #181818;
    border-left-color: #3a7fb0;
}

.setHint {
    font-size: 11px;
    color: #888;
    white-space: nowrap;
}

.setHint.setAlert {
    color: #d08080;
}

.setPanes {
    flex: 1;
    min-width: 0;
}

.setPane {
    display: none;
}

.setPane.active {
    display: block;
}

/* The boxes of a tab one below the other */
.setGrid > .section {
    min-width: 0;
}

.setHelpBtn {
    float: right;
    min-width: 1.8em;
    padding: 0 4px;
    font-size: 12px;
}

.setHelp {
    display: none;
    margin-bottom: 8px;
    line-height: 1.45;
}

.setHelp.open {
    display: block;
}

/* Fill of a capture ring */
.fillBar {
    height: 5px;
    background: #2a2a2a;
    border-radius: 3px;
    overflow: hidden;
    margin-top: 4px;
    max-width: 260px;
}

.fillBar i {
    display: block;
    height: 100%;
    background: #4ea3d8;
}

@media (max-width: 900px) {
    .setLayout {
        flex-direction: column;
        align-items: stretch;
    }

    .setTabs {
        flex-direction: row;
        min-width: 0;
        padding: 10px 15px 0;
        border-bottom: 1px solid #333;
        overflow-x: auto;
        position: static;
    }

    .setTabs button {
        border-left: none;
        border-bottom: 3px solid transparent;
        white-space: nowrap;
        padding: 8px 10px;
    }

    .setTabs button.active {
        border-bottom-color: #3a7fb0;
    }

    .setHint {
        display: none;
    }

    table.kv td:first-child {
        width: 120px;
    }

    .fwGrid {
        grid-template-columns: 120px 1fr;
    }
}

canvas {
    width: 100%;
    height: 300px;
    background: #080808;
    border: 1px solid #333;
}

#waterfall {
    height: 450px;
}

#networkGraph {
    height: 430px;
    cursor: pointer;
}

#clientGraph {
    height: 520px;
    cursor: pointer;
}

#bleGraph {
    height: 380px;
}

.controls {
    display: flex;
    flex-wrap: wrap;
    gap: 8px;
    align-items: center;
}

select,
button,
input[type=text] {
    background: #222;
    color: #ddd;
    border: 1px solid #555;
    padding: 6px 10px;
    border-radius: 4px;
}

button {
    cursor: pointer;
}

button.modeBtn.active {
    background: #1d4a63;
    border-color: #2f7ea6;
    color: #fff;
}

/* USB and Serial on the static page while no link is up */
button.modeBtn.unlinked {
    background: #5a2020;
    border-color: #d08080;
    color: #fff;
}

/* Page choice under the event log */
.pager {
    display: flex;
    flex-wrap: wrap;
    gap: 6px;
    align-items: center;
    margin-top: 8px;
}

.pager button {
    padding: 3px 9px;
}

.pager button.active {
    background: #1d4a63;
    border-color: #2f7ea6;
    color: #fff;
}

.modeView {
    display: none;
}

.modeView.active {
    display: block;
}

#zbSpectrum {
    height: 360px;
    cursor: pointer;
}

#zbWaterfall {
    height: 420px;
}

.modeNote {
    margin: 0 15px 15px 15px;
    padding: 8px 12px;
    border: 1px solid #5a4416;
    background: #2a2210;
    color: #d8c48a;
    border-radius: 4px;
    font-size: 13px;
    display: none;
}

.modeNote.on {
    display: block;
}

button.paused {
    background: #7a3b12;
    border-color: #b4671f;
    color: #fff;
}

.channels {
    display: flex;
    flex-wrap: wrap;
    gap: 5px;
}

.channelGroup {
    margin-bottom: 12px;
}

.channelGroupTitle {
    font-weight: bold;
    margin-bottom: 5px;
}

.channelBox {
    display: inline-block;
    padding: 4px 7px;
    margin: 2px;
    border: 1px solid #444;
    border-radius: 3px;
    background: #222;
    cursor: pointer;
}

.channelBox input {
    margin-right: 3px;
}

table {
    width: 100%;
    border-collapse: collapse;
    font-size: 13px;
}

th,
td {
    padding: 6px;
    border-bottom: 1px solid #333;
    text-align: left;
    white-space: nowrap;
}

th {
    color: #aaa;
    cursor: pointer;
    user-select: none;
}

th:hover {
    color: #fff;
}

/*
 * Every table sits in one of these, see wrapTables(): a table
 * wider than the screen scrolls on its own instead of widening
 * the whole page, which on a phone left it without any way to
 * reach the right-hand columns.
 */
.tableWrap {
    overflow-x: auto;
    max-width: 100%;
    -webkit-overflow-scrolling: touch;
}

/* The list of what the sensor reads, below the IE catalog */
details.reads {
    margin-top: 12px;
}

details.reads summary {
    cursor: pointer;
    color: #aaa;
    user-select: none;
}

details.reads .readsGroup {
    margin: 8px 0 2px;
    color: #9cc4e8;
}

details.reads .readsItem {
    display: inline-block;
    margin: 1px 12px 1px 0;
    color: #bbb;
}

/* Column widths come from the header row and never move */
table.fixedCols {
    table-layout: fixed;

    /* Keeps room for the SSID column on narrow windows */
    min-width: 1340px;
}

table.fixedCols td {
    overflow: hidden;
    text-overflow: ellipsis;
}

/*
 * The IE catalog fits the width of the other tables: a long name,
 * vendor or example wraps instead of being cut off or pushing the
 * pcap link out of sight.
 */
#catalogTable td {
    white-space: normal;
    overflow-wrap: anywhere;
}

th .arrow {
    color: #00aaff;
    font-size: 10px;
}

tbody tr:hover {
    background: #202020;
}

tbody tr.highlight {
    background: #2b3a44;
}

span.dim {
    color: #555;
}

/* The minutes a BSS was heard: green heard, red listened to but not
   heard, grey no data; see "Timeline" */
img.tlBar {
    width: 120px;
    height: 10px;
    vertical-align: middle;
    image-rendering: pixelated;
}

img.tlBar.day {
    width: 288px;
    image-rendering: auto;
}

a.dl {
    color: #4ea3d8;
    text-decoration: none;
    border-bottom: 1px dotted #33607d;
}

a.dl:hover {
    color: #8fd0f5;
}

/* Leaves the page: the usual box with an arrow out of it */
a.dl.ext {
    border-bottom: none;
    white-space: nowrap;
}

a.dl.ext svg {
    width: 0.85em;
    height: 0.85em;
    margin-right: 0.2em;
    vertical-align: -0.05em;
}

/* At least one association request was captured, so the
   capability data for this station is the complete set */
tbody tr.assocSeen {
    background: #16301c;
}

tbody tr.assocSeen:hover {
    background: #1e4027;
}

tbody tr.assocSeen.highlight {
    background: #2b4a3a;
}

/* The "?" beside the filter and the list it opens */
.helpBtn {
    min-width: 2.2em;
    font-weight: bold;
}

.filterHelp {
    margin: -2px 0 12px 0;
    padding: 8px 10px;
    border: 1px solid #333;
    border-radius: 6px;
    background: #151515;
    font-size: 0.9em;
    line-height: 1.5;
}

.filterHelp code {
    color: #9fd0ff;
    white-space: nowrap;
}

.networkControls {
    display: flex;
    flex-wrap: wrap;
    gap: 8px;
    align-items: center;
    margin-bottom: 10px;
}

/* Settings -> Firmware: what each row is for on the left, as in the
   kv tables above; on a phone the label above its row */
.fwGrid {
    display: grid;
    grid-template-columns: 190px 1fr;
    row-gap: 10px;
    align-items: center;
    margin-top: 10px;
}

/* As the label cell of a kv table: 13 px, 6 px in */
.fwLabel {
    color: #888;
    font-size: 13px;
    padding-left: 6px;
}

.fwRow {
    display: flex;
    flex-wrap: wrap;
    gap: 8px;
    align-items: center;
}

.fwPair {
    display: flex;
    gap: 8px;
}

.fwStatus {
    margin-top: 10px;
    min-height: 1.2em;
}

/* Right end of the row, above the graph's top right corner */
.flushBtn {
    margin-left: auto;
}

/* The Absent view's button, lit while it is on */
button.absentBtn.on {
    background: #1d4a63;
    border-color: #2f7ea6;
    color: #fff;
}

/* In a snapshot there is no live table to empty */
.flushBtn:disabled {
    opacity: 0.4;
    cursor: not-allowed;
}

/* A 6 GHz link its AP MLD has switched off for now */
.sixDisabled {
    color: #7aaed0;
    font-size: 0.85em;
}

/* Greyed out; the span around it keeps the title on hover, which
   a disabled button does not show in every browser */
.sixDiscover:disabled {
    opacity: 0.4;
    cursor: not-allowed;
    pointer-events: none;
}

.small {
    font-size: 12px;
    color: #888;
}

#tip {
    position: fixed;
    display: none;
    pointer-events: none;
    background: #000;
    border: 1px solid #555;
    border-radius: 4px;
    padding: 8px 10px;
    font-size: 12px;
    line-height: 1.5;
    color: #ddd;
    z-index: 50;
    max-width: min(420px, 92vw);
    overflow-y: auto;
    overscroll-behavior: contain;
    box-shadow: 0 3px 12px rgba(0,0,0,0.7);
}

/* Close button, only where nothing hovers: a tap opens the
   tooltip and no "mouse leaves" ever comes to close it */
#tip .tipClose {
    display: none;
    position: absolute;
    top: 2px;
    right: 4px;
    pointer-events: auto;
    background: none;
    border: none;
    color: #bbb;
    font-size: 20px;
    line-height: 1;
    padding: 2px 6px;
}

@media (hover: none) {
    /* Taps reach it, so one taller than the screen can be scrolled */
    #tip {
        padding-top: 26px;
        pointer-events: auto;
    }

    #tip .tipClose {
        display: block;
    }

    /* Tabs a finger can hit: 18 px high was too little */
    #tip .tipTabs {
        gap: 8px;
    }

    #tip .tipTab {
        font-size: 13px;
        min-height: 36px;
        padding: 6px 14px;
    }
}

/* Pinned by a click: it takes the mouse, see pinOnClick() */
#tip.pinned {
    pointer-events: auto;
    padding-top: 26px;
    border-color: #4ea3d8;
}

#tip.pinned .tipClose {
    display: block;
}

/* The folded details of a tooltip, see tipMore(): a bar across it in
   the colour of a pinned one, the count and the topics on it */
#tip .tipMore {
    margin-top: 8px;
    border-top: 1px solid #3a4a56;
}

#tip .tipMore > summary {
    list-style: none;
    cursor: pointer;
    color: #4ea3d8;
    font-size: 11px;
    padding: 4px 0 2px;
}

#tip .tipMore > summary::-webkit-details-marker {
    display: none;
}

#tip .tipMore > summary::before {
    content: "\25B8";
    display: inline-block;
    width: 1.1em;
}

#tip .tipMore[open] > summary::before {
    content: "\25BE";
}

#tip .tipMore > summary:hover {
    color: #7cc4f0;
}

/* A button in the tooltip of a graph, see withScanButton() */
#tip .tipAction {
    margin-top: 8px;
}

#tip .scanOnly {
    background: #1b1b1b;
    border: 1px solid #4ea3d8;
    border-radius: 3px;
    color: #ddd;
    font-size: 11px;
    padding: 2px 9px;
}

/* Where the filter's terms are, see markFilterHits() */
#tip mark.filterHit {
    background: #e0b030;
    color: #000;
    border-radius: 2px;
    padding: 0 1px;
}

/* A hit in the folded details: the dot and the topics that hold it */
#tip .tipMoreHit.on::after {
    content: " \25cf";
    color: #e0b030;
}

#tip .tipTopic.hit {
    background: #e0b030;
    color: #000;
    border-radius: 2px;
    padding: 0 2px;
}

#tip .tipHint {
    margin-top: 6px;
    color: #777;
    font-size: 11px;
}

/* Details | Graphs in a pinned network tooltip, see addGraphTab() */
/* The edge of a column head, dragged for its width, see initColumnResize() */
th {
    position: relative;
}

.colResize {
    position: absolute;
    top: 0;
    right: 0;
    width: 7px;
    height: 100%;
    cursor: col-resize;
    touch-action: none;
}

.colResize:hover,
.colResize.dragging {
    background: #555;
}

/* Columns ▾ above a table and its list, see initColumnChoosers() */
.colChooser {
    position: relative;
    display: flex;
    justify-content: flex-end;
    margin: 2px 0;
}

.colPanel {
    display: none;
    position: absolute;
    top: 100%;
    right: 0;
    z-index: 40;
    background: #1b1b1b;
    border: 1px solid #444;
    border-radius: 3px;
    padding: 6px 10px;
    font-size: 12px;
    max-height: 60vh;
    overflow-y: auto;
}

.colPanel.open {
    display: block;
}

.colPanel label {
    display: block;
    white-space: nowrap;
    margin: 2px 0;
}

.colPanel .colDefault {
    margin-top: 6px;
}

#tip .tipTabs {
    display: flex;
    gap: 4px;
    margin-bottom: 6px;
}

#tip .tipTab {
    background: #1b1b1b;
    border: 1px solid #444;
    border-radius: 3px;
    color: #aaa;
    font-size: 11px;
    padding: 2px 9px;
}

#tip .tipTab.active {
    border-color: #4ea3d8;
    color: #fff;
}

/* A recording's graphs opened in Settings, Capture, under its row */
.watchView {
    max-width: min(640px, calc(100vw - 50px));
    padding: 2px 0 8px;

    /* On a phone the table is wider than the screen and scrolls
       sideways: the graphs stay on screen at its left edge */
    position: sticky;
    left: 0;
}

/* Graphs recorded on the sensor, in the network table */
.wkBadge {
    color: #4ea3d8;
}

.wkBadge svg {
    width: 1em;
    height: 1em;
    vertical-align: -0.12em;
}

#tip .graphCtl,
.watchView .graphCtl {
    display: flex;
    align-items: center;
    gap: 10px;
    margin: 4px 0 2px;
    font-size: 11px;
    color: #aaa;
}

/* Under the mouse, before the row is clicked: shown, not yet usable */
#tip .tipTabs.preview .tipTab:not(.active) {
    color: #777;
    border-style: dashed;
}

#tip .tipGraph canvas,
.watchView .tipGraph canvas {
    display: block;
    width: 100%;
    height: 72px;
}

/* Phones held upright: less padding, so more of a row fits */
@media (max-width: 700px) {
    .section {
        margin: 8px;
        padding: 8px;
    }

    /* Firmware: the label above its row, one button a line, Backup
       and Restore side by side */
    .fwGrid {
        display: block;
    }

    .fwLabel {
        padding: 12px 0 6px;
        font-size: 11px;
        letter-spacing: 1px;
        text-transform: uppercase;
    }

    .fwRow > button,
    .fwRow > input[type=file],
    .fwCheck,
    .fwPair {
        flex: 1 1 100%;
    }

    .fwPair > button {
        flex: 1 1 0;
    }

    /* The four view tabs on one line */
    .tab {
        padding: 7px 10px;
    }

    .wideLabel {
        display: none;
    }

    .narrowLabel {
        display: inline;
    }

    /* Six buttons do not fit a phone held upright: break within
       the group, still right-aligned */
    header {
        padding: 10px 10px;
        gap: 10px;
    }

    /* Padded to fixed widths, so it cannot wrap; a smaller pitch
       keeps it on a 360 px screen */
    .version {
        font-size: 10px;
    }

    .headerButtons {
        flex-wrap: wrap;
        gap: 4px;
    }

    /* Snapshot and bell stay together on the title line, at the
       right edge: the version badge and paused badge take the next
       line, whatever their width (PAUSED) */
    #snapBtn {
        order: 1;
        margin-left: auto;
    }

    .bellWrap {
        order: 1;
        margin-left: -4px;
    }

    #version,
    #pausedBadge,
    .headerButtons {
        order: 2;
    }

    .headerButtons button {
        padding: 5px 6px;
        font-size: 13px;
    }

    th,
    td {
        padding: 4px 5px;
        font-size: 12px;
    }
}

/* Tooltip sections: a dim heading, then label / value rows */
#tip .tipSec,
.watchView .tipSec {
    color: #888;
    font-size: 10px;
    letter-spacing: 0.08em;
    margin-top: 6px;
}

#tip table {
    width: auto;
    border-collapse: collapse;
    font-size: 12px;
}

#tip td {
    padding: 0 8px 0 0;
    border: none;
    vertical-align: top;
    white-space: normal;
}

#tip td.tipL {
    color: #999;
    white-space: nowrap;
    /* As narrow as the label: a row spanning both columns would
       otherwise widen this column as well */
    width: 1%;
}

#tip b {
    color: #fff;
}

/* Device and chip maker from the vendor elements, top right */
#tip .tipMaker {
    float: right;
    margin-left: 14px;
    text-align: right;
    color: #9cc4e8;
    max-width: 60%;
}

#tip .tipGuess {
    color: #888;
    font-size: 10px;
    letter-spacing: 0.08em;
}

#tip .tipGuessKey {
    color: #888;
}

button.pending {
    border-color: #c8a050;
    color: #e8c070;
}

.logo {
    width: 26px;
    height: 26px;
    flex: none;
    margin-right: 2px;
}

/* Next to the badge on every view: keep the moment */
.snapBtn {
    display: inline-flex;
    align-items: center;
    gap: 5px;
    background: none;
    color: #aaa;
    border: 1px solid #3a3a3a;
    border-radius: 3px;
    padding: 2px 7px;
    font-size: 12px;
    cursor: pointer;
}

.snapBtn svg {
    width: 15px;
    height: 15px;
}

.snapBtn.ok {
    color: #8fbf8f;
    border-color: #5a8f5a;
}

.snapBtn.bad {
    color: #d08080;
    border-color: #8f5a5a;
}

/* Title, snapshot and bell on one line down to a 320 px screen */
@media (max-width: 400px) {
    header h1 {
        font-size: 18px;
    }
}

@media (max-width: 350px) {
    header h1 {
        font-size: 14px;
    }
}

/* The network count once the sensor's table is full */
.atCap {
    color: #e05050;
    font-weight: bold;
}

/* The bell: configuration changes of the BSSs */
.bellWrap {
    position: relative;
}

.bellCount {
    display: none;
    min-width: 14px;
    padding: 0 4px;
    border-radius: 7px;
    background: #ddd;
    color: #111;
    font-size: 10px;
    font-weight: bold;
    line-height: 14px;
    text-align: center;
}

.bellCount.on {
    display: inline-block;
}

.changesPanel {
    display: none;
    position: fixed;
    z-index: 50;
    width: min(460px, calc(100vw - 32px));
    max-height: min(420px, 60vh);
    overflow-y: auto;
    scrollbar-width: thin;
    scrollbar-color: #666 #1b1b1b;
    background: #1b1b1b;
    border: 1px solid #3a3a3a;
    border-radius: 4px;
    padding: 8px 10px;
    font-size: 12px;
    box-shadow: 0 4px 14px rgba(0, 0, 0, 0.5);
}

.changesPanel.open {
    display: block;
}

.changesPanel .chg {
    padding: 4px 0;
    border-top: 1px solid #2a2a2a;
    cursor: pointer;
}

.tipNotify {
    text-transform: none;
    letter-spacing: normal;
    font-weight: normal;
    margin-left: 8px;
}

.tipNotify input {
    vertical-align: middle;
    margin: 0 2px 0 0;
}

.changesPanel .mute {
    float: right;
    color: #888;
    cursor: pointer;
    text-decoration: underline;
}

.changesPanel .chg.new b::before {
    content: "\2022 ";
}

/* New firmware, pinned at the top of the bell's list */
.changesPanel .chg.update {
    color: #cfe9d0;
}

.changesPanel .chg.update b {
    color: #7fd483;
}

/* The update button while a newer release is there */
button.updateReady {
    background: #24642b;
    border-color: #3f9a48;
    color: #fff;
}

.pausedBadge {
    display: none;
    background: #7a3b12;
    color: #fff;
    padding: 2px 8px;
    border-radius: 3px;
    font-size: 12px;
}

.pausedBadge.on {
    display: inline-block;
}

</style>

</head>


<body>


<div id="tip"></div>


<header>

<svg class="logo"
     viewBox="0 0 64 64"
     aria-hidden="true">
<circle cx="32" cy="32" r="32" fill="#4ea3d8"/>
<g fill="none" stroke="#ffffff" stroke-width="6" stroke-linecap="round">
<path d="M7.4 29.8A30 30 0 0 1 56.6 29.8"/>
<path d="M14.8 35.0A21 21 0 0 1 49.2 35.0"/>
<path d="M22.2 40.1A12 12 0 0 1 41.8 40.1"/>
</g>
<circle cx="32" cy="47" r="4.5" fill="#ffffff"/>
</svg>

<h1>
ESP32-C5 wlanscout+
</h1>

<span class="version"
      id="version">
</span>

<button id="snapBtn"
        class="snapBtn"
        title="Take a snapshot: keep this moment on the sensor (Settings, Snapshots)"
        aria-label="Take snapshot"
        onclick="window.takeSnapshot()">
<svg viewBox="0 0 24 24"
     aria-hidden="true">
<path d="M4 7h3l2-3h6l2 3h3a1 1 0 0 1 1 1v11a1 1 0 0 1-1 1H4a1 1 0 0 1-1-1V8a1 1 0 0 1 1-1z"
      fill="none" stroke="currentColor" stroke-width="2"
      stroke-linejoin="round"/>
<circle cx="12" cy="13" r="3.5"
        fill="none" stroke="currentColor" stroke-width="2"/>
</svg>
<span class="wideLabel">Snapshot</span>
</button>

<span class="bellWrap"
      id="bellWrap">
<button id="bellBtn"
        class="snapBtn"
        style="display:none"
        title="Configuration changes of the BSSs"
        aria-label="Configuration changes"
        onclick="window.toggleChanges()">
<svg viewBox="0 0 24 24"
     aria-hidden="true">
<path d="M6 17v-6a6 6 0 0 1 12 0v6l2 2H4z M10 21h4"
      fill="none" stroke="currentColor" stroke-width="2"
      stroke-linejoin="round" stroke-linecap="round"/>
</svg>
<span id="bellCount"
      class="bellCount"></span>
</button>
<div id="changesPanel"
     class="changesPanel"></div>
</span>

<span id="pausedBadge"
      class="pausedBadge">
PAUSED
</span>

<div class="headerButtons">

<button id="modeWifiBtn"
        class="modeBtn active"
        onclick="window.setMode('wifi')">
Wi-Fi
</button>

<button id="modeBleBtn"
        class="modeBtn"
        onclick="window.setMode('ble')">
BLE
</button>

<button id="modeZbBtn"
        class="modeBtn"
        onclick="window.setMode('zb')">
802.15.4
</button>

<button id="pageSettingsBtn"
        class="modeBtn"
        onclick="window.showSettings()">
Settings
</button>

<button id="usbBtn"
        class="modeBtn"
        style="display:none"
        title="Connect to the sensor's USB port (marked USB, not UART)"
        onclick="window.toggleUsb()">
USB
</button>

<button id="serialBtn"
        class="modeBtn"
        style="display:none"
        title="Connect through the computer's serial port for the board (Web Serial), e.g. /dev/ttyACM0 on Linux, where the serial driver keeps WebUSB out"
        onclick="window.toggleSerial()">
Serial
</button>

<!-- Last, with its symbol: the one to find without reading -->
<button id="pauseBtn"
        onclick="window.togglePause()">
&#x275A;&#x275A; Pause
</button>

</div>

</header>


<div id="status">Ethernet: waiting...</div>

<div id="snapshotBar"></div>


<div id="modeNote"
     class="modeNote">
</div>


<!-- ===================================================== -->
<!-- MODE: WI-FI -->
<!-- ===================================================== -->

<div id="wifiMode"
     class="modeView active">


<!-- ===================================================== -->
<!-- CHANNEL SELECTION -->
<!-- ===================================================== -->

<div class="section">

<div class="title collapsible"
     onclick="window.toggleScanPanel()">
<span id="scanCaret">&#9656;</span>
Scan channels
<span class="small"
      id="scanInfo">
</span>
</div>


<!--
  Collapsed in the markup, not by script. Anything that throws
  during startup used to leave the panel open, because the
  only thing closing it ran at the very end of the init block.
-->
<div id="scanBody"
     style="display:none">


<div class="channelGroup">

<div class="channelGroupTitle">
2.4 GHz
</div>

<div id="channels24"
     class="channels">
</div>

</div>


<div class="channelGroup">

<div class="channelGroupTitle">
5 GHz &mdash; UNII-1 / UNII-2A
</div>

<div id="channels5a"
     class="channels">
</div>

</div>


<div class="channelGroup">

<div class="channelGroupTitle">
5 GHz &mdash; UNII-2C
</div>

<div id="channels5b"
     class="channels">
</div>

</div>


<div class="channelGroup">

<div class="channelGroupTitle"
     title="Not part of the European channel plan. Listening is not transmitting, and imported equipment does turn up here, so the channels are available but off by default.">
5 GHz &mdash; UNII-3
</div>

<div id="channels5c"
     class="channels">
</div>

</div>


<div class="channelGroup">

<div class="channelGroupTitle"
     title="C-V2X band in Europe. Vehicle hotspots have been seen here, but Wi-Fi traffic is the exception, so these are off by default.">
5 GHz &mdash; UNII-4
</div>

<div id="channels5d"
     class="channels">
</div>

</div>


<div class="controls">

<button onclick="window.selectAll()">
All
</button>

<button onclick="window.selectNone()">
None
</button>

<button onclick="window.select24()">
2.4 GHz
</button>

<button onclick="window.select5()">
5 GHz
</button>

<button onclick="window.select5low()">
5 GHz low (36-64)
</button>

<button onclick="window.select5high()">
5 GHz high (100-144)
</button>

<button onclick="window.selectUnii3()">
UNII-3 (149-165)
</button>

<button onclick="window.selectUnii4()">
UNII-4 (169-177)
</button>

<button id="applyBtn"
        onclick="uiAction(window.applyChannels)"
        title="The channel selection is the one setting that is not applied on click: changing it restarts the sweep and clears the history, so it is collected here first.">
Apply
</button>

<button onclick="window.restoreAllChannels()">
Scan all channels
</button>

<button onclick="uiAction(window.saveDefaultChannels)"
        title="Store the ticked channels as the plan the views go back to">
Save as default
</button>

<button onclick="window.restoreDefaultChannels()">
Load default
</button>

<label class="small"
       title="Standard sweep: every selected channel gets the same dwell time, which wastes time on empty channels. Fast sweep: only channels that currently carry a BSSID, plus 1, 5, 9 and 13 as coverage for 2.4 GHz, plus one rotating idle channel per sweep so new networks are still found. A beacon states its real channel in the DS Parameter Set, so an AP on channel 3 is discovered while listening on 1 or 5 and its channel then joins the plan. 5 GHz channels do not overlap, so nothing can be saved there beyond skipping empty ones.">
<input type="checkbox"
       autocomplete="off"
       id="fastSweep"
       onchange="uiAction(window.setFastSweep, this.checked)">
Fast sweep
</label>

</div>


<div class="controls"
     style="margin-top:10px">

<label class="small"
       title="Every management frame that is parsed is also kept in a ring buffer in PSRAM, exactly as it came off the air. Downloading it gives a libpcap file with a radiotap header per frame, so Wireshark shows channel, signal strength, noise floor and rate and dissects every element, including the ones this tool does not evaluate.">
<input type="checkbox"
       autocomplete="off"
       id="captureOn"
       checked
       onchange="uiAction(window.applyCaptureOptions)">
Capture to pcap
</label>

<label class="small"
       title="Beacons are not put into the ring: the newest beacon of each BSSID is kept in its own slot and simply overwritten, so ten beacons per second per AP no longer push the interesting frames out. Probe responses do go into the ring, they are rare and they are what reveals a hidden SSID.">
<input type="checkbox"
       autocomplete="off"
       id="capBeacons"
       checked
       onchange="uiAction(window.applyCaptureOptions)">
beacons and probe responses
</label>

<label class="small">
<input type="checkbox"
       autocomplete="off"
       id="capProbes"
       checked
       onchange="uiAction(window.applyCaptureOptions)">
probe requests
</label>

<label class="small"
       title="Association and reassociation requests are kept in a ring of their own, 300 entries, so probe requests cannot push them out. They carry the complete capability set of a station rather than the subset a probe request holds, which is why a green row stays meaningful.">
<input type="checkbox"
       autocomplete="off"
       id="capAssoc"
       checked
       onchange="uiAction(window.applyCaptureOptions)">
association requests
</label>

<label class="small"
       title="Authentication, deauthentication, disassociation, association responses and action frames. Action frames carry the 802.11k neighbour reports and the 802.11v BSS transition requests, so this is where steering decisions become visible. The sensor evaluates association responses and Apple's AWDL action frames in any case; this box only decides whether these frames go into the capture.">
<input type="checkbox"
       autocomplete="off"
       id="capOther"
       onchange="uiAction(window.applyCaptureOptions)">
action, auth and deauth
</label>

<button onclick="apiDownload('/api/pcap')">
Download pcap
</button>

<button onclick="uiAction(window.clearCapture)">
Clear buffer
</button>

<span class="small"
      id="captureInfo">
</span>

</div>

</div>

</div>


<!-- ===================================================== -->
<!-- VIEW TABS -->
<!-- ===================================================== -->

<div class="section">

<div class="tabs">

<button class="tab active"
        onclick="window.showView('networkView',this)">
BSSIDs
</button>

<button class="tab"
        onclick="window.showView('clientView',this)">
Stations
</button>

<button class="tab"
        onclick="window.showView('spectrumView',this)">
<span class="wideLabel">RSSI spectrum</span><span class="narrowLabel">RSSI spec.</span>
</button>

<button class="tab"
        onclick="window.showView('catalogView',this)">
<span class="wideLabel">IE catalog</span><span class="narrowLabel">IE cat.</span>
</button>

</div>


<!-- ===================================================== -->
<!-- VIEW 1: BSSIDs -->
<!-- ===================================================== -->

<div id="networkView"
     class="view active">


<div class="title">
Detected WLAN networks
</div>


<div class="networkControls">

<input type="text"
       id="filter"
       placeholder="Filter: SSID, BSSID, ch:36, 80MHz, WPA3, wifi6, CCMP, Apple"
       style="min-width:340px">

<button onclick="window.clearFilter()">
Clear
</button>

<button class="helpBtn"
        title="What the filter finds"
        onclick="window.toggleFilterHelp('filterHelp')">
?
</button>

<button class="restoreBtn"
        style="display:none"
        onclick="window.restoreDefaultChannels()">
</button>

<span class="small"
      id="filterInfo">
</span>

<button id="absentBtn"
        class="absentBtn"
        style="margin-left:auto"
        title="Networks no longer heard, kept until their slot is needed: graph and table show those only, as last heard"
        onclick="window.toggleAbsent()">
Absent
</button>

<button class="flushBtn"
        style="margin-left:6px"
        title="Empty the network table; it fills again from what is heard next"
        onclick="uiAction(window.flushTable, 'networks')">
Flush
</button>

</div>

<div id="filterHelp" class="filterHelp" style="display:none"></div>


<canvas id="networkGraph"></canvas>


<div style="height:15px"></div>


<div id="networkTableBox">

<table class="fixedCols">

<thead id="networkHead">
</thead>

<tbody id="networkTable">
</tbody>

</table>


<div style="height:20px"></div>

</div>


<div class="title">
6 GHz networks announced by their neighbours
<span class="small"
      id="sixInfo">
</span>
</div>

<table>

<thead>
<tr>
<th style="cursor:default">SSID</th>
<th style="cursor:default;width:132px">BSSID</th>
<th style="cursor:default;width:148px">Vendor</th>
<th style="cursor:default;width:60px">Band</th>
<th style="cursor:default;width:78px">Channel</th>
<th style="cursor:default;width:64px">Width</th>
<th style="cursor:default;width:54px">NSS</th>
<th style="cursor:default;width:126px">Security</th>
<th style="cursor:default;width:96px">Standard</th>
<th style="cursor:default;width:120px">Capabilities</th>
<th style="cursor:default;width:76px">Stations</th>
<th style="cursor:default">Announced by</th>
<th style="cursor:default;width:70px" data-hidden>Known</th>
<th style="cursor:default;width:60px">Age</th>
<th style="cursor:default;width:50px">&#x26a0;</th>
</tr>
</thead>

<tbody id="sixTable">
</tbody>

</table>

<div class="small"
     style="margin-top:8px">
This radio cannot tune above 5 GHz, so these entries were
never heard directly. They come from the Reduced Neighbor
Report element that an AP puts into its 2.4 and 5 GHz
beacons to announce its co-located 6 GHz BSSs, which is how
clients find them without scanning the band. A name is shown
when the report says the BSS carries the same SSID as the
announcing AP, or when its short SSID, a CRC-32 of the name,
matches a network already known here. A Wi-Fi 7 AP that answers a
multi-link probe request, or associates a multi-link client,
describes its 6 GHz link in full; such a row has every column a BSS
on 2.4 or 5 GHz has, but RSSI, and the same tooltip.
</div>


<div class="small"
     id="networkTableHelp"
     style="margin-top:8px">
Click a column header to sort, hover for full details,
click a bar to restrict the sweep to that channel. An SSID
marked with * came from a directed probe or association
request, not from the beacon: the network hides its name. The
pcap link in each row exports the newest beacon of that BSSID
on its own, the full buffer is available in the scan panel. An
entry marked [mesh] is an 802.11s mesh point, whose SSID
element is empty by design and whose name is the Mesh ID
from element 114.
</div>


</div>


<!-- ===================================================== -->
<!-- VIEW 2: Spectrum -->
<!-- ===================================================== -->

<div id="spectrumView"
     class="view">


<div class="title">
Live RSSI spectrum

<select autocomplete="off" id="historyTime">
</select>

<span class="small"
      id="spectrumLegend">
</span>

</div>

<canvas id="spectrum"></canvas>


<div style="height:15px"></div>


<div class="title">

Waterfall (same time range)



</div>


<canvas id="waterfall"></canvas>


<div class="small"
     style="margin-top:8px">
Waterfall: one column per scanned channel, equal column
width, time running from top to bottom.
</div>


</div>


<!-- ===================================================== -->
<!-- VIEW 3: Stations -->
<!-- ===================================================== -->

<div id="clientView"
     class="view">


<div class="title">
Stations per AP
</div>


<div class="networkControls">

<input type="text"
       id="stationFilter"
       placeholder="Filter: MAC, AP, SSID, wifi6, SAE, Apple, broadcom chip"
       style="min-width:340px">

<button onclick="window.clearStationFilter()">
Clear
</button>

<button class="helpBtn"
        title="What the filter finds"
        onclick="window.toggleFilterHelp('stationFilterHelp')">
?
</button>

<button class="restoreBtn"
        style="display:none"
        onclick="window.restoreDefaultChannels()">
</button>

<span class="small"
      id="clientInfo">
</span>

<button class="flushBtn"
        title="Empty the station table; it fills again from what is heard next"
        onclick="uiAction(window.flushTable, 'stations')">
Flush
</button>

</div>

<div id="stationFilterHelp" class="filterHelp" style="display:none"></div>


<canvas id="clientGraph"></canvas>


<div style="height:15px"></div>


<div class="subTabs">

<button class="subTab active"
        data-pane="assocPane"
        onclick="window.showStationPane('assocPane')">
Associated <span id="assocTabCount"></span>
</button>

<button class="subTab"
        data-pane="probePane"
        onclick="window.showStationPane('probePane')">
Probing only <span id="probeTabCount"></span>
</button>

<button class="subTab"
        data-pane="histPane"
        onclick="window.showStationPane('histPane')">
History <span id="histTabCount"></span>
</button>

</div>


<div id="assocPane"
     class="stationPane active">

<div class="title">
Associated stations
<span class="small"
      id="clientAssocInfo">
</span>
</div>

<table class="fixedCols">

<thead id="clientHead">
</thead>

<tbody id="clientTable">
</tbody>

</table>

</div>


<div id="probePane"
     class="stationPane">

<div class="title">
Probing only, not seen on any BSS
<span class="small"
      id="clientProbeInfo">
</span>
</div>

<table class="fixedCols">

<thead id="clientHeadProbe">
</thead>

<tbody id="clientTableProbe">
</tbody>

</table>

</div>


<div id="histPane"
     class="stationPane">

<div class="title">
Stations that associated, kept permanently
<span class="small"
      id="assocHistInfo">
</span>
<button class="small"
        style="float:right"
        onclick="uiAction(window.clearBuffer, 'history')">
clear
</button>
</div>

<table class="fixedCols">

<thead id="clientHeadHist">
</thead>

<tbody id="assocHistTable">
</tbody>

</table>


<div class="small"
     style="margin-top:8px">
The Associated and Probing only tabs age entries out after
the station timeout. This one does not: every station whose association
or reassociation request was decoded stays here until the
device reboots or the table is cleared. An association
request names the station, the BSS and usually the network in
clear and is seen only at the moment a station joins, so it
is worth keeping long after the station itself has gone
quiet.
</div>

</div>


<div class="small"
     style="margin-top:8px">
An AP name in green was learned from a directed probe or an
association request of a station, not from a beacon: that AP
is out of range, on a channel that is not being swept, or
hiding its SSID.

The pcap link in each row exports the probe and association
requests of that station that are still in the ring buffer.

Stations are split into those seen on a BSS and those only
ever heard probing; a station keeps its data when it moves
over. A green row means at least one association request was
captured, so its capability data is the complete set rather
than the subset a probe request carries.

Clicking an AP node keeps its tooltip open; its scan only
channel button restricts the sweep to that channel, which
captures far more traffic. Stations are derived from
data frames (ToDS/FromDS), probe requests and
(re)association requests. To AP / From AP are frame counts,
byte counts are in the tooltip. Peer is Addr3, the address
behind the AP. Capabilities from probe requests are often
incomplete and only become complete in the association
request. Randomised MACs without an association are dropped
after 30 s.
</div>


</div>


<!-- ===================================================== -->
<!-- VIEW 4: IE catalog -->
<!-- ===================================================== -->

<div id="catalogView"
     class="view">


<div class="title">
Elements to look at in Wireshark
<span class="small">
not decoded, or decoded only in part (marked parsed)
</span>
<span class="small"
      id="catalogInfo">
</span>
</div>


<div class="networkControls">

<label class="small">
<input type="checkbox"
       autocomplete="off"
       id="catalogEnable"
       onchange="uiAction(window.setCatalog, this.checked)">
Record, kept across reboots
</label>

</div>


<table class="fixedCols">

<thead>
<tr id="catalogHead">
<th style="width:62px" data-sort="type">Type</th>
<th style="width:78px" data-sort="id">Number</th>
<th style="width:160px" data-sort="vendor">Vendor</th>
<th style="width:66px" data-sort="sub">Subtype</th>
<th data-sort="name">Name</th>
<th style="width:130px" data-sort="in">Seen in</th>
<th style="width:58px" data-sort="count">Count</th>
<th style="width:140px" data-sort="first">First seen</th>
<th style="width:140px" data-sort="last">Last seen</th>
<th style="width:230px" data-sort="mac">Example</th>
<th style="width:44px" data-sort="ch">Ch</th>
<th style="width:62px" data-sort="frames">Frames</th>
<th style="width:48px">pcap</th>
</tr>
</thead>

<tbody id="catalogTable">
</tbody>

</table>


<div class="networkControls"
     style="margin-top:10px">

<button onclick="apiDownload('/api/catalog.pcap')">
Download all frames
</button>

<button onclick="uiAction(window.clearCatalog)">
Clear catalog
</button>

<span class="small"
      id="catalogStore">
</span>

</div>


<details id="catalogReads"
         class="reads">
<summary>What this sensor reads</summary>
<div id="catalogReadsBody"
     class="small">
</div>
</details>


<div class="small"
     style="margin-top:8px">
Meant for carrying the sensor around, without a network: with
recording on, every beacon, probe response, probe request and
association request is searched for what the firmware does not
read, or reads only in part. That is any element it does not
know, any vendor specific element it does not decode, any AKM or
cipher suite it has no name for, and Interworking (107), of which
only the network type and venue are shown. Each gets one row with
a counter, the frame types it came in, when it was first and last
seen, and one example: the sender, its SSID or the network it
asked for, and the channel. The first three frames
carrying it go into a pcap file for Wireshark. The pcap link of a
row hands out every stored frame that carries the element, which
can be more than the three kept for it, the full set comes from
the button below the table.

The catalog lives in the flash and survives reboots and power
cuts; new rows are written within seconds, counters every five
minutes. Without a clock (no NTP, no browser, no AP sending a
Time Advertisement) a time is given as the boot and the time
since it. Flashing a new firmware keeps the catalog; only a
full flash image or an erase removes it.
</div>


</div>


</div>

</div>


<!-- ===================================================== -->
<!-- MODE: BLE -->
<!-- ===================================================== -->

<div id="bleMode"
     class="modeView">

<div class="section">

<div>


<div class="title">
BLE advertising
</div>


<div class="networkControls">

<button id="bleModeBtn"
        onclick="window.setMode('ble')">
Start BLE mode
</button>

<label class="small">
<input type="checkbox"
       autocomplete="off"
       id="bleActive"
       onchange="uiAction(window.setActiveScan, this.checked)">
Active scan (sends scan requests)
</label>

<label class="small"
       title="Names for the Bluetooth company identifiers: this browser fetches the Bluetooth SIG's list from bitbucket.org and keeps it for a week. Nothing about the devices is sent.">
<input type="checkbox"
       autocomplete="off"
       id="btCompanies"
       onchange="window.setBtCompanies(this.checked)">
Company names from the internet
<span class="dim" id="btCompanyInfo"></span>
</label>

<input type="text"
       id="bleFilter"
       placeholder="Filter: address, name, Apple, random"
       style="min-width:280px">

<span class="small"
      id="bleInfo">
</span>

</div>


<canvas id="bleGraph"></canvas>


<div style="height:15px"></div>


<table>

<thead id="bleHead">
</thead>

<tbody id="bleTable">
</tbody>

</table>


<div id="bleHitsBox"
     style="display:none; margin-top:18px">

<div class="title">
Seen most
<span class="small dim" id="bleHitsInfo"></span>
</div>

<div class="networkControls">

<button class="small"
        onclick="apiDownload('/api/pcap?src=ble')">
Download advertisements (pcap)
</button>

<button class="small"
        onclick="uiAction(window.clearBleHits)">
Clear counts
</button>

</div>

<table>

<thead>
<tr>
<th>Address</th>
<th>Type</th>
<th>Name, maker</th>
<th>Hits</th>
<th>Adverts</th>
<th>First seen</th>
<th>Last seen</th>
<th title="Hits per hour of the day, sensor time, 0 to 23 h">Hours</th>
<th>pcap</th>
</tr>
</thead>

<tbody id="bleHitsTable">
</tbody>

</table>

</div>


<div class="small"
     style="margin-top:8px">
Advertising channels 37/38/39 only. Data channels of
established connections cannot be sniffed with this
controller. A passive scan transmits nothing, an active
scan also collects scan responses (more names, but the
analyzer becomes visible itself). The advertisement says
whether an address is public or random, the top two bits
of a random one its kind: resolvable private addresses
rotate and are therefore useless for tracking. <i>Seen
most</i> counts only addresses that stay, public and
random static ones: a hit is a device heard again after
five minutes of silence, kept on the sensor across
restarts.
</div>


</div>

</div>

</div>


<!-- ===================================================== -->
<!-- PAGE: SETTINGS -->
<!-- ===================================================== -->

<div id="settingsMode"
     class="modeView">

<div class="setLayout">

<!-- Tabs: on the left, on a phone on top; each with a short status -->
<nav class="setTabs"
     id="setTabs">
<button data-tab="sensor" onclick="window.showSettingsTab('sensor')">Sensor <span class="setHint" id="hintSensor"></span></button>
<button data-tab="network" onclick="window.showSettingsTab('network')">Network <span class="setHint" id="hintNetwork"></span></button>
<button data-tab="capture" onclick="window.showSettingsTab('capture')">Capture <span class="setHint" id="hintCapture"></span></button>
<button data-tab="snapshots" onclick="window.showSettingsTab('snapshots')">Snapshots <span class="setHint" id="hintSnapshots"></span></button>
<button data-tab="log" onclick="window.showSettingsTab('log')">Event log <span class="setHint" id="hintLog"></span></button>
<button data-tab="diag" onclick="window.showSettingsTab('diag')">Diagnostics <span class="setHint" id="hintDiag"></span></button>
</nav>

<div class="setPanes">

<!-- ======================= SENSOR ======================= -->
<div class="setPane"
     id="setSensor">

<div class="setGrid">

<div class="section">

<div class="title">
Sensor
<button class="helpBtn setHelpBtn"
        title="What this shows"
        onclick="window.toggleSetHelp(this)">
?
</button>
</div>

<div class="small setHelp">
The sensor id identifies the sensor in the export and the snapshots: the MAC of the W5500, or without one the same address derived from the chip, so it stays either way; the name is free and goes into the export, the snapshots and the DHCP hostname. The settings page does not change the radio mode, the scanner keeps running in whatever mode it was in.
</div>

<div class="controls">

<input type="text"
       id="sensorName"
       autocomplete="off"
       placeholder="sensor name, e.g. hall-north"
       style="background:#1a1a1a;color:#ddd;border:1px solid #3a3a3a;
              border-radius:3px;padding:4px 8px;font-size:13px;
              width:220px">

<button onclick="window.saveSensorName()">
Save name
</button>

</div>

<label class="small"
       id="keepModeBox"
       style="display:none"
       title="Off: every start scans Wi-Fi. On: the sensor starts in the mode picked last, Wi-Fi, BLE or 802.15.4, e.g. a BLE sensor on a power bank. 802.15.4 then stays on until a page switches it, also without anyone asking.">
<input type="checkbox"
       autocomplete="off"
       id="keepMode"
       onchange="uiAction(window.setKeepMode, this.checked)">
Remember capture mode after a restart
</label>

<table class="kv">
<tbody id="sysTable">
</tbody>
</table>

</div>


<div class="section">

<div class="title">
Firmware
<span class="small"
      id="otaInfo">
</span>
</div>

<table class="kv">
<tbody id="fwTable">
</tbody>
</table>

<div class="fwGrid"
     id="otaControls">

<div class="fwLabel">Releases</div>
<div class="fwRow">

<button onclick="uiAction(window.checkFirmwareUpdate, true)">
Check for new firmware
</button>

<button id="otaFetch"
        style="display:none"
        onclick="uiAction(window.fetchFirmwareUpdate)">
Download
</button>

<button id="otaInstall"
        style="display:none"
        onclick="uiAction(window.installFirmwareUpdate)">
Install
</button>

<button id="otaFlasher"
        style="display:none"
        onclick="uiAction(window.openFlasher)">
Update in download mode
</button>

<span class="small"
      id="otaUpdate">
</span>

</div>

<div class="fwLabel"
     id="otaUpdateLabel">Update</div>
<div class="fwRow"
     id="otaUpdateRow">

<input type="file"
       id="otaFile"
       accept=".bin">

<button onclick="uiAction(window.uploadFirmware)">
Upload and restart
</button>

<button id="otaRollback"
        style="display:none"
        onclick="uiAction(window.rollbackFirmware)">
Back to previous firmware
</button>

</div>

<div class="fwLabel">Restart</div>
<div class="fwRow">

<button id="rebootBtn"
        onclick="uiAction(window.rebootSensor)">
Reboot
</button>

</div>

<div class="fwLabel">Data</div>
<div class="fwRow">

<label class="small fwCheck"
       title="Before restarting for a reboot or an update the sensor writes its data to flash and loads it back: networks, stations, graphs, timeline. Not when the new firmware stores its tables differently.">
<input type="checkbox"
       id="keepData"
       checked>
keep data across restarts and updates
</label>

<label class="small fwCheck"
       title="Also the captured frames (pcap), for a restart and for a backup. Saving takes longer, up to half a minute with full logs.">
<input type="checkbox"
       id="keepPcap">
with frames (pcap)
</label>

<span class="fwPair">

<button id="backupBtn"
        title="Download what the sensor has collected, as kept across a restart: networks, stations, graphs, timeline, with frames when ticked. Restore puts it back later, on this sensor only."
        onclick="uiAction(window.backupSensor)">
Backup
</button>

<button id="restoreBtn"
        title="Put a backup of this sensor back: it restarts with the backup's data, what it collected since is dropped. Tables a newer firmware lays out differently start empty."
        onclick="document.getElementById('restoreFile').click()">
Restore&hellip;
</button>

</span>

<input type="file"
       id="restoreFile"
       accept=".wlsbak"
       style="display:none"
       onchange="uiAction(() => window.restoreSensor(this))">

</div>

</div>

<div class="small fwStatus"
     id="otaStatus">
</div>

</div>


<div class="section">

<div class="title">
Time
<button class="helpBtn setHelpBtn"
        title="What this shows"
        onclick="window.toggleSetHelp(this)">
?
</button>
</div>

<div class="small setHelp">
The timezone shifts displayed times only. Inside the device
everything stays on UTC &mdash; the capture timestamps, the
export and the clock arithmetic &mdash; so a capture taken
here still lines up with one taken anywhere else. Pick the
standard offset, the one of winter, and the daylight saving
rule of your region; the sensor then adds the summer hour
itself, also to times recorded before a switch. Until you pick
one, the sensor takes both from the country code most APs in
range send, if that country has a single timezone.
</div>

<div class="controls">

<span class="small">Timezone</span>

<select id="tzSelect"
        onchange="uiAction(window.setTimezone, this.value)"
        style="background:#1a1a1a;color:#ddd;border:1px solid #3a3a3a;
               border-radius:3px;padding:4px 8px;font-size:13px">
<option value="auto">auto, from the country codes</option>
<option value="-720">UTC-12:00</option>
<option value="-660">UTC-11:00</option>
<option value="-600">UTC-10:00</option>
<option value="-570">UTC-09:30</option>
<option value="-540">UTC-09:00</option>
<option value="-480">UTC-08:00</option>
<option value="-420">UTC-07:00</option>
<option value="-360">UTC-06:00</option>
<option value="-300">UTC-05:00</option>
<option value="-240">UTC-04:00</option>
<option value="-210">UTC-03:30</option>
<option value="-180">UTC-03:00</option>
<option value="-120">UTC-02:00</option>
<option value="-60">UTC-01:00</option>
<option value="0">UTC</option>
<option value="60">UTC+01:00</option>
<option value="120">UTC+02:00</option>
<option value="180">UTC+03:00</option>
<option value="210">UTC+03:30</option>
<option value="240">UTC+04:00</option>
<option value="270">UTC+04:30</option>
<option value="300">UTC+05:00</option>
<option value="330">UTC+05:30</option>
<option value="345">UTC+05:45</option>
<option value="360">UTC+06:00</option>
<option value="390">UTC+06:30</option>
<option value="420">UTC+07:00</option>
<option value="480">UTC+08:00</option>
<option value="525">UTC+08:45</option>
<option value="540">UTC+09:00</option>
<option value="570">UTC+09:30</option>
<option value="600">UTC+10:00</option>
<option value="630">UTC+10:30</option>
<option value="660">UTC+11:00</option>
<option value="720">UTC+12:00</option>
<option value="765">UTC+12:45</option>
<option value="780">UTC+13:00</option>
<option value="825">UTC+13:45</option>
<option value="840">UTC+14:00</option>
</select>

<span class="small">Auto daylight saving</span>

<select id="dstSelect"
        onchange="uiAction(window.setDst, this.value)"
        style="background:#1a1a1a;color:#ddd;border:1px solid #3a3a3a;
               border-radius:3px;padding:4px 8px;font-size:13px">
<option value="0">off</option>
<option value="1">Europe</option>
<option value="2">North America</option>
<option value="3">Australia, south-east</option>
<option value="4">New Zealand</option>
</select>

</div>

<table class="kv">
<tbody id="timeTable">
</tbody>
</table>

</div>

</div>

</div>


<!-- ======================= NETWORK ====================== -->
<div class="setPane"
     id="setNetwork">

<div class="setGrid">

<div class="section">

<div class="title">
Ethernet
</div>

<table class="kv">
<tbody id="netTable">
</tbody>
</table>

</div>


<div class="section">

<div class="title">
DHCP
</div>

<table class="kv">
<tbody id="dhcpTable">
</tbody>
</table>

</div>

</div>

</div>


<!-- ======================= CAPTURE ====================== -->
<div class="setPane"
     id="setCapture">

<div class="setGrid">

<div class="section">

<div class="title">
Sweep and frames
</div>

<table class="kv">
<tbody id="cntTable">
</tbody>
</table>

</div>


<div class="section">

<div class="title">
Capture
</div>

<table class="kv">
<tbody id="capTable">
</tbody>
</table>

</div>

</div>


<div class="section">

<div class="title">
Stored on the sensor
<button class="helpBtn setHelpBtn"
        title="What this shows"
        onclick="window.toggleSetHelp(this)">
?
</button>
</div>

<div class="small setHelp">
Each ring keeps the newest; once full the oldest go, as designed. <i>download all</i> gives a pcap for Wireshark, <i>clear</i> empties only that store. The association history holds station records, not frames, so it has nothing to download.
</div>

<table>
<thead>
<tr>
<th style="cursor:default">Store</th>
<th style="cursor:default">Fill</th>
<th style="cursor:default">Size</th>
<th style="cursor:default"></th>
</tr>
</thead>
<tbody id="storeTable">
</tbody>
</table>

</div>


<div class="section">

<div class="title">
Graphs recorded
<span class="small"
      id="watchInfo">
</span>
<button class="helpBtn setHelpBtn"
        title="What this shows"
        onclick="window.toggleSetHelp(this)">
?
</button>
</div>

<div class="small setHelp">
The Graphs tab of a pinned tooltip records its BSS while it is open.
With <i>keep recording without this tab</i> the sensor goes on
without it, also after a restart (the samples start anew then), until
it is unticked or stopped here. Four at most at once, 24 hours each;
<i>View</i> opens its graphs under it, <i>CSV</i> gives
the samples, one line per 5 s step.
</div>

<table>
<tbody id="watchTable">
</tbody>
</table>

</div>

</div>


<!-- ====================== SNAPSHOTS ===================== -->
<div class="setPane"
     id="setSnapshots">

<div class="section">

<div class="title">
Snapshots
<span class="small"
      id="snapInfo">
</span>
<button class="helpBtn setHelpBtn"
        title="What this shows"
        onclick="window.toggleSetHelp(this)">
?
</button>
</div>

<div class="small setHelp">
A snapshot keeps what the page shows at one moment on the
sensor's flash, the last ten (fewer when the tables are full and
the flash runs short); <i>Keep</i> chooses what goes in,
stored on the sensor. The camera button next to the status badge
takes one from any view, and so does a short press on the board's
BOOT button, without the page; the LED blinks green twice
when it is written, red when it failed. <i>View</i> shows it with the
usual tables and tooltips until <i>Back to live</i>. <i>Export</i>
saves one as a .zip, <i>Export all</i> every one in a single .zip;
<i>Import</i> puts such files on a sensor again, this one or another,
where they count as the newest. <i>View file</i> shows a file without
putting it on the sensor, also without one; <i>Clear all</i>
deletes every snapshot on the sensor. The capture buffers are
not included: the pcap links in a snapshot ask the connected sensor
for what it holds now, so the frames may be gone, and for a snapshot
from another sensor they were never there; the message then says so.
</div>

<div class="controls">

<button onclick="window.takeSnapshot()">
Take snapshot
</button>

<button onclick="window.exportAllSnapshots()">
Export all
</button>

<button onclick="document.getElementById('snapImport').click()">
Import
</button>

<button onclick="document.getElementById('snapFile').click()">
View file
</button>

<button onclick="window.clearSnapshots()">
Clear all
</button>

<input type="file"
       id="snapImport"
       accept=".zip,.json,application/zip,application/json"
       multiple
       style="display:none"
       onchange="window.importSnapshotFiles(this)">

<input type="file"
       id="snapFile"
       accept=".zip,.json,application/zip,application/json"
       style="display:none"
       onchange="window.openSnapshotFile(this)">

</div>

<div class="controls"
     id="snapParts"
     style="margin-top:8px">
<span class="small">Keep:</span>
<label><input type="checkbox" data-bit="1"> networks</label>
<label><input type="checkbox" data-bit="2"> stations</label>
<label><input type="checkbox" data-bit="4"> association history</label>
<label><input type="checkbox" data-bit="8"> spectrum</label>
<label><input type="checkbox" data-bit="16"> IE catalog</label>
<label><input type="checkbox" data-bit="32"> BLE</label>
<label><input type="checkbox" data-bit="64"> 802.15.4</label>
</div>

<table style="margin-top:8px">
<tbody id="snapTable">
</tbody>
</table>

</div>


<div class="section">

<div class="title">
Export
<button class="helpBtn setHelpBtn"
        title="What this shows"
        onclick="window.toggleSetHelp(this)">
?
</button>
</div>

<div class="small setHelp">
/api/export returns everything this sensor knows as one JSON
document, meant to be merged with other sensors covering the
same area. Captured frames are not included, those stay
behind /api/pcap. Every timestamp is absolute UTC epoch
seconds rather than an age, so records from several sensors
line up. Narrow the document with sections=networks,clients
and with since=&lt;epoch&gt; to get only what changed.
</div>

<table class="kv">
<tbody id="idTable">
</tbody>
</table>

<div class="controls"
     style="margin-top:10px">

<button onclick="apiOpen('/api/export')">
Open export
</button>

</div>

</div>

</div>


<!-- ====================== EVENT LOG ===================== -->
<div class="setPane"
     id="setLog">

<div class="section">

<div class="title">
Event log
<span class="small"
      id="logInfo">
</span>
<button class="helpBtn setHelpBtn"
        title="What this shows"
        onclick="window.toggleSetHelp(this)">
?
</button>
</div>

<div class="small setHelp">
Configuration changes with the address they came from, newest
first, 20 to a page. The last 80 entries are kept on the device's flash, so they
survive a restart and a power cut; each start is logged with its
reason (power on, crash, watchdog, restart by the firmware); after a
crash the box above the table holds its core dump. Entries
from an earlier start have no age when the clock was not known
then.
</div>

<div id="crashBox"
     style="display:none; border-left:3px solid #e05050;
            padding:4px 10px; margin-bottom:8px">
</div>

<table>
<thead>
<tr>
<th style="cursor:default" id="logTimeHead">Time</th>
<th style="cursor:default">Age</th>
<th style="cursor:default">From</th>
<th style="cursor:default">Event</th>
</tr>
</thead>
<tbody id="logTable">
</tbody>
</table>

<div class="pager"
     id="logPages">
</div>

</div>

</div>


<!-- ===================== DIAGNOSTICS ==================== -->
<div class="setPane"
     id="setDiag">

<div class="setGrid">

<div class="section">

<div class="title">
CPU
<span class="small"
      id="cpuInfo">
</span>
<button class="helpBtn setHelpBtn"
        title="What this shows"
        onclick="window.toggleSetHelp(this)">
?
</button>
</div>

<div class="small setHelp">
Shares of the last 10 s, from the run time FreeRTOS counts for every
task; the load is what the idle task did not get, interrupts count
for the task they interrupt. <i>loopTask</i> runs the parser and the
web server, <i>wifi</i> and <i>tiT</i> (lwIP) the radio and the
network. While loop() answers a request it reads no frames: the
management queue fills up and, once full, frames are dropped. The
temperature is the chip's own, not the air around it.
</div>

<table class="kv">
<tbody id="cpuTable">
</tbody>
</table>

</div>


<div class="section">

<div class="title">
Memory
</div>

<table class="kv">
<tbody id="memTable">
</tbody>
</table>

</div>


<div class="section">

<div class="title">
Tasks
</div>

<table>
<thead>
<tr>
<th style="cursor:default">Task</th>
<th style="cursor:default">CPU</th>
<th style="cursor:default"
    title="lowest and highest share of a 10 s window since the start">Since start</th>
<th style="cursor:default">Stack never used</th>
</tr>
</thead>
<tbody id="cpuTasks">
</tbody>
</table>

</div>


<div class="section">

<div class="title">
Allocated buffers
</div>

<table>
<thead id="allocHead">
</thead>
<tbody id="allocTable">
</tbody>
</table>

</div>

</div>

</div>

</div>

</div>

</div>


<!-- ===================================================== -->
<!-- MODE: 802.15.4 -->
<!-- ===================================================== -->

<div id="zbMode"
     class="modeView">

<div class="section">

<div class="title">
IEEE 802.15.4 / Zigbee / Thread
</div>


<div class="networkControls">

<button id="zbModeBtn"
        onclick="window.setMode('zb')">
Start 802.15.4 mode
</button>

<button id="zbScanFramesBtn"
        class="modeBtn"
        onclick="window.setZbScan(0)">
Frame capture
</button>

<button id="zbScanEnergyBtn"
        class="modeBtn"
        onclick="window.setZbScan(1)">
Energy waterfall
</button>

<label class="small">
<input type="checkbox"
       autocomplete="off"
       id="zbOverlay"
       checked
       onchange="window.drawZbSpectrum()">
Show overlapping Wi-Fi channels
</label>

<span class="small"
      id="zbInfo">
</span>

</div>


<canvas id="zbSpectrum"></canvas>


<div id="zbFramesPane">

<div style="height:15px"></div>


<table>

<thead id="zbHead">
</thead>

<tbody id="zbTable">
</tbody>

</table>

</div>


<div id="zbEnergyPane"
     style="display:none">

<div style="height:15px"></div>

<div class="title">

Energy waterfall

<select autocomplete="off" id="zbRange">

<option value="30000">
30 s
</option>

<option value="120000">
2 min
</option>

<option value="600000">
10 min
</option>

<option value="1800000">
30 min
</option>

</select>

<span class="small"
      id="zbRateInfo">
</span>

</div>

<canvas id="zbWaterfall"></canvas>

</div>


<div class="small"
     style="margin-top:8px">
Two independent modes. Frame capture decodes 802.15.4
traffic; the energy waterfall measures raw power in each
channel and therefore also shows everything that is not
decodable at all: microwave ovens, video senders, hopping
Bluetooth links, wireless mice, broken transmitters. Only
2.4 GHz, since the 802.15.4 receiver does not go anywhere
else, and the levels are relative to that receiver rather
than calibrated dBm.

Channels 11 to 26, 2405 to 2480 MHz, 2 MHz wide with 5 MHz
spacing. The bar is the energy detect reading of the radio,
which shows a noise floor even when nothing is transmitting;
the marker is the strongest frame actually decoded on that
channel. Addresses come from the MAC header of promiscuous
frames, so encrypted payloads do not matter. Frames from a
network the sniffer is not part of are still counted, only
their contents stay opaque.
</div>

</div>

</div>


<script>


// ==========================================================
// Global state
// ==========================================================

let liveData = null;
let snapshotView = null;    // see "Snapshots"
let lastPointerType = "mouse";  // see letTapThrough()
let tipTapTimer = null;
let historyData = null;
let networks = [];

/*
 * Absent networks: out of the table, their data kept by the sensor
 * until a new one needs the slot (/api/networks?absent=1). Loaded
 * while the Absent button is on, every 10 s at most.
 */
let showAbsent = false;
let absentNetworks = [];
let absentCount = 0;
let absentLoadedAt = 0;
let absentLoading = false;
let absentSix = [];
// A BSSID asked for (the bell) that is not held at all any more
let absentMissing = null;
let stations = [];

// AWDL senders from /api/clients, for the station tooltip
let awdlDevices = [];
let assocHistory = null;

let paused = false;

let scanMode = "wifi";

let bleDevices = [];
let bleStats = null;
let bleFilterText = "";
let stationFilterText = "";

let bleSortKey = "rssi";
let bleSortDir = -1;

let bleHits = [];

let filterText = "";

// By name and address: RSSI and counters change with every poll
// and would reorder the rows all the time
let sortKey = "ssid";
let sortDir = 1;

let clientSortKey = "mac";
let clientSortDir = 1;

// Until a column head is clicked the history keeps its own order
let clientSortChosen = false;

let hoverBSSID = null;

let graphHits = [];
let graphLabels = [];
let graphLoad = [];
let clientHits = [];


// ==========================================================
// Channel configuration
// ==========================================================

let channels24 =
    [1,2,3,4,5,6,7,8,9,10,11,12,13];

/*
 * Filled from /api/plan at startup. Keeping a copy of the
 * sketch's channel tables here only meant that the two drift
 * apart, which is exactly what happened when UNII-3 was
 * added. The values below are a fallback for the moment
 * before the fetch returns.
 */
let channels5 =
    [36,40,44,48,
     52,56,60,64,
     100,104,108,112,
     116,120,124,128,
     132,136,140,144];


/*
 * The 5 GHz boxes are split along the UNII bands rather than
 * shown as one long row: the regulatory rules, and with them
 * what is worth scanning, change at exactly those edges.
 */
const unii = [
    ["channels5a", ch => ch <= 64],
    ["channels5b", ch => ch >= 100 && ch <= 144],
    ["channels5c", ch => ch >= 149 && ch <= 165],
    ["channels5d", ch => ch >= 169]
];


function createChannels()
{
    createChannelGroup("channels24", channels24);

    unii.forEach(u =>
        createChannelGroup(u[0], channels5.filter(u[1])));
}


/*
 * Ask the device which channels it actually sweeps and build
 * the selection from that, so a change to the plan in the
 * sketch needs no matching edit here.
 */
async function loadChannelPlan()
{
    try
    {
        const response =
            await api("/api/plan",
                        { cache: "no-store", signal: timeoutSignal(4000) });

        const plan = await response.json();

        if (plan.b24 && plan.b24.length)
            channels24 = plan.b24;

        if (plan.b5 && plan.b5.length)
            channels5 = plan.b5;

        if (plan.def && plan.def.length)
            defaultChannels = plan.def;

        createChannels();

        // The next poll ticks the boxes from the device state
    }
    catch (e)
    {
        console.log(e);
    }
}


function createChannelGroup(element, channels)
{
    const container =
        document.getElementById(element);

    container.innerHTML = "";

    channels.forEach(ch =>
    {
        const label =
            document.createElement("label");

        label.className = "channelBox";

        const cb =
            document.createElement("input");

        cb.type = "checkbox";
        cb.value = ch;
        cb.checked = true;

        // Firefox restores form state across reloads and would
        // otherwise override what the device actually scans
        cb.autocomplete = "off";

        // Changing a box only changes the plan on screen, the
        // device follows when Apply is pressed
        cb.addEventListener("change", markChannelsDirty);

        label.appendChild(cb);

        label.appendChild(
            document.createTextNode(ch)
        );

        container.appendChild(label);
    });
}


function selectedChannels()
{
    return [
        ...document.querySelectorAll(
            ".channelBox input:checked"
        )
    ].map(e => parseInt(e.value));
}


function setChannels(predicate)
{
    document.querySelectorAll(".channelBox input").forEach(e =>
    {
        e.checked = predicate(parseInt(e.value));
    });

    updateScanInfo();
}


function selectAll()
{
    markChannelsDirty();

    setChannels(() => true);
}


function selectNone()
{
    markChannelsDirty();

    setChannels(() => false);
}


function select24()
{
    markChannelsDirty();

    setChannels(ch => ch <= 14);
}


function select5()
{
    markChannelsDirty();

    setChannels(ch => ch > 14);
}


function select5low()
{
    markChannelsDirty();

    setChannels(ch => ch >= 36 && ch <= 64);
}


function select5high()
{
    markChannelsDirty();

    setChannels(ch => ch >= 100 && ch <= 144);
}


function selectUnii3()
{
    markChannelsDirty();

    setChannels(ch => ch >= 149 && ch <= 165);
}


function selectUnii4()
{
    markChannelsDirty();

    setChannels(ch => ch >= 169);
}


window.selectUnii3 = selectUnii3;
window.selectUnii4 = selectUnii4;


function applyChannels()
{
    const channels = selectedChannels();

    if (!channels.length)
    {
        alert("Select at least one channel.");
        return;
    }

    queueCommand("/api/config?channels=" + channels.join(","));

    channelsDirty = false;

    const btn = document.getElementById("applyBtn");

    if (btn)
        btn.classList.remove("pending");

    updateScanInfo();
}


function focusChannel(ch)
{
    if (!ch)
        return;

    setChannels(c => c === ch);

    applyChannels();
}


function restoreAllChannels()
{
    selectAll();

    applyChannels();
}


/*
 * The default channel plan, stored on the device. Until /api/plan
 * has answered it is the firmware's startup default.
 */
let defaultChannels = null;

function defaultPlan()
{
    return defaultChannels ||
        channels24.concat(channels5).filter(ch => ch < 149);
}

function restoreDefaultChannels()
{
    const def = defaultPlan();

    setChannels(ch => def.includes(ch));

    applyChannels();
}

function saveDefaultChannels()
{
    const channels = selectedChannels();

    if (!channels.length)
    {
        alert("Select at least one channel.");
        return;
    }

    queueCommand("/api/config?defchannels=" + channels.join(","), () =>
    {
        defaultChannels = channels;

        updateScanInfo();
    });
}

window.restoreDefaultChannels = restoreDefaultChannels;
window.saveDefaultChannels    = saveDefaultChannels;


/*
 * Control commands go through the same single lane as the
 * polling.
 *
 * The device serves one connection at a time. Firing a
 * control request while a poll is in flight worked in
 * Chromium but silently never reached the device in Firefox,
 * so commands are queued and sent between polls instead.
 */
let pendingCommands = [];
let pollBusy        = false;
let lastCommandError = "";

/*
 * A message in the status line that stays for a few seconds, as
 * after a snapshot: until then the poll rounds leave it alone
 * instead of clearing it in the next second.
 */
let statusHeldUntil = 0;

function holdStatus(ms)
{
    statusHeldUntil = Date.now() + ms;
}

// Empties the status line, unless a message is still held
function clearStatus()
{
    if (Date.now() >= statusHeldUntil)
        document.getElementById("status").innerText = "";
}


async function drainCommands()
{
    while (pendingCommands.length)
    {
        const cmd = pendingCommands.shift();

        try
        {
            const response =
                await api(cmd.url,
                            { cache: "no-store",
                              signal: timeoutSignal(8000) });

            lastCommandError = "";

            if (cmd.then)
            {
                let body = null;

                try
                {
                    body = await response.json();
                }
                catch (e)
                {
                    body = null;
                }

                cmd.then(body);
            }
        }
        catch (e)
        {
            cmdFailed++;

            lastCommandError = cmd.url + " failed";

            console.log("command failed", cmd.url, e);
        }
    }
}


let cmdSent   = 0;
let cmdFailed = 0;


/*
 * Wrapper for the inline handlers.
 *
 * Inline handlers resolve names against the element and the
 * document before reaching the global scope. Firefox still
 * implements the old Element.setCapture(), so a global
 * function of that name was shadowed by the element's method
 * and the click did nothing. Every handler is therefore
 * referenced through window, and nothing is named after a DOM
 * method any more.
 *
 * If one of them throws, the click silently does nothing at
 * all, which is impossible to tell apart from a request that
 * never left the browser. This makes both visible.
 */
function uiAction(fn, arg)
{
    try
    {
        fn(arg);
    }
    catch (e)
    {
        lastCommandError = "click failed: " + e.message;

        console.log("ui action failed", e);
    }
}


function queueCommand(url, then)
{
    // Nothing to change in a moment that has passed; the clock
    // still goes to a sensor that is plugged in meanwhile
    if (snapshotView && !url.startsWith("/api/time"))
    {
        alert("Showing a snapshot: press Back to live first");
        return;
    }

    cmdSent++;

    pendingCommands.push({ url: url, then: then });

    // The round after a command fetches the tables too
    pollTick = -1;

    // Send straight away when the lane is free
    if (!pollBusy)
        drainCommands();
}


/*
 * Pending control changes.
 *
 * The device serves one connection at a time, so a control
 * request can end up queued behind a big table response and
 * time out. The poll would then read back the old state and
 * quietly undo what was just clicked. A wanted state is kept
 * here until the device confirms it, and resent if it does
 * not arrive.
 */
let capWanted  = null;
let capRetries = 0;

let fastWanted  = null;
let fastRetries = 0;


function sendCapture(state)
{
    queueCommand("/api/mode?capture=" + (state.on ? 1 : 0) +
                 "&capmask=" + state.mask,
                 r =>
    {
        if (!r)
            return;

        // The device answers with what it actually stored
        if (r.capmask !== state.mask ||
            r.capture !== (state.on ? 1 : 0))
        {
            console.log("capture not applied, device reports",
                        r.capture, r.capmask,
                        "expected", state.on ? 1 : 0, state.mask);

            return;
        }

        capWanted  = null;
        capRetries = 0;

        if (liveData)
        {
            liveData.capture = r.capture;
            liveData.capmask = r.capmask;
        }
    });
}


function applyCaptureOptions()
{
    const on = document.getElementById("captureOn").checked;

    let mask = 0;

    if (document.getElementById("capBeacons").checked) mask |= 1;
    if (document.getElementById("capProbes").checked)  mask |= 2;
    if (document.getElementById("capAssoc").checked)   mask |= 4;
    if (document.getElementById("capOther").checked)   mask |= 8;

    capWanted  = { on: on, mask: mask };
    capRetries = 0;

    sendCapture(capWanted);
}


function clearCapture()
{
    queueCommand("/api/pcapclear");
}


/*
 * Empty one buffer. "history" is the permanent association
 * record, which is not part of the capture buffers and so has
 * its own endpoint.
 */
function clearBuffer(what)
{
    if (what === "history")
    {
        queueCommand("/api/assocclear", () =>
        {
            assocHistory = null;

            fillAssocHistory();
        });

        return;
    }

    queueCommand("/api/pcapclear?what=" + encodeURIComponent(what));
}

window.clearBuffer = clearBuffer;


/*
 * Flush button: the sensor forgets the network or station table
 * (with the 6 GHz list or the names learned from stations), the
 * page drops its copy and fetches the table again.
 */
function flushTable(what)
{
    if (snapshotView)
        return;

    const name = what === "networks" ? "network" : "station";

    if (!confirm("Discard everything in the " + name + " table? " +
                 "It fills again from what is heard next."))
        return;

    queueCommand("/api/flush?what=" + what, () =>
    {
        // Emptied at once, also while paused
        if (what === "networks")
        {
            networks = [];
            sixGhzList = [];
            absentNetworks = [];
            absentCount = 0;
            updateNetworkTable();
            updateSixTable();
            drawNetworkGraph();
            updateNetworks();
        }
        else
        {
            stations = [];
            awdlDevices = [];
            updateClientTable();
            drawClientGraph();
            updateClients();
        }
    });
}

window.flushTable = flushTable;

/*
 * What the filters find beyond the plain text of the table: the
 * terms the code adds itself, each with what it stands for. Every
 * word typed has to match somewhere, as part of a word too, case
 * does not matter. test_filter_help.py checks that each finds what
 * it says.
 */
const FILTER_HELP = [
    ["ch:36", "channel, exactly"],
    ["80mhz", "width (20mhz \u2026 320mhz)"],
    ["2.4ghz", "band, or 5ghz"],
    ["wifi6", "standard (wifi4 \u2026 wifi7), also ax"],
    ["wpa3", "security as in the table (open, owe, wpa2-eap \u2026)"],
    ["sae", "AKM (psk, eap, owe \u2026), also in the RSNE Override"],
    ["ccmp", "cipher (tkip, gcmp-256 \u2026)"],
    ["pmf:required", "PMF required, capable or off"],
    ["wps", "WPS on"],
    ["de", "country, two letters"],
    ["2ss", "spatial streams"],
    ["mesh", "802.11s mesh point"],
    ["ibss", "ad hoc, also adhoc"],
    ["mlo", "multi-link (Wi-Fi 7)"],
    ["drone", "Remote ID, also remote id"],
    ["changed", "configuration changed (the bell)"],
    ["fastbeacons", "beacons faster than their interval"],
    ["probetsf0", "timestamp 0 in every probe response"],
    ["dtim:3", "DTIM period, exactly"],
    ["mdid:4a2b", "802.11r mobility domain"],
    ["ranging", "FTM frames seen with this BSSID"],
    ["ftm responder", "FTM announced (also ftm initiator)"],
    ["colour change", "BSS colour change announced"],
    ["broken suite", "cipher suite under a misplaced OUI"],
    ["basic:1", "a basic rate in Mbit/s, exactly (basic:none: none marked)"],
    ["headunit", "a car's (Car Connectivity Consortium element, CarPlay accessory)"],
    ["camera", "wireless camera kit (Xiongmai/AltoBeam element)"],
    ["punctured", "Wi-Fi 7 subchannels left out (preamble puncturing)"],
    ["twt", "Target Wake Time offered or scheduled (twt schedule: a broadcast one)"],
    ["wave2", "Wi-Fi 5 AP with MU-MIMO (Wave 2), wave1 without"],
    ["collision", "BSS colour also used by another device on the channel"],
    ["broadcom chip", "Wi-Fi chip from the vendor elements"],
    ["ma-m", "BSSID from a small IEEE block, also ma-s"],
    ["mbssid", "in a Multiple BSSID set (nontransmitted: the BSSIDs without beacons of their own)"]
];

const STATION_FILTER_HELP = [
    ["ch:36", "channel, exactly"],
    ["associated", "with an AP, or probing"],
    ["wifi6", "standard (wifi4 \u2026 wifi7), also ax"],
    ["sae", "AKM of its association (psk \u2026)"],
    ["pmf", "PMF"],
    ["wmm", "WMM"],
    ["11k", "radio measurement, also 11v, 11r"],
    ["ft roam", "a fast transition (802.11r) seen"],
    ["ranging", "FTM requests seen"],
    ["twt", "Target Wake Time, the station asks for it"],
    ["mumimo", "the station takes MU-MIMO (MU beamformee)"],
    ["mlo", "multi-link (Wi-Fi 7)"],
    ["awdl", "Apple Wireless Direct Link, also apple"],
    ["broadcom chip", "Wi-Fi chip from the vendor elements"],
    ["ma-m", "address from a small IEEE block, also ma-s"]
];

function filterHelpHtml(list, what)
{
    return "Every word has to match somewhere in what the table and " +
        "the tooltip say about " + what + ", each on its own and as " +
        "part of a word too: names, addresses, vendor, the tooltip's " +
        "lines and its notes (<code>tkip</code>, <code>evil twin</code> " +
        "\u2026). Words in quotes only together, in that order: " +
        "<code>\"no bss load element\"</code>. Further terms:<br>" +
        list.map(([term, meaning]) =>
            "<code>" + escapeHTML(term) + "</code> " + escapeHTML(meaning))
        .join(" \u00b7 ");
}

function toggleFilterHelp(id)
{
    const box = document.getElementById(id);

    if (box.style.display === "none")
    {
        box.innerHTML = id === "filterHelp"
            ? filterHelpHtml(FILTER_HELP, "a BSS")
            : filterHelpHtml(STATION_FILTER_HELP, "a station");
        box.style.display = "";
    }
    else
        box.style.display = "none";
}

window.toggleFilterHelp = toggleFilterHelp;


function toggleScanPanel(force)
{
    const body = document.getElementById("scanBody");

    const open =
        (force === undefined)
            ? (body.style.display === "none")
            : force;

    body.style.display = open ? "block" : "none";

    document.getElementById("scanCaret").innerHTML =
        open ? "&#9662;" : "&#9656;";

    try
    {
        localStorage.setItem("scanPanelOpen", open ? "1" : "0");
    }
    catch (e)
    {
        // Private mode or storage disabled, not important
    }
}


function sendFastSweep(on)
{
    queueCommand("/api/mode?fast=" + (on ? 1 : 0), r =>
    {
        if (r && r.fast === (on ? 1 : 0))
        {
            fastWanted  = null;
            fastRetries = 0;

            if (liveData)
                liveData.fast = r.fast;
        }
    });
}


function setFastSweep(on)
{
    fastWanted  = on;
    fastRetries = 0;

    sendFastSweep(on);
}


/*
 * The channel checkboxes are the one control that is not
 * applied on click.
 *
 * Changing the selection restarts the sweep and clears the
 * history, so it is collected first and sent on Apply. The
 * button says so by lighting up while the selection on screen
 * differs from what the device is scanning.
 */
let channelsDirty = false;


function markChannelsDirty()
{
    channelsDirty = true;

    const btn = document.getElementById("applyBtn");

    if (btn)
        btn.classList.add("pending");

    updateScanInfo();
}


// Mirror the device's selection while nothing is pending
function syncChannelBoxes(list)
{
    if (channelsDirty || !list)
        return;

    const wanted = new Set(list);

    document.querySelectorAll("#channels24 input, .channels input")
        .forEach(cb =>
    {
        cb.checked = wanted.has(parseInt(cb.value, 10));
    });
}


function updateScanInfo()
{
    const count = selectedChannels().length;

    const dwell = 120;

    let text =
        count +
        " channels selected | approx. " +
        (count * dwell / 1000).toFixed(2) +
        " s per sweep";

    // Once the device reports a plan, show what is really scanned
    if (liveData && liveData.plan)
    {
        if (liveData.fast)
        {
            text =
                liveData.plan + " of " + count +
                " channels in the fast plan | approx. " +
                (liveData.plan * dwell / 1000).toFixed(2) +
                " s per sweep";
        }
        else
        {
            text =
                count + " channels | approx. " +
                (liveData.plan * dwell / 1000).toFixed(2) +
                " s per sweep";
        }
    }

    if (channelsDirty)
        text += " | selection changed, press Apply";

    document.getElementById("scanInfo").innerText = text;

    updateRestoreButtons();
}


/*
 * A click on a BSS or an AP node narrows the sweep to one
 * channel. Whenever the sweep differs from the default channel
 * plan, the BSSID and station views offer the way back; while
 * it is narrow they also say which channels are left.
 */
const RESTRICTED_MAX = 4;

function updateRestoreButtons()
{
    const chans = selectedChannels();
    const def   = defaultPlan();

    const differs = chans.length > 0 &&
        (chans.length !== def.length ||
         chans.some(ch => !def.includes(ch)));

    document.querySelectorAll(".restoreBtn").forEach(b =>
    {
        b.style.display = differs ? "" : "none";

        b.innerText = "Back to default channels" +
            (chans.length <= RESTRICTED_MAX
                ? " (now: ch " + chans.join(", ") + ")"
                : " (now: " + chans.length + " of " + def.length + ")");
    });
}


// ==========================================================
// Operating mode
//
// Wi-Fi promiscuous mode and BLE share the radio, so only
// one of them runs at a time.
// ==========================================================

function setMode(mode)
{
    uiPage = mode;

    // Switch the page right away. Waiting for /api/status only
    // worked when the mode actually changed, so coming back
    // from settings to the mode that was already active did
    // nothing at all.
    applyModeUI();

    document.getElementById("status").innerText = "Switching mode...";

    // The switch itself happens in loop() on the device.
    // pollLoop() picks up the new mode from /api/status.
    queueCommand("/api/mode?mode=" + mode);
}


// Remember capture mode, stored on the sensor
function setKeepMode(on)
{
    queueCommand("/api/mode?keepmode=" + (on ? 1 : 0));
}

window.setKeepMode = setKeepMode;


function setActiveScan(on)
{
    queueCommand("/api/mode?active=" + (on ? 1 : 0));
}


/*
 * The page shown and the radio mode are two different things:
 * settings can be looked at without interrupting a scan.
 */
let uiPage = "wifi";


function showSettings(tab)
{
    uiPage = "settings";

    applyModeUI();

    showSettingsTab(tab || settingsTab());

    updateSystem();
    updateSnapshots();
}


/*
 * The tab of Settings shown, kept per browser; Sensor when none was
 * picked yet or the stored one no longer exists.
 */
const SETTINGS_TABS = ["sensor", "network", "capture", "snapshots", "log",
                       "diag"];

function settingsTab()
{
    let tab = null;

    try
    {
        tab = localStorage.getItem("wlanscout.settingsTab");
    }
    catch (e)
    {
    }

    return SETTINGS_TABS.includes(tab) ? tab : "sensor";
}

function showSettingsTab(tab)
{
    if (!SETTINGS_TABS.includes(tab))
        tab = "sensor";

    // A recording's graphs open in Capture end with it
    if (tab !== "capture")
        closeWatchView();

    document.querySelectorAll("#setTabs button").forEach(b =>
        b.classList.toggle("active", b.dataset.tab === tab));

    document.querySelectorAll(".setPane").forEach(p =>
        p.classList.toggle("active",
            p.id === "set" + tab[0].toUpperCase() + tab.slice(1)));

    try
    {
        localStorage.setItem("wlanscout.settingsTab", tab);
    }
    catch (e)
    {
    }
}

window.showSettingsTab = showSettingsTab;

// The "?" of a Settings box opens its explanation
function toggleSetHelp(button)
{
    const help = button.closest(".section").querySelector(".setHelp");

    if (help)
        help.classList.toggle("open");
}

window.toggleSetHelp = toggleSetHelp;

// The short status beside a tab
function setHint(id, text)
{
    const el = document.getElementById(id);

    if (el)
        el.innerText = text || "";
}


function applyModeUI()
{
    if (uiPage !== "settings")
        closeWatchView();

    const views = {
        wifi: "wifiMode",
        ble: "bleMode",
        zb: "zbMode",
        settings: "settingsMode"
    };

    Object.keys(views).forEach(key =>
    {
        document.getElementById(views[key])
            .classList.toggle("active", key === uiPage);
    });

    document.getElementById("modeWifiBtn")
        .classList.toggle("active", scanMode === "wifi");

    document.getElementById("modeBleBtn")
        .classList.toggle("active", scanMode === "ble");

    document.getElementById("modeZbBtn")
        .classList.toggle("active", scanMode === "zb");

    document.getElementById("pageSettingsBtn")
        .classList.toggle("active", uiPage === "settings");

    const note = document.getElementById("modeNote");

    if (scanMode === "wifi")
    {
        note.classList.remove("on");
    }
    else
    {
        note.classList.add("on");

        note.innerText =
            (scanMode === "ble" ? "BLE" : "802.15.4") +
            " mode active. Wi-Fi scanning is halted; the radio" +
            " is shared, so only one mode runs at a time.";
    }

    document.getElementById("bleModeBtn").style.display =
        scanMode === "ble" ? "none" : "inline-block";

    document.getElementById("zbModeBtn").style.display =
        scanMode === "zb" ? "none" : "inline-block";
}


// ==========================================================
// Pause
// ==========================================================

function togglePause()
{
    paused = !paused;

    const btn = document.getElementById("pauseBtn");

    // Two heavy bars for pause; U+FE0E keeps the triangle a plain
    // symbol, not an emoji
    btn.innerText = paused ? "\u25B6\uFE0E Resume"
                           : "\u275A\u275A Pause";

    btn.classList.toggle("paused", paused);

    document.getElementById("pausedBadge")
        .classList.toggle("on", paused);

    // Back from a pause: the next round fetches everything
    if (!paused)
        pollTick = -1;
}


// ==========================================================
// Tabs
// ==========================================================

function showView(id, button)
{
    document.querySelectorAll(".view").forEach(
        e => e.classList.remove("active")
    );

    document.querySelectorAll(".tab").forEach(
        e => e.classList.remove("active")
    );

    document.getElementById(id).classList.add("active");

    button.classList.add("active");

    if (id === "networkView")
        drawNetworkGraph();

    if (id === "spectrumView")
    {
        drawSpectrum();
        drawWaterfall();
    }

    if (id === "clientView")
        drawClientGraph();

    if (id === "catalogView")
        updateCatalog(true);

}


// ==========================================================
// Canvas helper
// ==========================================================

function resizeCanvas(canvas, ctx)
{
    const dpr = window.devicePixelRatio || 1;

    const rect = canvas.getBoundingClientRect();

    canvas.width = rect.width * dpr;
    canvas.height = rect.height * dpr;

    ctx.setTransform(dpr, 0, 0, dpr, 0, 0);

    return {
        width: rect.width,
        height: rect.height
    };
}


// ==========================================================
// Tooltip
// ==========================================================

// Fetches must not hang forever: if the device stops
// servicing its socket the browser would otherwise wait
// indefinitely and the status line would never change.
function timeoutSignal(ms)
{
    const controller = new AbortController();

    setTimeout(() => controller.abort(), ms);

    return controller.signal;
}


// ==========================================================
// Transport: the web server, or the sensor's USB port
// ==========================================================
//
// Served by the sensor, the page asks it over HTTP. Opened from a
// static copy (https, a phone with the sensor on its USB-C port)
// it talks to the chip's own USB port with WebUSB instead; the
// sensor answers the same API there. The protocol is described in
// the firmware at "Requests over Ethernet or USB": a request line
// "GET /api/...", the answer 0x02, a header line "200 type [file]"
// and the body in chunks of a two-byte length, ended by length 0.

// The sensor never serves https, so this copy came from elsewhere
/*
 * The static copy: published over https, or served from this computer
 * for a try (http://localhost is a secure context as well, so WebUSB
 * works there). The sensor's own page is plain http from its address.
 */
function isStaticPage()
{
    return location.protocol === "https:" ||
           ["localhost", "127.0.0.1", "[::1]"].includes(location.hostname);
}

// The open USB link, null without one
let usbLink = null;

// Espressif's USB Serial/JTAG
const USB_VENDOR_ESPRESSIF = 0x303a;

/*
 * Reads the answers out of the byte stream. Bytes before the
 * start byte are skipped, so a half answer after a reset does no
 * harm; but for USB_PUT_ACK, the sensor's go-ahead for the next
 * piece of a PUT.
 */
const USB_PUT_PIECE = 2048;
const USB_PUT_ACK = 0x06;

class UsbAnswerParser
{
    constructor(onAnswer, onAck = () => { })
    {
        this.onAnswer = onAnswer;
        this.onAck = onAck;
        this.reset();
    }

    reset()
    {
        this.state = "idle";
        this.head = [];
        this.parts = [];
        this.lengthBytes = [];
        this.left = 0;
    }

    feed(bytes)
    {
        let i = 0;

        while (i < bytes.length)
        {
            if (this.state === "idle")
            {
                const b = bytes[i++];

                if (b === 0x02)
                {
                    this.state = "head";
                    this.head = [];
                }
                else if (b === USB_PUT_ACK)
                {
                    this.onAck();
                }
            }
            else if (this.state === "head")
            {
                const b = bytes[i++];

                if (b === 0x0a)
                {
                    this.state = "length";
                    this.lengthBytes = [];
                    this.parts = [];
                }
                else
                {
                    this.head.push(b);
                }
            }
            else if (this.state === "length")
            {
                this.lengthBytes.push(bytes[i++]);

                if (this.lengthBytes.length === 2)
                {
                    this.left = this.lengthBytes[0] |
                                (this.lengthBytes[1] << 8);
                    this.lengthBytes = [];

                    if (this.left === 0)
                        this.finish();
                    else
                        this.state = "body";
                }
            }
            else
            {
                const take = Math.min(this.left, bytes.length - i);

                this.parts.push(bytes.slice(i, i + take));
                this.left -= take;
                i += take;

                if (this.left === 0)
                    this.state = "length";
            }
        }
    }

    finish()
    {
        const words = new TextDecoder().decode(
            new Uint8Array(this.head)).split(" ");

        const total = this.parts.reduce((n, p) => n + p.length, 0);
        const body = new Uint8Array(total);

        let at = 0;

        this.parts.forEach(p =>
        {
            body.set(p, at);
            at += p.length;
        });

        this.reset();

        this.onAnswer({
            status: parseInt(words[0], 10) || 0,
            type: words[1] || "",
            filename: words[2] || "",
            body
        });
    }
}

// An answer that looks enough like fetch's Response for the page
function usbResponse(answer)
{
    const text = () => new TextDecoder().decode(answer.body);

    return {
        ok: answer.status >= 200 && answer.status < 300,
        status: answer.status,
        filename: answer.filename,
        json: async () => JSON.parse(text()),
        text: async () => text(),
        blob: async () => new Blob([answer.body], { type: answer.type })
    };
}

class UsbLink
{
    constructor(device, epIn, epOut)
    {
        this.device = device;
        this.epIn = epIn;
        this.epOut = epOut;
        this.closed = false;
        this.queue = [];
        this.current = null;
        this.parser = new UsbAnswerParser(a => this.answered(a),
                                          () => this.acked());
        this.ackWaiter = null;
    }

    // The device: chosen by the user, or one already allowed (a
    // sensor coming back after a firmware update)
    static async open(known = null)
    {
        const device = known || await navigator.usb.requestDevice(
            { filters: [{ vendorId: USB_VENDOR_ESPRESSIF }] });

        await device.open();

        let ctrl, data;

        try
        {
            if (!device.configuration)
                await device.selectConfiguration(1);

            const ifaces = device.configuration.interfaces;

            ctrl = ifaces.find(i => i.alternates[0].interfaceClass === 2);
            data = ifaces.find(i => i.alternates[0].interfaceClass === 10);

            if (!ctrl || !data)
                throw new Error("no serial interface on this device");

            await device.claimInterface(ctrl.interfaceNumber);
            await device.claimInterface(data.interfaceNumber);
        }
        catch (e)
        {
            // Claimed by the system's serial driver, on Linux: let
            // go, so that Web Serial can have it
            await device.close().catch(() => { });
            throw e;
        }

        const eps = data.alternates[0].endpoints;

        // DTR on, RTS off: RTS is what resets the chip
        await device.controlTransferOut({
            requestType: "class", recipient: "interface",
            request: 0x22, value: 0x01, index: ctrl.interfaceNumber });

        const link = new UsbLink(device,
                                 eps.find(e => e.direction === "in"),
                                 eps.find(e => e.direction === "out"));

        link.readLoop();

        return link;
    }

    /*
     * Google's web-serial-polyfill cannot be used here: the ESP
     * ends a transfer with an empty packet, which the polyfill
     * hands to its stream and the stream refuses. Empty reads are
     * simply skipped.
     */
    async readLoop()
    {
        try
        {
            while (!this.closed)
            {
                const r = await this.device.transferIn(
                    this.epIn.endpointNumber, this.epIn.packetSize * 64);

                if (r.status !== "ok")
                    throw new Error("USB transfer " + r.status);

                if (r.data && r.data.byteLength)
                    this.parser.feed(new Uint8Array(r.data.buffer,
                        r.data.byteOffset, r.data.byteLength));
            }
        }
        catch (e)
        {
            this.fail(e);
        }
    }

    /*
     * One request at a time: the sensor answers in order. With a
     * body (Uint8Array) it goes as "PUT url&len=..." and the bytes
     * right after the line, see usbApiRequest() in the firmware.
     */
    request(url, body, options = {})
    {
        // Closed, the queue is never worked off: a request would wait
        // for ever
        if (this.closed)
            return Promise.reject(new Error("USB link closed"));

        return new Promise((resolve, reject) =>
        {
            this.queue.push({ url, body, resolve, reject,
                              timeout: options.timeout || 30000,
                              progress: options.progress });
            this.next();
        });
    }

    next()
    {
        if (this.current || !this.queue.length || this.closed)
            return;

        this.current = this.queue.shift();

        // A pcap of the whole ring takes a few seconds
        this.current.timer = setTimeout(() =>
        {
            const c = this.current;

            this.current = null;
            this.parser.reset();
            c.reject(new Error("USB: no answer for " + c.url));
            this.next();
        }, this.current.timeout);

        const c = this.current;

        if (!c.body)
        {
            this.write(
                new TextEncoder().encode("GET " + c.url + "\n"))
                .catch(e => this.fail(e));
            return;
        }

        this.sendBody(c).catch(e => this.fail(e));
    }

    /*
     * The bytes go in pieces of USB_PUT_PIECE, each but the last
     * after the sensor's USB_PUT_ACK for the one before: it drops
     * what does not fit its receive queue while it writes the flash.
     */
    async sendBody(c)
    {
        await this.write(
            new TextEncoder().encode("PUT " + c.url + "\n"));

        for (let at = 0; at < c.body.length && !this.closed;
             at += USB_PUT_PIECE)
        {
            const end = Math.min(at + USB_PUT_PIECE, c.body.length);
            const ack = end < c.body.length ? this.nextAck() : null;

            await this.write(
                c.body.subarray(at, end));

            if (c.progress)
                c.progress(end, c.body.length);

            // No go-ahead: stop sending; the sensor gives up after
            // 10 s without data and answers with its error
            if (ack && !await ack)
                break;
        }
    }

    // True on the sensor's next USB_PUT_ACK, false after 15 s
    nextAck()
    {
        return new Promise(resolve =>
        {
            const timer = setTimeout(() =>
            {
                this.ackWaiter = null;
                resolve(false);
            }, 15000);

            this.ackWaiter = () =>
            {
                clearTimeout(timer);
                this.ackWaiter = null;
                resolve(true);
            };
        });
    }

    acked()
    {
        if (this.ackWaiter)
            this.ackWaiter();
    }

    answered(answer)
    {
        const c = this.current;

        if (!c)
            return;

        clearTimeout(c.timer);
        this.current = null;

        c.resolve(usbResponse(answer));

        this.next();
    }

    fail(error)
    {
        if (this.closed)
            return;

        this.closed = true;

        const waiting = (this.current ? [this.current] : []).concat(this.queue);

        this.current = null;
        this.queue = [];

        waiting.forEach(c =>
        {
            clearTimeout(c.timer);
            c.reject(error);
        });

        if (usbLink === this)
        {
            usbLink = null;
            showUsbState("USB lost: " + (error.message || error));
        }
    }

    write(bytes)
    {
        return this.device.transferOut(this.epOut.endpointNumber, bytes);
    }

    async closeDevice()
    {
        await this.device.close();
    }

    async close()
    {
        this.fail(new Error("closed"));

        try
        {
            await this.closeDevice();
        }
        catch (e)
        {
        }
    }
}

/*
 * The same link through Web Serial, for a desktop where the system's
 * serial driver holds the board (Linux: cdc_acm, /dev/ttyACM0) and
 * WebUSB cannot claim it. The bytes are the same; only the port is
 * opened differently, with DTR on and RTS off as above.
 */
class SerialLink extends UsbLink
{
    static async open(known = null)
    {
        const port = known || await navigator.serial.requestPort(
            { filters: [{ usbVendorId: USB_VENDOR_ESPRESSIF }] });

        await port.open({ baudRate: 115200, bufferSize: 65536 });
        await port.setSignals({ dataTerminalReady: true,
                                requestToSend: false });

        const link = new SerialLink(null, null, null);

        link.port = port;
        link.writer = port.writable.getWriter();
        link.readLoop();

        return link;
    }

    async readLoop()
    {
        try
        {
            this.reader = this.port.readable.getReader();

            while (!this.closed)
            {
                const { value, done } = await this.reader.read();

                if (done)
                    throw new Error("serial port closed");

                if (value && value.length)
                    this.parser.feed(value);
            }
        }
        catch (e)
        {
            this.fail(e);
        }
    }

    write(bytes)
    {
        return this.writer.write(bytes);
    }

    async closeDevice()
    {
        await this.reader?.cancel().catch(() => { });
        this.reader?.releaseLock();
        this.writer?.releaseLock();
        await this.port.close();
    }
}

/*
 * How the link was made last, "usb" (WebUSB) or "serial" (Web
 * Serial): a sensor coming back after a firmware update is taken up
 * the same way.
 */
let lastLinkKind = null;

/*
 * fetch() for the API: HTTP when the sensor served the page, USB
 * when connected that way. A static copy without a link has no
 * sensor to ask.
 */
function api(url, options = {})
{
    if (snapshotView && snapshotServes(url))
        return Promise.resolve(snapshotAnswer(url));

    if (snapshotView && snapshotView.catalogframes &&
        snapshotPath(url) === "/api/catalog.pcap")
        return Promise.resolve(snapshotCatalogPcap(url));

    if (usbLink)
        return withSignal(usbLink.request(url), options.signal);

    if (isStaticPage())
        return Promise.reject(new Error("not connected"));

    return fetch(url, options);
}

// An AbortSignal for a USB request as fetch() has it: given up after
// a time limit, so a request to a sensor gone away cannot hold up
// whoever waits for it
function withSignal(promise, signal)
{
    if (!signal)
        return promise;

    return new Promise((resolve, reject) =>
    {
        if (signal.aborted)
            return reject(new Error("aborted"));

        signal.addEventListener("abort",
                                () => reject(new Error("aborted")));
        promise.then(resolve, reject);
    });
}

// Save an answer as a file: a link for HTTP, a blob over USB
/*
 * Said under a failed pcap download while a snapshot is shown: the
 * snapshot keeps no frames, the link asks the connected sensor.
 */
const SNAPSHOT_PCAP_NOTE =
    "This is a snapshot: it keeps no frames, the link asks the " +
    "connected sensor for what its capture holds now. The frames of " +
    "that moment may have been overwritten since, and for a snapshot " +
    "from another sensor they were never there.";

// The same for the IE catalog of a snapshot without its frames
const SNAPSHOT_CATALOG_NOTE =
    "This snapshot keeps no catalog frames (taken before 2.8.21 or " +
    "without the catalog): the link asks the connected sensor, and " +
    "for a snapshot from another sensor they are not there.";

// Over HTTP outside a snapshot a plain link; otherwise fetched here
async function apiDownload(url)
{
    if (!usbLink && !snapshotView)
    {
        window.location = url;
        return;
    }

    const note = !snapshotView ? ""
        : url.startsWith("/api/pcap") ? "\n\n" + SNAPSHOT_PCAP_NOTE
        : url.startsWith("/api/catalog.pcap") && !snapshotView.catalogframes
            ? "\n\n" + SNAPSHOT_CATALOG_NOTE : "";

    try
    {
        const response = await api(url);

        if (!response.ok)
        {
            alert((await response.text()).trim() + note);
            return;
        }

        // Over USB the answer names the file, over HTTP the header
        const disposition = (response.headers &&
            response.headers.get("Content-Disposition")) || "";

        saveBlob(await response.blob(), response.filename ||
                 (disposition.match(/filename=([^;]+)/) || [])[1] ||
                 "download");
    }
    catch (e)
    {
        alert("Download failed: " + (e.message || e) + note);
    }
}

/*
 * Send a file to the sensor: over USB as a PUT with the bytes behind
 * the request line, over HTTP as a multipart upload, as the firmware
 * update does.
 */
function apiUpload(url, bytes)
{
    if (snapshotView && snapshotServes(url))
        return Promise.reject(new Error("not while a snapshot is shown"));

    if (usbLink)
        return usbLink.request(url, bytes);

    if (isStaticPage())
        return Promise.reject(new Error("not connected"));

    const form = new FormData();

    form.append("file", new Blob([bytes], { type: "application/json" }),
                "snapshot.json");

    return fetch(url, { method: "POST", body: form });
}

// Hand a file made in the page to the browser to save
function saveBlob(blob, filename)
{
    const a = document.createElement("a");

    a.href = URL.createObjectURL(blob);
    a.download = filename;

    document.body.appendChild(a);
    a.click();
    a.remove();

    setTimeout(() => URL.revokeObjectURL(a.href), 60000);
}

// A JSON answer in a new tab, as /api/export opens
async function apiOpen(url)
{
    if (!usbLink)
    {
        window.open(url, "_blank");
        return;
    }

    try
    {
        const response = await api(url);

        window.open(URL.createObjectURL(await response.blob()), "_blank");
    }
    catch (e)
    {
        alert("Failed: " + (e.message || e));
    }
}

// The pcap links in the tables: over USB they download by script
function apiLink(event, a)
{
    event.stopPropagation();

    if (!usbLink && !snapshotView)
        return true;

    event.preventDefault();

    apiDownload(a.getAttribute("href"));

    return false;
}


// ==========================================================
// Snapshots: a moment kept on the sensor, read back later
// ==========================================================

/*
 * The snapshot being viewed, as the sensor writes it (see
 * "Snapshots" in the firmware): the answers of the read-only
 * endpoints, keyed by the URL the page asks for. While it is set,
 * api() answers those from it; everything else, the snapshot list
 * included, still goes to the sensor. Declared with the other
 * state at the top.
 */
function snapshotPath(url)
{
    return url.split("?")[0];
}

/*
 * Every endpoint a snapshot can hold, whether this one kept it or
 * not: one left out by Keep answers 404 rather than coming live from
 * the sensor, which would mix today's stations into an old picture.
 */
const SNAPSHOT_PATHS = ["/api/status", "/api/plan", "/api/live",
    "/api/networks", "/api/changes", "/api/clients", "/api/assochistory",
    "/api/catalog",
    "/api/history", "/api/ble", "/api/blehits", "/api/zb",
    "/api/zbwaterfall"];

function snapshotServes(url)
{
    return SNAPSHOT_PATHS.includes(snapshotPath(url));
}

/*
 * The IE catalog's frames out of a snapshot that keeps them (see
 * writeSnapshotFrames() in the firmware): all of them, or with k and
 * id those carrying that row, as the sensor's /api/catalog.pcap.
 */
function snapshotCatalogPcap(url)
{
    const kept = snapshotView.catalogframes;
    const args = new URLSearchParams(url.split("?")[1] || "");
    const one  = args.has("k") && args.has("id");
    const k    = Number(args.get("k"));
    const id   = Number(args.get("id"));

    // Each frame lists its rows as kind, key, kind, key, ...
    const frames = kept.frames.filter(([, rows]) => !one ||
        rows.some((v, i) => i % 2 === 0 && v === k && rows[i + 1] === id));

    if (!frames.length)
        return new Response(one ? "No frames for this entry in this snapshot."
                                : "No frames in this snapshot's catalog.",
                            { status: 404 });

    const bytes = text => Uint8Array.from(atob(text), c => c.charCodeAt(0));

    let name = "element-catalog.pcap";

    const catalog = snapshotView.answers["/api/catalog"];
    const entry   = one && catalog && (catalog.entries || [])
        .find(e => e.k === k && e.id === id);

    if (entry)
        name = catalogFileName(entry, catalogName(entry)[1]);

    return new Response(
        new Blob([bytes(kept.hdr), ...frames.map(f => bytes(f[0]))],
                 { type: "application/vnd.tcpdump.pcap" }),
        { status: 200,
          headers: { "Content-Disposition": "attachment; filename=" + name } });
}

// The exact URL, else any answer of the same endpoint
function snapshotAnswer(url)
{
    const answers = snapshotView.answers;

    let body = answers[url];

    if (body === undefined)
    {
        const key = Object.keys(answers)
            .find(k => snapshotPath(k) === snapshotPath(url));

        body = key ? answers[key] : null;
    }

    if (body === null || body === undefined)
        return new Response("Not in this snapshot", { status: 404 });

    return new Response(JSON.stringify(body),
        { status: 200, headers: { "Content-Type": "application/json" } });
}

// "2026-10-13 14:50" or, without a clock, the uptime then
function snapshotTimeText(s)
{
    return s.epoch ? stampText(s.epoch, 0)
                   : uptimeText(s.uptime) + " after power-on";
}

// Whatever the page collected from the other source goes
function resetViewData()
{
    liveData = null;
    historyData = null;
    networks = [];
    // The Absent view is of the live sensor only: a snapshot keeps
    // none of them
    showAbsent = false;
    absentNetworks = [];
    absentSix = [];
    absentCount = 0;
    timeline = new Map();
    timelineAllAt = 0;
    timelineAsked = new Map();
    timelineImages = new Map();
    stations = [];
    awdlDevices = [];
    assocHistory = null;
    catalogData = null;
    bleDevices = [];
    zbData = null;
    zbWaterfallData = null;

    Object.keys(apNameCache).forEach(k => delete apNameCache[k]);
    Object.keys(apNameFromStation).forEach(k => delete apNameFromStation[k]);

    hideTip();

    // The next round fetches everything
    pollTick = -1;
}

function enterSnapshot(data)
{
    if (!data || data.wlanscout_snapshot !== 1 || !data.answers)
        throw new Error("not a wlanscout+ snapshot");

    snapshotView = data;

    resetViewData();
    resetChanges();

    const st = data.answers["/api/status"] || {};

    uiPage = st.mode === 1 ? "ble" : (st.mode === 2 ? "zb" : "wifi");
    scanMode = uiPage;

    applyModeUI();
    showSnapshotBar();
    loadChannelPlan();
}

function leaveSnapshot()
{
    snapshotView = null;

    resetViewData();
    resetChanges();
    showSnapshotBar();
    loadChannelPlan();
}

window.leaveSnapshot = leaveSnapshot;

function showSnapshotBar()
{
    const bar = document.getElementById("snapshotBar");

    bar.classList.toggle("on", !!snapshotView);

    // Flush empties the sensor's live tables, nothing a snapshot has
    document.querySelectorAll(".flushBtn").forEach(b =>
    {
        b.dataset.title = b.dataset.title || b.title;
        b.disabled = !!snapshotView;
        b.title = snapshotView ? "Not in a snapshot: Back to live first"
                               : b.dataset.title;
    });

    if (!snapshotView)
    {
        bar.innerHTML = "";
        return;
    }

    const s = snapshotView;

    bar.innerHTML = "Snapshot " + s.seq +
        (s.name ? " “" + escapeHTML(s.name) + "”" : "") +
        (s.sensor ? " of sensor " + escapeHTML(s.sensor) : "") +
        ", " + snapshotTimeText(s) +
        (s.fw ? ", firmware " + escapeHTML(s.fw) : "") +
        (s.parts !== undefined && s.parts !== 127
            ? " (without " + snapshotPartsText(127 & ~s.parts) + ")"
            : "") +
        ": the page shows that moment, the sensor is not asked" +
        "<button onclick='leaveSnapshot()'>Back to live</button>";
}

async function viewSnapshot(seq)
{
    try
    {
        const response = await api("/api/snapshot?get=" + seq,
                                   { cache: "no-store" });

        if (!response.ok)
            throw new Error(await response.text());

        enterSnapshot(await response.json());

        // An imported one carries its old number inside
        snapshotView.seq = seq;
        showSnapshotBar();
    }
    catch (e)
    {
        alert("Cannot open snapshot " + seq + ": " + (e.message || e));
    }
}

window.viewSnapshot = viewSnapshot;

/*
 * From the camera button on any view or from Settings. The answer
 * shows on the button, green or red as the board's LED, and in
 * the status line for a few seconds.
 */
async function takeSnapshot()
{
    let text;
    let ok = false;

    try
    {
        const response = await api("/api/snapshot?take=1",
                                   { cache: "no-store" });

        const list = await response.json();

        ok = !!list.taken;

        text = ok ? "Snapshot " + list.taken + " kept on the sensor " +
                    "(Settings, Snapshots)"
                  : "The snapshot could not be written";

        showSnapshotList(list);
    }
    catch (e)
    {
        text = "No snapshot: " + (e.message || e);
    }

    const button = document.getElementById("snapBtn");
    const status = document.getElementById("status");

    button.classList.remove("ok", "bad");
    button.classList.add(ok ? "ok" : "bad");

    status.innerText = text;
    holdStatus(5000);

    setTimeout(() =>
    {
        button.classList.remove("ok", "bad");

        if (status.innerText === text)
            status.innerText = "";
    }, 5000);
}

// The checkboxes under Keep, as bits for /api/snapshot?parts=
async function setSnapshotParts()
{
    let parts = 0;

    document.querySelectorAll("#snapParts input").forEach(box =>
    {
        if (box.checked)
            parts |= Number(box.dataset.bit);
    });

    try
    {
        const response = await api("/api/snapshot?parts=" + parts,
                                   { cache: "no-store" });

        showSnapshotList(await response.json());
    }
    catch (e)
    {
        updateSnapshots();
    }
}

document.querySelectorAll("#snapParts input").forEach(box =>
    box.addEventListener("change", setSnapshotParts));

// "networks, spectrum" for the bits set
function snapshotPartsText(parts)
{
    const names = ["networks", "stations", "association history",
                   "spectrum", "IE catalog", "BLE", "802.15.4"];

    return names.filter((name, i) => parts & (1 << i)).join(", ");
}

window.takeSnapshot = takeSnapshot;

// The last list from the sensor, for the name to start from
let snapshotList = [];

async function renameSnapshot(seq)
{
    const old = (snapshotList.find(s => s.seq === seq) || {}).name || "";

    const name = prompt("Name for snapshot " + seq +
                        " (empty removes it):", old);

    if (name === null)
        return;

    try
    {
        await api("/api/snapshot?rename=" + seq + "&name=" +
                  encodeURIComponent(name.trim()), { cache: "no-store" });
    }
    catch (e)
    {
        alert("Cannot rename: " + (e.message || e));
    }

    updateSnapshots();
}

window.renameSnapshot = renameSnapshot;

async function deleteSnapshot(seq)
{
    if (!confirm("Delete snapshot " + seq + "?"))
        return;

    await api("/api/snapshot?del=" + seq, { cache: "no-store" });

    updateSnapshots();
}

window.deleteSnapshot = deleteSnapshot;

// Every snapshot on the sensor gone, after asking
async function clearSnapshots()
{
    const count = snapshotList.length;

    if (!count)
    {
        alert("There are no snapshots on the sensor");
        return;
    }

    if (!confirm("Delete all " + count + " snapshot" +
                 (count === 1 ? "" : "s") + " on the sensor? " +
                 "Export all first to keep them."))
        return;

    try
    {
        const response = await api("/api/snapshot?clear=1",
                                   { cache: "no-store" });

        showSnapshotList(await response.json());

        snapshotStatus(count + " snapshot" + (count === 1 ? "" : "s") +
                       " deleted");
    }
    catch (e)
    {
        snapshotStatus("Clear failed: " + (e.message || e));
    }
}

window.clearSnapshots = clearSnapshots;

// Short-lived progress and result in the status line
function snapshotStatus(text, keep)
{
    const status = document.getElementById("status");

    status.innerText = text;

    if (keep)
        return;

    holdStatus(6000);

    setTimeout(() =>
    {
        if (status.innerText === text)
            status.innerText = "";
    }, 6000);
}

// ==========================================================
// ZIP: snapshots go out packed, a tenth of their size
// ==========================================================

/*
 * Just enough of the ZIP format for snapshot files: deflate through
 * the browser's own CompressionStream ("deflate-raw"), stored where a
 * browser lacks it, UTF-8 names, no data descriptors. Reading takes
 * the sizes from the central directory, so archives made elsewhere
 * work as well, as long as they are stored or deflated.
 */
const CRC_TABLE = (() =>
{
    const table = new Uint32Array(256);

    for (let n = 0; n < 256; n++)
    {
        let c = n;

        for (let k = 0; k < 8; k++)
            c = c & 1 ? 0xEDB88320 ^ (c >>> 1) : c >>> 1;

        table[n] = c >>> 0;
    }

    return table;
})();

function crc32(bytes)
{
    let c = 0xFFFFFFFF;

    for (let i = 0; i < bytes.length; i++)
        c = CRC_TABLE[(c ^ bytes[i]) & 0xFF] ^ (c >>> 8);

    return (c ^ 0xFFFFFFFF) >>> 0;
}

async function streamBytes(bytes, stream)
{
    const out = new Blob([bytes]).stream().pipeThrough(stream);

    return new Uint8Array(await new Response(out).arrayBuffer());
}

// MS-DOS time and date of an epoch, local time as ZIP tools expect
function dosTime(epoch)
{
    const d = new Date((epoch || Date.now() / 1000) * 1000);

    return {
        time: (d.getHours() << 11) | (d.getMinutes() << 5) |
              (d.getSeconds() >> 1),
        date: ((Math.max(d.getFullYear(), 1980) - 1980) << 9) |
              ((d.getMonth() + 1) << 5) | d.getDate()
    };
}

// files: [{name, bytes, epoch}] -> Blob of a .zip
async function makeZip(files)
{
    const enc = new TextEncoder();
    const parts = [];
    const central = [];

    let offset = 0;

    for (const f of files)
    {
        const name = enc.encode(f.name);
        const crc = crc32(f.bytes);

        let method = 0;
        let data = f.bytes;

        if (typeof CompressionStream !== "undefined")
        {
            try
            {
                data = await streamBytes(f.bytes,
                                         new CompressionStream("deflate-raw"));
                method = 8;
            }
            catch (e)
            {
                data = f.bytes;
            }
        }

        const t = dosTime(f.epoch);

        // Local file header, 30 bytes and the name
        const head = new DataView(new ArrayBuffer(30));

        head.setUint32(0, 0x04034b50, true);
        head.setUint16(4, 20, true);            // version needed
        head.setUint16(6, 0x0800, true);        // UTF-8 name
        head.setUint16(8, method, true);
        head.setUint16(10, t.time, true);
        head.setUint16(12, t.date, true);
        head.setUint32(14, crc, true);
        head.setUint32(18, data.length, true);
        head.setUint32(22, f.bytes.length, true);
        head.setUint16(26, name.length, true);
        head.setUint16(28, 0, true);

        parts.push(head.buffer, name, data);

        // Central directory record, 46 bytes and the name
        const dir = new DataView(new ArrayBuffer(46));

        dir.setUint32(0, 0x02014b50, true);
        dir.setUint16(4, 20, true);             // made by
        dir.setUint16(6, 20, true);
        dir.setUint16(8, 0x0800, true);
        dir.setUint16(10, method, true);
        dir.setUint16(12, t.time, true);
        dir.setUint16(14, t.date, true);
        dir.setUint32(16, crc, true);
        dir.setUint32(20, data.length, true);
        dir.setUint32(24, f.bytes.length, true);
        dir.setUint16(28, name.length, true);
        dir.setUint32(42, offset, true);

        central.push(dir.buffer, name);

        offset += 30 + name.length + data.length;
    }

    const size = central.reduce((n, p) => n + p.byteLength, 0);
    const end = new DataView(new ArrayBuffer(22));

    end.setUint32(0, 0x06054b50, true);
    end.setUint16(8, files.length, true);
    end.setUint16(10, files.length, true);
    end.setUint32(12, size, true);
    end.setUint32(16, offset, true);

    return new Blob(parts.concat(central, [end.buffer]),
                    { type: "application/zip" });
}

// bytes of a .zip -> [{name, bytes}]
async function readZip(bytes)
{
    const view = new DataView(bytes.buffer, bytes.byteOffset,
                              bytes.byteLength);

    // End of central directory: the last 22 bytes, or before a comment
    let end = -1;

    for (let i = bytes.length - 22; i >= Math.max(0, bytes.length - 65557);
         i--)
    {
        if (view.getUint32(i, true) === 0x06054b50)
        {
            end = i;
            break;
        }
    }

    if (end < 0)
        throw new Error("not a ZIP file");

    const count = view.getUint16(end + 10, true);
    let at = view.getUint32(end + 16, true);

    const dec = new TextDecoder();
    const files = [];

    for (let n = 0; n < count; n++)
    {
        if (view.getUint32(at, true) !== 0x02014b50)
            throw new Error("damaged ZIP directory");

        const method = view.getUint16(at + 10, true);
        const packed = view.getUint32(at + 20, true);
        const nameLen = view.getUint16(at + 28, true);
        const extraLen = view.getUint16(at + 30, true);
        const commentLen = view.getUint16(at + 32, true);
        const local = view.getUint32(at + 42, true);
        const name = dec.decode(bytes.subarray(at + 46, at + 46 + nameLen));

        at += 46 + nameLen + extraLen + commentLen;

        if (name.endsWith("/"))
            continue;

        const start = local + 30 + view.getUint16(local + 26, true) +
                      view.getUint16(local + 28, true);
        const data = bytes.subarray(start, start + packed);

        if (method === 0)
            files.push({ name, bytes: data });
        else if (method === 8)
            files.push({ name, bytes: await streamBytes(data,
                new DecompressionStream("deflate-raw")) });
        else
            throw new Error(name + ": packed in a way not supported " +
                            "(method " + method + ")");
    }

    return files;
}

// A file picked by the user: the snapshots in it, JSON or ZIP
async function snapshotsInUpload(file)
{
    const bytes = new Uint8Array(await file.arrayBuffer());

    // "PK\3\4": a ZIP, each .json in it a snapshot or an old bundle
    if (bytes[0] === 0x50 && bytes[1] === 0x4b)
    {
        let docs = [];

        for (const f of await readZip(bytes))
            if (/\.json$/i.test(f.name))
                docs = docs.concat(snapshotsInFile(
                    JSON.parse(new TextDecoder().decode(f.bytes))));

        if (!docs.length)
            throw new Error("no snapshot in " + file.name);

        return docs;
    }

    return snapshotsInFile(JSON.parse(new TextDecoder().decode(bytes)));
}

// "wlanscout-snapshot-7-Keller": number, then the name if it has one
function snapshotFileName(doc, seq)
{
    const name = (doc.name || "").replace(/[^A-Za-z0-9._-]+/g, "_")
        .replace(/^_+|_+$/g, "").slice(0, 40);

    return "wlanscout-snapshot-" + seq + (name ? "-" + name : "");
}

async function fetchSnapshot(seq)
{
    const response = await api("/api/snapshot?get=" + seq,
                               { cache: "no-store" });

    if (!response.ok)
        throw new Error("snapshot " + seq + ": " + await response.text());

    return response.json();
}

// One snapshot as a .zip holding its .json
async function exportSnapshot(seq)
{
    try
    {
        const doc = await fetchSnapshot(seq);
        const base = snapshotFileName(doc, seq);

        saveBlob(await makeZip([{
            name: base + ".json",
            bytes: new TextEncoder().encode(JSON.stringify(doc)),
            epoch: doc.epoch }]), base + ".zip");
    }
    catch (e)
    {
        snapshotStatus("Export failed: " + (e.message || e));
    }
}

window.exportSnapshot = exportSnapshot;

/*
 * Every snapshot of the sensor in one .zip, each its own .json as
 * Export gives it. Made in the page, so it works over USB as well.
 * Files of Export all before 1.73.0 held them in one JSON instead,
 *   {"wlanscout_snapshots":1, ..., "snapshots":[...]},
 * which Import still takes.
 */
async function exportAllSnapshots()
{
    try
    {
        const list = await (await api("/api/snapshot",
                                      { cache: "no-store" })).json();

        if (!list.snapshots || !list.snapshots.length)
        {
            alert("There are no snapshots on the sensor");
            return;
        }

        const files = [];
        let sensorName = "";

        for (const s of list.snapshots)
        {
            snapshotStatus("Exporting snapshot " + (files.length + 1) +
                           " of " + list.snapshots.length + " ...", true);

            const doc = await fetchSnapshot(s.seq);

            sensorName = doc.sensor || sensorName;

            files.push({ name: snapshotFileName(doc, s.seq) + ".json",
                         bytes: new TextEncoder().encode(JSON.stringify(doc)),
                         epoch: doc.epoch });
        }

        const sensor = (sensorName || "sensor")
            .replace(/[^A-Za-z0-9._-]+/g, "_");
        const day = new Date().toISOString().slice(0, 10);

        saveBlob(await makeZip(files),
                 "wlanscout-snapshots-" + sensor + "-" + day + ".zip");

        snapshotStatus(files.length + " snapshots exported");
    }
    catch (e)
    {
        snapshotStatus("Export failed: " + (e.message || e));
    }
}

window.exportAllSnapshots = exportAllSnapshots;

// The snapshots in a file: one as Export saves it, or Export all's
function snapshotsInFile(data)
{
    if (data && data.wlanscout_snapshot === 1 && data.answers)
        return [data];

    if (data && data.wlanscout_snapshots === 1 &&
        Array.isArray(data.snapshots))
        return data.snapshots.filter(s =>
            s && s.wlanscout_snapshot === 1 && s.answers);

    throw new Error("not a wlanscout+ snapshot");
}

/*
 * Put snapshots from files on the sensor, one by one, oldest first.
 * The name goes as an argument, the rest as the file is, starting
 * the way the firmware checks.
 */
async function importSnapshotFiles(input)
{
    const files = [...(input.files || [])];

    input.value = "";

    let docs = [];

    try
    {
        for (const file of files)
            docs = docs.concat(await snapshotsInUpload(file));
    }
    catch (e)
    {
        alert("Cannot import: " + (e.message || e));
        return;
    }

    if (!docs.length)
        return;

    docs.sort((a, b) => (a.epoch - b.epoch) || (a.seq - b.seq));

    if (!confirm("Import " + docs.length + " snapshot" +
                 (docs.length === 1 ? "" : "s") + " onto the sensor? " +
                 "They count as its newest; it keeps the last ten, the " +
                 "oldest make room."))
        return;

    let done = 0;
    let failed = "";

    for (const doc of docs)
    {
        snapshotStatus("Importing snapshot " + (done + 1) + " of " +
                       docs.length + " ...", true);

        const { name, ...rest } = doc;
        const bytes = new TextEncoder().encode(
            JSON.stringify({ wlanscout_snapshot: 1, ...rest }));

        try
        {
            const response = await apiUpload(
                "/api/snapshotimport?len=" + bytes.length +
                "&epoch=" + (doc.epoch || 0) +
                "&uptime=" + (doc.uptime || 0) +
                "&name=" + encodeURIComponent(name || ""), bytes);

            const answer = await response.json();

            if (!answer.ok)
                throw new Error(answer.error);

            done++;
        }
        catch (e)
        {
            failed = e.message || String(e);
            break;
        }
    }

    snapshotStatus(failed
        ? "Import stopped after " + done + " of " + docs.length + ": " +
          failed
        : done + " snapshot" + (done === 1 ? "" : "s") + " imported");

    updateSnapshots();
}

window.importSnapshotFiles = importSnapshotFiles;

function openSnapshotFile(input)
{
    const file = input.files && input.files[0];

    if (!file)
        return;

    // From a .zip of several the newest; Import takes them all
    snapshotsInUpload(file)
        .then(docs =>
        {
            docs.sort((a, b) => (a.epoch - b.epoch) || (a.uptime - b.uptime));

            enterSnapshot(docs[docs.length - 1]);

            if (docs.length > 1)
                snapshotStatus(file.name + " holds " + docs.length +
                               " snapshots, showing the newest");
        })
        .catch(e => alert("Cannot open " + file.name + ": " +
                          (e.message || e)))
        .finally(() => input.value = "");
}

window.openSnapshotFile = openSnapshotFile;

async function updateSnapshots()
{
    try
    {
        const response = await api("/api/snapshot",
                                   { cache: "no-store",
                                     signal: timeoutSignal(4000) });

        if (response.ok)
            showSnapshotList(await response.json());
    }
    catch (e)
    {
        showSnapshotList(null);
    }
}

function showSnapshotList(list)
{
    const table = document.getElementById("snapTable");
    const info = document.getElementById("snapInfo");

    if (!list || !list.snapshots)
    {
        table.innerHTML = "";
        info.innerText = "(sensor not reachable)";
        return;
    }

    info.innerText = list.fs
        ? "(" + list.snapshots.length + " of " + list.keep + ")"
        : "(no flash file system)";

    setHint("hintSnapshots", list.fs
        ? list.snapshots.length + " of " + list.keep : "");

    // Firmware before 1.70.0 keeps everything and has no setting
    document.querySelectorAll("#snapParts input").forEach(box =>
    {
        box.disabled = list.parts === undefined;
        box.checked = list.parts === undefined ||
                      !!(list.parts & Number(box.dataset.bit));
    });
    table.innerHTML = list.snapshots.slice().reverse().map(s =>
        "<tr><td>" + s.seq + "</td>" +
        "<td>" + (s.name ? "<b>" + escapeHTML(s.name) + "</b>" : "") +
        "</td>" +
        "<td>" + snapshotTimeText(s) + "</td>" +
        "<td>" + Math.round(s.bytes / 1024) + " kB</td>" +
        "<td><button onclick='window.viewSnapshot(" + s.seq +
        ")'>View</button> " +
        "<button onclick='window.exportSnapshot(" + s.seq +
        ")'>Export</button> " +
        "<button onclick='window.renameSnapshot(" + s.seq +
        ")'>Rename</button> " +
        "<button onclick='window.deleteSnapshot(" + s.seq +
        ")'>Delete</button></td></tr>").join("");

    snapshotList = list.snapshots;
}

/*
 * The sensor did not answer. Not while a snapshot is shown: the
 * sensor is not asked then, and a part the snapshot left out (the
 * spectrum, say) answers 404. That put "Connection lost" in the
 * status line every poll round and the next round took it away
 * again, the whole page jumping by a line each time.
 */
function showOffline()
{
    if (snapshotView)
        return;

    document.getElementById("status").innerText = offlineText();
}

/*
 * The sensor answers nothing while it writes a backup, 10 s and more
 * with the frame logs. A reload then breaks off the download.
 */
const BACKUP_BUSY_TEXT =
    "The sensor is busy with the backup: do not reload the page";

let backupRunning = false;

// What the status line says when the sensor does not answer
function offlineText()
{
    if (backupRunning)
        return BACKUP_BUSY_TEXT;

    return isStaticPage() && !usbLink
        ? "Not connected: plug in the sensor's USB port and press USB"
        : "Connection lost";
}

function clearOfflineText()
{
    const status = document.getElementById("status");

    if (status.innerText === offlineText() ||
        status.innerText === "Connection lost" ||
        status.innerText === BACKUP_BUSY_TEXT ||
        status.innerText.startsWith("Not connected"))
    {
        status.innerText = "";
    }
}

function showUsbState(text)
{
    const serial = usbLink instanceof SerialLink;

    [["usbBtn", "USB", usbLink && !serial],
     ["serialBtn", "Serial", serial]].forEach(([id, name, on]) =>
    {
        const button = document.getElementById(id);

        button.classList.toggle("active", !!on);
        // Red while nothing is connected, so it is the first thing
        // to press
        button.classList.toggle("unlinked", !usbLink);
        button.title = text;
        button.innerText = on ? name + " \u2713" : name;
    });

    if (!usbLink && isStaticPage())
        document.getElementById("status").innerText = text;
}

function toggleUsb()
{
    return toggleLink("usb");
}

function toggleSerial()
{
    return toggleLink("serial");
}

/*
 * The button of the link that is up closes it; the other one closes
 * it and opens its own.
 */
async function toggleLink(kind)
{
    if (usbLink)
    {
        const link = usbLink;
        const same = (link instanceof SerialLink) === (kind === "serial");

        usbLink = null;
        await link.close();
        showUsbState("disconnected");

        if (same)
            return;
    }

    try
    {
        usbLink = kind === "serial" ? await SerialLink.open()
                                    : await UsbLink.open();
        lastLinkKind = kind;

        showUsbState(kind === "serial" ? "connected over Web Serial"
                                       : "connected over USB");
        clearOfflineText();

        // The one at page load went nowhere, there was no sensor
        sendBrowserTime();

        // Fetch everything now instead of waiting for the poll
        loadChannelPlan();
        updateStatus();
        updateNetworks();
    }
    catch (e)
    {
        usbLink = null;

        // Linux: cdc_acm has the board, Web Serial goes through it
        if (kind === "usb" && navigator.serial &&
            /claim|access denied/i.test(e.message || ""))
        {
            showUsbState("USB: the system's serial driver holds the " +
                         "board, use Serial instead");
            return;
        }

        showUsbState((kind === "serial" ? "Serial: " : "USB: ") +
                     (e.message || e));
    }
}

if (navigator.serial)
{
    navigator.serial.addEventListener("disconnect", e =>
    {
        if (usbLink && usbLink.port && e.target === usbLink.port)
            usbLink.fail(new Error("sensor unplugged"));
    });

    // Back after a firmware update, as for WebUSB below
    navigator.serial.addEventListener("connect", async e =>
    {
        if (!usbReconnect || usbLink || lastLinkKind !== "serial")
            return;

        try
        {
            usbLink = await SerialLink.open(e.target);
            showUsbState("connected over Web Serial");
        }
        catch (err)
        {
            usbLink = null;
        }
    });
}

if (navigator.usb)
{
    navigator.usb.addEventListener("disconnect", e =>
    {
        if (usbLink && e.device === usbLink.device)
            usbLink.fail(new Error("sensor unplugged"));
    });

    // After a firmware update over USB the sensor restarts and comes
    // back as a new device; the browser already allows it, so the
    // link is taken up again without asking
    navigator.usb.addEventListener("connect", async e =>
    {
        if (!usbReconnect || usbLink || lastLinkKind === "serial" ||
            e.device.vendorId !== USB_VENDOR_ESPRESSIF)
            return;

        try
        {
            usbLink = await UsbLink.open(e.device);
            showUsbState("connected over USB");
        }
        catch (err)
        {
            usbLink = null;
        }
    });
}

// Set while a firmware update over USB waits for the sensor
let usbReconnect = false;


function showTip(html, clientX, clientY, pinnable = false)
{
    const tip = document.getElementById("tip");

    // Pinned: the mouse going over other rows leaves it alone
    if (tipPinned && /^mouse/.test((window.event || {}).type || ""))
        return;

    // How to keep it open, for the mouse on a table row or a graph
    if (pinnable && !tipPinned && lastPointerType === "mouse")
        html += "<div class='tipHint'>" +
                (pinnable === true ? "click the row" : pinnable) +
                " to keep it open" +
                (html.includes("tipDetails") && !html.includes("data-six")
                    ? ", then Graphs works" : "") +
                "</div>";

    // What is on screen: on a phone the page can be wider than
    // that, and a tooltip placed by the page width ran off it
    const vv = window.visualViewport;

    const viewX = vv ? vv.offsetLeft : 0;
    const viewY = vv ? vv.offsetTop : 0;
    const viewW = vv ? vv.width : window.innerWidth;
    const viewH = vv ? vv.height : window.innerHeight;

    tip.style.maxWidth = Math.min(420, viewW - 16) + "px";

    // Never taller than the screen; the rest scrolls inside it
    tip.style.maxHeight = (viewH - 8) + "px";

    // Another tooltip: the graphs of the one before stop recording
    stopGraphWatch();

    tip.innerHTML =
        "<button class='tipClose' aria-label='Close' " +
        "onclick='hideTip()'>\u2715</button>" + html;

    // Details folded under the mouse, else as last left
    const more = tip.querySelector(".tipMore");

    if (more)
        more.open = (tipPinned || lastPointerType !== "mouse") && tipMoreOpen;

    // A network's tooltip shows where the filter's terms are in it
    const netDetails = tip.querySelector(".tipDetails[data-bssid]");

    if (netDetails)
        markFilterHits(netDetails, filterText, FILTER_KEYS);

    // A station's, from its table or the station graph, those of
    // the station filter
    const staDetails = tip.querySelector(".staDetails");

    if (staDetails)
        markFilterHits(staDetails, stationFilterText, STATION_FILTER_KEYS);

    // An announced 6 GHz BSS's, those of the network filter
    const sixDetails = tip.querySelector(".sixDetails");

    if (sixDetails)
        markFilterHits(sixDetails, filterText, FILTER_KEYS);

    markFoldedHits(tip);

    // A tap's tooltip stays and takes taps, it can switch to graphs;
    // under the mouse the tabs show already, so Graphs can be found
    if (lastPointerType !== "mouse")
        addGraphTab(tip);
    else if (!tipPinned)
        addGraphTab(tip, true);

    // Only when it opens: mousemove calls this again and again
    if (tip.style.display !== "block")
        letTapThrough(tip);

    tip.style.display = "block";
    tip.scrollTop = 0;

    const w = tip.offsetWidth;
    const h = tip.offsetHeight;

    let x = clientX + 16;
    let y = clientY + 16;

    if (x + w > viewX + viewW - 8)
        x = clientX - w - 16;

    if (y + h > viewY + viewH - 8)
        y = clientY - h - 16;

    x = Math.min(Math.max(viewX + 4, x), viewX + viewW - w - 4);
    y = Math.min(Math.max(viewY + 4, y), viewY + viewH - h - 4);

    tip.style.left = x + "px";
    tip.style.top = y + "px";

    // A hit further down than the tooltip shows: scrolled to it
    const hit = tip.querySelector("mark.filterHit");

    if (hit && tip.scrollHeight > tip.clientHeight)
    {
        const top = hit.getBoundingClientRect().top -
                    tip.getBoundingClientRect().top;

        if (top > tip.clientHeight - 24)
            tip.scrollTop = top - tip.clientHeight / 3;
    }
}

/*
 * The filter's terms in a tooltip, marked where they are in its
 * text, case as the filter ignores it. key:value terms compare a
 * field rather than text and are left out; a term that matched
 * words the tooltip does not show (fastbeacons, 2.4ghz) marks
 * nothing.
 */
const reEscape = t => t.replace(/[.*+?^${}()|[\]\\]/g, "\\$&");

/*
 * The terms of a filter, lower case: each word, or the words in
 * quotes as one, which then match only together and in that order
 * ("no bss load element"). An open quote runs to the end, so it
 * already works while typing.
 */
function filterTerms(text)
{
    return [...(text || "").toLowerCase().matchAll(/"([^"]*)"?|(\S+)/g)]
        .map(m => m[1] !== undefined ? m[1].trim().replace(/\s+/g, " ")
                                     : m[2])
        .filter(t => t);
}

/*
 * Words the filter adds of its own (see FILTER_HELP) are not in the
 * tooltip as typed: mlo stands for the MULTI-LINK section, wifi7 for
 * "Wi-Fi 7", 80mhz for "80 MHz". What each marks instead, beside
 * itself.
 */
const FILTER_MARK_ALIASES = [
    [/^mlo$/,            () => "multi-link|\\bmld\\b"],
    [/^wifi(\d)$/,       m => "wi-fi " + m[1]],
    [/^(\d+)mhz$/,       m => m[1] + " mhz"],
    [/^(\d+(\.\d)?)ghz$/, m => reEscape(m[1]) + " ghz"],
    [/^(\d)ss$/,         m => m[1] + " spatial stream"],
    [/^(ibss|adhoc)$/,   () => "ad[- ]?hoc|ibss"],
    [/^drone$/,          () => "remote id"],
    [/^changed$/,        () => "changes?"],
    [/^fastbeacons$/,    () => "faster than their interval"],
    [/^probetsf0$/,      () => "timestamp 0"],
    [/^ranging$/,        () => "\\bftm\\b"],
    [/^headunit$/,       () => "head ?unit|carplay"],
    [/^wave([12])$/,     m => "wave " + m[1]],
    [/^mumimo$/,         () => "mu-mimo"],
    [/^mbssid$/,         () => "multiple bssid"]
];

// One filter term as the pattern that marks it in a tooltip
function filterMarkPattern(t)
{
    const extra = FILTER_MARK_ALIASES
        .map(([re, f]) => { const m = t.match(re); return m ? f(m) : ""; })
        .filter(x => x);

    // Words in quotes across any space between them
    return [reEscape(t).replace(/ /g, "\\s+")].concat(extra).join("|");
}

function markFilterHits(root, text, keys)
{
    const terms = filterTerms(text).filter(t =>
    {
        const kv = t.match(/^([a-z]+):(.+)$/);

        return t && !(kv && keys[kv[1]]);
    });

    if (!terms.length)
        return;

    // Longest first, so "wpa2" does not cut "wpa2-psk" short
    const re = new RegExp(terms.sort((a, b) => b.length - a.length)
        .map(filterMarkPattern).join("|"), "gi");

    const walker = document.createTreeWalker(root, NodeFilter.SHOW_TEXT);
    const nodes = [];

    for (let n = walker.nextNode(); n; n = walker.nextNode())
        if (!n.parentElement.closest("button, script, style, mark"))
            nodes.push(n);

    nodes.forEach(node =>
    {
        const s = node.nodeValue;

        re.lastIndex = 0;

        if (!re.test(s))
            return;

        const frag = document.createDocumentFragment();
        let at = 0;

        re.lastIndex = 0;

        for (let m = re.exec(s); m; m = re.exec(s))
        {
            if (!m[0].length)
            {
                re.lastIndex++;
                continue;
            }

            frag.append(s.slice(at, m.index));

            const mark = document.createElement("mark");

            mark.className = "filterHit";
            mark.textContent = m[0];
            frag.append(mark);
            at = m.index + m[0].length;
        }

        frag.append(s.slice(at));
        node.replaceWith(frag);
    });
}

/*
 * A tap anywhere else closes the tooltip, a tap on another row
 * opens that one's. Mouse clicks leave it alone, the pointer
 * leaving does that.
 */
document.addEventListener("pointerdown", e =>
{
    const tip = document.getElementById("tip");

    lastPointerType = e.pointerType;

    if ((e.pointerType !== "mouse" || tipPinned) &&
        tip.style.display === "block" && !tip.contains(e.target))
    {
        hideTip();
    }
}, true);

/*
 * A tap opens a tooltip through the mouse events the browser makes
 * up for it: mouseenter and mousemove first, then mousedown, mouseup
 * and click. A tooltip taller than the space above or below the
 * finger lands under it, and since on a touch screen it takes taps
 * (to scroll and for its close button) those later events went to
 * the tooltip: the row saw the mouse leave and closed it again. So
 * for a moment after a tap it lets them through to the row.
 */
/*
 * With a mouse the tooltip follows the pointer and lets it through,
 * so nothing in it could be clicked, a map link say. A click on a
 * table row pins it where it is: it takes the mouse, scrolls, has
 * the close button, and stays while the pointer moves on, until the
 * close button, Escape or a click outside it. On a touch screen a
 * tooltip opened by a tap stays anyway.
 */
let tipPinned = false;

function pinOnClick(tr, makeHtml)
{
    tr.addEventListener("click", ev =>
    {
        if (lastPointerType !== "mouse" ||
            ev.target.closest("a, button, input"))
            return;

        pinTip(makeHtml(), ev.clientX, ev.clientY);
    });
}

function pinTip(html, clientX, clientY)
{
    tipPinned = false;
    showTip(html, clientX, clientY);

    const tip = document.getElementById("tip");

    tipPinned = true;
    tip.classList.add("pinned");
    tip.style.pointerEvents = "";

    addGraphTab(tip);
}

/*
 * A click on a network or station in a graph pins its tooltip, like
 * a click on a table row; restricting the sweep to its channel, which
 * the click did before, is a button in it now. On a touch screen the
 * tapped tooltip stays anyway and has the button too.
 */
function withScanButton(html, ch, pinning)
{
    if (!ch || snapshotView || (!pinning && lastPointerType === "mouse"))
        return html;

    return html + "<div class='tipAction'><button class='scanOnly' " +
        "onclick='scanOnlyChannel(" + ch + ")'>scan only channel " + ch +
        "</button></div>";
}

function scanOnlyChannel(ch)
{
    focusChannel(ch);
    hideTip();
}

window.scanOnlyChannel = scanOnlyChannel;

document.addEventListener("keydown", e =>
{
    if (e.key === "Escape" && tipPinned)
        hideTip();
});

/*
 * After a tap the browser keeps a mouse pointer where the finger was,
 * and sends mouseover, mouseenter, mousemove and mouseleave again
 * whenever the page changes under it: each time a table is drawn
 * anew. Those opened, moved and closed the tooltip of whatever row
 * now lay there, so on a phone the tooltip jumped every poll round,
 * and came back after being closed (worst in a snapshot, whose
 * tables are drawn the most). On a touch screen only the mouse
 * events that follow a tap right away count; the rest stop here,
 * before any row or graph sees them.
 */
let lastTouchAt = 0;

// A mouse that really moves is back in charge (one that only seems
// to, standing still where a finger was, does not)
document.addEventListener("pointermove", e =>
{
    if (e.pointerType === "mouse" && (e.movementX || e.movementY))
        lastPointerType = "mouse";
}, true);

["pointerdown", "pointerup"].forEach(type =>
    document.addEventListener(type, e =>
    {
        if (e.pointerType !== "mouse")
            lastTouchAt = performance.now();
    }, true));

["mouseover", "mouseout", "mouseenter", "mouseleave", "mousemove"]
    .forEach(type => document.addEventListener(type, e =>
    {
        if (lastPointerType !== "mouse" &&
            performance.now() - lastTouchAt > 800)
        {
            e.stopPropagation();
        }
    }, true));

function letTapThrough(tip)
{
    if (lastPointerType === "mouse")
        return;

    tip.style.pointerEvents = "none";

    clearTimeout(tipTapTimer);

    tipTapTimer = setTimeout(() => tip.style.pointerEvents = "", 700);
}


function hideTip()
{
    const type = (window.event || {}).type || "";

    if (tipPinned && /^mouse/.test(type))
        return;

    /*
     * A tap makes up mouse events too: one on the tooltip moved the
     * "mouse" from the graph or row below into it, which saw it leave
     * and closed the tooltip, and the click that followed went to
     * what was under it then, often another network on the graph.
     * On a touch screen a tap elsewhere or the close button close it.
     */
    if (lastPointerType !== "mouse" && /^mouse/.test(type))
        return;

    tipPinned = false;
    tipMoreOpen = false;
    document.getElementById("tip").classList.remove("pinned");

    document.getElementById("tip").style.display = "none";

    stopGraphWatch();
}


// ==========================================================
// Graphs of one BSS in its pinned tooltip
// ==========================================================

/*
 * Recorded by the sensor only while asked for: the Graphs tab starts
 * it with /api/watch and renews it every GRAPH_POLL_MS, fetching the
 * samples since the last ones; closing or replacing the tooltip stops
 * it, and a sensor nobody renews stops it after 3 min. One sample per
 * step (5 s): RSSI min/avg/max of the beacons and probe responses,
 * the BSS Load's utilisation and stations, the stations the sensor
 * sees on the BSS.
 */
const GRAPH_POLL_MS = 5000;

let graphWatch = null;

function addGraphTab(tip, preview = false)
{
    const details = tip.querySelector(".tipDetails:not([data-six])");
    const shown = tip.querySelector(".tipTabs");

    // Pinned: the preview gives way to the tabs that work
    if (shown && !preview && shown.classList.contains("preview"))
        shown.remove();
    else if (shown)
        return;

    if (!details)
        return;

    const tabs = document.createElement("div");

    // preview: the tooltip that follows the mouse, it takes no clicks
    tabs.className = "tipTabs" + (preview ? " preview" : "");
    // Beacons: firmware that keeps beacon versions says how many
    const beacons = details && details.dataset.bvn
        ? "<button class='tipTab' data-tab='beacons'" +
          (preview ? " title='Click to keep the tooltip open'" : "") +
          ">Beacons</button>"
        : "";

    tabs.innerHTML =
        "<button class='tipTab active' data-tab='details'>Details</button>" +
        "<button class='tipTab' data-tab='graphs'" +
        (preview ? " title='Click to keep the tooltip open'" : "") +
        ">Graphs</button>" + beacons;

    if (preview)
    {
        details.before(tabs);
        return;
    }

    const graphs = document.createElement("div");

    graphs.className = "tipGraphs";
    graphs.style.display = "none";

    const versions = document.createElement("div");

    versions.className = "tipBeacons";
    versions.style.display = "none";

    details.before(tabs);
    details.after(graphs);
    graphs.after(versions);

    tabs.addEventListener("click", ev =>
    {
        const b = ev.target.closest(".tipTab");

        if (!b)
            return;

        const tab = b.dataset.tab;

        tabs.querySelectorAll(".tipTab").forEach(t =>
            t.classList.toggle("active", t === b));

        details.style.display = tab === "details" ? "" : "none";
        graphs.style.display = tab === "graphs" ? "" : "none";
        versions.style.display = tab === "beacons" ? "" : "none";

        if (tab === "graphs")
            startGraphWatch(details.dataset.bssid, graphs);
        else
            stopGraphWatch();

        if (tab === "beacons")
            showBeaconVersions(details.dataset.bssid, versions);
    });
}


// ==========================================================
// Beacon versions of one BSS, in its pinned tooltip
// ==========================================================

/*
 * The sensor keeps the first beacon of a BSS and each one whose
 * content changed for good (see "Beacon versions" in the firmware).
 * Here they are listed with what changed from one to the next,
 * element by element. The parts that change with every beacon are
 * set aside the same way as on the sensor, so they show no change.
 */

// The sensor's kind of an element, see bvKeyOf()
function bvKeyOf(id, body)
{
    if (id === 255 && body.length >= 1)
        return 0x100 | body[0];

    if (id === 221 && body.length >= 4)
    {
        const x = ((body[0] << 16) | (body[1] << 8) | body[2]) * 31 + body[3];

        return 0x8000 | ((x ^ (x >>> 15)) & 0x7FFF);
    }

    return id;
}

// Not content: changes with every beacon, as bvElemSkipped()
const BV_SKIPPED = [5, 11, 63, 68, 193, 216];

// The octets that count by themselves set to 0, as bvElemHash()
function bvNormalized(id, body)
{
    const b = Uint8Array.from(body);

    if (id === 12 && b.length >= 1)
        b[0] &= 0xF0;
    else if (id === 37 && b.length >= 3)
        b[2] = 0;
    else if (id === 40 && b.length >= 1)
        b[0] = 0;
    else if (id === 60 && b.length >= 4)
        b[3] = 0;
    else if (id === 85 && b.length >= 3)
        b[2] = 0;
    else if (id === 221 && b.length >= 7 && b[0] === 0x00 &&
             b[1] === 0x50 && b[2] === 0xF2 && b[3] === 2)
        b[6] &= 0xF0;
    else if (id === 255 && b.length >= 2 && b[0] === 42)
        b[1] = 0;
    else if (id === 71)
    {
        // The DTIM count of each nontransmitted profile
        for (let pos = 1; pos + 2 <= b.length; )
        {
            const sid = b[pos], slen = b[pos + 1];

            if (pos + 2 + slen > b.length)
                break;

            for (let q = pos + 2; sid === 0 && q + 2 <= pos + 2 + slen; )
            {
                if (b[q] === 85 && b[q + 1] >= 3)
                    b[q + 4] = 0;

                q += 2 + b[q + 1];
            }

            pos += 2 + slen;
        }
    }

    return b;
}

function bvElementName(id, body)
{
    if (id === 255 && body.length)
        return elementName(256 + body[0]);

    if (id === 221 && body.length >= 4)
        return "221 vendor " + hexOf(body.slice(0, 3)) + " type " + body[3];

    return elementName(id);
}

function hexOf(bytes)
{
    return Array.from(bytes, x => x.toString(16).toUpperCase()
        .padStart(2, "0")).join("");
}

/*
 * A beacon's content: the fixed fields and each element, as
 * [label, key, normalized octets]; a second element of the same
 * kind gets "#2". Beacon interval and capabilities are listed apart,
 * so a change names the one that changed; both share key 0xFFFF,
 * which the firmware gives the two together for volatile.
 */
function bvContent(frame)
{
    const out = [["beacon interval", 0xFFFF, frame.slice(32, 34)],
                 ["capabilities", 0xFFFF, frame.slice(34, 36)]];
    const seen = {};

    for (let pos = 36; pos + 2 <= frame.length; )
    {
        const id = frame[pos], len = frame[pos + 1];

        if (pos + 2 + len > frame.length)
            break;

        const body = frame.slice(pos + 2, pos + 2 + len);

        pos += 2 + len;

        if (BV_SKIPPED.includes(id))
            continue;

        const key = bvKeyOf(id, body);

        seen[key] = (seen[key] || 0) + 1;

        out.push([bvElementName(id, body) +
                      (seen[key] > 1 ? " #" + seen[key] : ""),
                  key, bvNormalized(id, body)]);
    }

    return out;
}

// What differs between two beacons, the volatile kinds left out
function bvDiff(older, newer, volatile)
{
    const a = new Map(bvContent(older).filter(e => !volatile.includes(e[1]))
                      .map(e => [e[0], e[2]]));
    const b = new Map(bvContent(newer).filter(e => !volatile.includes(e[1]))
                      .map(e => [e[0], e[2]]));
    const lines = [];
    const hex = x => {
        const h = hexOf(x);
        return h.length > 96 ? h.slice(0, 96) + "\u2026" : h;
    };

    // Each line opens to the element's octets: both versions of a
    // changed one, the added or the dropped one alone
    const line = (sign, colour, k, octets) =>
        "<details><summary" +
        (colour ? " style='color:" + colour + "'" : "") + ">" + sign +
        " " + escapeHTML(k) + "</summary><code>" + octets +
        "</code></details>";

    b.forEach((v, k) =>
    {
        if (!a.has(k))
            lines.push(line("+", "#7c7", k, hex(v)));
        else if (hexOf(a.get(k)) !== hexOf(v))
            lines.push(line("~", "", k, hex(a.get(k)) + "<br>" + hex(v)));
    });

    a.forEach((v, k) =>
    {
        if (!b.has(k))
            lines.push(line("\u2212", "#d08080", k, hex(v)));
    });

    return lines.length ? lines.join("")
                        : "<span class='dim'>no difference in the " +
                          "octets kept (the beacon was cut off, or " +
                          "the change was in an element now left out)" +
                          "</span>";
}

function bvFrame(text)
{
    return text ? Uint8Array.from(atob(text), c => c.charCodeAt(0)) : null;
}

async function showBeaconVersions(bssid, box)
{
    if (snapshotView)
    {
        box.innerHTML = "<span class='dim'>Beacon versions are kept " +
                        "live, there are none in a snapshot.</span>";
        return;
    }

    box.innerHTML = "<span class='dim'>loading\u2026</span>";

    let d;

    try
    {
        const r = await api("/api/beaconversions?bssid=" + bssid,
                            { cache: "no-store" });

        d = await r.json();
    }
    catch (e)
    {
        box.innerHTML = "<span class='dim'>Beacon versions could not be " +
                        "read: " + escapeHTML(e.message || e) + "</span>";
        return;
    }

    const volatile = d.volatile || [];
    const frames = d.versions.map(v => bvFrame(v.frame));
    const names = {};

    frames.forEach(f => f && bvContent(f).forEach(e =>
        names[e[1]] = e[0].replace(/ #\d+$/, "")));

    const rows = d.versions.map((v, i) =>
    {
        const head = "v" + v.seq +
            (v.seq === d.current ? " (current)" : "") + ", " +
            agoSpan("first " + secondsText(v.ago) + " ago", v.ago,
                    Date.now()) +
            (v.times > 1 ? ", current again " + secondsText(v.since) +
                           " ago, " + v.times + " times" : "") +
            ", " + v.len + " octets";

        let body;

        if (!frames[i])
            body = "<span class='dim'>its frame is no longer kept</span>";
        else if (i === 0)
            body = "<span class='dim'>the first beacon seen</span>";
        else if (!frames[i - 1])
            body = "<span class='dim'>the one before is no longer kept" +
                   "</span>";
        else
            body = bvDiff(frames[i - 1], frames[i], volatile);

        return "<div style='margin-bottom:6px'><b>" + head + "</b><br>" +
               body + "</div>";
    });

    box.innerHTML =
        "<div class='tipSec'>BEACON VERSIONS</div>" +
        "<div class='dim' style='margin-bottom:6px'>" +
        d.versions.length + " kept, " + d.changes + " change" +
        (d.changes === 1 ? "" : "s") + " since the sensor started" +
        (volatile.length ? "; left out as changing by themselves: " +
            volatile.map(k => escapeHTML(names[k] || "key " + k))
                .join(", ") : "") +
        " \u00b7 <a class='dl' target='_blank' " +
        "onclick='return apiLink(event, this)' " +
        "href='/api/pcap?src=versions&ta=" + d.bssid + "'>pcap</a></div>" +
        rows.reverse().join("");
}

function startGraphWatch(bssid, box)
{
    stopGraphWatch();

    if (snapshotView)
    {
        box.innerHTML = "<span class='dim'>Graphs are recorded live, " +
                        "there are none in a snapshot.</span>";
        return;
    }

    graphWatch = { bssid: bssid, box: box, next: 0, samples: [],
                   step: 5, epoch: 0, up: 0, first: 0, error: "",
                   answered: false, restarts: 0,
                   seed: graphSeed(bssid),
                   timer: setInterval(fetchGraphWatch, GRAPH_POLL_MS) };

    drawGraphWatch();
    fetchGraphWatch();
}

/*
 * What the tooltip says when the tab opens, as the point before the
 * first step: the curves start with something instead of nothing
 */
function graphSeed(bssid)
{
    const n = networks.find(x => x.bssid === bssid);

    if (!n || !n.rssi)
        return null;

    return { k: -1, seed: true,
             s: [n.rssi, n.rssi, n.rssi,
                 n.util >= 0 ? n.util : 255,
                 n.sta >= 0 ? n.sta : 65535,
                 n.clients || 0, 1] };
}

/*
 * The checkbox of the Graphs tab: the sensor records this BSS on
 * without the tab, after a restart as well, until it is unticked
 */
function setGraphKeep(on)
{
    if (graphWatch)
        fetchGraphWatch("&keep=" + (on ? 1 : 0));
}

function stopGraphWatch()
{
    if (!graphWatch)
        return;

    clearInterval(graphWatch.timer);

    const bssid = graphWatch.bssid;

    graphWatch = null;

    api("/api/watch?bssid=" + bssid + "&stop=1", { cache: "no-store" })
        .catch(() => { });
}

async function fetchGraphWatch(extra = "")
{
    const w = graphWatch;

    if (!w)
        return;

    try
    {
        const response = await api("/api/watch?bssid=" + w.bssid +
                                   "&since=" + w.next + extra,
                                   { cache: "no-store",
                                     signal: timeoutSignal(4000) });

        const j = await response.json();

        // Stopped or replaced meanwhile
        if (graphWatch !== w)
            return;

        if (!j.ok)
        {
            w.error = j.error || "not recorded";
            drawGraphWatch();
            return;
        }

        /*
         * The sensor dropped the recording (no poll for a while, a
         * restart) and began a new one: its numbers start at 0
         * again, so the old points go and the new one is read whole
         */
        if (w.answered && j.up !== w.up)
        {
            // An earlier start than the old one: the sensor restarted
            w.restartedSensor = j.up < w.up;
            w.samples = [];
            w.seed = null;
            w.next = 0;
            w.up = j.up;
            w.restarts++;
            return fetchGraphWatch();
        }

        w.answered = true;
        w.keep = !!j.keep;
        w.error = "";
        w.step = j.step;
        w.epoch = j.epoch;
        w.up = j.up;
        w.first = j.first;

        // Samples the ring no longer holds go here as well
        w.samples = w.samples.concat(j.s.map((s, i) =>
            ({ k: Math.max(w.next, j.first) + i, s: s })))
            .filter(x => x.k >= j.first);

        w.next = j.next;

        drawGraphWatch();
    }
    catch (e)
    {
        if (graphWatch === w)
        {
            w.error = "no answer from the sensor";
            drawGraphWatch();
        }
    }
}

// The time a sample's step began, as text, in the sensor's timezone
function graphTimeText(w, k)
{
    if (w.epoch)
    {
        const at = w.epoch + k * w.step;

        return new Date((at + tzOffsetSeconds(at)) * 1000).toISOString()
            .slice(11, 16);
    }

    const ago = (w.next - k) * w.step;

    return ago < 90 ? "\u2212" + ago + " s"
                    : "\u2212" + Math.round(ago / 60) + " min";
}

function drawGraphWatch()
{
    const w = graphWatch;

    if (!w)
        return;

    const n = w.samples.length;
    const gaps = w.samples.filter(x => !x.s[6]).length;

    // The tooltip's values first, while the ring still holds sample 0
    const points = (w.seed && w.first === 0 ? [w.seed] : []).concat(w.samples);

    let head;

    if (w.error)
        head = "Not recorded: " + escapeHTML(w.error);
    else if (!w.next)
        head = "Recording, the first step ends after " + w.step + " s" +
               (w.seed ? "; so far what the tooltip says" : "");
    else
        head = (w.epoch ? "Recording since " + graphTimeText(w, w.first)
                        : "Recording for " +
                          uptimeText((w.next - w.first) * w.step)) +
               " \u00b7 " + w.step + " s steps \u00b7 " + n + " point" +
               (n === 1 ? "" : "s") +
               (w.restarts ? "<br><span class='dim'>Started anew: " +
                             (w.restartedSensor
                                 ? "the sensor restarted"
                                 : "the sensor had dropped the recording, " +
                                   "no poll came for 3 min") +
                             "</span>" : "") +
               (gaps ? "<br><span class='dim'>" + gaps + " without a " +
                       "beacon: the sweep was elsewhere; for whole curves " +
                       "scan only its channel, with the button in its tooltip in the graph" +
                       "</span>" : "");

    if (!w.box.querySelector("canvas"))
    {
        w.box.innerHTML =
            "<div class='graphHead'></div>" +
            "<div class='graphCtl'><label><input type='checkbox' " +
            "class='graphKeep'> keep recording without this tab</label>" +
            "<button class='small graphCsv'>CSV</button></div>" +
            ["RSSI (dBm): average, the band from lowest to highest",
             "BSS Load (% of the channel)",
             "Stations: <span style='color:#c8a050'>per the AP</span>, " +
             "<span style='color:#8fbf8f'>seen by the sensor</span>"].map(t =>
                "<div class='tipSec'>" + t + "</div>" +
                "<div class='tipGraph'><canvas></canvas></div>").join("");

        w.box.querySelector(".graphKeep").addEventListener("change", ev =>
            setGraphKeep(ev.target.checked));
        w.box.querySelector(".graphCsv").addEventListener("click", () =>
            apiDownload("/api/watch?bssid=" + w.bssid + "&csv=1"));
    }

    w.box.querySelector(".graphHead").innerHTML = head;

    const keepBox = w.box.querySelector(".graphKeep");

    keepBox.checked = !!w.keep;
    keepBox.disabled = !w.answered;
    w.box.querySelector(".graphCsv").disabled = !w.answered;

    const canvases = w.box.querySelectorAll("canvas");
    const xs = points.map(x => x.k);

    drawGraphSeries(canvases[0], w, points, xs, {
        band: x => x.s[6] ? [x.s[0], x.s[2]] : null,
        lines: [{ value: x => x.s[6] ? x.s[1] : null, color: "#4ea3d8" }],
        unit: " dBm"
    });

    drawGraphSeries(canvases[1], w, points, xs, {
        lines: [{ value: x => x.s[3] !== 255 ? x.s[3] : null,
                  color: "#c8a050" }],
        min: 0, max: 100, unit: " %",
        empty: "no BSS Load element"
    });

    drawGraphSeries(canvases[2], w, points, xs, {
        lines: [{ value: x => x.s[4] !== 65535 ? x.s[4] : null,
                  color: "#c8a050" },
                { value: x => x.s[5], color: "#8fbf8f" }],
        min: 0, unit: "", integer: true
    });
}

/*
 * One small graph: lines broken where a value is missing, an optional
 * band behind the first, the newest value and the range at the right
 */
function drawGraphSeries(canvas, w, samples, xs, o)
{
    const ctx = canvas.getContext("2d");
    const dpr = window.devicePixelRatio || 1;
    const width = canvas.clientWidth || 380;
    const height = canvas.clientHeight || 72;

    canvas.width = width * dpr;
    canvas.height = height * dpr;
    ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
    ctx.clearRect(0, 0, width, height);

    const values = [];

    samples.forEach(x =>
    {
        o.lines.forEach(l => { const v = l.value(x); if (v !== null) values.push(v); });

        const b = o.band && o.band(x);

        if (b)
            values.push(b[0], b[1]);
    });

    ctx.font = "10px Arial";
    ctx.fillStyle = "#777";

    if (!values.length)
    {
        ctx.fillText(samples.length && o.empty ? o.empty : "no data yet",
                     4, height / 2);
        return;
    }

    let lo = o.min !== undefined ? o.min : Math.min(...values) - 3;
    let hi = o.max !== undefined ? o.max : Math.max(...values) + 3;

    if (hi - lo < (o.integer ? 2 : 6))
        hi = lo + (o.integer ? 2 : 6);

    const left = 4, right = width - 46, top = 4, bottom = height - 14;
    const k0 = xs[0], k1 = Math.max(xs[xs.length - 1], k0 + 1);

    const X = k => left + (right - left) * (k - k0) / (k1 - k0);
    const Y = v => bottom - (bottom - top) * (v - lo) / (hi - lo);

    // Frame and time labels
    ctx.strokeStyle = "#333";
    ctx.strokeRect(left, top, right - left, bottom - top);
    ctx.fillText(graphTimeText(w, k0), left, height - 2);

    const endText = graphTimeText(w, xs[xs.length - 1]);

    ctx.fillText(endText, right - ctx.measureText(endText).width, height - 2);
    ctx.fillText(Math.round(hi) + o.unit, right + 4, top + 8);
    ctx.fillText(Math.round(lo) + o.unit, right + 4, bottom);

    // The band as one area per run of samples that have it
    if (o.band)
    {
        ctx.fillStyle = "rgba(78,163,216,0.22)";

        let run = [];

        const fillRun = () =>
        {
            if (!run.length)
                return;

            ctx.beginPath();
            run.forEach((p, i) => i ? ctx.lineTo(p.x, p.hi) : ctx.moveTo(p.x, p.hi));

            if (run.length === 1)
                ctx.lineTo(run[0].x + 1, run[0].hi);

            [...run].reverse().forEach(p => ctx.lineTo(p.x + (run.length === 1 ? 1 : 0), p.lo));
            ctx.closePath();
            ctx.fill();
            run = [];
        };

        samples.forEach(x =>
        {
            const b = o.band(x);

            if (b)
                run.push({ x: X(x.k), lo: Y(b[0]), hi: Y(b[1]) });
            else
                fillRun();
        });

        fillRun();
    }

    o.lines.forEach(l =>
    {
        ctx.strokeStyle = l.color;
        ctx.lineWidth = 1.5;
        ctx.beginPath();

        let open = false;

        samples.forEach(x =>
        {
            const v = l.value(x);

            if (v === null)
            {
                open = false;
                return;
            }

            if (open)
                ctx.lineTo(X(x.k), Y(v));
            else
            {
                ctx.moveTo(X(x.k), Y(v));

                // A lone point still shows
                ctx.lineTo(X(x.k) + 0.5, Y(v));
            }

            open = true;
        });

        ctx.stroke();
    });

    // The newest value of each line, at the right
    let ty = top + 20;

    o.lines.forEach(l =>
    {
        const last = [...samples].reverse().map(l.value).find(v => v !== null);

        if (last === undefined)
            return;

        ctx.fillStyle = l.color;
        ctx.fillText(String(last) + o.unit, right + 4, ty);
        ty += 11;
    });
}


// ==========================================================
// Frequency helpers
// ==========================================================

function channelToFreq(ch)
{
    if (ch === 14)
        return 2484;

    if (ch <= 14)
        return 2407 + 5 * ch;

    return 5000 + 5 * ch;
}


function isBand24(ch)
{
    return ch <= 14;
}

/*
 * A network object of the 6 GHz list (n.six), parsed from a
 * Multi-Link probe response: its channel numbers are 6 GHz ones,
 * 5950 + 5 x channel, and 1 to 13 are not 2.4 GHz.
 */
function netChannelFreq(n, ch)
{
    return n.six ? 5950 + 5 * ch : channelToFreq(ch);
}

function netIs24(n)
{
    return !n.six && isBand24(n.channel);
}

function netBandText(n)
{
    return n.six ? "6 GHz" : isBand24(n.channel) ? "2.4 GHz" : "5 GHz";
}


/*
 * vhtcap: VHT Capabilities beyond streams and width, 1 MU beamformer,
 * 2 MU beamformee, 4 SU beamformer, 8 SU beamformee, 16 256-QAM,
 * 32 read. An AP's side is what it sends (Wave 2 with MU-MIMO), a
 * station's what it takes.
 */
function vhtCapText(x, station)
{
    const c = x.vhtcap || 0;

    if (!c)
        return "";

    const mu = station
        ? (c & 2 ? "MU-MIMO (MU beamformee)" : (c & 8 ? "SU beamformee" : ""))
        : (c & 1 ? "MU-MIMO (Wave 2)"
                 : "no MU-MIMO (Wave 1)" + (c & 4 ? ", SU beamformer" : ""));

    return [c & 16 ? "256-QAM" : "no 256-QAM (MCS 0\u20137)", mu]
        .filter(s => s).join(", ");
}

/*
 * hecap: HE Capabilities beyond streams and width, 1 1024-QAM,
 * 2 UL MU-MIMO, 4 MU beamformer, 8 SU beamformer, 16 DCM
 */
function heCapText(x)
{
    const c = x.hecap || 0;

    return [c & 1 ? "1024-QAM" : "", c & 2 ? "UL MU-MIMO" : "",
            c & 4 ? "MU beamformer" : (c & 8 ? "SU beamformer" : ""),
            c & 16 ? "DCM" : ""].filter(s => s).join(", ");
}

/*
 * Other devices' BSSs on the same channel with the same BSS colour:
 * the colour is what lets a station tell its own BSS's frames from
 * a neighbour's, for spatial reuse among others. Colour 0 is no
 * colour, so two BSSs with it do not collide.
 */
/*
 * The BSSs on the same channel as n: in the network table for 2.4
 * and 5 GHz, among the described 6 GHz links for one of those, whose
 * channels 1 to 13 are not the 2.4 GHz ones
 */
function sameChannelNets(n)
{
    const pool = n.six
        ? sixGhzList.map(e => e.net).filter(o => o)
        : networks;

    return pool.filter(o => o !== n && o.bssid !== n.bssid &&
                            o.channel === n.channel);
}

function colourTwins(n)
{
    if (!n.color || n.color[1] || !n.color[0])
        return [];

    return sameChannelNets(n).filter(o =>
        o.color && !o.color[1] && o.color[0] === n.color[0] &&
        !nearAddress(o.bssid, n.bssid));
}

/*
 * twt: TWT support from HE Capabilities, 1 requester, 2 responder,
 * 4 broadcast; btwt: the broadcast schedules of the TWT element,
 * [ID, recommendation (4 restricted TWT), interval µs, duration µs].
 */
function twtText(x)
{
    const t = x.twt || 0;

    const parts = [t & 2 ? "responder" : "", t & 1 ? "requester" : "",
                   t & 4 ? "broadcast" : "",
                   (x.heop || 0) & 1 ? "required by the AP" : ""].filter(s => s);

    const ms = us => String(Math.round(us / 100) / 10);

    (x.btwt || []).forEach(([id, rec, interval, duration]) =>
        parts.push("schedule " + id + ": every " + ms(interval) + " ms for " +
                   ms(duration) + " ms" +
                   (rec === 4 ? " (restricted TWT, for low latency)" : "")));

    return parts.join(", ");
}

/*
 * ehtcap: [EHT MAC capabilities, first EHT PHY octet, 4096-QAM] from
 * the EHT Capabilities element: what Wi-Fi 7 adds beyond the streams.
 */
function ehtCapText(x)
{
    if (!x.ehtcap)
        return "";

    const [mac, phy, qam] = x.ehtcap;

    return [qam ? "4096-QAM" : "",
            phy & 0x02 ? "320 MHz (6 GHz)" : "",
            mac & 0x10 ? "restricted TWT" : "",
            mac & 0x01 ? "EPCS priority access" : "",
            // Said once, in the QoS Mgmt row, when the WFA element has it
            mac & 0x20 && !((x.wfacapa || 0) & 4)
                ? "SCS traffic description" : ""]
        .filter(t => t).join(", ");
}

/*
 * What a Wi-Fi 7 AP lacks of the security Wi-Fi 7 asks for: Wi-Fi
 * CERTIFIED 7 has WPA3 with SAE-EXT-KEY (AKM 24), GCMP-256 and beacon
 * protection, and clients fall back to Wi-Fi 6 on one link without
 * them. The RSNE Override counts, Wi-Fi 7 clients take it. Only for
 * PSK and SAE networks.
 */
/* "a", "a and b", "a, b and c" */
function listText(items)
{
    return items.length < 2 ? items.join("")
         : items.slice(0, -1).join(", ") + " and " + items[items.length - 1];
}

function wifi7SecurityGaps(n)
{
    if (n.std !== 7 || !/PSK|SAE/.test((n.akm || "") + (n.ovr ? n.ovr.akm : "")))
        return [];

    const akm  = (n.akm || "") + " " + (n.ovr ? n.ovr.akm : "");
    const pair = (n.pair || "") + " " + (n.ovr ? n.ovr.pair : "");

    return [/SAE-EXT-KEY/.test(akm) ? "" : "SAE-EXT-KEY",
            /GCMP-256/.test(pair) ? "" : "GCMP-256",
            n.bprot ? "" : "beacon protection"].filter(t => t);
}

/*
 * eht: [width MHz, centre channel, bitmap of 20 MHz subchannels left
 * out, lowest first] from the EHT Operation element. The punctured
 * ones as channel numbers.
 */
function puncturedChannels(n)
{
    if (!n.eht || !n.eht[2])
        return [];

    const [width, centre, bitmap] = n.eht;
    const lowest = centre - (width / 20 - 1) * 2;
    const out = [];

    for (let i = 0; i < width / 20 && i < 16; i++)
        if (bitmap & (1 << i))
            out.push(lowest + i * 4);

    return out;
}

function puncturedText(n)
{
    const ch = puncturedChannels(n);

    if (!ch.length)
        return "";

    // Neighbouring subchannels as one range, as the hatch draws them
    const runs = [];

    for (const c of ch)
    {
        const lo = netChannelFreq(n, c) - 10;
        const last = runs[runs.length - 1];

        if (last && last[1] === lo)
            last[1] = lo + 20;
        else
            runs.push([lo, lo + 20]);
    }

    // and the Disabled Subchannel Bitmap as the EHT Operation has it
    return ch.join(", ") + " left out (" +
        runs.map(r => r[0] + "\u2013" + r[1]).join(", ") + " MHz), " +
        "bitmap 0x" + (n.eht[2] & 0xffff).toString(16).toUpperCase()
                                          .padStart(4, "0");
}

// 802.11b only: DSSS, the one shape in the graph that is not OFDM's
function isDsssOnly(n)
{
    return n.std === 1;
}

/*
 * Wi-Fi 7 may run wider than HT, VHT and HE Operation say: those keep
 * the width the older stations use, EHT Operation (n.eht) gives the
 * one of the EHT stations, 160 MHz for instance where the others get
 * 80. The wider one is what the BSS occupies; 80+80 has no EHT form.
 */
function ehtWider(n)
{
    return !!n.eht && n.eht[0] > 0 && n.bandwidth !== 8080 &&
           n.eht[0] > (n.bandwidth || 20);
}

// The width as table, graph and filter give it
function widthText(n)
{
    return bandwidthText(ehtWider(n) ? n.eht[0] : n.bandwidth);
}

function networkWidthMHz(n)
{
    if (ehtWider(n))
        return n.eht[0];

    if (n.bandwidth === 8080)
        return 80;

    if (n.bandwidth === 160 ||
        n.bandwidth === 80 ||
        n.bandwidth === 40)
    {
        return n.bandwidth;
    }

    return 20;
}


function networkCenterFreq(n)
{
    const bw = networkWidthMHz(n);

    if (bw === 20)
        return netChannelFreq(n, n.channel);

    if (ehtWider(n))
        return netChannelFreq(n, n.eht[1]);

    const center = n.center ? n.center : n.channel;

    return netChannelFreq(n, center);
}


function colorForKey(key, alpha)
{
    let h = 0;

    const s = key || "";

    for (let i = 0; i < s.length; i++)
        h = (h * 31 + s.charCodeAt(i)) & 0xffff;

    return "hsla(" + (h % 360) + ",70%,55%," + alpha + ")";
}


function colorForNetwork(n, alpha)
{
    return colorForKey(n.bssid || n.ssid, alpha);
}


function bandwidthText(bw)
{
    if (bw === 8080)
        return "80+80";

    return bw + " MHz";
}


function stdText(std)
{
    if (std === 7) return "Wi-Fi 7 (802.11be)";
    if (std === 6) return "Wi-Fi 6 (802.11ax)";
    if (std === 5) return "Wi-Fi 5 (802.11ac)";
    if (std === 4) return "Wi-Fi 4 (802.11n)";
    if (std === 3) return "Wi-Fi 3 (802.11g)";
    if (std === 2) return "Wi-Fi 2 (802.11a)";
    if (std === 1) return "Wi-Fi 1 (802.11b)";

    return "unknown";
}


/*
 * The generations a BSS announces, oldest first, as the names
 * people actually use on the air: b, g, a, n, ac, ax, be.
 */
function modeList(modes)
{
    if (!modes)
        return "";

    const names = [
        [0x01, "b"],
        [0x02, "g"],
        [0x04, "a"],
        [0x08, "n"],
        [0x10, "ac"],
        [0x20, "ax"],
        [0x40, "be"]
    ];

    return names
        .filter(m => (modes & m[0]) !== 0)
        .map(m => m[1])
        .join("/");
}


function stdShort(std)
{
    if (std === 7) return "7 (be)";
    if (std === 6) return "6 (ax)";
    if (std === 5) return "5 (ac)";
    if (std === 4) return "4 (n)";
    if (std === 3) return "3 (g)";
    if (std === 2) return "2 (a)";
    if (std === 1) return "1 (b)";

    return "?";
}


function bytesText(b)
{
    if (b > 1048576)
        return (b / 1048576).toFixed(1) + " MB";

    if (b > 1024)
        return (b / 1024).toFixed(1) + " kB";

    return b + " B";
}


// ==========================================================
// Shared axis layout
// ==========================================================

const SEG_GAP = 16;
const BAND_GAP = 34;


function computeLayout(channelList, left, right, nets)
{
    const ch24 = channelList.filter(isBand24);
    const ch5 = channelList.filter(c => !isBand24(c));

    function makeBand(label, channels, is24)
    {
        const sorted = channels.slice().sort((a, b) => a - b);

        const segments = [];

        let cur = null;

        sorted.forEach(ch =>
        {
            const f = channelToFreq(ch);

            if (cur === null || f - cur.lastFreq > 60)
            {
                cur = {
                    channels: [ch],
                    lastFreq: f,
                    fMin: f - 10,
                    fMax: f + 10
                };

                segments.push(cur);
            }
            else
            {
                cur.channels.push(ch);
                cur.lastFreq = f;
                cur.fMax = f + 10;
            }
        });

        if (nets)
        {
            nets.forEach(n =>
            {
                if (isBand24(n.channel) !== is24)
                    return;

                const f = networkCenterFreq(n);
                const w = networkWidthMHz(n);

                /*
                 * Band membership comes from the primary
                 * channel, the frequency from the centre
                 * channel. A record where the two disagree
                 * would stretch this band across the gap and
                 * squeeze every real network into a few
                 * pixels, so it is ignored for the layout.
                 */
                if (is24 !== (f < 2500))
                    return;

                // The segment nearest to a frequency
                const nearest = fr =>
                {
                    let best = null;
                    let bestDist = Infinity;

                    segments.forEach(s =>
                    {
                        const d =
                            fr < s.fMin ? s.fMin - fr
                                        : (fr > s.fMax ? fr - s.fMax : 0);

                        if (d < bestDist)
                        {
                            bestDist = d;
                            best = s;
                        }
                    });

                    return best;
                };

                const best = nearest(f);

                if (!best)
                    return;

                best.fMin = Math.min(best.fMin, f - w / 2);
                best.fMax = Math.max(best.fMax, f + w / 2);

                n._seg = best;

                // 80+80: the panel holding the second 80 MHz takes it
                // in whole as well, or it is not drawn
                if (n.bandwidth === 8080 && n.center2 && !isBand24(n.center2))
                {
                    const f2 = channelToFreq(n.center2);
                    const s2 = nearest(f2);

                    s2.fMin = Math.min(s2.fMin, f2 - 40);
                    s2.fMax = Math.max(s2.fMax, f2 + 40);
                }
            });
        }

        let span = 0;

        segments.forEach(s =>
        {
            s.fMin -= 4;
            s.fMax += 4;
            s.span = s.fMax - s.fMin;

            span += s.span;
        });

        return {
            label: label,
            is24: is24,
            segments: segments,
            span: span
        };
    }

    const bands = [];

    if (ch24.length)
        bands.push(makeBand("2.4 GHz", ch24, true));

    if (ch5.length)
        bands.push(makeBand("5 GHz", ch5, false));

    if (!bands.length)
        return bands;

    const usable =
        (right - left) - BAND_GAP * (bands.length - 1);

    let shares;

    if (bands.length === 1)
    {
        shares = [1];
    }
    else
    {
        let s =
            bands[0].span / (bands[0].span + bands[1].span);

        s = Math.max(0.28, Math.min(0.55, s));

        shares = [s, 1 - s];
    }

    let cursor = left;

    bands.forEach((b, i) =>
    {
        b.x0 = cursor;
        b.x1 = cursor + usable * shares[i];

        cursor = b.x1 + BAND_GAP;

        const inner =
            (b.x1 - b.x0) - SEG_GAP * (b.segments.length - 1);

        let sx = b.x0;

        b.segments.forEach(s =>
        {
            s.x0 = sx;
            s.x1 = sx + inner * (s.span / b.span);

            sx = s.x1 + SEG_GAP;
        });
    });

    return bands;
}


function bandForChannel(bands, ch)
{
    return bands.find(b => b.is24 === isBand24(ch));
}


function segForFreq(b, f)
{
    if (!b)
        return null;

    let best = null;
    let bestDist = Infinity;

    b.segments.forEach(s =>
    {
        const d =
            f < s.fMin ? s.fMin - f
                       : (f > s.fMax ? f - s.fMax : 0);

        if (d < bestDist)
        {
            bestDist = d;
            best = s;
        }
    });

    return best;
}


function xForFreq(s, f)
{
    const v = Math.max(s.fMin, Math.min(s.fMax, f));

    return s.x0 + (v - s.fMin) / s.span * (s.x1 - s.x0);
}


// The band's channels whose centre lies inside the segment
function axisChannels(b, s)
{
    const all = (b.is24 ? channels24 : channels5).concat(s.channels);

    return [...new Set(all)]
        .filter(ch =>
        {
            const f = channelToFreq(ch);

            return f >= s.fMin && f <= s.fMax;
        })
        .sort((x, y) => x - y);
}


function drawAxis(ctx, bands, top, bottom, withFreqRange, noLabels)
{
    bands.forEach(b =>
    {
        ctx.fillStyle = "#aaa";
        ctx.font = "13px Arial";
        ctx.textAlign = "left";

        if (!noLabels)
            ctx.fillText(b.label, b.x0, 16);

        b.segments.forEach((s, si) =>
        {
            ctx.strokeStyle = "#444";
            ctx.lineWidth = 1;

            ctx.beginPath();
            ctx.moveTo(s.x0, bottom);
            ctx.lineTo(s.x1, bottom);
            ctx.stroke();

            /*
             * Every channel of the band inside this segment, not
             * only the scanned ones: with one channel focused the
             * segment still spans the networks heard before. The
             * scanned channels are always labelled, the others
             * dimmer and only where they leave room.
             */
            const axis = axisChannels(b, s);

            const pxPerChannel =
                axis.length > 1
                    ? (xForFreq(s, channelToFreq(axis[1])) -
                       xForFreq(s, channelToFreq(axis[0])))
                    : 40;

            const labelStep =
                Math.max(1,
                    Math.ceil(26 / Math.max(1, pxPerChannel)));

            const scannedX = s.channels.map(ch =>
                xForFreq(s, channelToFreq(ch)));

            ctx.font = "10px Arial";
            ctx.textAlign = "center";

            axis.forEach((ch, i) =>
            {
                const x = xForFreq(s, channelToFreq(ch));
                const scanned = s.channels.includes(ch);

                ctx.strokeStyle = "#3a3a3a";

                ctx.beginPath();
                ctx.moveTo(x, bottom);
                ctx.lineTo(x, bottom + 4);
                ctx.stroke();

                const label = scanned ||
                    (i % labelStep === 0 &&
                     scannedX.every(sx => Math.abs(sx - x) >= 26));

                if (label)
                {
                    ctx.fillStyle = scanned ? "#888" : "#5a5a5a";
                    ctx.fillText(ch, x, bottom + 16);
                }
            });

            if (withFreqRange)
            {
                ctx.fillStyle = "#555";
                ctx.textAlign = "left";

                ctx.fillText(
                    Math.round(s.fMin) + " - " +
                    Math.round(s.fMax) + " MHz",
                    s.x0,
                    bottom + 32
                );
            }

            if (si < b.segments.length - 1)
            {
                const gx = s.x1 + SEG_GAP / 2;

                ctx.strokeStyle = "#555";
                ctx.setLineDash([4, 4]);

                ctx.beginPath();
                ctx.moveTo(gx, top - 6);
                ctx.lineTo(gx, bottom + 4);
                ctx.stroke();

                ctx.setLineDash([]);
            }
        });
    });
}


function activeChannels()
{
    if (liveData && liveData.channels && liveData.channels.length)
        return liveData.channels.map(c => c.ch);

    return selectedChannels();
}


// ==========================================================
// RSSI spectrum
// ==========================================================

function drawSpectrum()
{
    const canvas =
        document.getElementById("spectrum");

    const ctx = canvas.getContext("2d");

    const size = resizeCanvas(canvas, ctx);

    const width = size.width;
    const height = size.height;

    ctx.clearRect(0, 0, width, height);

    if (!liveData || !liveData.channels.length)
        return;

    const left = 58;
    const right = width - 15;
    const top = 26;
    const bottom = height - 26;

    const graphHeight = bottom - top;

    const RSSI_MIN = -100;
    const RSSI_MAX = -20;

    function yForRSSI(r)
    {
        let v = (r - RSSI_MIN) / (RSSI_MAX - RSSI_MIN);

        v = Math.max(0, Math.min(1, v));

        return bottom - v * graphHeight;
    }

    const bands =
        computeLayout(activeChannels(), left, right, null);

    if (!bands.length)
        return;

    ctx.font = "11px Arial";
    ctx.textAlign = "left";

    for (let r = RSSI_MAX; r >= RSSI_MIN; r -= 10)
    {
        const y = yForRSSI(r);

        ctx.strokeStyle = "#292929";
        ctx.lineWidth = 1;

        bands.forEach(b =>
        {
            b.segments.forEach(s =>
            {
                ctx.beginPath();
                ctx.moveTo(s.x0, y);
                ctx.lineTo(s.x1, y);
                ctx.stroke();
            });
        });

        if (r % 20 === 0)
        {
            ctx.fillStyle = "#777";
            ctx.fillText(r + " dBm", 4, y + 4);
        }
    }

    drawAxis(ctx, bands, top, bottom, false);

    const byChannel = {};

    liveData.channels.forEach(c => byChannel[c.ch] = c);

    // Max hold and average over the selected time range.
    // The history v arrays use the same order as
    // liveData.channels.
    const maxHold = {};
    const avgHold = {};

    if (historyData && historyData.points.length)
    {
        const sum = {};
        const cnt = {};

        historyData.points.forEach(p =>
        {
            p.v.forEach((val, idx) =>
            {
                if (val <= -127)
                    return;

                const c = liveData.channels[idx];

                if (!c)
                    return;

                if (maxHold[c.ch] === undefined || val > maxHold[c.ch])
                    maxHold[c.ch] = val;

                sum[c.ch] = (sum[c.ch] || 0) + val;
                cnt[c.ch] = (cnt[c.ch] || 0) + 1;
            });
        });

        Object.keys(cnt).forEach(ch =>
        {
            avgHold[ch] = sum[ch] / cnt[ch];
        });
    }

    bands.forEach(b =>
    {
        b.segments.forEach(s =>
        {
            const points = [];
            const maxPoints = [];
            const avgPoints = [];

            s.channels.forEach(ch =>
            {
                const c = byChannel[ch];

                if (!c)
                    return;

                let rssi = c.avg;

                if (rssi <= -127)
                    rssi = RSSI_MIN;

                const x = xForFreq(s, channelToFreq(ch));

                points.push({
                    ch: ch,
                    x: x,
                    y: yForRSSI(rssi)
                });

                if (maxHold[ch] !== undefined)
                    maxPoints.push({ x: x, y: yForRSSI(maxHold[ch]) });

                if (avgHold[ch] !== undefined)
                    avgPoints.push({ x: x, y: yForRSSI(avgHold[ch]) });
            });

            if (!points.length)
                return;

            function polyline(pts, color, width, dash)
            {
                if (pts.length < 1)
                    return;

                ctx.beginPath();

                pts.forEach((p, i) =>
                {
                    if (i === 0)
                        ctx.moveTo(p.x, p.y);
                    else
                        ctx.lineTo(p.x, p.y);
                });

                ctx.setLineDash(dash || []);
                ctx.strokeStyle = color;
                ctx.lineWidth = width;
                ctx.stroke();
                ctx.setLineDash([]);
            }

            polyline(avgPoints, "rgba(150,165,175,0.8)", 1, [4, 3]);
            polyline(maxPoints, "rgba(255,144,48,0.9)", 1.5);

            ctx.beginPath();
            ctx.moveTo(points[0].x, bottom);

            points.forEach(p => ctx.lineTo(p.x, p.y));

            ctx.lineTo(points[points.length - 1].x, bottom);
            ctx.closePath();

            ctx.fillStyle = "rgba(0,170,255,0.12)";
            ctx.fill();

            ctx.beginPath();

            points.forEach((p, i) =>
            {
                if (i === 0)
                    ctx.moveTo(p.x, p.y);
                else
                    ctx.lineTo(p.x, p.y);
            });

            ctx.strokeStyle = "#00aaff";
            ctx.lineWidth = 2;
            ctx.stroke();

            points.forEach(p =>
            {
                const isCurrent =
                    (p.ch === liveData.currentChannel);

                ctx.beginPath();
                ctx.arc(p.x, p.y, isCurrent ? 4 : 2.5, 0, Math.PI * 2);

                ctx.fillStyle = isCurrent ? "#fff" : "#00aaff";
                ctx.fill();

                if (isCurrent)
                {
                    ctx.strokeStyle = "rgba(255,255,255,0.35)";
                    ctx.lineWidth = 1;

                    ctx.beginPath();
                    ctx.moveTo(p.x, top);
                    ctx.lineTo(p.x, bottom);
                    ctx.stroke();
                }
            });
        });
    });
}


// ==========================================================
// Waterfall
// ==========================================================

function drawWaterfall()
{
    const canvas =
        document.getElementById("waterfall");

    const ctx = canvas.getContext("2d");

    const size = resizeCanvas(canvas, ctx);

    const width = size.width;
    const height = size.height;

    ctx.clearRect(0, 0, width, height);

    if (!historyData || !liveData || !liveData.channels.length)
        return;

    const rows = historyData.points;

    if (!rows.length)
        return;

    // Same geometry as the spectrum above so the columns
    // line up with the curve, including the segment breaks.
    const left = 58;
    const right = width - 15;

    const bands =
        computeLayout(activeChannels(), left, right, null);

    if (!bands.length)
        return;

    // Map channel number to its pixel range once
    const columns = {};

    bands.forEach(b =>
    {
        b.segments.forEach(s =>
        {
            s.channels.forEach(ch =>
            {
                const f = channelToFreq(ch);

                columns[ch] = {
                    x0: xForFreq(s, f - 10),
                    x1: xForFreq(s, f + 10)
                };
            });
        });
    });

    const rowHeight = height / rows.length;

    for (let y = 0; y < rows.length; y++)
    {
        const values = rows[y].v;

        for (let x = 0; x < values.length; x++)
        {
            const c = liveData.channels[x];

            if (!c)
                continue;

            const col = columns[c.ch];

            if (!col)
                continue;

            let rssi = values[x];

            if (rssi <= -127)
                rssi = -100;

            let v = (rssi + 100) / 80;

            v = Math.max(0, Math.min(1, v));

            let rr, gg, bb;

            if (v < 0.33)
            {
                const t = v / 0.33;

                rr = 0;
                gg = Math.round(40 + 80 * t);
                bb = Math.round(80 + 120 * t);
            }
            else if (v < 0.66)
            {
                const t = (v - 0.33) / 0.33;

                rr = Math.round(50 + 205 * t);
                gg = Math.round(120 + 100 * (1 - t));
                bb = Math.round(200 * (1 - t));
            }
            else
            {
                const t = (v - 0.66) / 0.34;

                rr = 255;
                gg = Math.round(100 * (1 - t));
                bb = 0;
            }

            ctx.fillStyle =
                "rgb(" + rr + "," + gg + "," + bb + ")";

            ctx.fillRect(
                col.x0,
                y * rowHeight,
                Math.ceil(col.x1 - col.x0) + 1,
                Math.ceil(rowHeight) + 1
            );
        }
    }

    // Segment breaks, same position as in the spectrum
    bands.forEach(b =>
    {
        b.segments.forEach((s, si) =>
        {
            if (si >= b.segments.length - 1)
                return;

            const gx = s.x1 + SEG_GAP / 2;

            ctx.strokeStyle = "#555";
            ctx.lineWidth = 1;
            ctx.setLineDash([4, 4]);

            ctx.beginPath();
            ctx.moveTo(gx, 0);
            ctx.lineTo(gx, height);
            ctx.stroke();

            ctx.setLineDash([]);
        });

        // Band label for orientation
        ctx.fillStyle = "rgba(200,200,200,0.55)";
        ctx.font = "11px Arial";
        ctx.textAlign = "left";

        ctx.fillText(b.label, b.x0 + 2, 12);
    });
}


// ==========================================================
// Filter
// ==========================================================

/*
 * key:value terms, compared exactly rather than as part of a word:
 * ch:1 is channel 1 and not 11 or 100. Anything else with a colon,
 * a piece of a MAC address for instance, is searched as text.
 */
const FILTER_KEYS = {
    ch:   (n, v) => String(n.channel) === v,
    dtim: (n, v) => !!n.dtim && String(n.dtim[0]) === v,
    pmf:  (n, v) => v === (n.mfpr ? "required" : n.mfpc ? "capable" : "off"),
    // In Mbit/s as the tooltip lists them, or none when none is marked
    basic: (n, v) => (n.basicrates || []).length
        ? n.basicrates.map(r => String(r / 2)).includes(v) : v === "none",
    // As Wireshark shows it or as hostapd's mobility_domain has it
    mdid: (n, v) => !!n.mdid &&
        [n.mdid[0].toString(16).padStart(4, "0"), mdidHostapd(n.mdid[0])]
            .includes(v.replace(/^0x/, ""))
};

const STATION_FILTER_KEYS = {
    ch: (c, v) => String(c.ch) === v
};

// One term against a haystack, or exactly when it is key:value
function termMatches(t, x, haystack, keys)
{
    const kv = t.match(/^([a-z]+):(.+)$/);

    if (kv && keys[kv[1]])
        return keys[kv[1]](x, kv[2]);

    return haystack.indexOf(t) >= 0;
}

function matchesFilter(n)
{
    if (!filterText)
        return true;

    const terms =
        filterTerms(filterText);

    const haystack = [
        n.ssid,
        n.bssid,
        n.cfgn ? "changed configuration" : "",
        beaconsTooFast(n) ? "fastbeacons" : "",
        probeTsfZero(n) ? "probetsf0" : "",
        // FTM frames seen, not the capability ("ftm responder")
        n.ftm ? "ranging" : "",
        n.vendor,
        vendorBlockText(n.bssid, n.vblk),
        n.channel,
        bandwidthText(n.bandwidth).replace(" ", ""),
        widthText(n).replace(" ", ""),
        n.sec,
        n.pair,
        n.group,
        n.akm,
        "wifi" + n.std,
        stdShort(n.std),
        stdText(n.std),
        n.six ? "6ghz" : isBand24(n.channel) ? "2.4ghz" : "5ghz",
        n.mesh ? "mesh 802.11s" : "",
        // Both sides of a Multiple BSSID set
        n.mbssid ? "mbssid multiple bssid transmitted" : "",
        n.ntx ? "mbssid multiple bssid nontransmitted" : "",
        n.vht24 ? "vht24 256qam" : "",
        n.cc,
        n.mfpr ? "pmf" : "",
        n.wps ? "wps" : "",
        n.ibss ? "ibss adhoc" : "",
        n.suitebad ? "broken suite " + suiteBadText(n) : "",
        n.wpanoakm ? "wpa element without akm" : "",
        n.rid ? "drone remote id " + ridMaker(n.rid) + " " +
                (RID_UA_TYPES[n.rid.ua] || "") + " " + (n.rid.sid || "")
              : "",
        n.color ? "bss colour color " + n.color[0] : "",
        n.bcc ? "colour change color change" : "",
        n.maxidle ? "max idle" : "",
        n.wfacapa !== undefined
            ? "qos management " + wfaCapaText(n.wfacapa) : "",
        (n.basicrates || []).length
            ? "basic rates " + n.basicrates.map(r => r / 2).join(" ")
            : "basic rates none marked basic",

        // What the tooltip spells out, so it can be searched too:
        // capabilities, 11k/11v detail, multi-link, streams, the
        // power envelope, unknown elements and the notes
        apCapsText(n),
        rrmText(n.rrm || 0),
        wnmText(n.wnm || 0),
        n.mld ? "mlo mld " + n.mld : "",
        n.nss ? n.nss + "ss" : "",
        (n.tpe || []).length
            ? "tpe tx power envelope " + n.tpe.map(tpeText).join(" ")
            : "",
        n.tpc !== undefined ? "tpc " + n.tpc + " dbm" : "",
        n.pwrc !== undefined ? "power constraint " + n.pwrc + " db" : "",
        erpText(n.erp) ? "erp " + erpText(n.erp) : "",
        xloadText(n),
        n.apclk ? "time advertisement clock" : "",
        n.aptz ? "time zone " + n.aptz : "",
        n.iw ? "interworking " + iwText(n) : "",
        n.adv ? advText(n) : "",
        n.bprot ? "beacon protection" : "",
        n.apname ? "ap name " + n.apname : "",
        n.uuid ? "uuid " + n.uuid : "",
        n.vfw ? "firmware " + n.vfw : "",
        n.camkit ? "camera kit " + n.camkit : "",
        puncturedChannels(n).length ? "punctured" : "",
        n.twt || n.btwt ? "twt " + twtText(n) : "",
        n.hecap ? heCapText(n) : "",
        n.vhtcap && n.std === 5
            ? vhtCapText(n, false) + (n.vhtcap & 1 ? " wave2" : " wave1") : "",
        colourTwins(n).length ? "colour collision" : "",
        n.ovr ? "override " + overrideText(n) : "",
        n.p2p || n.wfd !== undefined ? "wi-fi direct p2p " + p2pText(n) : "",
        deviceTypeText(n) ? "device " + deviceTypeText(n) : "",
        n.mbo ? mboText(n) : "",
        n.hp ? "printer " + printerText(n) : "",
        n.wpsname ? "wps device " + n.wpsname : "",
        n.wpsdev ? "wps " + wpsDeviceText(n) : "",
        omnText(n) ? "operating mode " + omnText(n) : "",
        isNan(n) || n.nan ? "nan cluster wi-fi aware " + nanText(n) : "",
        quietText(n) ? "quiet " + quietText(n) : "",
        n.mband ? "multi-band fst " + multiBandText(n) +
            (n.mband[0] === 5 ? " 60ghz 60 ghz wigig dmg" : "") : "",
        aacText(n) ? "admission " + aacText(n) : "",
        apMakers(n).makers.join(" "),
        n.acc ? "apple accessory carplay headunit " + appleAccText(n) : "",
        (n.voui || []).some(v => v[0] === "04DF69") ? "car headunit" : "",
        (n.voui || []).map(v => v[2]).join(" "),
        apMakers(n).chips.map(c => c + " chip").join(" "),
        (n.unk || []).map((c, i) => unknownElementText(n, i)).join(" "),
        // Their text, not the markup of a link in them
        networkNotes(n).map(note => note[1].replace(/<[^>]*>/g, ""))
            .join(" ")
    ].join(" ").toLowerCase();

    // A word not among those: what the tooltip says, as it marks it
    return terms.every(t => termMatches(t, n, haystack, FILTER_KEYS) ||
                            inTooltipText(t, n, networkTooltip));
}

/*
 * The text of a network's or station's tooltip (tooltip(x)), details
 * included, for the filter. Built once per object: each answer of the
 * API brings new ones, so it follows the data. Lines apart by a
 * space, so no word runs into the next.
 */
const tooltipTexts = new WeakMap();

function tooltipSearchText(x, tooltip = networkTooltip)
{
    let t = tooltipTexts.get(x);

    if (t === undefined)
    {
        const d = document.createElement("div");

        d.innerHTML = tooltip(x).replace(/<(br|div|tr|summary)\b/g,
                                         " <$1");
        t = d.textContent.replace(/\s+/g, " ").toLowerCase();
        tooltipTexts.set(x, t);
    }

    return t;
}

// A plain word (not key:value) in the tooltip's text
function inTooltipText(t, x, tooltip)
{
    return !/^[a-z]+:/.test(t) && tooltipSearchText(x, tooltip).indexOf(t) >= 0;
}


/*
 * The filter on the 6 GHz table: one described in full goes as a
 * network, any other by what its tooltip says (SSID, BSSID, channel,
 * width, the announcing APs and their MLD). key:value terms take
 * its channel; the rest of them only a described one has.
 */
function matchesSixFilter(e)
{
    if (!filterText)
        return true;

    if (e.net)
        return matchesFilter(e.net);

    const terms = filterTerms(filterText);

    const haystack = [
        e.ssid, e.bssid, "6ghz", "ch " + e.ch,
        e.width ? e.width + "mhz" : "",
        (e.reps || []).some(r => (sixMldOfRep(r) || {}).id > 0)
            ? "mbssid multiple bssid nontransmitted" : ""
    ].join(" ").toLowerCase();

    const keys = { ch: (x, v) => String(x.ch) === v };

    return terms.every(t => termMatches(t, e, haystack, keys) ||
                            inTooltipText(t, e, sixTooltip));
}

function filteredNetworks()
{
    return networks.filter(matchesFilter);
}


// ==========================================================
// The bell: configuration changes of all BSSs
// ==========================================================

/*
 * /api/changes, fetched again only when /api/status names a newer
 * change: {boot, seq, changes: [[number, seconds ago, BSSID, SSID,
 * what, from, to], ...]}, newest first. What the viewer has seen
 * is kept in this browser, per sensor start.
 */
let cfgList     = { boot: -1, seq: -1, changes: [] };
let cfgFetchAt  = 0;
let cfgFetching = false;

function cfgSeenFrom()
{
    try
    {
        const seen = JSON.parse(localStorage.getItem("wlanscout.cfgSeen"));

        return seen && seen.boot === cfgList.boot ? seen.seq : 0;
    }
    catch (e)
    {
        return 0;
    }
}

/*
 * Changes of one BSS that came in together - a new security setting
 * changes label, AKM, PMF and ciphers at once - shown and counted as
 * one: neighbours in the list, same BSSID, at most 2 s apart.
 */
function groupChanges(changes)
{
    const groups = [];

    changes.forEach(c =>
    {
        const last = groups[groups.length - 1];

        if (last && last[0][2] === c[2] && Math.abs(last[0][1] - c[1]) <= 2)
            last.push(c);
        else
            groups.push([c]);
    });

    return groups;
}

// The same changes, field by field
function sameChanges(a, b)
{
    return a.length === b.length && a.every((c, i) =>
        c[4] === b[i][4] && c[5] === b[i][5] && c[6] === b[i][6]);
}

/*
 * One entry per device: a radio that sends several SSIDs changes its
 * BSS colour, channel or width in all their beacons at once. Groups
 * of BSSIDs of one device with the same changes at most 2 s apart
 * are one entry, {bssids, ssids, changes}, and count once.
 */
function bellGroups()
{
    const out = [];

    groupChanges(bellChanges()).forEach(g =>
    {
        const twin = out.find(o =>
            Math.abs(o.changes[0][1] - g[0][1]) <= 2 &&
            sameChanges(o.changes, g) &&
            o.bssids.some(b => nearAddress(b, g[0][2])));

        if (twin)
        {
            twin.bssids.push(g[0][2]);
            twin.ssids.push(g[0][3]);
            twin.numbers = twin.numbers.concat(g.map(c => c[0]));
        }
        else
            out.push({ bssids: [g[0][2]], ssids: [g[0][3]], changes: g,
                       numbers: g.map(c => c[0]) });
    });

    return out;
}

// What the filter takes for an entry: the BSSID, or for several of
// one radio the part they share, ":61:B4:B7:3D:F8"
function bellFilterKey(bssids)
{
    const tail = bssids[0].slice(2);

    return bssids.length > 1 && bssids.every(b => b.slice(2) === tail)
        ? tail : bssids[0];
}

// The changes of the BSSs that ring the bell
function bellChanges()
{
    const muted = cfgList.muted || [];

    // By the time of the last change: a flapping entry is updated in
    // place and keeps the number it was made with
    return cfgList.changes.filter(c => !muted.includes(c[2]))
        .sort((a, b) => a[1] - b[1] || b[0] - a[0]);
}

function fillBell()
{
    const from    = cfgSeenFrom();
    const changes = bellGroups()
        .filter(g => g.numbers.some(n => n > from)).length;
    const update  = updateUnseen();
    const unread  = changes + (update ? 1 : 0);
    const count   = document.getElementById("bellCount");

    count.innerText = unread > 99 ? "99+" : String(unread);

    // A snapshot's list is read as it was, nothing in it is new
    count.classList.toggle("on", unread > 0 && !snapshotView);

    // Not over the open list's title
    document.getElementById("bellBtn").title =
        document.getElementById("changesPanel").classList.contains("open")
        ? ""
        : snapshotView
        ? "Configuration changes up to this snapshot"
        : changes
        ? changes + " new configuration change" + (changes === 1 ? "" : "s") +
          (update ? ", new firmware" : "")
        : update
        ? "New firmware v" + updateLatest.version
        : "Configuration changes of the BSSs";
}

/*
 * New firmware for this sensor, from the update check (GitHub Pages):
 * pinned at the top of the bell's list as long as it is newer than
 * what runs, counted once until the list was opened.
 */
function updateOffered()
{
    return !snapshotView && !!updateLatest && !!sensorFirmware &&
        versionNewer(updateLatest.version, sensorFirmware);
}

function updateSeen()
{
    try { return localStorage.getItem("wlanscout.updateSeen") || ""; }
    catch (e) { return ""; }
}

function updateUnseen()
{
    return updateOffered() && updateSeen() !== updateLatest.version;
}

function updateEntry()
{
    if (!updateOffered())
        return "";

    return "<div class='chg update" + (updateUnseen() ? " new" : "") +
        "' onclick='window.openUpdate()'>" +
        "<b>New firmware v" + escapeHTML(updateLatest.version) + "</b> " +
        "<span class='dim'>this sensor runs v" + escapeHTML(sensorFirmware) +
        "</span><br>Install it under Settings, Sensor</div>";
}

// The pinned entry clicked: Settings, Sensor, where the button is
function openUpdate()
{
    document.getElementById("changesPanel").classList.remove("open");

    showSettings("sensor");

    fillBell();
}

window.openUpdate = openUpdate;

// The update check answered: the bell and its open list follow,
// only when what it offers changed
let bellUpdateShown = "";

function refreshBellUpdate()
{
    const now = updateOffered()
        ? updateLatest.version + "|" + sensorFirmware : "";

    if (now === bellUpdateShown)
        return;

    bellUpdateShown = now;

    fillBell();

    if (document.getElementById("changesPanel").classList.contains("open"))
        fillChanges(snapshotView ? Infinity : cfgSeenFrom());
}

/*
 * When a change was, for hovering over "… ago": "9:43:27 18.10.2026".
 * Live from the browser's clock, in a snapshot from the moment it
 * was taken if the sensor knew the time then; null when unknown.
 */
function changeStamp(secondsBefore, liveBase)
{
    let at;

    if (snapshotView)
    {
        if (!snapshotView.epoch)
            return null;

        at = snapshotView.epoch * 1000 - secondsBefore * 1000;
    }
    else
        at = liveBase - secondsBefore * 1000;

    // In the sensor's timezone, as every other time on the page
    return deviceTimeText(Math.round(at / 1000));
}

// "… ago" with the time itself on hover
function agoSpan(text, secondsBefore, liveBase)
{
    const stamp = changeStamp(secondsBefore, liveBase);

    return stamp ? "<span title='" + stamp + "'>" + text + "</span>" : text;
}

// Into or out of a snapshot: its list, or the live one again
function resetChanges()
{
    cfgList = { boot: -1, seq: -1, changes: [] };

    document.getElementById("changesPanel").classList.remove("open");
}

async function checkChanges(st)
{
    const button = document.getElementById("bellBtn");

    // Older firmware: no bell
    if (st.cfgseq === undefined)
    {
        button.style.display = "none";
        return;
    }

    button.style.display = "";

    // cfgver also moves when an entry is updated, a flapping BSS's
    const version = st.cfgver !== undefined ? st.cfgver : st.cfgseq;
    const known   = cfgList.ver !== undefined ? cfgList.ver : cfgList.seq;

    if (cfgFetching || (st.boot === cfgList.boot && version === known))
        return;

    cfgFetching = true;

    try
    {
        const response = await api("/api/changes",
            { cache: "no-store", signal: timeoutSignal(4000) });

        // A snapshot taken before the bell has no list
        if (!response.ok)
            throw new Error("no list");

        cfgList    = await response.json();
        cfgFetchAt = Date.now();

        fillBell();

        if (document.getElementById("changesPanel")
                .classList.contains("open"))
            fillChanges(cfgSeenFrom());
    }
    catch (e)
    {
        // The next status answer tries again; a snapshot without the
        // list shows no bell
        if (snapshotView)
            button.style.display = "none";
    }
    finally
    {
        cfgFetching = false;
    }
}

function changeText([, , , , what, from, to])
{
    return configChangeText(what, from, to);
}

// WPS Config Methods, as the WPS note names them
function wpsMethodNames(m)
{
    const names = [];

    if (m & 0x0004) names.push("Label");
    if (m & 0x0008) names.push("Display");
    if (m & 0x0100) names.push("Keypad");
    if (m & (0x0080 | 0x0200 | 0x0400)) names.push("Push Button");
    if (m & 0x0040) names.push("NFC");

    return names;
}

// One change: a restart, a flapping BSS or a field with both values
function configChangeText(what, from, to)
{
    // The sensor sends the bitmask, "0x0688" or "-"
    if (what === "WPS methods")
    {
        const named = v => v === "-" ? "-"
            : wpsMethodNames(parseInt(v, 16)).join(", ") || v;

        from = named(from);
        to   = named(to);
    }

    if (what === "restart")
        return "AP restarted, was up " + uptimeText(Number(from));

    // "link 3: 4" → "link 3: 5", the BSS Parameters Change Count the
    // RNR gives that 6 GHz link
    const six = what === "6 GHz link parameters" &&
                /^link (\d+): (\d+)$/.exec(from);
    const sixTo = six && /^link (\d+): (\d+)$/.exec(to);

    if (sixTo && six[1] === sixTo[1])
        return "6 GHz link " + six[1] + " parameters, change count " +
               "<span class='dim'><s>" + six[2] + "</s></span> → " +
               sixTo[2];

    if (what === "two clocks")
        return "two devices send as this BSSID, their beacon timers " +
               escapeHTML(to);

    if (what === "flapping")
        return "flapping between two configurations (" +
               escapeHTML(from) + "), " + escapeHTML(to);

    return escapeHTML(what) + " <span class='dim'><s>" + escapeHTML(from) +
           "</s></span> \u2192 " + escapeHTML(to);
}

function fillChanges(newFrom)
{
    const panel = document.getElementById("changesPanel");

    // In a snapshot the times count back from the moment it was taken
    const since = snapshotView ? 0 : Math.round((Date.now() - cfgFetchAt) / 1000);
    const ago   = snapshotView ? " before the snapshot" : " ago";

    const muted = cfgList.muted || [];
    // One BSSID or all of an entry's, comma separated
    const mute  = (bssids, on) => snapshotView ? "" :
        "<a class='mute' onclick='event.stopPropagation(); " +
        "window.setCfgNotifyAll(\"" + bssids + "\", " + on + ")'>" +
        (on ? "unmute" : "mute") + "</a>";

    panel.innerHTML =
        updateEntry() +
        "<b>Configuration changes</b>" +
        (bellChanges().length
            ? bellGroups().map(g =>
                "<div class='chg" + (g.numbers.some(n => n > newFrom) ? " new" : "") +
                "' onclick='window.filterChange(\"" + bellFilterKey(g.bssids) + "\")'>" +
                mute(g.bssids.join(","), false) +
                "<b>" + [...new Set(g.ssids.map(s => s || "<hidden>"))]
                    .map(escapeHTML).join(", ") + "</b> " +
                "<span class='dim'>" + g.bssids[0] +
                (g.bssids.length > 1 ? " +" + (g.bssids.length - 1) : "") +
                " \u00b7 " +
                agoSpan(secondsText(g.changes[0][1] + since) + ago,
                        g.changes[0][1], cfgFetchAt) +
                "</span><br>" +
                g.changes.map(changeText).join("<br>") + "</div>").join("")
            : "<div class='chg dim'>None since the sensor started</div>") +
        (muted.length
            ? "<div class='chg dim'>Not notified: " + muted.map(b =>
                b + " " + mute(b, true)).join("<br>") + "</div>"
            : "");
}

/*
 * The checkbox in the tooltip and mute/unmute in the list: whether a
 * BSS rings the bell. Kept on the sensor, for every viewer.
 */
function setCfgNotify(bssid, on)
{
    queueCommand("/api/cfgmute?bssid=" + bssid + "&on=" + (on ? 0 : 1), () =>
    {
        const muted = (cfgList.muted || []).filter(b => b !== bssid);

        cfgList.muted = on ? muted : muted.concat([bssid]);

        const n = networks.find(x => x.bssid === bssid);

        if (n)
            n.cfgmute = on ? 0 : 1;

        fillBell();

        if (document.getElementById("changesPanel")
                .classList.contains("open"))
            fillChanges(cfgSeenFrom());

        updateNetworkTable();
    });
}

window.setCfgNotify = setCfgNotify;

// mute or unmute every BSSID of a bell entry, "A,B,C"
window.setCfgNotifyAll = (bssids, on) =>
    bssids.split(",").forEach(b => setCfgNotify(b, on));

// Under the bell, but kept inside the window: on a phone the bell
// sits near the right edge
function positionChanges(panel)
{
    const bell  = document.getElementById("bellBtn").getBoundingClientRect();
    const width = panel.offsetWidth;

    panel.style.top  = Math.round(bell.bottom + 4) + "px";
    panel.style.left = Math.round(Math.max(8, Math.min(bell.left,
        document.documentElement.clientWidth - width - 8))) + "px";
}

function toggleChanges()
{
    const panel = document.getElementById("changesPanel");

    if (panel.classList.toggle("open") && snapshotView)
    {
        fillChanges(Infinity);
        positionChanges(panel);
        fillBell();
        return;
    }

    // Closed: the bell's title back
    if (!panel.classList.contains("open"))
        fillBell();

    if (panel.classList.contains("open"))
    {
        fillChanges(cfgSeenFrom());

        positionChanges(panel);

        // Opened is seen
        try
        {
            localStorage.setItem("wlanscout.cfgSeen", JSON.stringify(
                { boot: cfgList.boot, seq: cfgList.seq }));

            if (updateOffered())
                localStorage.setItem("wlanscout.updateSeen",
                                     updateLatest.version);
        }
        catch (e)
        {
            // Without storage the count comes back on reload
        }

        fillBell();
    }
}

window.toggleChanges = toggleChanges;

// A change clicked: the network table filtered to that BSS
function filterChange(bssid)
{
    document.getElementById("filter").value = bssid;

    filterText = bssid;

    // A BSS of 2.4 or 5 GHz out of the view chosen (the 6 GHz one, or
    // the other band): back to both, where its row and graph are
    const n = networks.find(o => o.bssid === bssid && !o.six);

    if (n && graphBand && (graphBand === "6" || !inShownBand(n)))
        setGraphBand("");

    absentMissing = null;

    // A live one: out of the Absent view
    if (n && showAbsent)
        setAbsentShown(false);

    updateNetworkTable();
    drawNetworkGraph();
    updateSixTable();

    document.getElementById("changesPanel").classList.remove("open");

    // Out of the table by now: among the absent ones, or not held at
    // all any more, which the line under the filter says
    if (!n && !sixGhzList.some(e => e.bssid === bssid) && !snapshotView)
        return setAbsentShown(true).then(() =>
        {
            if (!absentNetworks.some(o => o.bssid === bssid))
            {
                absentMissing = bssid;
                updateNetworkTable();
            }
        });
}

window.filterChange = filterChange;

document.addEventListener("click", ev =>
{
    const panel = document.getElementById("changesPanel");

    if (panel.classList.contains("open") &&
        !document.getElementById("bellWrap").contains(ev.target))
    {
        panel.classList.remove("open");
        fillBell();
    }
});


function clearFilter()
{
    document.getElementById("filter").value = "";

    filterText = "";

    updateNetworkTable();
    drawNetworkGraph();
    updateSixTable();
}


/*
 * Reported airtime as a background hatch.
 *
 * This is not a measurement the sensor made. It is the BSS
 * Load element, which every AP fills in from its own point of
 * view, so two APs on one channel can legitimately disagree
 * and an AP without the element contributes nothing at all.
 * A band can therefore look clear because nobody reports,
 * not because it is free.
 *
 * Each BSS covers the frequency span it actually occupies,
 * the band is binned at 2 MHz and the worst reporter wins per
 * bin: the question the picture answers is "can I still send
 * here", and for that the pessimist is the honest one.
 */
/*
 * Where a BSS reports load, as [from MHz, to MHz, %]. BSS Load is
 * about the primary 20 MHz channel only; an AP that also fills in
 * the Extended BSS Load element (193) says how busy its secondary
 * 20, 40 and 80 MHz were, and each of those gets its own value.
 * Without it, or with values that do not fit together, the primary
 * value stands for the whole width.
 */
function loadSpans(n)
{
    const f = networkCenterFreq(n);
    const w = networkWidthMHz(n);
    const p = channelToFreq(n.channel);

    let lo = f - w / 2;
    let hi = f + w / 2;

    if (!xloadPlausible(n) || p < lo || p > hi)
        return [[lo, hi, n.util]];

    const x = n.xload;

    const busy  = { 20: x[2], 40: x[3], 80: x[4] };
    const spans = [];

    // Halve towards the primary channel, the other half each time
    // is the secondary of that size
    while (hi - lo > 20)
    {
        const mid = (lo + hi) / 2;
        const pct = Math.round(busy[mid - lo] * 100 / 255);

        if (p < mid)
        {
            spans.push([mid, hi, pct]);
            hi = mid;
        }
        else
        {
            spans.push([lo, mid, pct]);
            lo = mid;
        }
    }

    spans.push([lo, hi, n.util]);

    return spans.sort((a, b) => a[0] - b[0]);
}


/*
 * Whether the secondary values of Extended BSS Load can be taken:
 * a BSS wider than 20 MHz, and every secondary its width has
 * filled in once one is. A FRITZ!Box sends 96 % on the secondary
 * 20 MHz of an 80 MHz BSS and 0 on the secondary 40, and numbers
 * for a secondary channel its 20 MHz BSS on 2.4 GHz does not have.
 */
function xloadPlausible(n)
{
    const x = n.xload;
    const w = networkWidthMHz(n);

    if (!x || w <= 20)
        return false;

    const own = [x[2], x[3], x[4]].slice(0, Math.log2(w / 20));

    return own.some(v => v) && own.every(v => v);
}


function drawLoadHatch(ctx, bands, nets, top, bottom)
{
    const BIN   = 2;    // MHz
    const FLOOR = 40;   // below this, nothing is drawn

    bands.forEach(b =>
    {
        b.segments.forEach(seg =>
        {
            const count =
                Math.max(1, Math.ceil((seg.fMax - seg.fMin) / BIN));

            const load = new Array(count).fill(0);

            nets.forEach(n =>
            {
                if ((n._seg || segForFreq(b, networkCenterFreq(n))) !== seg)
                    return;

                loadSpans(n).forEach(([lo, hi, util]) =>
                {
                    if (!(util >= FLOOR))
                        return;

                    const i0 = Math.max(0, Math.floor((lo - seg.fMin) / BIN));
                    const i1 = Math.min(count, Math.ceil((hi - seg.fMin) / BIN));

                    for (let i = i0; i < i1; i++)
                    {
                        if (util > load[i])
                            load[i] = util;
                    }
                });
            });

            /*
             * Runs of equal load become one rectangle each, and the
             * runs that touch one block with a single badge at its
             * end: a 160 MHz BSS with a busier 80 MHz one on its
             * upper half is still one stretch, not two.
             */
            let i = 0;

            while (i < count)
            {
                if (!load[i])
                {
                    i++;
                    continue;
                }

                const parts = [];

                while (i < count && load[i])
                {
                    let j = i;

                    while (j < count && load[j] === load[i])
                        j++;

                    const x0 = xForFreq(seg, seg.fMin + i * BIN);
                    const x1 = xForFreq(seg, seg.fMin + j * BIN);

                    hatchRect(ctx, x0, x1, top, bottom, load[i]);

                    parts.push({ x0: x0, x1: x1, f0: seg.fMin + i * BIN,
                                 f1: seg.fMin + j * BIN, util: load[i] });

                    i = j;
                }

                const first = parts[0];
                const last  = parts[parts.length - 1];
                const util  = Math.max(...parts.map(r => r.util));

                loadBadge(ctx, first.x0, last.x1, top, util >= 70);

                /*
                 * Keep who contributed to this block so the hover
                 * can name them. Its load is the busiest reporter,
                 * but the others overlapping it are what makes the
                 * picture make sense.
                 */
                graphLoad.push({
                    x0: first.x0, x1: last.x1,
                    f0: first.f0, f1: last.f1,
                    util: util,
                    parts: parts.length > 1 ? parts : null,
                    nets: nets.filter(n => loadSpans(n).some(([lo, hi, u]) =>
                        u >= FLOOR && lo < last.f1 && hi > first.f0))
                });
            }
        });
    });
}


/*
 * Amber at the floor, red towards full. The opacity rises
 * with it as well, from 40 to 100 % without a step, so a busy
 * channel reads as busy even at a glance, without the hatch
 * ever competing with the network outlines in front of it.
 */
function hatchRect(ctx, x0, x1, top, bottom, util)
{
    if (x1 <= x0)
        return;

    /*
     * Amber from 40 %, red from 70 %. Two colour steps rather than
     * a continuous ramp, because a reader should be able to say
     * which band a stretch is in without a colour key. The density
     * does rise all the way from 40 to 100 %, across the step, so
     * 70 % never looks fainter than 69 %.
     */
    const red = (util >= 70);

    const t = Math.min(1, Math.max(0, (util - 40) / 60));

    ctx.save();

    ctx.beginPath();
    ctx.rect(x0, top, x1 - x0, bottom - top);
    ctx.clip();

    ctx.strokeStyle =
        (red ? "rgba(208,128,128," : "rgba(200,160,80,") +
        (0.22 + t * 0.24).toFixed(2) + ")";

    ctx.lineWidth = 1;

    const step = 7;
    const span = bottom - top;

    for (let x = x0 - span; x < x1 + span; x += step)
    {
        ctx.beginPath();
        ctx.moveTo(x, bottom);
        ctx.lineTo(x + span, top);
        ctx.stroke();
    }

    ctx.restore();
}


/*
 * A trapeze from xl to xr with count 20 MHz subchannels, some left
 * out (gone(i), preamble puncturing): filled where it sends, the
 * fill style as set, and cross-hatched in hatch over each run left
 * out, with the marker of the load hatch in badge at its top right.
 * Called with the trapeze's path as clip. Returns the runs left out
 * as [x0, x1].
 */
function fillPunctured(ctx, xl, xr, y, bottom, count, gone, hatch, badge)
{
    const sub = (xr - xl) / count;
    const runs = [];

    // Runs of neighbouring subchannels, filled or hatched as one
    for (let i = 0; i < count; )
    {
        let k = i;

        while (k < count && gone(k) === gone(i))
            k++;

        const x0 = xl + i * sub;
        const span = (k - i) * sub;

        if (!gone(i))
            ctx.fillRect(x0, y, span, bottom - y);
        else
        {
            ctx.save();
            ctx.beginPath();
            ctx.rect(x0, y, span, bottom - y);
            ctx.clip();
            ctx.beginPath();

            // Cross-hatched, both diagonals
            for (let d = -(bottom - y); d < span; d += 6)
            {
                ctx.moveTo(x0 + d, bottom);
                ctx.lineTo(x0 + d + (bottom - y), y);
                ctx.moveTo(x0 + d, y);
                ctx.lineTo(x0 + d + (bottom - y), bottom);
            }

            ctx.strokeStyle = hatch;
            ctx.lineWidth = 1;
            ctx.stroke();
            ctx.restore();

            // At an edge of the trapeze inside its shoulder, not on
            // the slope
            const edge = Math.min(12, (xr - xl) * 0.15);

            loadBadge(ctx, Math.max(x0, xl + edge),
                      Math.min(x0 + span, xr - edge), y, false, badge);

            runs.push([x0, x0 + span]);
        }

        i = k;
    }

    return runs;
}

/*
 * A marker in the top right corner of the hatched stretch.
 *
 * The hatch alone says "busy" but not how busy without
 * comparing shades, and shades are hard to judge against a
 * dark background. The badge states the step outright.
 */
function loadBadge(ctx, x0, x1, top, red, colour)
{
    // In a colour of its own, a punctured BSS's own
    const ink = colour || (red ? "#d08080" : "#c8a050");

    const size = 14;

    // Too narrow and the badge would cover the stretch itself
    if (x1 - x0 < size + 8)
        return;

    const cx = x1 - 4 - size / 2;
    const cy = top + 4 + size / 2;

    ctx.save();

    ctx.lineWidth = 1.5;
    ctx.strokeStyle = ink;
    ctx.fillStyle = "rgba(20,20,20,0.85)";

    ctx.beginPath();

    if (red)
    {
        ctx.rect(cx - size / 2, cy - size / 2, size, size);
    }
    else
    {
        // Triangle, slightly taller than wide so the ! fits
        ctx.moveTo(cx, cy - size / 2 - 1);
        ctx.lineTo(cx + size / 2, cy + size / 2);
        ctx.lineTo(cx - size / 2, cy + size / 2);
        ctx.closePath();
    }

    ctx.fill();
    ctx.stroke();

    ctx.fillStyle = ink;
    ctx.font = "bold 10px Arial";
    ctx.textAlign = "center";
    ctx.textBaseline = "middle";

    // The triangle puts its centre of area below the centroid
    ctx.fillText(red ? "\u2715" : "!", cx, cy + (red ? 0 : 2));

    ctx.restore();
}


// ==========================================================
// Network graph
// ==========================================================

/*
 * The band headings of the BSSID graph are buttons: one shows only
 * that band across the whole width, which a phone held upright needs,
 * the lit one again shows both. The sweep stays as it is. The browser
 * keeps the choice.
 */
let graphBand = (() =>
{
    // 6 GHz only while there are such networks, not at the start
    try { const b = localStorage.getItem("wlanscout.graphBand") || "";
          return b === "6" ? "" : b; }
    catch (e) { return ""; }
})();

let graphBandButtons = [];

/*
 * In the 6 GHz view only the 6 GHz list below the graph: the
 * network table of 2.4 and 5 GHz and its help are hidden
 */
function showSixTableOnly(on)
{
    ["networkTableBox", "networkTableHelp"].forEach(id =>
    {
        const el = document.getElementById(id);

        if (el)
            el.style.display = on ? "none" : "";
    });
}

function setGraphBand(band)
{
    graphBand = band;

    try { localStorage.setItem("wlanscout.graphBand", band); } catch (e) { }

    drawNetworkGraph();
    updateNetworkTable();
}

// The band chosen, while the sweep covers both, else "" for all
function shownGraphBand()
{
    const swept = activeChannels();

    // The 6 GHz view hides the network table rather than filter it:
    // the 6 GHz list below it is that band's table
    if (graphBand === "6")
        return "";

    return swept.some(isBand24) && swept.some(c => !isBand24(c))
        ? graphBand : "";
}

// In the band the graph and the network table show
function inShownBand(n)
{
    const band = shownGraphBand();

    return !band || (band === "24") === isBand24(n.channel);
}

function bandButtonTip(band)
{
    if (band === "6off")
        return "<b>6 GHz</b><br><span class='dim'>No 6 GHz network " +
               "announced yet. The button works once an AP on 2.4 or " +
               "5 GHz announces one in its Reduced Neighbor Report.</span>";

    if (band === "6")
        return graphBand === "6"
            ? "<b>Back to 2.4 and 5 GHz</b><br><span class='dim'>Graph " +
              "and network table as before.</span>"
            : "<b>Show the 6 GHz networks</b><br><span class='dim'>As " +
              "announced on 2.4 and 5 GHz (Reduced Neighbor Report, " +
              "multi-link responses). The sensor does not hear 6 GHz: " +
              "no RSSI, so all at one height. Below it only the 6 GHz " +
              "list, the network table is hidden. The sweep stays as it " +
              "is.</span>";

    const name = band === "24" ? "2.4 GHz" : "5 GHz";

    return graphBand === band
        ? "<b>Show both bands again</b><br><span class='dim'>Graph and " +
          "network table back to 2.4 and 5 GHz.</span>"
        : "<b>Show only " + name + "</b><br><span class='dim'>Graph across " +
          "the whole width and the network table limited to " + name +
          ". The sweep stays as it is.</span>";
}

function bandButtonAt(x, y)
{
    // A finger is wider than the button: on touch it takes taps a
    // little further down too (not up, Flush is just above it)
    const below = lastPointerType === "mouse" ? 0 : 10;

    const b = graphBandButtons.find(r => x >= r.x0 && x <= r.x1 &&
                                         y >= r.y0 && y <= r.y1 + below);

    return b ? b.band : null;
}

/*
 * The 6 GHz button at the right end of the heading line: lit in the
 * 6 GHz view, greyed out while no 6 GHz network is known
 */
function drawSixButton(ctx, right)
{
    const on = sixShown().length > 0;
    const lit = graphBand === "6";
    // In the 6 GHz view it says where it goes
    const label = lit ? "Back to 2.4/5 GHz" : "6 GHz";

    ctx.font = "13px Arial";

    const w = ctx.measureText(label).width + 14;
    const x = right - w - 1;

    ctx.fillStyle = lit ? "#1d3a50" : "#1b1b1b";
    ctx.strokeStyle = lit ? "#4ea3d8" : on ? "#555" : "#333";
    ctx.lineWidth = 1;
    ctx.beginPath();
    ctx.rect(x + 0.5, 3.5, w, 19);
    ctx.fill();
    ctx.stroke();

    ctx.fillStyle = lit ? "#fff" : on ? "#aaa" : "#555";
    ctx.textAlign = "left";
    ctx.textBaseline = "alphabetic";
    ctx.fillText(label, x + 7, 17);

    graphBandButtons.push({ x0: x, x1: x + w + 1, y0: 2, y1: 24,
                            band: on || lit ? "6" : "6off" });
}

// Over each band shown its heading as a button, beside a lone band
// the button of the other one
function drawBandButtons(ctx, bands, both)
{
    graphBandButtons = [];

    // A sweep over one band only: the heading as before, nothing to switch
    if (!both)
    {
        ctx.font = "13px Arial";
        ctx.fillStyle = "#aaa";
        ctx.textAlign = "left";
        bands.forEach(b => ctx.fillText(b.label, b.x0, 16));
        return;
    }

    const draw = (label, band, x) =>
    {
        ctx.font = "13px Arial";

        const w = ctx.measureText(label).width + 14;
        const lit = graphBand === band;

        ctx.fillStyle = lit ? "#1d3a50" : "#1b1b1b";
        ctx.strokeStyle = lit ? "#4ea3d8" : "#555";
        ctx.lineWidth = 1;
        ctx.beginPath();
        ctx.rect(x + 0.5, 3.5, w, 19);
        ctx.fill();
        ctx.stroke();

        ctx.fillStyle = lit ? "#fff" : "#aaa";
        ctx.textAlign = "left";
        ctx.textBaseline = "alphabetic";
        ctx.fillText(label, x + 7, 17);

        graphBandButtons.push({ x0: x, x1: x + w + 1, y0: 2, y1: 24,
                                band: band });

        return x + w + 8;
    };

    if (!graphBand)
    {
        bands.forEach(b => draw(b.label, b.is24 ? "24" : "5", b.x0));
        return;
    }

    let x = draw(bands[0].label, graphBand, bands[0].x0);

    draw(graphBand === "24" ? "5 GHz" : "2.4 GHz",
         graphBand === "24" ? "5" : "24", x);
}

function drawNetworkGraph()
{
    const canvas =
        document.getElementById("networkGraph");

    const ctx = canvas.getContext("2d");

    const size = resizeCanvas(canvas, ctx);

    const width = size.width;
    const height = size.height;

    ctx.clearRect(0, 0, width, height);

    graphHits = [];
    graphLabels = [];
    graphLoad = [];

    const left = 58;
    const right = width - 15;
    const top = 32;
    const bottom = height - 46;

    const graphHeight = bottom - top;

    sixHits = [];

    // The 6 GHz view, while there is anything to show in it
    if (graphBand === "6" && !sixShown().length)
        graphBand = "";

    showSixTableOnly(graphBand === "6");

    if (graphBand === "6")
    {
        drawSixGraph(ctx, left, right, top, bottom);
        return;
    }

    const RSSI_MIN = -100;
    const RSSI_MAX = -20;

    function yForRSSI(r)
    {
        let v = (r - RSSI_MIN) / (RSSI_MAX - RSSI_MIN);

        v = Math.max(0, Math.min(1, v));

        return bottom - v * graphHeight;
    }

    // One band only, by its button: the drawing, not the sweep
    const swept = activeChannels();
    const has24 = swept.some(isBand24);
    const has5 = swept.some(c => !isBand24(c));

    if (graphBand && graphBand !== "6" && !(has24 && has5))
        graphBand = "";

    const inBand = ch => !graphBand || (graphBand === "24") === isBand24(ch);

    // The Absent view: those, as last heard, instead of the live ones
    const shown = showAbsent ? shownAbsent()
                             : filteredNetworks().filter(inShownBand);

    const bands =
        computeLayout(swept.filter(inBand), left, right, shown);

    if (!bands.length)
        return;

    ctx.font = "11px Arial";
    ctx.textAlign = "left";

    for (let r = RSSI_MAX; r >= RSSI_MIN; r -= 10)
    {
        const y = yForRSSI(r);

        ctx.strokeStyle = "#292929";
        ctx.lineWidth = 1;

        bands.forEach(b =>
        {
            b.segments.forEach(s =>
            {
                ctx.beginPath();
                ctx.moveTo(s.x0, y);
                ctx.lineTo(s.x1, y);
                ctx.stroke();
            });
        });

        if (r % 20 === 0)
        {
            ctx.fillStyle = "#777";
            ctx.fillText(r + " dBm", 4, y + 4);
        }
    }

    drawAxis(ctx, bands, top, bottom, true, true);

    drawBandButtons(ctx, bands, has24 && has5);
    drawSixButton(ctx, right);

    const placed = [];


    function labelFits(x0, x1, y0, y1)
    {
        if (y0 < top || y1 > bottom)
            return false;

        return !placed.some(p =>
            !(x1 < p.x0 || x0 > p.x1 ||
              y1 < p.y0 || y0 > p.y1)
        );
    }


    /*
     * A free place for a label over its trapezoid, up to 72 px above
     * or below its edge: first centred, then moved sideways as long as
     * it still covers the trapezoid's centre and stays in the graph
     * (the labels of a crowded neighbour are wider than their
     * trapezoids and reach over). Null if none is free; going further
     * up put labels far from their networks.
     */
    function placeLabel(text, xc, yPref)
    {
        const w = ctx.measureText(text).width + 6;
        const most = w / 2 - 3;
        const sideways = [0, most / 3, -most / 3, 2 * most / 3,
                          -2 * most / 3, most, -most];

        function tryAt(shifts, dyMax)
        {
            for (let dy = 0; dy <= dyMax; dy += 11)
            {
                const cands =
                    dy === 0 ? [yPref] : [yPref - dy, yPref + dy];

                for (const y of cands)
                    for (const dx of shifts)
                    {
                        const x0 = xc + dx - w / 2;
                        const x1 = xc + dx + w / 2;

                        if ((dx === 0 || (x0 >= left && x1 <= right)) &&
                            labelFits(x0, x1, y - 9, y + 2))
                        {
                            const rect = {
                                x0: x0, x1: x1,
                                y0: y - 9, y1: y + 2
                            };

                            placed.push(rect);

                            return rect;
                        }
                    }
            }

            return null;
        }

        return tryAt([0], 72) || tryAt(sideways, 72);
    }


    // The panel segment of an 80+80 BSS's second 80 MHz, if shown
    function secondSegmentOf(n)
    {
        if (n.bandwidth !== 8080 || !n.center2)
            return null;

        const b = bandForChannel(bands, n.center2);
        const f = channelToFreq(n.center2);
        const s = b ? segForFreq(b, f) : null;

        // Only where the panel shows it, not drawn into a neighbour
        return s && f >= s.fMin && f <= s.fMax ? s : null;
    }

    function segmentOf(n)
    {
        const b = bandForChannel(bands, n.channel);

        if (!b)
            return null;

        if (n._seg && b.segments.indexOf(n._seg) >= 0)
            return n._seg;

        return segForFreq(b, networkCenterFreq(n));
    }


    const visible =
        shown
            .filter(n => bandForChannel(bands, n.channel))
            .slice()
            .sort((a, b) => b.rssi - a.rssi);


    // Their load was then, not now
    if (!showAbsent)
        drawLoadHatch(ctx, bands, visible, top, bottom);
    else
    {
        ctx.fillStyle = "#d0a060";
        ctx.font = "12px Arial";
        ctx.textAlign = "left";
        ctx.fillText("Absent networks, as last heard", left + 4, top + 12);
    }

    visible.forEach(n =>
    {
        const s = segmentOf(n);

        if (!s)
            return;

        const f = networkCenterFreq(n);
        const dsss = isDsssOnly(n);

        // DSSS takes 22 MHz from null to null
        const w = dsss ? 22 : networkWidthMHz(n);

        const xl = xForFreq(s, f - w / 2);
        const xr = xForFreq(s, f + w / 2);

        const y = yForRSSI(n.rssi);

        const highlight = (n.bssid === hoverBSSID);

        ctx.beginPath();
        ctx.moveTo(xl, bottom);

        if (dsss)
        {
            /*
             * The main lobe of DSSS, sin(x)/x squared over the 11 MHz
             * chip rate: strongest at the centre, falling away to the
             * nulls 11 MHz either side, no flat top as with OFDM.
             * On the dBm axis, cut off at the bottom of the graph.
             */
            for (let i = 1; i < 40; i++)
            {
                const u = (i / 40) * 2 - 1;
                const sinc = u === 0 ? 1 : Math.sin(Math.PI * u) / (Math.PI * u);
                const level = n.rssi + 20 * Math.log10(Math.abs(sinc) || 1e-6);

                ctx.lineTo(xl + (xr - xl) * i / 40,
                           Math.min(bottom, yForRSSI(level)));
            }
        }
        else
        {
            // OFDM: flat over the channel, steep at its edges
            const shoulder = Math.min(12, (xr - xl) * 0.15);

            ctx.lineTo(xl + shoulder, y);
            ctx.lineTo(xr - shoulder, y);
        }

        ctx.lineTo(xr, bottom);
        ctx.closePath();

        // The 20 MHz subchannels left out (preamble puncturing)
        const out = dsss ? [] : puncturedChannels(n).map(channelToFreq);
        const gone = i => out.includes(f - w / 2 + 10 + i * 20);

        // Where the hatch is, for its own line on top of the tooltip
        const punctX = [];

        ctx.fillStyle =
            colorForNetwork(n, highlight ? 0.45 : 0.20);

        if (!out.length)
            ctx.fill();
        else
        {
            /*
             * Punctured: the whole trapeze, filled where it sends and
             * hatched in its colour over the subchannels left out
             */
            ctx.save();
            ctx.clip();
            punctX.push(...fillPunctured(ctx, xl, xr, y, bottom, w / 20,
                                         gone, colorForNetwork(n, 0.6),
                                         colorForNetwork(n, 0.95)));
            ctx.restore();

            // The outline again, the clip took the path
            const shoulder = Math.min(12, (xr - xl) * 0.15);

            ctx.beginPath();
            ctx.moveTo(xl, bottom);
            ctx.lineTo(xl + shoulder, y);
            ctx.lineTo(xr - shoulder, y);
            ctx.lineTo(xr, bottom);
            ctx.closePath();
        }

        ctx.strokeStyle = colorForNetwork(n, 0.95);
        ctx.lineWidth = highlight ? 2.5 : 1.5;
        ctx.setLineDash(n.absent ? [6, 4] : []);
        ctx.stroke();
        ctx.setLineDash([]);

        graphHits.push({
            n: n,
            xl: xl, xr: xr,
            y: y, bottom: bottom,
            punct: punctX
        });

        // 80+80: the second segment, often far off, dashed
        const s2 = secondSegmentOf(n);

        if (!s2)
            return;

        const f2  = channelToFreq(n.center2);
        const xl2 = xForFreq(s2, f2 - 40);
        const xr2 = xForFreq(s2, f2 + 40);
        const sh2 = Math.min(12, (xr2 - xl2) * 0.15);

        ctx.beginPath();
        ctx.moveTo(xl2, bottom);
        ctx.lineTo(xl2 + sh2, y);
        ctx.lineTo(xr2 - sh2, y);
        ctx.lineTo(xr2, bottom);
        ctx.closePath();

        ctx.fillStyle = colorForNetwork(n, highlight ? 0.35 : 0.12);
        ctx.fill();

        ctx.setLineDash([5, 4]);
        ctx.stroke();
        ctx.setLineDash([]);

        graphHits.push({
            n: n,
            xl: xl2, xr: xr2,
            y: y, bottom: bottom
        });
    });


    ctx.font = "11px Arial";
    ctx.textAlign = "center";
    ctx.lineWidth = 1;

    visible.forEach(n =>
    {
        const s = segmentOf(n);

        if (!s)
            return;

        const xc = xForFreq(s, networkCenterFreq(n));

        const y = yForRSSI(n.rssi);

        let name = isNan(n) ? "NAN cluster" : (n.ssid || "<hidden>");

        if (name.length > 18)
            name = name.substring(0, 18) + "\u2026";

        const text =
            name + "  " + n.channel + "/" + widthText(n);

        const rect = placeLabel(text, xc, y - 6);

        if (rect === null)
            return;

        ctx.fillStyle =
            (n.bssid === hoverBSSID) ? "#ffffff" : "#e0e0e0";

        ctx.fillText(text, (rect.x0 + rect.x1) / 2, rect.y1);

        graphLabels.push({
            n: n,
            x0: rect.x0, x1: rect.x1,
            y0: rect.y0, y1: rect.y1
        });

        // And the second 80 MHz of 80+80 under a label of its own
        const s2 = secondSegmentOf(n);

        if (!s2)
            return;

        const text2 = name + "  2nd 80 (" + n.center2 + ")";
        const xc2   = xForFreq(s2, channelToFreq(n.center2));
        const rect2 = placeLabel(text2, xc2, y - 6);

        if (rect2 === null)
            return;

        ctx.fillText(text2, (rect2.x0 + rect2.x1) / 2, rect2.y1);

        graphLabels.push({
            n: n,
            x0: rect2.x0, x1: rect2.x1,
            y0: rect2.y0, y1: rect2.y1
        });
    });


    if (!visible.length)
    {
        ctx.fillStyle = "#666";
        ctx.textAlign = "center";
        ctx.font = "13px Arial";

        ctx.fillText(
            showAbsent
                ? (absentLoading ? "Loading the absent networks\u2026"
                   : filterText ? "No absent network matches the filter"
                   : "No absent networks: none has gone silent yet")
                : filterText
                ? "No network matches the filter"
                : "No networks on the scanned channels",
            (left + right) / 2,
            (top + bottom) / 2
        );
    }
}


/*
 * The 6 GHz view of the BSSID graph: the BSSs the APs on 2.4 and 5 GHz
 * announce, never heard by the sensor. Without an RSSI every one has
 * the same height; across the European range (channels 1 to 93,
 * 5925-6425 MHz), the whole band once one lies beyond for sure,
 * not just by a guess. The fixed 80 and 160 MHz blocks as faint
 * lines. Width and centre from a multi-link description where there
 * is one, else from the operating class around the primary channel
 * (320 MHz on the 320-1 raster, 320-2 in Europe where 320-1 would
 * leave its range).
 */
let sixHits = [];
let sixHover = null;

/*
 * The centre frequencies of the 20 MHz subchannels a described
 * 6 GHz BSS leaves out, when drawn as its description says (span s)
 */
function sixPunctured(e, s)
{
    const p = e.prof;

    if (!p || !p.punct || !p.centre || p.width !== s.width ||
        5950 + 5 * p.centre !== s.centre)
        return [];

    return puncturedChannels({ eht: [p.width, p.centre, p.punct] })
        .map(ch => 5950 + 5 * ch);
}

function sixGraphSpan(e)
{
    const prof = e.prof || {};
    const width = prof.width || e.width || 20;
    const primary = 5950 + 5 * e.ch;

    if (prof.centre)
        return { width: width, centre: 5950 + 5 * prof.centre };

    // A described BSS of the same radio: its centre
    const sib = sixSameRadio(e);

    if (sib)
        return { width: sib.prof.width,
                 centre: 5950 + 5 * sib.prof.centre, sib: sib };

    const block = Math.floor((primary - 5945) / width);

    const span = { width: width, centre: 5945 + width * (block + 0.5) };

    if (sixRasterUnsure(e.ch, width))
    {
        span.unsure = true;

        // 320-2 instead where 320-1 leaves the European range and
        // the announcing AP is in Europe, which allows only that
        const two = 6105 + 320 * Math.floor((primary - 6105) / 320) + 160;

        if (span.centre + 160 > 6425 && two + 160 <= 6425 &&
            sixInEurope(e))
            span.centre = two;
    }

    return span;
}

/*
 * A BSS described by a multi-link response on the same primary
 * channel, announced as wide and by one of the same APs: the same
 * radio, so the same centre. Nontransmitted BSSIDs of a Multiple
 * BSSID set are rarely described themselves.
 */
function sixSameRadio(e)
{
    if (e.prof)
        return null;

    const mine = sixReporters(e).map(r => r.bssid);

    return sixShown().find(o => o !== e && o.prof && o.prof.centre &&
                                o.ch === e.ch && o.width === e.width &&
                                sixReporters(o).some(r =>
                                    mine.includes(r.bssid))) || null;
}

/*
 * The CEPT countries, whose 6 GHz band ends at 6425 MHz: the
 * announcing AP's Country element names one
 */
const CEPT_COUNTRIES = new Set((
    "AD AL AT AZ BA BE BG BY CH CY CZ DE DK EE ES FI FO FR GB GE GI " +
    "GR HR HU IE IS IT LI LT LU LV MC MD ME MK MT NL NO PL PT RO RS " +
    "RU SE SI SK SM TR UA VA XK EU").split(" "));

function sixInEurope(e)
{
    return sixReporters(e).some(r =>
    {
        const ap = networks.find(o => o.bssid === r.bssid);

        return ap && ap.cc && CEPT_COUNTRIES.has(ap.cc.substring(0, 2));
    });
}

/*
 * 320 MHz channels overlap: 320-1 centred on 31, 95, 159, 320-2 on
 * 63, 127, 191. The operating class (137) does not say which, so a
 * primary inside both leaves it open.
 */
function sixRasterUnsure(ch, width)
{
    if (width !== 320)
        return false;

    const inside = c => Math.abs(ch - c) < 32;

    return [31, 95, 159].some(inside) && [63, 127, 191].some(inside);
}

// Where the 6 GHz view draws a BSS without a description, and why
function sixSpanText(e)
{
    const s = sixGraphSpan(e);
    const lo = Math.round(s.centre - s.width / 2);
    const hi = Math.round(s.centre + s.width / 2);

    if (s.sib)
        return "Drawn on " + lo + "\u2013" + hi + " MHz like " +
               s.sib.bssid + ", described on the same channel by an " +
               "AP that announces both";

    if (s.unsure)
        return "320-1 or 320-2: the operating class does not say " +
               "which, drawn dashed on " + lo + "\u2013" + hi + " MHz";

    return "";
}

/*
 * A description from before a channel change: the sensor saw the
 * RNR channel move since (prof.stale), and its primary channel is no
 * longer the one the RNR gives. Dropped, the entry is announced only
 * again and may be asked anew; what it said stays as e.moved. Without
 * the move a mismatch stays a note (sixRnrMismatches).
 */
function sixDropMoved(e)
{
    if (!e.prof || !e.prof.stale || !e.prof.primary ||
        e.prof.primary === e.ch)
        return;

    e.moved = { ch: e.prof.primary, width: e.prof.width, age: e.prof.age };
    delete e.prof;
    delete e.net;
}

function drawSixGraph(ctx, left, right, top, bottom)
{
    const spans = sixShown().filter(matchesSixFilter)
        .map(e => ({ e: e, s: sixGraphSpan(e) }));
    const fMin = 5925;
    // Beyond Europe's range only for a place known, not guessed
    const fMax = spans.some(x => !x.s.unsure &&
                                 x.s.centre + x.s.width / 2 > 6425)
        ? 7125 : 6425;

    const xOf = f => left + (f - fMin) / (fMax - fMin) * (right - left);

    // Heading, and the 6 GHz button to go back
    graphBandButtons = [];
    ctx.font = "13px Arial";
    ctx.fillStyle = "#aaa";
    ctx.textAlign = "left";
    ctx.textBaseline = "alphabetic";
    ctx.fillText("6 GHz, as announced", left, 16);
    drawSixButton(ctx, right);

    // 80 MHz blocks faint, 160 MHz a little stronger
    for (let f = 5945; f <= fMax; f += 80)
    {
        ctx.strokeStyle = (f - 5945) % 160 === 0 ? "#333" : "#262626";
        ctx.lineWidth = 1;
        ctx.beginPath();
        ctx.moveTo(Math.round(xOf(f)) + 0.5, top);
        ctx.lineTo(Math.round(xOf(f)) + 0.5, bottom);
        ctx.stroke();
    }

    // Axis: the 20 MHz channels, labelled as far as there is room
    ctx.strokeStyle = "#444";
    ctx.beginPath();
    ctx.moveTo(left, bottom);
    ctx.lineTo(right, bottom);
    ctx.stroke();

    const px20 = xOf(5970) - xOf(5950);
    const step = px20 >= 22 ? 1 : px20 >= 11 ? 2 : px20 >= 6 ? 4 : 8;

    ctx.font = "11px Arial";
    ctx.textAlign = "center";

    for (let ch = 1, i = 0; 5950 + 5 * ch + 10 <= fMax; ch += 4, i++)
    {
        const x = xOf(5950 + 5 * ch);

        ctx.strokeStyle = "#444";
        ctx.beginPath();
        ctx.moveTo(x, bottom);
        ctx.lineTo(x, bottom + (i % step ? 2 : 4));
        ctx.stroke();

        if (i % step === 0)
        {
            ctx.fillStyle = "#999";
            ctx.fillText(String(ch), x, bottom + 15);
        }
    }

    ctx.fillStyle = "#666";
    ctx.fillText(fMin + " MHz", xOf(fMin) + 24, bottom + 32);
    ctx.fillText(fMax + " MHz", xOf(fMax) - 24, bottom + 32);

    ctx.textAlign = "left";
    ctx.fillText("no RSSI: the sensor does not hear 6 GHz", left + 4,
                 top + 12);

    // One height for all, widest first so the narrow ones stay on top
    const y = top + (bottom - top) * 0.35;

    // A guess beyond the range shown is cut at its edge
    ctx.save();
    ctx.beginPath();
    ctx.rect(left, top, right - left, bottom - top + 2);
    ctx.clip();

    spans.sort((a, b) => b.s.width - a.s.width).forEach(({ e, s }) =>
    {
        const xl = xOf(s.centre - s.width / 2);
        const xr = xOf(s.centre + s.width / 2);
        const shoulder = Math.min(12, (xr - xl) * 0.15);
        const lit = sixHover === e.bssid;

        ctx.beginPath();
        ctx.moveTo(xl, bottom);
        ctx.lineTo(xl + shoulder, y);
        ctx.lineTo(xr - shoulder, y);
        ctx.lineTo(xr, bottom);
        ctx.closePath();

        ctx.fillStyle = colorForKey(e.bssid, lit ? 0.45 : 0.2);

        // Punctured, as its description says: those hatched
        const out = sixPunctured(e, s);
        let punct = [];

        if (out.length)
        {
            const lowest = s.centre - s.width / 2 + 10;

            ctx.save();
            ctx.clip();
            punct = fillPunctured(ctx, xl, xr, y, bottom, s.width / 20,
                                  i => out.includes(lowest + i * 20),
                                  colorForKey(e.bssid, 0.6),
                                  colorForKey(e.bssid, 0.95));
            ctx.restore();

            ctx.beginPath();
            ctx.moveTo(xl, bottom);
            ctx.lineTo(xl + shoulder, y);
            ctx.lineTo(xr - shoulder, y);
            ctx.lineTo(xr, bottom);
            ctx.closePath();
        }
        else
            ctx.fill();

        ctx.strokeStyle = colorForKey(e.bssid, 0.95);
        ctx.lineWidth = lit ? 2.5 : 1.5;
        ctx.setLineDash(s.unsure ? [6, 4] : []);
        ctx.stroke();
        ctx.setLineDash([]);

        sixHits.push({ e: e, width: s.width, xl: xl, xr: xr, y: y,
                       bottom: bottom, punct: punct,
                       x0: 0, x1: 0, y0: 0, y1: 0 });
    });

    ctx.restore();

    // Labels above, stacked upwards where they would overlap
    const placed = [];

    ctx.font = "11px Arial";
    ctx.textAlign = "center";

    sixHits.slice().sort((a, b) => a.xl - b.xl).forEach(h =>
    {
        const e = h.e;
        let name = e.ssid || "unknown SSID";

        if (name.length > 18)
            name = name.substring(0, 18) + "…";

        const text = name + "  " + e.ch + "/" + h.width + " MHz";
        const w = ctx.measureText(text).width + 6;
        const xc = (h.xl + h.xr) / 2;

        let yl = y - 6;

        while (yl - 9 > top + 16 && placed.some(r =>
                   !(xc + w / 2 < r.x0 || xc - w / 2 > r.x1 ||
                     yl + 2 < r.y0 || yl - 9 > r.y1)))
            yl -= 12;

        const rect = { x0: xc - w / 2, x1: xc + w / 2,
                       y0: yl - 9, y1: yl + 2 };

        placed.push(rect);
        Object.assign(h, rect);

        ctx.fillStyle = sixHover === e.bssid ? "#fff" : "#e0e0e0";
        ctx.fillText(text, xc, yl);
    });
}

// The 6 GHz BSS under the pointer in the 6 GHz view: its label, else
// the narrowest trapeze there
function sixAt(x, y)
{
    const label = sixHits.find(h => x >= h.x0 && x <= h.x1 &&
                                    y >= h.y0 - 3 && y <= h.y1 + 3);

    if (label)
        return label.e;

    const hits = sixHits.filter(h => x >= h.xl && x <= h.xr &&
                                     y >= h.y - 6 && y <= h.bottom)
        .sort((a, b) => (a.xr - a.xl) - (b.xr - b.xl));

    return hits.length ? hits[0].e : null;
}


// ==========================================================
// Tooltip content
// ==========================================================

function cipherText(n)
{
    if (!n.pair && !n.group)
        return "none";

    let s = n.pair || "?";

    if (n.group)
        s += " / group " + n.group;

    if (n.mgmt)
        s += " / Mgmt " + n.mgmt;

    return s;
}


function pmfText(n)
{
    if (n.mfpr) return "required";
    if (n.mfpc) return "capable";

    return "off";
}


/*
 * Element names for the "unknown element" notes, generated from
 * Wireshark's ie_tag_num_vals and tag_num_vals_eid_ext
 * (epan/dissectors/packet-ieee80211.c, GPL-2.0-or-later). Only
 * used to name what the sensor itself does not decode.
 */
const IE_NAMES = {
    0:"SSID parameter set", 1:"Supported Rates", 2:"FH Parameter set",
    3:"DS Parameter set", 4:"CF Parameter set",
    5:"Traffic Indication Map (TIM)", 6:"IBSS Parameter set",
    7:"Country Information", 8:"Hopping Pattern Parameters",
    9:"Hopping Pattern Table", 10:"Request", 11:"QBSS Load Element",
    12:"EDCA Parameter Set", 13:"Traffic Specification",
    14:"Traffic Classification", 15:"Schedule", 16:"Challenge text",
    32:"Power Constraint", 33:"Power Capability", 34:"TPC Request",
    35:"TPC Report", 36:"Supported Channels",
    37:"Channel Switch Announcement", 38:"Measurement Request",
    39:"Measurement Report", 40:"Quiet", 41:"IBSS DFS",
    42:"ERP Information", 43:"TS Delay", 44:"TCLAS Processing",
    45:"HT Capabilities", 46:"QoS Capability", 47:"ERP Information",
    48:"RSN Information", 50:"Extended Supported Rates",
    51:"AP Channel Report", 52:"Neighbor Report", 53:"RCPI",
    54:"Mobility Domain", 55:"Fast BSS Transition", 56:"Timeout Interval",
    57:"RIC Data", 58:"DSE Registered Location",
    59:"Supported Operating Classes",
    60:"Extended Channel Switch Announcement", 61:"HT Operation",
    62:"Secondary Channel Offset (802.11n D1.10)",
    63:"BSS Average Access Delay", 64:"Antenna", 65:"RSNI",
    66:"Measurement Pilot Transmission",
    67:"BSS Available Admission Capacity",
    68:"BSS AC Access Delay/WAPI Parameter Set", 69:"Time Advertisement",
    70:"RM Enabled Capabilities", 71:"Multiple BSSID",
    72:"20/40 BSS Coexistence", 73:"20/40 BSS Intolerant Channel Report",
    74:"Overlapping BSS Scan Parameters", 75:"RIC Descriptor",
    76:"Management MIC", 78:"Event Request", 79:"Event Report",
    80:"Diagnostic Request", 81:"Diagnostic Report",
    82:"Location Parameters", 83:"Non Transmitted BSSID Capability",
    84:"SSID List", 85:"Multiple BSSID Index", 86:"FMS Descriptor",
    87:"FMS Request", 88:"FMS Response", 89:"QoS Traffic Capability",
    90:"BSS Max Idle Period", 91:"TFS Request", 92:"TFS Response",
    93:"WNM-Sleep Mode", 94:"TIM Broadcast Request",
    95:"TIM Broadcast Response", 96:"Collocated Interference Report",
    97:"Channel Usage", 98:"Time Zone", 99:"DMS Request",
    100:"DMS Response", 101:"Link Identifier", 102:"Wakeup Schedule",
    104:"Channel Switch Timing", 105:"PTI Control", 106:"PU Buffer Status",
    107:"Interworking", 108:"Advertisement Protocol",
    109:"Expedited Bandwidth Request", 110:"QoS Map Set",
    111:"Roaming Consortium", 112:"Emergency Alert Identifier",
    113:"Mesh Configuration", 114:"Mesh ID", 115:"Mesh Link Metric Report",
    116:"Congestion Notification", 117:"Mesh Peering Management",
    118:"Mesh Channel Switch Parameters", 119:"Mesh Awake Window",
    120:"Beacon Timing", 121:"MCCAOP Setup Request",
    122:"MCCAOP SETUP Reply", 123:"MCCAOP Advertisement",
    124:"MCCAOP Teardown", 125:"Gate Announcement", 126:"Root Announcement",
    127:"Extended Capabilities", 128:"Lucent/Agere Proprietary",
    130:"Path Request", 131:"Path Reply", 132:"Path Error",
    133:"Cisco CCX1 CKIP + Device Name", 136:"Cisco CCX2",
    137:"Proxy Update", 138:"Proxy Update Confirmation",
    139:"Authenticated Mesh Peering Exchange",
    140:"MIC (Message Integrity Code)", 141:"Destination URI",
    142:"U-APSD Coexistence", 143:"Wakeup Schedule 802.11ad",
    144:"Extended Schedule", 145:"STA Availability", 146:"DMG TSPEC",
    147:"Next DMG ATI", 148:"DMG Capabilities", 149:"Cisco Unknown 95",
    150:"Vendor Specific", 151:"DMG Operating",
    152:"DMG BSS Parameter Change", 153:"DMG Beam Refinement",
    154:"Channel Measurement Feedback", 157:"Awake Window",
    158:"Multi Band", 159:"ADDBA Extension", 160:"NEXTPCP List",
    161:"PCP Handover", 162:"DMG Link Margin", 163:"Switching Stream",
    164:"Session Transmission", 165:"Dynamic Tone Pairing Report",
    166:"Cluster Report", 167:"Relay Capabilities",
    168:"Relay Transfer Parameter", 169:"Beamlink Maintenance",
    170:"Multiple MAC Sublayers", 171:"U-PID",
    172:"DMG Link Adaption Acknowledgment", 173:"Symbol Proprietary",
    174:"MCCAOP Advertisement Overview", 175:"Quiet Period Request",
    177:"Quiet Period Response", 182:"ECAPC Policy",
    183:"Cluster Time Offset", 184:"Intra-Access Category Priority",
    185:"SCS Descriptor", 190:"Antenna Sector ID", 191:"VHT Capabilities",
    192:"VHT Operation", 193:"Extended BSS Load",
    194:"Wide Bandwidth Channel Switch", 195:"Tx Power Envelope",
    196:"Channel Switch Wrapper", 199:"Operating Mode Notification",
    201:"Reduced Neighbor Report", 206:"Fine Time Measurement Params",
    207:"S1G Open-Loop Link Margin Index", 208:"RPS", 209:"Page Slice",
    210:"AID Request", 211:"AID Response", 212:"Sector Operation",
    213:"S1G Beacon Compatibility", 214:"Short Beacon Interval",
    215:"Change Sequence", 216:"Target Wake Time", 217:"S1G Capabilities",
    220:"Subchannel Selective Transmission", 221:"Vendor Specific",
    222:"Authentication Control", 223:"TSF Timer Accuracy", 224:"S1G Relay",
    225:"Reachable Address", 226:"S1G Relay Discovery",
    228:"AID Announcement", 229:"PV1 Probe Response Option",
    230:"EL Operation", 231:"Sectorized Group ID List", 232:"S1G Operation",
    233:"Header Compression", 234:"SST Operation", 235:"MAD",
    236:"S1G Relay Activation", 237:"CAG Number", 239:"AP-CSN",
    240:"FILS Indication", 241:"Differential Initial Link Setup",
    242:"Fragment", 244:"RSN eXtension", 255:"Element ID Extension"
};

const IE_EXT_NAMES = {
    1:"Association Delay Info", 2:"FILS Request Parameters",
    3:"FILS Key Confirmation", 4:"FILS Session", 5:"FILS HLP Container",
    6:"FILS IP Address Assignment", 7:"Key Delivery", 8:"Wrapped Data",
    9:"FTM Synchronization Information", 10:"Extended Request",
    11:"Estimated Service Parameters", 12:"FILS Public Key",
    13:"FILS Nonce", 14:"Future Channel Guidance",
    32:"OWE Diffie-Hellman Parameter", 33:"Password Identifier",
    35:"HE Capabilities", 36:"HE Operation", 37:"UORA Parameter Set",
    38:"MU EDCA Parameter Set", 39:"Spatial Reuse Parameter Set",
    41:"NDP Feedback Report Parameter Set",
    42:"BSS Color Change Announcement", 43:"Quiet Time Period Setup",
    45:"ESS Report", 46:"Opportunistic Power Save", 47:"HE BSS Load",
    52:"Max Channel Switch Time", 54:"Operating Channel Information",
    55:"Multiple BSSID Configuration", 56:"Non-Inheritance",
    57:"Known BSSID", 58:"Short SSID", 59:"HE 6 GHz Band Capabilities",
    60:"UL MU Power Capabilities", 88:"MSCS Descriptor Element",
    89:"TCLAS Mask", 92:"Rejected Groups",
    93:"Anti-Clogging Token Container", 94:"Secure LTF Parameters",
    95:"ISTA Passive TB Ranging Measurement Report",
    96:"RSTA Passive TB Ranging Measurement Report",
    97:"Passive TB Ranging LCI Table element",
    98:"ISTA Availability Window", 99:"RSTA Availability Window",
    100:"PASN Parameters", 101:"Ranging Parameters",
    102:"Direction Measurement Results", 103:"Multiple AOD Feedback",
    104:"Multiple Best AWV ID", 105:"LOS Likelihood", 106:"EHT Operation",
    107:"Multi-Link", 108:"EHT Capabilities", 109:"TID-To-Link Mapping",
    110:"Multi-Link Traffic Indication", 113:"QoS Characteristics",
    114:"AKM Suite Selector", 133:"MLO Link Information", 134:"AID Bitmap",
    135:"Bandwidth Indication", 137:"Non-AP STA Regulatory Connectivity",
    161:"Supported Groups"
};

/*
 * Transmit Power Envelope (element 195), raw octets from the
 * firmware. First octet: bits 0-2 the count, bits 3-5 the
 * interpretation, bits 6-7 the category. Then signed values in
 * 0.5 dB steps: for EIRP one per width (20, 40, 80, 160 MHz, an
 * extra one for 320), for PSD one per 20 MHz subchannel.
 */
function tpeText(t)
{
    const count  = t[0] & 7;
    const interp = (t[0] >> 3) & 7;
    const cat    = (t[0] >> 6) & 3;

    const dbm = v => ((v > 127 ? v - 256 : v) / 2);

    const kind = ["local EIRP", "local PSD", "regulatory client EIRP",
                  "regulatory client PSD"][interp] ||
                 "interpretation " + interp;

    const values = t.slice(1);

    let text;

    if (interp === 0 || interp === 2)
    {
        const widths = [20, 40, 80, 160, 320];

        const list = values.slice(0, Math.min(values.length, 5))
            .map((v, i) => ({ w: widths[i], p: dbm(v) }));

        // One value for all widths reads easier than a list
        text = list.every(x => x.p === list[0].p)
            ? list[0].p + " dBm up to " + list[list.length - 1].w + " MHz"
            : list.map(x => x.w + " MHz " + x.p + " dBm").join(", ");
    }
    else
    {
        // -128 forbids the subchannel, 127 sets no limit
        const psd = v => v === 128 ? "off" : v === 127 ? "no limit"
                                           : dbm(v) + " dBm/MHz";

        const list = values.map(psd);

        text = list.every(x => x === list[0])
            ? list[0] + (count ? " on all " + list.length + " subchannels" : "")
            : list.join(", ");
    }

    return kind + " " + text + (cat === 1 ? " (subordinate devices)" : "");
}

// The single EIRP of an envelope that has the same one for every
// width, else null
function tpeFlatEirp(t)
{
    const interp = (t[0] >> 3) & 7;

    if (interp !== 0 && interp !== 2)
        return null;

    const values = t.slice(1).map(v => (v > 127 ? v - 256 : v) / 2);

    return values.length && values.every(v => v === values[0])
        ? values[0] : null;
}

// The frame types an unknown element came in, see SEEN_* in the sketch
function seenInText(bits)
{
    return [[1, "beacon"], [2, "probe response"],
            [4, "probe request"], [8, "assoc request"]]
        .filter(s => bits & s[0])
        .map(s => s[1])
        .join(", ");
}

// "Unknown element 98 Time Zone (probe response)"
function unknownElementText(x, i)
{
    const seen = seenInText((x.unkin || [])[i] || 0);

    return "Unknown element " + elementName(x.unk[i]) +
           (seen ? " (" + seen + ")" : "");
}

function elementName(code)
{
    if (code >= 256)
        return "ext " + (code - 256) + " " +
               (IE_EXT_NAMES[code - 256] || "unnamed");

    return code + " " + (IE_NAMES[code] || "unnamed");
}

/*
 * Things worth pointing out about a BSS.
 *
 * Deliberately kept out of the table: most of these apply to
 * a minority of networks, and a column that is empty nine
 * times out of ten wastes width while a coloured cell that
 * fires constantly stops being read. In the tooltip they cost
 * nothing until someone looks.
 *
 * Three groups, by what the reader is meant to do with them:
 * amber for odd but harmless, blue for the current state of
 * the air, red for something that should be fixed.
 */
/*
 * bgap: [gaps between back-to-back beacons, of them under half an
 * interval, the shortest in µs]. Delayed beacons make a few short
 * gaps; at least ten measured and more than a fifth short is a
 * second sender.
 */
function beaconsTooFast(n)
{
    return !!n.bgap && n.bgap[0] >= 10 && n.bgap[1] / n.bgap[0] > 0.2;
}

// ptsf: [probe responses with timestamp 0, with one]; three with 0,
// none with a time and a timer in the beacons is the AP's way
function probeTsfZero(n)
{
    return !!n.ptsf && n.ptsf[0] >= 3 && n.ptsf[1] === 0 &&
        n.tsfup != null;
}

// TIM: [DTIM period, group traffic buffered, stations waiting]
function dtimText(n)
{
    if (!n.dtim)
        return "";

    const [period, mcast, waiting] = n.dtim;

    return period + " (" + Math.round(period * (n.bi || 100) * 1.024) +
           " ms)" + (mcast ? " \u00b7 mcast buffered" : "") +
           (waiting ? " \u00b7 " + waiting + " STA waiting" : "");
}

function beaconGapText(n)
{
    // Only where it says something: for a normal AP it is all long gaps
    if (!beaconsTooFast(n))
        return "";

    return n.bgap[1] + " of " + n.bgap[0] + " gaps under half the " +
           "interval, shortest " + (n.bgap[2] / 1000).toFixed(1) + " ms";
}

// clocks: [frames of one timer, of another, switches, µs apart]
function clockTwin(n)
{
    return !!n.clocks && n.clocks[2] >= 4 &&
           n.clocks[0] >= 3 && n.clocks[1] >= 3;
}

// How much a security label protects, for comparing BSSs of one SSID
function secRank(sec)
{
    const ranks = { "Open": 0, "WEP": 1, "OWE": 2, "WPA": 2, "WPA-EAP": 3,
                    "WPA/WPA2": 3, "WPA2": 4, "WPA/WPA3": 4,
                    "WPA/WPA2/WPA3": 4, "WPA2/WPA3": 5, "WPA3": 6,
                    "WPA2-EAP": 7 };

    return ranks[sec] !== undefined ? ranks[sec] : -1;
}

/*
 * A BSS that is not like the others of its SSID: weaker security, no
 * PMF where they require it, another or no Country element. Only
 * against BSSs of other devices (one device with WPA2 in 2.4 GHz
 * and WPA2/WPA3 in 5 GHz has a note of its own), and only where at
 * least two of them agree, two thirds of them. Weaker security is
 * what an evil twin with its own BSSID looks like.
 */
/*
 * Fine Timing Measurement. ftmpar: the FTM Parameters element's nine
 * octets in hex (802.11-2020 9.4.2.166): status, number of bursts as
 * an exponent and their duration, FTMs per burst with ASAP, format
 * and bandwidth, burst period in 100 ms.
 */
const FTM_FORMATS = { 8: "non-HT 20 MHz", 9: "HT 20 MHz", 10: "VHT 20 MHz",
    11: "HT 40 MHz", 12: "VHT 40 MHz", 13: "VHT 80 MHz", 14: "VHT 80+80 MHz",
    15: "VHT 160 MHz", 16: "VHT 160 MHz" };

function hexBytes(hex)
{
    const out = [];

    for (let i = 0; i + 1 < (hex || "").length; i += 2)
        out.push(parseInt(hex.substr(i, 2), 16));

    return out;
}

function ftmParamText(hex)
{
    const b = hexBytes(hex);

    if (b.length < 9)
        return "";

    const exp     = b[1] & 0x0F;
    const perBurst = b[5] >> 3;
    const format  = b[6] >> 2;
    const period  = b[7] | (b[8] << 8);

    return [
        perBurst ? perBurst + " FTM frames per burst" : "",
        exp === 15 ? "" : (1 << exp) + (exp ? " bursts" : " burst"),
        period && exp ? "every " + (period / 10) + " s" : "",
        b[5] & 0x04 ? "ASAP" : "",
        format ? FTM_FORMATS[format] || "format " + format : ""
    ].filter(x => x).join(", ");
}

// External link: a box with an arrow leaving it, in the link's colour
const EXT_ICON = "<svg viewBox='0 0 24 24' aria-hidden='true'>" +
    "<path d='M14 4h6v6 M20 4l-9 9 M18 14v5a1 1 0 0 1-1 1H5a1 1 0 0 1-1-1" +
    "V7a1 1 0 0 1 1-1h5' fill='none' stroke='currentColor' " +
    "stroke-width='2.5' stroke-linecap='round' stroke-linejoin='round'/>" +
    "</svg>";

// [<icon>map] to OpenStreetMap in a new tab; href without quotes
function mapLink(href, label)
{
    return "<a class='dl ext' target='_blank' rel='noopener' " +
        "title='Open in OpenStreetMap' href='" + href + "'>[" + EXT_ICON +
        (label || "map") + "]</a>";
}

/*
 * ftmlci: the LCI field of a Measurement Report, 16 octets, bits
 * from the least significant of the first octet (802.11-2020
 * 9.4.2.21.10): latitude and longitude of 34 bits with 25 fractional,
 * altitude of 30 bits with 8, its type 1 metres, 2 floors.
 */
function lciText(hex)
{
    const b = hexBytes(hex);

    if (b.length < 16)
        return "";

    let v = 0n;

    b.forEach((x, i) => v |= BigInt(x) << BigInt(8 * i));

    const bits = (off, len) =>
        Number((v >> BigInt(off)) & ((1n << BigInt(len)) - 1n));
    const signed = (x, len) => x >= 2 ** (len - 1) ? x - 2 ** len : x;

    const lat = signed(bits(6, 34), 34) / 2 ** 25;
    const lon = signed(bits(46, 34), 34) / 2 ** 25;
    const altType = bits(80, 4);
    const alt = signed(bits(90, 30), 30) / 2 ** 8;

    const deg = (x, pos, neg) => Math.abs(x).toFixed(5) + "\u00b0 " +
                                 (x < 0 ? neg : pos);

    // On OpenStreetMap, as the drone's position
    const y = lat.toFixed(6), x = lon.toFixed(6);

    return mapLink("https://www.openstreetmap.org/?mlat=" + y + "&mlon=" +
                   x + "#map=18/" + y + "/" + x) + " " +
        deg(lat, "N", "S") + ", " + deg(lon, "E", "W") +
        (altType === 1 ? ", " + Math.round(alt) + " m"
         : altType === 2 ? ", floor " + Math.round(alt) : "");
}

/*
 * ftmciv: a Location Civic field in the format of RFC 4776 from the
 * country code on: two letters, then CAtype, length, value.
 */
const CIVIC_TYPES = { 1: "state", 2: "county", 3: "city", 4: "district",
    5: "neighbourhood", 6: "street", 19: "number", 23: "name", 24: "postcode",
    25: "building", 26: "unit", 27: "floor", 28: "room", 34: "road" };

function civicText(hex)
{
    const b = hexBytes(hex);

    if (b.length < 2)
        return "";

    const text = bytes => bytes.map(x => String.fromCharCode(x)).join("");
    const parts = {};

    for (let i = 2; i + 2 <= b.length; )
    {
        const type = b[i];
        const len  = b[i + 1];

        if (i + 2 + len > b.length)
            break;

        if (CIVIC_TYPES[type])
            parts[CIVIC_TYPES[type]] = text(b.slice(i + 2, i + 2 + len));

        i += 2 + len;
    }

    const street = parts.road || parts.street;
    const place = [
        [street, parts.number].filter(x => x).join(" "),
        [parts.postcode, parts.city].filter(x => x).join(" "),
        text(b.slice(0, 2))
    ].filter(x => x);
    const all = place.concat([
        parts.building ? "building " + parts.building : "",
        parts.floor ? "floor " + parts.floor : "",
        parts.room ? "room " + parts.room : ""
    ].filter(x => x)).map(escapeHTML).join(", ");

    // OpenStreetMap searches the street, the city and the country;
    // building, floor and room it would not find
    if (!street && !parts.city && !parts.postcode)
        return all;

    return mapLink("https://www.openstreetmap.org/search?query=" +
                   encodeURIComponent(place.join(", "))
                       .replace(/'/g, "%27")) + " " + all;
}

// ftm of a BSS: [requests to it, FTM frames from it, [stations]]
function ftmRangingText(n)
{
    if (!n.ftm)
        return "";

    const st = n.ftm[2].length;

    return n.ftm[0] + (n.ftm[0] === 1 ? " request" : " requests") +
        (st ? " from " + st + (st === 1 ? " station" : " stations") +
              (st >= 4 ? " or more" : "") : "") +
        ", " + n.ftm[1] + " FTM frames sent";
}

// ftm of a station: [requests, FTM frames to it, [responders]], ftmask
function stationFtmText(c)
{
    if (!c.ftm)
        return "";

    const named = c.ftm[2].map(b =>
    {
        const n = networks.find(x => x.bssid === b);

        return n && n.ssid ? escapeHTML(n.ssid) + " " + b : b;
    });

    const ask = [c.ftmask & 1 ? "position" : "", c.ftmask & 2 ? "address" : ""]
        .filter(x => x).join(" and ");

    return "ranging with " + named.join(", ") +
        (c.ftm[2].length >= 3 ? " and more" : "") + ": " +
        c.ftm[0] + (c.ftm[0] === 1 ? " request, " : " requests, ") +
        c.ftm[1] + " FTM frames back" +
        (ask ? ", asks for the " + ask : "") +
        (c.ftmpar ? " \u00b7 " + ftmParamText(c.ftmpar) : "");
}

/*
 * camkit: the text of a wireless camera kit's element. A camera's
 * bridge gives its link to the recorder, "Signal:063"; the recorder
 * its model and whether it takes new cameras.
 */
function camKitText(text)
{
    const signal = /^Signal:0*(\d+)$/.exec(text);

    if (signal)
        return "camera, link to its recorder: signal " + signal[1];

    const pairing = /^(\S+) pairing (enable|disable)d?$/i.exec(text);

    if (pairing)
        return "recorder " + pairing[1] + ", pairing of new cameras " +
               (/^enable/i.test(pairing[2]) ? "on" : "off");

    return text;
}

// A Mobility Domain ID as Wireshark shows it, 0x4A2B
function mdidText(v)
{
    return "0x" + v.toString(16).toUpperCase().padStart(4, "0");
}

/*
 * The same as hostapd's mobility_domain takes it: the two octets in
 * the order they are sent, 0x4A2B is 2b4a there
 */
function mdidHostapd(v)
{
    return [v & 0xFF, v >> 8].map(b => b.toString(16).padStart(2, "0")).join("");
}

function mdidFullText(v)
{
    return mdidText(v) + " (" + mdidHostapd(v) + " in hostapd)";
}

// mdid: [Mobility Domain ID, FT Capability and Policy]
function ftText(n)
{
    if (!n.r)
        return "";

    if (!n.mdid)
        return "fast transition (mobility domain)";

    return "fast transition, mobility domain " + mdidFullText(n.mdid[0]) +
           (n.mdid[1] & 1 ? ", over the air and the DS" : ", over the air");
}

/*
 * A channel switch announced (CSA, Extended CSA): the channel, the
 * width after it from the Wide Bandwidth Channel Switch (csaw: [width,
 * centre, second centre]) with a new country (csacc) if any, the
 * beacons left, and the likely reason: mode 1 has the stations stop
 * sending until the switch, as after radar; the same width and centre
 * as now only move the primary channel, the AP's own choice.
 */
function csaText(n)
{
    const w = n.csaw;

    const width = !w ? ""
        : w[0] === 8080 ? ", 80+80 MHz (centres " + w[1] + " and " + w[2] + ")"
        : ", " + w[0] + " MHz (centre " + w[1] + ")";

    const sameBlock = w && w[0] === n.bandwidth && w[1] === n.center &&
                      (w[0] !== 8080 || w[2] === n.center2);

    const reason =
        n.csamode === 1
            ? "Its stations stop sending until then, as after a radar " +
              "detection on a DFS channel"
        : sameBlock
            ? "The same " + (w[0] === 8080 ? "80+80" : w[0] + " MHz") +
              " as now, only the primary channel moves: the AP's own " +
              "channel selection, no radar"
            : "Usually a radar detection on a DFS channel, or an automatic " +
              "channel selection run";

    // Max Channel Switch Time: off the air at most that long
    const gap = n.csatime
        ? ", off the air for at most " + n.csatime + " TU (" +
          Math.round(n.csatime * 1.024) + " ms)"
        : "";

    return "Channel switch announced: moving to channel " + n.csach + width +
           (n.csacc ? ", country " + escapeHTML(n.csacc) : "") +
           " in " + n.csacnt + " beacon" + (n.csacnt === 1 ? "" : "s") +
           gap + ". " + reason;
}

function ssidOutlierNotes(n)
{
    const amber = "#c8a050";
    const red   = "#d08080";

    if (!n.ssid || n.ssid === "<hidden>" || n.mesh)
        return [];

    const peers = networks.filter(o => o !== n && o.ssid === n.ssid &&
        !o.mesh && !nearAddress(o.bssid, n.bssid));

    if (peers.length < 2)
        return [];

    // The value most of them share, if two thirds do
    const usual = values =>
    {
        const count = {};

        values.forEach(v => count[v] = (count[v] || 0) + 1);

        const best = Object.keys(count).sort((a, b) => count[b] - count[a])[0];

        return count[best] >= 2 && count[best] * 3 >= values.length * 2
            ? best : null;
    };

    const notes = [];
    const name  = "\u201c" + escapeHTML(n.ssid) + "\u201d";
    const of    = " than the other " + peers.length + " BSSs of " + name +
                  " on other devices";

    const sec = usual(peers.map(o => o.sec || "Open"));

    if (sec !== null && secRank(n.sec || "Open") >= 0 && secRank(sec) >= 0 &&
        secRank(n.sec || "Open") < secRank(sec))
        notes.push([red,
            "Weaker security" + of + ": " + escapeHTML(n.sec || "Open") +
            " here, " + escapeHTML(sec) + " there" +
            pcapLinkLive(peers.find(o => (o.sec || "Open") === sec).bssid,
                         8) +
            ". A client looking for " +
            name + " may log in here: an evil twin, or an AP left behind " +
            "with an old setting"]);
    else if (usual(peers.map(o => o.mfpr ? "1" : "0")) === "1" && !n.mfpr)
        notes.push([amber,
            "PMF not required here, unlike the other " + peers.length +
            " BSSs of " + name + " on other devices"]);

    // 802.11r only works within one mobility domain
    const ftPeers = peers.filter(o => o.mdid);
    const md = n.mdid && usual(ftPeers.map(o => String(o.mdid[0])));

    if (md && ftPeers.length >= 2 && Number(md) !== n.mdid[0])
        notes.push([amber,
            "Mobility domain " + mdidFullText(n.mdid[0]) + " here, " +
            mdidFullText(Number(md)) + " on the other " + ftPeers.length +
            " BSSs with 802.11r of " + name + " on other devices: no " +
            "fast transition between them, a station roaming over logs " +
            "in anew"]);

    const cc = usual(peers.map(o => o.cc || "-"));

    if (cc !== null && cc !== "-" && (n.cc || "-") !== cc)
        notes.push([amber,
            "Country element " + (n.cc ? escapeHTML(n.cc) : "missing") +
            " here, " + cc + " on the other " + peers.length + " BSSs of " +
            name + " on other devices"]);

    return notes;
}

// Recognised as beaconing without being an AP, or ""
function notApText(n)
{
    if (n.xbox)
        return "an Xbox's link to its controllers";

    if (n.sec === "Wi-Fi Direct")
        return "a Wi-Fi Direct device waiting to be found, no group yet";

    return "";
}


function networkNotes(n)
{
    const notes = [];

    const amber = "#c8a050";
    const blue  = "#7aaed0";
    const red   = "#d08080";
    const pink  = "#e070c0";

    // ---- not understood by this sensor ------------------

    (n.unk || []).forEach((code, i) =>
        notes.push([pink, unknownElementText(n, i)]));

    // A device that beacons but is no AP: what is said of an AP's
    // SSID, rates, country and age does not apply to it
    const notAp = notApText(n);

    if (notAp)
        notes.push([blue, "Not an access point: " + notAp]);

    // The AP names it otherwise than its Multiple BSSID index does
    if (n.ntx && n.ntxrnr)
        // The beacons of both: the RNR in one, the index in the other
        notes.push([amber, escapeHTML(ntxRnrText(n)) +
                           (snapshotView ? ""
                            : " (RNR " + tipPcapLink(n.ntxrnr[1], 8) +
                              ", Multiple BSSID " +
                              tipPcapLink(n.ntx[0], 8) + ")")]);

    // ---- state of the air -------------------------------

    if (colourTwins(n).length)
    {
        const o = colourTwins(n);

        notes.push([amber,
            "BSS colour " + n.color[0] + " also on " +
            escapeHTML(o[0].ssid || "<hidden>") + " " + o[0].bssid +
            (o.length > 1 ? " and " + (o.length - 1) + " more" : "") +
            " on this channel, another device: a colour collision. " +
            "Stations cannot tell the two BSSs' frames apart by colour, " +
            "spatial reuse suffers; the APs should pick another colour" +
            // The other one's beacon
            pcapLinkLive(o[0].bssid, 8)]);
    }

    if (n.color && !n.color[1] && n.color[0] === 0)
        notes.push([blue,
            "BSS colour 0: the AP uses no colour, so stations cannot " +
            "tell its frames from others' by colour and spatial reuse " +
            "stays off"]);

    if (wifi7SecurityGaps(n).length)
    {
        const gaps = wifi7SecurityGaps(n);
        const have = ["SAE-EXT-KEY", "GCMP-256", "beacon protection"]
                     .filter(t => !gaps.includes(t));

        notes.push([amber,
            "Wi-Fi 7 without " + listText(gaps) +
            (have.length ? " (" + listText(have) + " " +
                           (have.length > 1 ? "are" : "is") +
                           " there)" : "") +
            ": Wi-Fi 7 asks for all three, and many Wi-Fi 7 clients " +
            "connect as Wi-Fi 6 on one link without them, no multi-link"]);
    }

    // The beacon with the RNR, and the responses that describe it
    sixRnrMismatches(n).forEach(t =>
        notes.push([amber, "Not as announced: " + t +
                           (snapshotView ? ""
                            : " (RNR " + tipPcapLink(n.six.entry.reporter, 8) +
                              ", description " +
                              tipPcapLink(n.six.via, n.six.from) + ")")]));

    if (sixRnrClass137Text(n))
        notes.push([blue, sixRnrClass137Text(n)]);

    // Off at the same time of day, more than once
    const sched = absenceSchedule(n);

    if (sched)
    {
        const hm = m => String(Math.floor(m / 60)).padStart(2, "0") + ":" +
                        String(m % 60).padStart(2, "0");

        notes.push([blue,
            "Switched off on a schedule, it seems: not heard from about " +
            hm(sched.off) + " to " + hm(sched.on) + ", " + sched.times +
            " times on different days. A time plan on the AP, or the " +
            "power to it switched"]);
    }

    if (n.mlrm)
    {
        const ids = [];

        for (let i = 0; i < 16; i++)
            if (n.mlrm[0] & (1 << i))
                ids.push(i);

        notes.push([blue,
            "Multi-link AP removing link " + ids.join(", ") + " in " +
            n.mlrm[1] + " beacons (\u2248 " +
            Math.round(n.mlrm[1] * (n.bi || 100) * 1.024 / 1000) +
            " s, Reconfiguration Multi-Link element): its stations move " +
            "to the other links"]);
    }

    if (puncturedChannels(n).length)
        notes.push([blue,
            "Part of the channel left out (preamble puncturing): " +
            puncturedChannels(n).join(", ") + ". Wi-Fi 7 keeps the rest " +
            "of the width instead of giving it up, usually after radar " +
            "on a DFS channel or interference there"]);

    if (n.camkit)
        notes.push([blue,
            "Wireless camera kit: " + escapeHTML(camKitText(n.camkit)) +
            ". The cameras' bridges and their recorder talk over Wi-Fi " +
            "of their own; video goes over it as well"]);

    if (n.ftmlci || n.ftmciv)
        notes.push([blue,
            "Gives its " + (n.ftmlci && n.ftmciv ? "position and address"
                            : n.ftmlci ? "position" : "address") +
            " in FTM frames to any station that asks, as configured " +
            "on the AP: see FTM above"]);

    if (n.csacnt > 0 || n.csach > 0)
        notes.push([blue, csaText(n)]);

    if (!n.six && n.channel >= 52 && n.channel <= 144)
    {
        notes.push([blue,
            "DFS channel under ETSI rules: the AP has to leave " +
            "it within 10 s of a radar detection and may not " +
            "come back for 30 minutes"]);
    }

    // ---- odd but harmless -------------------------------

    if (n.dtim && n.dtim[0] > 3)
        notes.push([amber,
            "DTIM every " + n.dtim[0] + " beacons: broadcast and " +
            "multicast wait up to " +
            Math.round(n.dtim[0] * (n.bi || 100) * 1.024) + " ms for " +
            "stations in power save, so ARP, mDNS and the like answer late"]);

    if (probeTsfZero(n))
        notes.push([red,
            "Timestamp 0 in every probe response (" + n.ptsf[0] +
            " seen), while the beacons carry the AP's timer: not as " +
            "802.11 has it, the field holds the TSF timer in probe " +
            "responses as well. Stations that sync on them get no time" +
            pcapLinkLive(n.bssid, 5)]);

    if (beaconsTooFast(n))
        notes.push([amber,
            "Beacons come faster than their interval allows: " +
            Math.round(100 * n.bgap[1] / n.bgap[0]) + " % of them less " +
            "than half an interval (" + Math.round(n.bi * 0.512) + " ms) " +
            "after the previous one. Two senders under one BSSID, or " +
            "software sending beacons of its own beside the AP"]);

    if (n.mbo && n.mbo.dis)
    {
        notes.push([red,
            "AP refuses new associations (MBO): " +
            (MBO_DISALLOWED[n.mbo.dis] || "reason " + n.mbo.dis)]);
    }

    if (n.p2p && (n.p2p[1] & 0x10))
    {
        notes.push([amber,
            "Wi-Fi Direct group bridged to the infrastructure " +
            "network (cross connection)"]);
    }

    // HT protection: a legacy client in the BSS, or legacy devices
    // around it; 20 MHz protection costs little, none nothing
    if (n.htprot !== undefined && (n.htprot & 3) === 3)
    {
        notes.push([blue,
            "HT protection on: a client without HT (11a/b/g) is " +
            "associated, frames go behind RTS/CTS or CTS-to-self, " +
            "which costs airtime"]);
    }
    else if (n.htprot !== undefined && (n.htprot & 3) === 1)
    {
        notes.push([blue,
            "HT protection on for non-HT devices on the channel " +
            "outside this BSS, which costs airtime"]);
    }

    // Links switched off by an advertised TID-to-link mapping, in
    // effect or to come
    (n.ttlm || []).forEach(t =>
    {
        const off = ttlmOffLinks(n, t).map(l => mldLinkName(n, l));

        if (!off.length)
            return;

        notes.push([blue,
            "Multi-link AP " + (t[3] >= 0
                ? "switches " + off.join(", ") + " off in " +
                  spanText(t[3]) + (t[4] >= 0 ? " for " + spanText(t[4]) : "")
                : "has " + off.join(", ") + " switched off" +
                  (t[4] >= 0 ? ", " + spanText(t[4]) + " left" : "")) +
            " (TID-to-link mapping): its clients get no traffic there"]);
    });

    if (wmmOddText(n))
    {
        notes.push([amber,
            "WMM parameters off the standard: " + wmmOddText(n) +
            ". They apply to the clients' uplink, and they take " +
            "airtime from the neighbours on the channel as well"]);
    }

    if (acmText(n))
    {
        notes.push([amber,
            "Admission control required for " + acmText(n) +
            ": clients without ADDTS fall back to a lower class"]);
    }

    if (n.vht24)
    {
        notes.push([amber,
            "VHT elements in a 2.4 GHz beacon: a vendor " +
            "extension to announce 256-QAM, not 802.11ac. The " +
            "standard defines VHT for 5 GHz only, which is why " +
            "this BSS is listed as Wi-Fi 4"]);
    }
    else if (n.channel <= 14 &&
             (n.voui || []).some(v => v[0] === "00904C" && v[1] === 4))
    {
        /*
         * The same, wrapped: Broadcom's vendor element type 4 carries
         * VHT capabilities so that Broadcom clients use 256-QAM in
         * 2.4 GHz ("TurboQAM"). In a Wi-Fi 6 BSS that is redundant,
         * HE brings 256-QAM in 2.4 GHz with the standard.
         */
        notes.push([amber,
            "Broadcom's element for 256-QAM in 2.4 GHz (00:90:4C " +
            "type 4, VHT capabilities wrapped as a vendor element): " +
            (n.std >= 6
                ? "for older Broadcom clients only, Wi-Fi 6 brings " +
                  "256-QAM in 2.4 GHz anyway"
                : "a vendor extension, 802.11n itself stops at " +
                  "64-QAM; only Broadcom clients use it")]);
    }

    /*
     * A hidden SSID: the name still goes out in clear in the probe
     * and association requests of every client that joins, so it
     * protects nothing. Not for a mesh (no SSID by design), a NAN
     * cluster, or the OWE half of a transition pair, which is hidden
     * by design.
     */
    if (!isNan(n) && !n.mesh && !n.owename && !notAp &&
        (n.ssid === "<hidden>" || n.resolved))
    {
        notes.push([amber,
            "Hidden SSID: no protection. Every client that joins " +
            "sends the name in clear in its probe and association " +
            "requests, and keeps asking for it wherever it goes, " +
            "telling everyone nearby" +
            (n.resolved ? "; that is how the name above was learned"
                        : "")]);
    }

    if (n.gf)
    {
        notes.push([amber,
            "HT Greenfield announced: no legacy preamble, so " +
            "802.11a and g stations cannot see these frames at " +
            "all and will not defer to them. Optional in " +
            "802.11n and removed from the standard in 802.11-2016"]);
    }

    if (n.wps)
    {
        /*
         * Config Methods bitmask. The PIN methods are the ones
         * an external registrar attack works against; push
         * button needs physical access and a short window.
         */
        const PIN = 0x0004 | 0x0008 | 0x0100 | 0x2000 | 0x4000;

        const m = n.wpsm || 0;

        const names = wpsMethodNames(m);

        const how =
            names.length ? names.join(", ") : "methods not announced";

        if ((m & PIN) && !n.wpslock)
        {
            notes.push([red,
                "WPS with a PIN method and AP Setup Locked not " +
                "set: " + how + ". That is the configuration the " +
                "external registrar attack works against"]);
        }
        else if (m & PIN)
        {
            notes.push([amber,
                "WPS with a PIN method, but AP Setup Locked is " +
                "set: " + how + ". The lock is what stops a PIN " +
                "brute force, and it can be lifted again"]);
        }
        else
        {
            notes.push([amber, names.length
                ? "WPS present: " + how + ". No PIN method among " +
                  "them, so the usual offline attack does not apply"
                : "WPS present, no configuration methods announced " +
                  "and so no PIN method: the usual offline attack " +
                  "does not apply"]);
        }

        if (n.wpsstate === 1)
        {
            notes.push([red,
                "WPS state \"not configured\": the AP will hand " +
                "its credentials to any enrollee that completes " +
                "the exchange"]);
        }
    }

    if (netIs24(n) && n.bandwidth >= 40)
    {
        notes.push([amber,
            "40 MHz in 2.4 GHz: the band holds three " +
            "non-overlapping 20 MHz channels, so a 40 MHz BSS " +
            "takes two of them and the gain rarely survives the " +
            "extra collisions. Not recommended"]);
    }

    if (n.intol && n.bandwidth >= 40 && netIs24(n))
    {
        notes.push([red,
            "40 MHz Intolerant, yet this BSS runs 40 MHz itself: it " +
            "makes every neighbouring AP in the band fall back to " +
            "20 MHz and keeps the width for itself. Either switch " +
            "it to 20 MHz or drop the intolerant bit"]);
    }
    else if (n.intol)
    {
        notes.push([amber,
            "40 MHz Intolerant: this BSS demands that every " +
            "neighbouring AP in the band falls back to 20 MHz"]);
    }

    if (n.basic && n.basic <= 4)
    {
        notes.push([amber,
            "Lowest basic rate " + (n.basic / 2) + " Mbit/s: " +
            "beacons and management frames are sent at that " +
            "rate and occupy the channel for everyone. 1 and " +
            "2 Mbit/s are 802.11b rates; unless 802.11b devices " +
            "still need this BSS, switch 802.11b off (lowest " +
            "basic rate 6 Mbit/s or more)"]);
    }

    /*
     * No rate marked basic: the BSS asks nothing of its clients.
     * Control frames then fall back to the mandatory rates of the
     * PHY (6, 12 and 24 Mbit/s in OFDM), and the AP picks the beacon
     * rate itself. It works, but it is not what the standard expects
     * of an AP, and nobody can tell from the beacon what it needs.
     */
    if (Array.isArray(n.basicrates) && !n.basicrates.length && !n.basic &&
        !notAp)
    {
        notes.push([amber,
            "No basic rate marked: the BSS requires no rate of its " +
            "clients, so control frames fall back to the mandatory " +
            "rates of the PHY (6, 12, 24 Mbit/s) and the AP picks " +
            "the beacon rate itself. Unusual; it works, but leaves " +
            "the clients guessing"]);
    }

    /*
     * Pre-authentication (RSN capabilities bit 0) runs 802.1X
     * towards the next AP ahead of a roam. With PSK or SAE alone
     * there is no 802.1X to run: the bit does nothing, and says the
     * configuration was copied from an enterprise one or set by
     * mistake.
     */
    if (n.preauth && !/802\.1X/.test(n.akm || ""))
    {
        notes.push([amber,
            "Pre-authentication announced without 802.1X: it " +
            "authenticates ahead of a roam over 802.1X, which " +
            escapeHTML(n.akm || "this AKM") + " does not use, so it " +
            "does nothing here; likely a misconfiguration"]);
    }

    if (n.suitebad)
    {
        notes.push([amber,
            (n.suitebad[0] === 2 ? "WPA" : "RSN") + " element lists " +
            "suite " + suiteBadText(n) + " under an OUI that does not " +
            "belong there: a firmware fault of the AP; stations may " +
            "skip the suite or fail to connect"]);
    }

    if (n.wpanoakm)
    {
        notes.push([blue,
            "WPA element without an AKM: it offers neither PSK nor " +
            "802.1X, so no station logs in over WPA" +
            (n.sec && n.sec !== "WPA"
                ? "; " + escapeHTML(n.sec) + " comes from the RSN element"
                : "")]);
    }

    if (n.rid && n.rid.st === 3)
    {
        notes.push([red,
            "The drone reports an emergency in its Remote ID"]);
    }

    if (n.bcc && n.bcc[2] > 1)
    {
        notes.push([blue,
            "BSS colour switched " + n.bcc[2] + " times: another BSS " +
            "on the channel keeps picking the same colour"]);
    }

    if (n.tsfreset && n.tsfreset[1] < 3600)
    {
        notes.push([blue,
            "Beacon timestamp went back " + uptimeText(n.tsfreset[1]) +
            " ago: the AP restarted, or at least its radio"]);
    }


    // A 6 GHz link's change count rising again and again
    sixLinkRises(n).forEach(r =>
        notes.push([amber,
            "6 GHz link " + r.link + ": change count rose " + r.rises +
            " times in " + Math.max(1, Math.round(r.span / 60)) + " min. " +
            "Each rise is a critical update of that link's beacon " +
            "(EDCA, MU EDCA, HE or EHT operation, channel switch, " +
            "quiet …), and multi-link clients read its parameters " +
            "again. Which element changed shows only in the 6 GHz " +
            "beacon: two Discovery answers after a rise tell"]));

    if (n.annch)
    {
        notes.push([amber,
            "Beacons announce channel " + n.annch + " (" +
            (5000 + 5 * n.annch) + " MHz) but are heard on channel " +
            n.channel + " (" + (5000 + 5 * n.channel) + " MHz), shown " +
            "there. A radio with a frequency converter or one set up " +
            "by hand does this; clients that go by the beacon look on " +
            "the wrong channel"]);
    }

    if (n.bi && n.bi !== 100)
    {
        notes.push([amber,
            "Beacon interval " + n.bi + " TU instead of the " +
            "usual 100. Lower costs airtime, higher delays " +
            "discovery and power-save wakeups"]);
    }

    if (!n.cc && !notAp)
    {
        notes.push([amber,
            "No Country element: clients cannot learn the " +
            "regulatory domain from this BSS and fall back to " +
            "their own conservative defaults"]);
    }

    const country = countryMajority();

    if (n.cc && country && n.cc !== country.cc)
    {
        notes.push([blue,
            "Country " + escapeHTML(n.cc) + " while " + country.count +
            " of " + country.total + " networks here with a Country " +
            "element say " + escapeHTML(country.cc) + " (" +
            Math.round(100 * country.count / country.total) + " %): " +
            "set up for another regulatory domain, likely bought " +
            "abroad or left at a default. Clients that follow it " +
            "take that domain's channels and power limits"]);
    }

    /*
     * A power envelope well below what the regulator allows. It
     * binds the clients of the BSS for certain, and usually means
     * the AP itself is set to reduced power as well, deliberately
     * or by a leftover setting. Not every AP lowers the envelope
     * along with its own power, so an AP without this note is not
     * necessarily at full power.
     */
    (n.tpe || []).forEach(t =>
    {
        const interp = (t[0] >> 3) & 7;

        if ((interp === 0 || interp === 2) && t.length > 1)
        {
            const eirp = (t[1] > 127 ? t[1] - 256 : t[1]) / 2;

            if (eirp < 18)
            {
                notes.push([amber,
                    "Tx power envelope of " + eirp + " dBm EIRP at " +
                    "20 MHz, below 18 dBm: clients are held to it, " +
                    "and the AP is probably set to reduced power too"]);
            }
        }
    });

    /*
     * ERP: bit 0 an 802.11b station is associated, bit 1 the AP
     * protects its OFDM frames, for its own 11b station or one
     * in an overlapping BSS
     */
    if (n.erp !== undefined && (n.erp & 2))
    {
        notes.push([amber,
            "ERP protection on: the AP sends OFDM frames behind " +
            "RTS/CTS or CTS-to-self because of " +
            (n.erp & 1 ? "an 802.11b station associated with it"
                       : "802.11b devices in an overlapping BSS") +
            ", which costs airtime"]);
    }
    else if (n.erp !== undefined && (n.erp & 1))
    {
        notes.push([amber,
            "802.11b station associated: its DSSS frames at " +
            "1 to 11 Mbit/s take a lot of airtime, even though the " +
            "AP announces no protection"]);
    }

    // The TPC Report states the power the beacon went out with
    if (n.tpc !== undefined && n.tpc < 18)
    {
        notes.push([amber,
            "Beacons sent at " + n.tpc + " dBm by the AP's own TPC " +
            "report, below 18 dBm: the AP runs at reduced power"]);
    }

    // ---- worth fixing -----------------------------------

    if (clockTwin(n))
        notes.push([red,
            "Two devices send as this BSSID: its frames carry two " +
            "different beacon timers, " + (n.clocks[3] / 1e6).toFixed(1) +
            " s apart, alternating " + n.clocks[2] + " times. A cloned " +
            "MAC address, an evil twin, or two APs set to the same BSSID"]);

    ssidOutlierNotes(n).forEach(note => notes.push(note));

    if ((n.sec || "").toUpperCase() === "WEP")
    {
        notes.push([red,
            "WEP: the Privacy bit is set but there is neither an " +
            "RSN nor a WPA element, so the only thing left is " +
            "WEP. Broken since 2001 and withdrawn from the " +
            "standard in 802.11-2012" +
            (!n.ssid || n.ssid === "<hidden>" ? "; or, with no SSID, the " +
             "proprietary link of a device that is no AP" : "")]);
    }

    const cipher = ((n.pair || "") + " " + (n.group || "")).toUpperCase();

    if (cipher.indexOf("TKIP") >= 0)
    {
        notes.push([red,
            "TKIP in use: caps the whole BSS at 802.11g rates, " +
            "HT and later are not allowed with it"]);
    }

    const akm = (n.akm || "").toUpperCase();

    const sae = akm.indexOf("SAE") >= 0;
    const psk = akm.indexOf("PSK") >= 0;

    if (sae && psk)
    {
        /*
         * Transition mode is supposed to look like this. PMF
         * cannot be required here because the PSK clients it
         * exists for cannot do it, so MFPR = 0 is correct and
         * only MFPC is mandatory. The weakness is the
         * downgrade path itself, not the configuration.
         */
        notes.push([amber,
            "WPA3 transition mode: SAE and PSK side by side, so " +
            "a client can be pushed back to the weaker one. PMF " +
            "cannot be required in this mode, which is why it is " +
            "not flagged here"]);
    }
    /*
     * WPA3 mandates PMF for an access point. An 802.11s mesh point is
     * none: its peering is secured by SAE and AMPE, and wpa_supplicant
     * (OpenWrt, Freifunk) turns PMF on there only when configured,
     * outside 6 GHz it is off by default. So no red note for a mesh,
     * only the state.
     */
    else if (sae && !n.mfpr && !n.mesh)
    {
        notes.push([red,
            "SAE without PSK alongside it, yet protected " +
            "management frames are not required. WPA3-only " +
            "mandates PMF, so this BSS is not conforming"]);
    }

    if (sae && !n.mfpc && !n.mesh)
    {
        notes.push([red,
            "SAE offered while protected management frames are " +
            "not even supported. SAE without PMF gives up the " +
            "protection it exists for"]);
    }

    if (sae && !n.mfpc && n.mesh)
    {
        notes.push([blue,
            "Mesh with SAE, management frames between the mesh " +
            "points not protected: PMF is off, the default of " +
            "wpa_supplicant for a mesh. The peering itself is " +
            "secured by SAE and AMPE"]);
    }

    const split = mloSplitText(n);

    if (split)
        notes.push([amber, split]);

    /*
     * 2.4 GHz channels lie 5 MHz apart, a 20 MHz BSS covers four of
     * them. On 1, 6, 11 (or 1, 5, 9, 13 in Europe) neighbours either
     * share a channel, and with it the airtime, or stay clear of
     * each other; in between, a BSS overlaps those on both sides,
     * hears them only as noise and collides with them.
     */
    if (OVERLAP_CHANNELS.includes(n.channel))
    {
        notes.push([amber,
            "Channel " + n.channel + " overlaps the neighbours on the " +
            "channels to either side: they cannot share the airtime " +
            "and disturb each other. Better 1, 6 or 11 (in Europe also " +
            "1, 5, 9, 13)"]);
    }

    /*
     * 802.11b, a or g alone, no 802.11n: the lowest rates and, in
     * 2.4 GHz, protection for every OFDM station around. An old
     * device; nothing to configure, it has to go.
     */
    if (n.std > 0 && n.std <= 3 && !notAp)
    {
        notes.push([amber,
            "No 802.11n: a " + ["802.11b", "802.11a", "802.11g"][n.std - 1] +
            " BSS sends at the old rates and takes that much more " +
            "airtime from everyone on the channel. Better replace the " +
            "old device with a new one"]);
    }

    /*
     * Open without OWE: everything goes out in clear. Not for the
     * open half of an OWE transition pair, a mesh or a NAN cluster.
     */
    if (/^open$/i.test(n.sec || "") && !n.owetrans && !n.owename &&
        !n.mesh && !isNan(n))
    {
        notes.push([amber,
            "Open network: everything is sent in clear for anyone " +
            "nearby to read. OWE (Enhanced Open) encrypts each client " +
            "without a password; better offer it, beside an open " +
            "transition network for older clients if need be"]);
    }

    const security = securityMismatchText(n);

    if (security && !split)
        notes.push([blue, security]);

    const countries = countryMismatchText(n);

    if (countries)
        notes.push([blue, countries]);

    return notes;
}


// Neither in 1, 6, 11 nor in 1, 5, 9, 13
const OVERLAP_CHANNELS = [2, 3, 4, 7, 8, 10, 12];

// The BSSIDs of one device: sameDevice(), or addresses at most 15
// apart, such as …:44:FF and …:45:00 (the locally administered bit
// left out)
function nearAddress(a, b)
{
    if (sameDevice(a, b))
        return true;

    const value = x =>
    {
        const o = x.split(":").map(h => parseInt(h, 16));
        o[0] &= ~2;
        return o.reduce((v, octet) => v * 256 + octet, 0);
    };

    return Math.abs(value(a) - value(b)) < 16;
}

/*
 * The same SSID with other security on another BSSID of this device,
 * typically WPA2 in 2.4 GHz and WPA2/WPA3 in 5 GHz: a client that
 * changes band changes between PSK and SAE and logs in anew, and
 * may not take the other band at all.
 */
function securityMismatchText(n)
{
    if (!n.ssid || n.ssid === "<hidden>")
        return "";

    const others = networks.filter(o => o !== n && o.ssid === n.ssid &&
        o.sec && n.sec && o.sec !== n.sec && nearAddress(o.bssid, n.bssid));

    if (!others.length)
        return "";

    const o = others[0];

    return "The same SSID on channel " + o.channel + " of this device " +
        "offers " + escapeHTML(o.sec) + ", here " + escapeHTML(n.sec) +
        ": a client changing between them has to log in anew, some " +
        "stay on one band. One setting for all bands avoids it";
}

/*
 * One device, several countries: its radios stand in one place and
 * should announce the same Country element, which sets channels and
 * power. An AP with DE on 2.4 GHz and US on 5 GHz has the region set
 * wrong on one radio. Other devices of the same SSID are the amber
 * note's, see ssidOutlierNotes().
 */
function countryMismatchText(n)
{
    if (!n.cc)
        return "";

    const other = [...new Set(networks.filter(o => o !== n && o.cc &&
        o.cc !== n.cc && nearAddress(o.bssid, n.bssid)).map(o => o.cc))];

    if (!other.length)
        return "";

    return "Country " + escapeHTML(n.cc) + " here, " +
        other.map(escapeHTML).join(", ") + " on other BSSs of this " +
        "device: one access point announcing several countries is " +
        "implausible, one radio has its region set wrong";
}


/*
 * The country most networks in range announce, when more than half
 * of at least five with a Country element agree: {cc, count, total},
 * else null. An AP saying something else is set up for another
 * regulatory domain.
 */
function countryMajority()
{
    const counts = {};
    let total = 0;

    networks.forEach(o =>
    {
        if (!o.cc)
            return;

        counts[o.cc] = (counts[o.cc] || 0) + 1;
        total++;
    });

    if (total < 5)
        return null;

    const cc = Object.keys(counts).sort((a, b) => counts[b] - counts[a])[0];

    return counts[cc] * 2 > total ? { cc, count: counts[cc], total } : null;
}

/*
 * One device, its BSSIDs: the same last five octets with another
 * first one, the locally administered bit set (08:… and 0A:…) or an
 * index in it as well (1A:…, 1C:…, 1E:… for three SSIDs of a radio),
 * or the same first five octets with the last one in the same block
 * of sixteen.
 */
function sameDevice(a, b)
{
    const x = a.split(":").map(h => parseInt(h, 16));
    const y = b.split(":").map(h => parseInt(h, 16));

    if (x.slice(1).join() === y.slice(1).join())
        return true;

    return x.slice(0, 5).join() === y.slice(0, 5).join() &&
           (x[5] >> 4) === (y[5] >> 4);
}

/*
 * An AP MLD with a single link: link 0, nothing else named, no other
 * BSSID of it heard. A higher link ID says there is a link 0
 * somewhere, on a band or channel not being heard.
 */
function singleLinkMld(n)
{
    return !!n.mld && n.mlolink === 0 && !n.mlolinks &&
           networks.filter(o => o.mld === n.mld).length === 1;
}

/*
 * Multi-link split up: one device runs several bands, each as an AP
 * MLD of its own with a single link, where one AP MLD with a link per
 * band was meant. The links of one AP MLD share SSID and security,
 * so separate names per band, or different security, keep them
 * apart. Two different MLD addresses on one device are two MLDs
 * whatever the sensor hears, so this cannot be a link on a channel
 * that is not being swept; a single MLD with one link alone is not
 * flagged for that reason.
 */
function mloSplitText(n)
{
    if (!singleLinkMld(n))
        return "";

    // On another band: several SSIDs on one radio, each its own
    // MLD (a guest network beside the main one), is how it should be
    const others = networks.filter(o => o !== n && o.mld &&
        o.mld !== n.mld && singleLinkMld(o) &&
        bandOfChannel(o.channel) !== bandOfChannel(n.channel) &&
        sameDevice(o.bssid, n.bssid));

    if (!others.length)
        return "";

    const which = others.map(o => "\u201c" + escapeHTML(o.ssid || "") +
        "\u201d on " + bandOfChannel(o.channel)).join(", ");

    const why = [];

    if (others.some(o => o.ssid !== n.ssid))
        why.push("the names differ");

    others.filter(o => o.sec !== n.sec).forEach(o =>
        why.push("the security differs (" + escapeHTML(n.sec || "open") +
                 " vs " + escapeHTML(o.sec || "open") + ")"));

    return "Multi-link split: this device also runs " + which +
        " as a separate AP MLD with one link, as it does this BSS. " +
        "The bands of one AP MLD share SSID and security" +
        (why.length ? "; here " + why.join(" and ") : "") +
        ", so clients get no multi-link across the bands";
}


/*
 * Rates come in units of 500 kbit/s, so 11 is 5.5 Mbit/s.
 * Every station must support all of these to join, and the
 * lowest of them is what beacons go out at.
 */
function basicRateText(n)
{
    const list = n.basicrates || [];

    if (!list.length)
        return "<span class='dim'>none marked basic</span>";

    return list
        .slice()
        .sort((a, b) => a - b)
        .map(r => (r / 2))
        .join(", ") + " Mbit/s";
}


/*
 * Tooltip layout: a header, then sections with a dim heading and
 * label / value rows. Rows with an empty value and sections
 * without rows are left out, so a plain BSS stays short.
 */
function tipRows(rows)
{
    const kept = rows.filter(r => r && r[1] !== undefined &&
                                  r[1] !== null && r[1] !== "");

    if (!kept.length)
        return "";

    return "<table>" + kept.map(r =>
        r[0] === null
            ? "<tr><td colspan='2'>" + r[1] + "</td></tr>"
            : "<tr><td class='tipL'>" + r[0] + "</td><td>" + r[1] +
              "</td></tr>").join("") + "</table>";
}

function tipSection(title, rows)
{
    const body = tipRows(rows);

    return body ? "<div class='tipSec'>" + title + "</div>" + body : "";
}

/*
 * The folded details of a tooltip, groups of [title, rows] under one
 * bar: "▸ 24 more · Capabilities · Airtime · …". Folded at first,
 * hovering always; in a pinned or tapped tooltip the bar unfolds
 * them, and they stay so while it is open, see showTip().
 * tipMoreOpen is that state, until the tooltip closes.
 */
let tipMoreOpen = false;

function tipMore(groups)
{
    const kept = groups.map(([title, rows]) => [title, tipRows(rows),
        rows.filter(r => r && r[1] !== undefined && r[1] !== null &&
                         r[1] !== "").length]).filter(g => g[1]);

    if (!kept.length)
        return "";

    const count = kept.reduce((sum, g) => sum + g[2], 0);
    const topics = kept.map(g => g[0] === "FTM" ? "FTM"
        : g[0].charAt(0) + g[0].slice(1).toLowerCase());

    return "<details class='tipMore'" + (tipMoreOpen ? " open" : "") +
           " ontoggle='tipMoreToggled(this.open)'>" +
           "<summary onclick='event.stopPropagation()'>" +
           "<b>" + count + " more</b><span class='tipMoreHit'></span> \u00b7 " +
           topics.map((t, i) => "<span class='tipTopic' data-g='" + i + "'>" +
                                t + "</span>").join(" \u00b7 ") +
           "</summary>" +
           kept.map((g, i) => "<div class='tipGroup' data-g='" + i + "'>" +
                              "<div class='tipSec'>" + g[0] + "</div>" +
                              g[1] + "</div>")
               .join("") +
           "</details>";
}

/*
 * A filter hit inside the folded details would go unseen: a dot
 * after "N more", and the topics that hold one marked like the hit
 */
function markFoldedHits(tip)
{
    const more = tip.querySelector(".tipMore");

    if (!more)
        return;

    let any = false;

    more.querySelectorAll(".tipGroup").forEach(g =>
    {
        if (!g.querySelector("mark.filterHit"))
            return;

        any = true;

        const topic = more.querySelector(".tipTopic[data-g='" +
                                         g.dataset.g + "']");

        if (topic)
            topic.classList.add("hit");
    });

    const dot = more.querySelector(".tipMoreHit");

    if (any && dot)
    {
        dot.classList.add("on");
        dot.title = "The filter matches in the details";
    }
}

// Folded or unfolded by hand, in a tooltip that takes clicks; the
// taller tooltip moved up as far as it then reaches past the screen
function tipMoreToggled(open)
{
    if (tipPinned || lastPointerType !== "mouse")
        tipMoreOpen = open;

    keepTipOnScreen();
}

function keepTipOnScreen()
{
    const tip = document.getElementById("tip");

    if (!tip || tip.style.display !== "block")
        return;

    const vv = window.visualViewport;
    const viewY = vv ? vv.offsetTop : 0;
    const viewH = vv ? vv.height : window.innerHeight;
    const top = parseFloat(tip.style.top) || 0;
    const h = tip.offsetHeight;

    if (top + h > viewY + viewH - 4)
        tip.style.top = Math.max(viewY + 4, viewY + viewH - h - 4) + "px";
}

window.tipMoreToggled = tipMoreToggled;

// Red first, then amber, blue, and pink last
const NOTE_ORDER = { "#d08080": 0, "#c8a050": 1, "#7aaed0": 2, "#e070c0": 3 };

// The notes as coloured bullets, last in every tooltip
function tipNotes(notes)
{
    if (!notes.length)
        return "";

    const sorted = notes.slice().sort((a, b) =>
        (NOTE_ORDER[a[0]] ?? 4) - (NOTE_ORDER[b[0]] ?? 4));

    return "<div class='tipSec'>NOTES</div>" + sorted.map(note =>
        "<span style='color:" + note[0] + "'>\u2022 " + note[1] +
        "</span>").join("<br>");
}

/*
 * ERP Information (42): bit 0 a non-ERP (802.11b) station is
 * present, bit 1 protection is on, bit 2 the long preamble is
 * required.
 */
function erpText(erp)
{
    if (erp === undefined || !(erp & 3))
        return "";

    return [
        erp & 1 ? "802.11b station present" : "",
        erp & 2 ? "protection on" : "",
        erp & 4 ? "long preamble" : ""
    ].filter(x => x).join(", ");
}

/*
 * HT Operation, octet 2 of its information (htprot): bits 0-1 the
 * HT Protection mode, bit 4 OBSS non-HT STAs present. Protection
 * means RTS/CTS or CTS-to-self ahead of HT frames, so that devices
 * without HT see the medium busy: airtime for every frame.
 */
const HT_PROT_MODES = [
    "none",
    "non-member: non-HT devices on the channel, not in this BSS",
    "20 MHz: an HT client that can only do 20 MHz in this 20/40 BSS",
    "non-HT mixed: a client without HT (11a/b/g) associated"];

function htProtText(n)
{
    if (n.htprot === undefined)
        return "";

    return HT_PROT_MODES[n.htprot & 3] +
        (n.htprot & 0x10 ? "; OBSS non-HT stations present" : "");
}

/*
 * WMM Parameter element (wmm): QoS Info, then four records of
 * ACI/AIFSN, ECWmin/ECWmax and TXOP limit in 32 us. The values the
 * AP gives its clients, for their uplink; what it uses itself is not
 * in the beacon. As {ac: 0 BE, 1 BK, 2 VI, 3 VO, aifsn, cwmin,
 * cwmax, txop in us}, voice first.
 */
const WMM_AC_SHORT = ["BE", "BK", "VI", "VO"];

function wmmRecords(n)
{
    const w = n.wmm;

    if (!w || w.length < 17)
        return [];

    const out = [];

    for (let i = 0; i < 4; i++)
    {
        const b = w[1 + i * 4], ecw = w[2 + i * 4];

        out.push({ ac: (b >> 5) & 3, aifsn: b & 15,
                   cwmin: 2 ** (ecw & 15) - 1, cwmax: 2 ** (ecw >> 4) - 1,
                   txop: (w[3 + i * 4] | (w[4 + i * 4] << 8)) * 32 });
    }

    return out.sort((a, b) => [3, 2, 0, 1].indexOf(a.ac) -
                              [3, 2, 0, 1].indexOf(b.ac));
}

function wmmText(n)
{
    const recs = wmmRecords(n);

    if (!recs.length)
        return "";

    return recs.map(r => WMM_AC_SHORT[r.ac] + " AIFSN " + r.aifsn +
            ", CW " + r.cwmin + "\u2013" + r.cwmax +
            (r.txop ? ", TXOP " + (r.txop / 1000).toFixed(3)
                                  .replace(/\.?0+$/, "") + " ms" : ""))
        .join(" \u00b7 ") +
        (n.wmm[0] & 0x80 ? " \u00b7 U-APSD" : "");
}

/*
 * What breaks the rules: an AIFSN below 2, which a client may not
 * use (only the AP may go down to 1), or best effort or background
 * contending at least as hard as voice. Clients of all BSSs on a
 * channel share the medium, so such values also take airtime from
 * the neighbours.
 */
function wmmOddText(n)
{
    const recs = wmmRecords(n);
    const vo = recs.find(r => r.ac === 3);
    const out = [];

    const low = recs.filter(r => r.aifsn < 2).map(r => WMM_AC_SHORT[r.ac]);

    if (low.length)
        out.push("AIFSN below 2 for " + low.join(", ") +
                 " (clients may not use less than 2)");

    const hard = recs.filter(r => (r.ac === 0 || r.ac === 1) && vo &&
                                  r.aifsn <= vo.aifsn && r.cwmin <= vo.cwmin)
                     .map(r => WMM_AC_SHORT[r.ac]);

    if (hard.length)
        out.push(hard.join(" and ") + " contend as hard as voice");

    return out.join("; ");
}


/*
 * Extended BSS Load (193): MU-MIMO capable stations, spatial
 * stream underutilization and the busy time on the secondary
 * channels, the last four scaled to 255. Empty when everything
 * is zero, many APs send the element without filling it in.
 * Secondary channels only as far as the BSS is wide.
 */
function xloadText(n)
{
    const x = n.xload;

    if (!x || !x.some(v => v))
        return "";

    const pct = v => Math.round(v * 100 / 255) + " %";

    const busy = secondaryBusyText(n);

    return [
        x[0] + " MU-MIMO station" + (x[0] === 1 ? "" : "s"),
        "streams idle " + pct(x[1]),
        busy,
        busy && !xloadPlausible(n) ? "Note: implausible load" : ""
    ].filter(v => v).join(" \u00b7 ");
}

// "secondary busy 20 MHz 5 % / 40 MHz 12 %", as far as the BSS is wide
function secondaryBusyText(n)
{
    const x = n.xload;

    if (!x || !x.some(v => v))
        return "";

    const w = networkWidthMHz(n);

    const busy = [[20, x[2]], [40, x[3]], [80, x[4]]]
        .filter(([mhz]) => w > mhz)
        .map(([mhz, v]) => mhz + " MHz " + Math.round(v * 100 / 255) + " %");

    return busy.length ? "secondary busy " + busy.join(" / ") : "";
}


// The AP's clock from its Time Advertisement, against the sensor's
function apClockText(n)
{
    if (!n.apclk)
        return "";

    const tz = (lastStatus && lastStatus.tzlabel) || "UTC";

    let delta = "";

    if (n.apdelta !== undefined)
        delta = Math.abs(n.apdelta) < 2
            ? ", same as the sensor"
            : ", " + (n.apdelta > 0 ? "+" : "\u2212") +
              (Math.abs(n.apdelta) < 60
                  ? Math.abs(n.apdelta) + " s"
                  : uptimeText(Math.abs(n.apdelta))) +
              " against the sensor";

    return n.apclk + " " + tz + delta;
}


/*
 * Who made the Wi-Fi chip, by the OUI of a vendor element its
 * driver adds to every beacon. Metalink is the WLAN part of
 * Lantiq, later Intel and now MaxLinear. Texas Instruments' ACX
 * chips sat in early 802.11g routers, FRITZ!Boxes among them. Intel's
 * 00:17:35 comes from the driver of its client chips. Any other OUI in a
 * vendor element names the maker of the device itself.
 *
 * Some Broadcom (Epigram) elements are copied by other chips so
 * that Broadcom clients understand them: type 4, 256-QAM in
 * 2.4 GHz, and the pre-802.11n HT elements 0x33 and 0x34. They
 * say nothing about the chip.
 *
 * Apple's Device IE (00:A0:40 type 0) comes from accessories made
 * for Apple devices, not from Apple: a car head unit with
 * wireless CarPlay, say. Its own manufacturer field is used
 * instead, see apMakers().
 *
 * Apple's hotspot element (00:17:F2 type 6) is copied by other
 * phones, so that Apple devices take them for a personal hotspot.
 * It counts only beside a Broadcom element, see apMakers().
 */
const VENDOR_COMPAT_TYPES = {
    "00904C": [0x04, 0x33, 0x34],
    "00A040": [0x00]
};

const WIFI_CHIP_OUIS = {
    "00904C": "Broadcom", "001018": "Broadcom",
    "8CFDF0": "Qualcomm", "00037F": "Qualcomm",
    "000C43": "MediaTek", "000CE7": "MediaTek",
    "00E04C": "Realtek",  "002686": "Quantenna",
    "000986": "MaxLinear (Lantiq)", "005043": "Marvell",
    "18FE34": "Espressif", "001C51": "Celeno",
    "4045DA": "Unisoc (Spreadtrum)", "00025B": "CSR (Qualcomm)",
    "080028": "Texas Instruments", "001735": "Intel"
};

/*
 * The maker's name for an OUI where the registry entry is long,
 * old or missing. 00:0B:86 is Aruba's, 00:19:77 Aerohive's, both
 * now owned by others; 00:A0:F8 was Symbol's, whose WLAN line went
 * via Motorola and Zebra to Extreme (WiNG). Sophos APs send their
 * own OUI 7C:5A:1C with the bytes reversed, 1C:5A:7C, which has
 * no registry entry. Mojo Networks (before that AirTight) belongs
 * to Arista, Xirrus to Cambium. DJI's element comes under
 * 44:32:44, ASCII "D2D", which has no registry entry.
 */
const MAKER_NAMES = {
    "000B86": "Aruba (HPE)",
    "001977": "Aerohive (Extreme)",
    "00A0F8": "Extreme WiNG",
    "1422DB": "eero (Amazon)",
    "000C42": "MikroTik",
    "00090F": "Fortinet",
    "001D0F": "TP-Link", "000AEB": "TP-Link",
    "009D85": "SigmaStar",
    "000E58": "Sonos",
    "00E0FC": "HUAWEI",
    "1C5A7C": "Sophos",
    "6CB227": "Sony",
    "8CBEBE": "Xiaomi",
    "001174": "Mojo Networks (Arista)", "30B62D": "Mojo Networks (Arista)",
    "88B1E1": "Mojo Networks (Arista)", "E4D124": "Mojo Networks (Arista)",
    "000F7D": "Xirrus (Cambium)", "443244": "DJI"
};

/*
 * OUIs that say nothing about the maker: 00:00:0F (NeXT) shows up
 * in odd elements, 00:02:BC (LVL7) wrote the software D-Link and
 * others ran, not the device. 00:13:74 is the OUI hostapd uses for
 * its QCA elements, built in whatever the chip. 00:00:00 is
 * registered to Xerox but stands for nothing in an element.
 */
const NO_MAKER_OUIS = ["00000F", "0002BC", "001374", "000000"];

// The registry's capitals where the maker writes itself otherwise
const MAKER_SPELLING = { "TP-LINK": "TP-Link" };

function ouiColons(hex)
{
    return hex.match(/../g).join(":");
}

/*
 * A car brand as the model of the Apple Device IE, where the head
 * unit's supplier gives itself as manufacturer: "HARMAN", "PORSCHE";
 * or as its first word, "Marelli", "Fiat CARLINE_11"
 */
const CAR_BRANDS = { "AUDI": "Audi", "PORSCHE": "Porsche",
    "VW": "Volkswagen", "VOLKSWAGEN": "Volkswagen", "SEAT": "SEAT",
    "CUPRA": "Cupra", "SKODA": "\u0160koda", "\u0160KODA": "\u0160koda",
    "BMW": "BMW", "MINI": "MINI", "MERCEDES": "Mercedes-Benz",
    "MERCEDES-BENZ": "Mercedes-Benz", "FORD": "Ford", "FIAT": "Fiat" };

/*
 * BSSID OUIs of modules made for cars only, named on a vehicle:
 * AUMOVIO, Continental's former automotive branch, and Visteon, for
 * a car's hotspot ("Hotspot67B0", "HotspotU667"); Panasonic
 * Automotive for a Toyota's head unit ("Smartphone_connect_849ee2")
 */
const CAR_MODULE_OUIS = { "00:54:AF": "AUMOVIO (telematics)",
                          "F8:55:CD": "Visteon (telematics)",
                          "B0:D8:88": "Panasonic Automotive (head unit)",
                          "CC:57:63": "Panasonic Automotive (head unit)",
                          "00:14:09": "Magneti Marelli (head unit)" };

// SoC makers giving themselves as manufacturer in the Apple Device
// IE, a CarPlay dongle's "arkmicro" / "Linux"
const ACC_CHIP_MAKERS = { "arkmicro": "Arkmicro" };

// Chips of the phones seen copying Apple's hotspot element
const HOTSPOT_COPY_CHIPS = ["Qualcomm", "MediaTek", "Unisoc (Spreadtrum)"];

/*
 * Xiaomi's phones (Redmi and POCO too) copy Apple's hotspot element.
 * All 12 copies in our captures came with a phone chip's element and
 * no other type of Apple's; 10 had a Xiaomi model as SSID. A router
 * set up to copy it normally sends no such chip element. Mi Share
 * opens an AP of its own, "ap_mishare_cf60".
 */
function isXiaomiHotspot(n)
{
    if (n.mac)
        return false;

    const voui = n.voui || [];
    const apple = voui.filter(([oui]) => oui === "0017F2");

    return /^ap_mishare_/.test(n.ssid || "") ||
        (apple.length > 0 && apple.every(([, type]) => type === 6) &&
         voui.some(([oui]) => HOTSPOT_COPY_CHIPS.includes(WIFI_CHIP_OUIS[oui])) &&
         !voui.some(([oui]) => WIFI_CHIP_OUIS[oui] === "Broadcom"));
}

// Chip and device makers from the vendor elements, each once
function apMakers(n)
{
    const chips  = [];
    const makers = [];
    const accChip = n.acc && ACC_CHIP_MAKERS[(n.acc[1] || "").toLowerCase()];

    if (accChip)
        chips.push(accChip);

    // The car brand in the model field, before the supplier
    const model = n.acc ? (n.acc[2] || "").toUpperCase() : "";
    const brand = CAR_BRANDS[model] || CAR_BRANDS[model.split(" ")[0]];

    if (brand)
        makers.push(brand);

    // Manufacturer from the Apple Device IE, given by the device;
    // "Apple" there is a placeholder, Apple makes no accessories
    // sending it ("ZJ", "Apple", "Device1,1")
    if (n.acc && n.acc[1] && n.acc[1] !== "Apple" && !accChip &&
        (!brand || CAR_BRANDS[n.acc[1].toUpperCase()] !== brand))
        makers.push(n.acc[1]);

    for (const [oui, type, name] of (n.voui || []))
    {
        if ((VENDOR_COMPAT_TYPES[oui] || []).includes(type) ||
            NO_MAKER_OUIS.includes(oui))
            continue;

        const chip = WIFI_CHIP_OUIS[oui];

        // Copied by other phones' hotspots, which have other chips;
        // Apple's without a Broadcom element send more types
        if (oui === "0017F2" && type === 6 &&
            !n.voui.some(([o]) => WIFI_CHIP_OUIS[o] === "Broadcom"))
            continue;

        // DD-WRT sends MikroTik's element too, with its radio name
        if (oui === "000C42" && n.vendor !== "Routerboard.com")
            continue;

        // No registry entry: often not an OUI at all but a broken
        // element, its first three octets mean nothing
        if (!chip && !name && !MAKER_NAMES[oui])
            continue;

        // The short names the catalog uses, then the registry's
        const list = chip ? chips : makers;
        const text = chip || MAKER_NAMES[oui] || VENDOR_IE_MAKERS[oui] ||
                     MAKER_SPELLING[name] || name;

        if (!list.includes(text))
            list.push(text);
    }

    if (isXiaomiHotspot(n) && !makers.includes("Xiaomi"))
        makers.push("Xiaomi");

    return { chips, makers };
}

/*
 * Interworking (107), 802.11-2020 9.4.2.92: access network type
 * and flags, then optionally the venue (group, type) and the
 * HESSID. Venue names from tables 9-65 and 9-66.
 */
const IW_NETWORK_TYPES = {
    0: "private network",
    1: "private network with guest access",
    2: "chargeable public network",
    3: "free public network",
    4: "personal device network",
    5: "emergency services only network",
    14: "test or experimental",
    15: "wildcard"
};

const VENUE_GROUPS = [
    "Unspecified", "Assembly", "Business", "Educational",
    "Factory and Industrial", "Institutional", "Mercantile",
    "Residential", "Storage", "Utility and Miscellaneous",
    "Vehicular", "Outdoor"
];

const VENUE_TYPES = {
    1: ["", "Arena", "Stadium", "Passenger Terminal", "Amphitheater",
        "Amusement Park", "Place of Worship", "Convention Center",
        "Library", "Museum", "Restaurant", "Theater", "Bar",
        "Coffee Shop", "Zoo or Aquarium",
        "Emergency Coordination Center"],
    2: ["", "Doctor or Dentist office", "Bank", "Fire Station",
        "Police Station", "", "Post Office", "Professional Office",
        "Research and Development Facility", "Attorney Office"],
    3: ["", "School, Primary", "School, Secondary",
        "University or College"],
    4: ["", "Factory"],
    5: ["", "Hospital", "Long-Term Care Facility",
        "Alcohol and Drug Rehabilitation Center", "Group Home",
        "Prison or Jail"],
    6: ["", "Retail Store", "Grocery Market",
        "Automotive Service Station", "Shopping Mall", "Gas Station"],
    7: ["", "Private Residence", "Hotel or Motel", "Dormitory",
        "Boarding House"],
    10: ["", "Automobile or Truck", "Airplane", "Bus", "Ferry",
         "Ship or Boat", "Train", "Motor Bike"],
    11: ["", "Muni-mesh Network", "City Park", "Rest Area",
         "Traffic Control", "Bus Stop", "Kiosk"]
};

function interworking(n)
{
    const b = (n.iw || "").match(/../g);

    if (!b)
        return null;

    const v = b.map(x => parseInt(x, 16));

    // Venue follows at 3 or 9 octets, HESSID at 7 or 9
    const venue = v.length === 3 || v.length >= 9;

    return {
        type: v[0] & 15,
        internet: (v[0] & 0x10) !== 0,
        asra: (v[0] & 0x20) !== 0,
        esr: (v[0] & 0x40) !== 0,
        uesa: (v[0] & 0x80) !== 0,
        group: venue ? v[1] : -1,
        vtype: venue ? v[2] : -1,
        hessid: v.length >= 7
            ? b.slice(v.length - 6).join(":") : ""
    };
}

function venueText(iw)
{
    if (iw.group < 0)
        return "";

    const group = VENUE_GROUPS[iw.group] || "group " + iw.group;
    const type = (VENUE_TYPES[iw.group] || [])[iw.vtype] ||
                 (iw.vtype ? "type " + iw.vtype : "");

    return group + (type ? " / " + type : "");
}

// "free public network, Internet, venue Vehicular / Bus"
function iwText(n)
{
    const iw = interworking(n);

    if (!iw)
        return "";

    return [
        IW_NETWORK_TYPES[iw.type] || "network type " + iw.type,
        iw.internet ? "Internet" : "",
        iw.asra ? "additional step required" : "",
        iw.esr ? "emergency services reachable" : "",
        iw.uesa ? "unauthenticated emergency service" : "",
        iw.group >= 0 ? "venue " + venueText(iw) : "",
        iw.hessid ? "HESSID " + iw.hessid : ""
    ].filter(t => t).join(", ");
}

/*
 * Apple Device IE: "SEAT · SE3821 · My SEAT 4624", manufacturer,
 * model and name as the accessory sends them.
 */
function appleAccText(n)
{
    if (!n.acc)
        return "";

    return [n.acc[1], n.acc[2], n.acc[0]].filter(t => t)
               .join(" \u00b7 ") || "element present";
}

/*
 * RSNE Override (Wi-Fi Alliance): the security offered to clients
 * that understand it, Wi-Fi 7 ones, beside the RSN element for
 * all others. "SAE, SAE-EXT-KEY · GCMP-256, CCMP-128 · PMF
 * required · H2E"
 */
function overrideText(n)
{
    const o = n.ovr;

    if (!o)
        return "";

    return [o.akm, o.pair,
            ["", "PMF capable", "PMF required"][o.pmf] || "",
            o.h2e ? "H2E" : ""].filter(t => t).join(" \u00b7 ");
}

/*
 * P2P (Wi-Fi Direct) and Wi-Fi Display (Miracast). P2P group
 * capability: bit 0 group owner, 1 persistent group, 4 cross
 * connection; device capability bit 2 concurrent operation. WFD
 * device information: bits 0-1 the device type, 4-5 whether a
 * session is possible.
 */
const WFD_TYPES = ["Miracast source", "Miracast sink",
                   "Miracast secondary sink", "Miracast source and sink"];

function p2pText(n)
{
    const parts = [];

    if (n.p2p)
    {
        const [dev, group, name] = n.p2p;

        parts.push([
            group & 0x01 ? "group owner" : "",
            group & 0x02 ? "persistent group" : "",
            group & 0x10 ? "cross connection" : "",
            dev & 0x04 ? "concurrent operation" : ""
        ].filter(t => t).join(", ") || "element present");

        if (name)
            parts.push("\u201c" + name + "\u201d");
    }

    if (n.wfd !== undefined)
        parts.push(WFD_TYPES[n.wfd & 3] +
                   (((n.wfd >> 4) & 3) === 1 ? ", available" : ""));

    return parts.join(" \u00b7 ");
}

/*
 * Operating Mode Notification (199): bits 0-1 channel width (20,
 * 40, 80, 160 MHz with bit 2 set), bits 4-6 receive streams - 1.
 * "20 MHz, 1 stream"
 */
function omnText(n)
{
    if (n.omn === undefined)
        return "";

    const w = n.omn & 3;
    const width = w === 2 && (n.omn & 4) ? 160 : [20, 40, 80, 160][w];
    const nss = ((n.omn >> 4) & 7) + 1;

    return width + " MHz, " + nss + " stream" + (nss > 1 ? "s" : "");
}

/*
 * Manufacturer, model name and model number from WPS, "HP G5J38A";
 * a model name that already holds the number keeps it once. The
 * firmware never reads the serial number.
 */
function wpsDeviceText(n)
{
    if (!n.wpsdev)
        return "";

    const [maker, model, number] = n.wpsdev;

    const parts = [maker];

    if (model && !(maker && model.startsWith(maker)))
        parts.push(model);
    else if (model)
        parts[0] = model;

    if (number && !parts.some(p => p && p.includes(number)))
        parts.push(number);

    return parts.filter(p => p).join(" ");
}

/*
 * What the device is, from the WSC Primary Device Type of its WPS
 * element or P2P Device Info (pdt: [category, subcategory], 0 for a
 * subcategory of another OUI). Without one, a Miracast sink is a
 * display of some kind. Network devices (category 6) are left out:
 * every router says it is one.
 */
const DEVICE_CATEGORIES = { 1: "computer", 2: "input device",
    3: "printer or scanner", 4: "camera", 5: "storage", 6: "network device",
    7: "display", 8: "media device", 9: "game console", 10: "phone",
    11: "audio device", 12: "docking station", 255: "other device" };

const DEVICE_TYPES = {
    "1/1": "PC", "1/2": "server", "1/3": "media centre", "1/4": "ultra-mobile PC",
    "1/5": "notebook", "1/6": "desktop", "1/7": "mobile internet device",
    "1/8": "netbook", "1/9": "tablet", "1/10": "ultrabook",
    "3/1": "printer", "3/2": "scanner", "3/3": "fax", "3/4": "copier",
    // The all-in-one: a printer first, as an HP's own element says
    "3/5": "printer",
    "4/1": "digital still camera", "4/2": "video camera", "4/3": "webcam",
    "4/4": "security camera",
    "5/1": "NAS",
    "6/1": "access point", "6/2": "router", "6/3": "switch", "6/4": "gateway",
    "6/5": "bridge",
    "7/1": "TV", "7/2": "picture frame", "7/3": "projector", "7/4": "monitor",
    "8/1": "digital audio recorder", "8/2": "video recorder",
    "8/3": "media centre extender", "8/4": "set-top box",
    "8/5": "media server or streamer", "8/6": "portable video player",
    "9/1": "Xbox", "9/2": "Xbox 360", "9/3": "PlayStation", "9/4": "game console",
    "9/5": "portable game console",
    "10/1": "phone", "10/2": "phone", "10/3": "phone", "10/4": "smartphone",
    "10/5": "smartphone",
    "11/1": "audio receiver", "11/2": "speakers", "11/3": "portable music player",
    "11/4": "headset", "11/5": "headphones", "11/6": "microphone",
    "11/7": "home theatre system",
    "12/1": "docking station", "12/2": "media kiosk" };

/*
 * Head units by their WPS or P2P device name, or the SSID after
 * "DIRECT-": "MBUX 93321", "BMW 90527", "BMW51589 CarPlay",
 * "Audi_MMI_2527", "My Skoda 9610", "My VW 9305", "My SEAT 2945",
 * "My Fiat SJ806696",
 * Ford's "SYNC_XU614B6V" only from Ford's OUI, a Toyota's
 * "Smartphone_connect_849ee2" only from Panasonic Automotive's, a
 * Mazda's "Mazda_c5e263c6cc57_SPL" only with its own BSSID in it.
 * Only names seen in the field; they send a phone's or a computer's
 * device type, if any. The head unit, its car maker, the OUI it
 * needs, a check of the network besides.
 */
const CAR_HEAD_UNITS = [
    [/^MBUX\b/, "Mercedes MBUX", "Mercedes-Benz"],
    [/^BMW(?![A-Za-z])/, "BMW", "BMW"],
    [/^Audi_MMI_/, "Audi MMI", "Audi"],
    [/^My Skoda\b/, "\u0160koda", "\u0160koda"],
    [/^My VW\b/, "VW", "Volkswagen"],
    [/^My SEAT\b/, "SEAT", "SEAT"],
    [/^My Fiat\b/, "Fiat", "Fiat"],
    [/^SYNC_/, "Ford SYNC", "Ford", "00:26:B4"],
    [/^Smartphone_connect_/, "Toyota", "Toyota", "B0:D8:88"],
    [/^Mazda_[0-9a-f]{12}_SPL$/i, "Mazda", "Mazda", null, mazdaSplName],
    // Uconnect and others, under whatever name the owner gave it:
    // the OUI alone, Magneti Marelli builds for cars only
    [/(?:)/, "Magneti Marelli", "", "00:14:09"]
];

// "Mazda_c5e263c6cc57_SPL": the BSSID CC:57:63:C6:C5:E2 with its
// three 16-bit words the other way round
function mazdaSplName(n)
{
    const words = (n.bssid || "").replace(/:/g, "").toLowerCase()
        .match(/..../g) || [];
    const hex = (n.ssid || "").slice(6, 18).toLowerCase();

    return words.length === 3 && words.reverse().join("") === hex;
}

// The head unit and its car maker, or null
function carHeadUnitOf(n)
{
    const names = [n.wpsname, n.p2p && n.p2p[2],
                   (n.ssid || "").replace(/^DIRECT-(\w\w-)?/, "")];
    const oui = (n.bssid || "").slice(0, 8).toUpperCase();

    for (const [re, text, maker, from, check] of CAR_HEAD_UNITS)
        if ((!from || from === oui) && (!check || check(n)) &&
            names.some(x => x && re.test(x)))
            return {text, maker};

    return null;
}

function carHeadUnit(n)
{
    const car = carHeadUnitOf(n);

    return car ? car.text : "";
}

/*
 * A box retrofitted for wireless CarPlay, by the model in Apple's
 * Device IE: "CAR" / "Magic" / "AutoBox", named after the car it
 * sits in ("VOLVO S9082"), no Wi-Fi Direct. "Magic AutoBox", or ""
 */
const CARPLAY_ADAPTER_MODELS = [/^AutoBox$/i];

function carPlayAdapter(n)
{
    if (!n.acc || !CARPLAY_ADAPTER_MODELS.some(re => re.test(n.acc[2] || "")))
        return "";

    return [n.acc[1], n.acc[2]].filter(Boolean).join(" ");
}

// Apple's Device IE on a car: wireless CarPlay
function carPlay(n, car)
{
    return !!n.acc && (car || !!n.p2p || /^DIRECT-/.test(n.ssid || "") ||
                       !!carPlayAdapter(n));
}

/*
 * A head unit for wireless Android Auto, by its name on a vehicle or
 * from Alps Alpine's OUI: "AndroidAuto_aaa2"
 */
function androidAuto(n)
{
    const iw = interworking(n);

    return /^AndroidAuto_/.test(n.ssid || "") &&
           ((iw && iw.group === 10) ||
            (n.bssid || "").slice(0, 8).toUpperCase() === "30:DF:17");
}

function deviceTypeText(n)
{
    // Consoles that send no type: an Xbox's link to its controllers,
    // Nintendo's own suites in the RSN element
    if (n.xbox)
        return "game console (Xbox, the link to its controllers)";

    if (/Nintendo/.test([n.akm, n.pair, n.group].join(" ")))
        return "game console (Nintendo, probably a Switch's local play)";

    // A car's head unit: by the name it gives itself, or Wi-Fi Direct
    // with Apple's Device IE, for wireless CarPlay
    const car = carHeadUnit(n);
    const carplay = carPlay(n, car);
    const adapter = carPlayAdapter(n);

    if (adapter && !car)
        return "car (wireless CarPlay adapter, " + adapter + ")";

    if (androidAuto(n) && !car)
        return "car (head unit, wireless Android Auto)";

    if (car || carplay)
        return "car (head unit" + (car ? ", " + car : "") +
               (carplay ? ", wireless CarPlay" : "") + ")";

    // An AP calling itself an access point or router says nothing new
    if (n.pdt && n.pdt[0] === 6)
        return "";

    const wfd = n.wfd === undefined ? -1 : n.wfd & 3;
    const sink = wfd === 1 || wfd === 2;

    // "Computer, unknown" is no more than a default: a Miracast sink
    // sending it is taken for a display
    if (n.pdt && !(sink && n.pdt[0] === 1 && n.pdt[1] === 0))
    {
        const [cat, sub] = n.pdt;

        return DEVICE_TYPES[cat + "/" + sub] || DEVICE_CATEGORIES[cat] ||
               "device category " + cat;
    }

    return sink ? "display (Miracast sink)" : "";
}

/*
 * A Wi-Fi Direct device in its Listen state answers probes with the
 * SSID "DIRECT-" and the Privacy bit but no RSN element; it is no
 * group yet, and one uses WPA2. Firmware before 2.7.18 called it WEP.
 */
function fixP2pListen(n)
{
    if (n.sec === "WEP" && n.ssid === "DIRECT-" && n.p2p && !(n.p2p[1] & 1))
        n.sec = "Wi-Fi Direct";

    return n;
}

// HP printers name their model in HP's element; not the serial
function printerText(n)
{
    return n.hp
        ? n.hp[0] + (n.hp[1] && !n.hp[0].includes(n.hp[1])
                         ? " (" + n.hp[1] + ")" : "")
        : "";
}

/*
 * MBO-OCE: AP capability bit 6 cellular data aware, the OCE
 * control bit 6 a non-OCE AP on the channel, the channels the AP
 * would rather clients avoid, and Association Disallowed with its
 * reason code.
 */
const MBO_DISALLOWED = {
    1: "unspecified reason",
    2: "maximum number of stations reached",
    3: "air interface overloaded",
    4: "authentication server overloaded",
    5: "signal too weak"
};

function mboText(n)
{
    const m = n.mbo;

    if (!m)
        return "";

    return [
        "MBO",
        m.cap & 0x40 ? "cellular data aware" : "",
        m.oce >= 0 ? "OCE" : "",
        m.oce >= 0 && (m.oce & 0x40) ? "non-OCE AP on the channel" : "",
        m.npc && m.npc.length ? "avoid channel " + m.npc.join(", ") : "",
        m.dis ? "no new associations" : ""
    ].filter(t => t).join(" \u00b7 ");
}

// Advertisement Protocol (108): what can be asked before joining
const ADV_PROTOCOLS = {
    0: "ANQP", 1: "MIH Information Service",
    2: "MIH Command and Event Services", 3: "EAS", 4: "RLQP",
    221: "vendor specific"
};

function advText(n)
{
    return (n.adv || []).map(id => ADV_PROTOCOLS[id] || "protocol " + id)
        .join(", ");
}

// "20 s", or "2 min 5 s" from a minute on
function secondsText(seconds)
{
    return seconds < 60 ? seconds + " s" : uptimeText(seconds);
}

/*
 * Quiet (40): [period, duration, offset], period in beacon
 * intervals, the others in TU. "Quiet 31 ms every 200 beacons
 * (≈ 20 s), 20 TU after the beacon"
 */
function quietText(n)
{
    if (!n.quiet)
        return "";

    const [period, duration, offset] = n.quiet;

    const ms = Math.round(duration * 1.024);

    const every = period
        ? "every " + period + " beacon" + (period === 1 ? "" : "s") +
          (n.bi ? " (\u2248 " + secondsText(Math.round(
              period * n.bi * 1.024 / 1000)) + ")" : "")
        : "once";

    return ms + " ms " + every + ", " + offset + " TU after the beacon";
}

/*
 * BSS Available Admission Capacity (67): a bitmask, bits 0 to 7
 * user priorities, 8 to 11 access categories, then one value per
 * set bit in units of 32 µs per second. Some APs (Aruba) put a
 * fixed value above one second there.
 */
const AC_NAMES = ["best effort", "background", "video", "voice"];

function aacText(n)
{
    const b = (n.aac || "").match(/../g);

    if (!b || b.length < 2)
        return "";

    const v = b.map(x => parseInt(x, 16));

    const mask = v[0] | (v[1] << 8);

    const parts = [];

    let pos = 2;

    for (let bit = 0; bit < 12 && pos + 1 < v.length; bit++)
    {
        if (!(mask & (1 << bit)))
            continue;

        parts.push([bit < 8 ? "UP" + bit : AC_NAMES[bit - 8],
                    v[pos] | (v[pos + 1] << 8)]);

        pos += 2;
    }

    // 31250 × 32 µs is the whole second
    const limited = parts.filter(([, raw]) => raw <= 31250);

    if (parts.length && !limited.length)
        return parts.map(([name]) => name).join(", ") +
               " \u2014 above 1 s/s, not limited";

    return parts.map(([name, raw]) => name + " " +
        (raw > 31250 ? "not limited"
                     : Math.round(raw * 32 / 1000) + " ms/s")).join(", ");
}

// Access categories that need admission control (WMM ACM bits)
function acmText(n)
{
    return n.acm > 0
        ? [3, 2, 0, 1].filter(i => n.acm & (1 << i))
              .map(i => AC_NAMES[i]).join(", ")
        : "";
}

// Top right of the AP and the station tooltip: BEST GUESS
/*
 * Drone Remote ID (ASTM F3411), decoded by the firmware: what the
 * drone broadcasts by law for anyone to read, the pilot's position
 * included. Of the serial number only its manufacturer code comes
 * along (ANSI/CTA-2063-A); 1581 is DJI's.
 */
const RID_UA_TYPES = ["drone", "aeroplane", "multirotor", "gyroplane",
    "VTOL", "ornithopter", "glider", "kite", "free balloon",
    "captive balloon", "airship", "parachute", "rocket",
    "tethered aircraft", "ground obstacle", "aircraft"];

const RID_STATUS = ["status undeclared", "on the ground", "airborne",
    "emergency", "Remote ID system failure"];

const RID_MAKERS = { "1581": "DJI" };

// Altitudes come as value / 2 - 1000 m, 0 meaning unknown
function ridMetres(raw)
{
    return raw ? raw / 2 - 1000 : null;
}

function ridMetresText(raw)
{
    const m = ridMetres(raw);

    return m === null ? "" : (Math.round(m * 10) / 10) + " m";
}

// A position on OpenStreetMap, the marker on it
function ridMapLink(lat, lon, label)
{
    if (!lat && !lon)
        return "";

    const y = (lat / 1e7).toFixed(6), x = (lon / 1e7).toFixed(6);

    return mapLink("https://www.openstreetmap.org/?mlat=" + y + "&mlon=" +
                   x + "#map=17/" + y + "/" + x, label) + " " + y + ", " + x;
}

function ridMaker(r)
{
    return RID_MAKERS[r.mk] || "";
}

function ridDeviceText(r)
{
    return "Drone" + (r.ua > 0 && r.ua !== 2 ? " (" + RID_UA_TYPES[r.ua] + ")"
                                            : "");
}

// "45 m above takeoff"
function ridHeightText(r)
{
    const h = ridMetresText(r.h);

    return h ? h + (r.hagl ? " above ground" : " above takeoff") : "";
}

// EU classification: category and class C0 to C6
function ridEuText(eu)
{
    if (!eu)
        return "";

    const cat = ["", "open", "specific", "certified"][eu >> 4] || "";
    const cls = (eu & 15) ? "class C" + ((eu & 15) - 1) : "";

    return [cat ? cat + " category" : "", cls].filter(x => x).join(", ");
}

function ridSpeedText(r)
{
    if (r.spd === undefined || r.spd < 0)
        return "";

    return (r.spd / 100).toFixed(1) + " m/s" +
        (r.trk !== undefined && r.trk <= 360 ? " towards " + r.trk + "\u00b0"
                                            : "") +
        (r.vs ? ", " + (r.vs > 0 ? "climbing " : "descending ") +
                (Math.abs(r.vs) / 100).toFixed(1) + " m/s" : "");
}

function ridRows(r)
{
    return [
        ["Status", r.st !== undefined ? RID_STATUS[r.st] || "status " + r.st
                                      : ""],
        ["Height", ridHeightText(r)],
        ["Altitude", [ridMetresText(r.ag) ? ridMetresText(r.ag) + " GNSS" : "",
                      ridMetresText(r.ab) ? ridMetresText(r.ab) +
                                            " barometric" : ""]
                         .filter(x => x).join(", ")],
        ["Speed", ridSpeedText(r)],
        ["Drone", ridMapLink(r.lat, r.lon, "map")],
        ["Pilot", ridMapLink(r.olat, r.olon, "map") +
            (ridMetresText(r.oalt) ? ", " + ridMetresText(r.oalt) +
                                     " altitude" : "")],
        ["Class", ridEuText(r.eu)],
        ["Self-ID", r.sid ? escapeHTML(r.sid) : ""],
        ["Report", r.ago !== undefined ? r.ago + " s ago" : ""]
    ];
}


function apMakerHeader(n)
{
    const m = apMakers(n);

    const rows = [];

    const makers = m.makers.slice();

    if (n.rid && ridMaker(n.rid) && !makers.includes(ridMaker(n.rid)))
        makers.push(ridMaker(n.rid));

    // A console that only says so through its own elements
    if (n.xbox && !makers.includes("Microsoft"))
        makers.push("Microsoft");

    // A car by its head unit's name, when nothing else names a maker
    const car = carHeadUnitOf(n);

    if (car && car.maker && !makers.length)
        makers.push(car.maker);

    if (makers.length)
        rows.push(["Manufacturer",
                   makers.map(escapeHTML).join(" \u00b7 ")]);

    if (m.chips.length)
        rows.push(["Chip", m.chips.map(escapeHTML).join(" / ")]);

    // A module made for cars, by the BSSID, on a vehicle only
    const module = CAR_MODULE_OUIS[(n.bssid || "").slice(0, 8).toUpperCase()];
    const iwCar = interworking(n);

    if (module && ((iwCar && iwCar.group === 10) || carHeadUnitOf(n)))
        rows.push(["Module", escapeHTML(module)]);

    // Venue group 10 from Interworking; the venue type is in the
    // SECURITY rows, it is not always set or not always right
    const iw = interworking(n);

    if (n.rid)
    {
        // What a drone says about itself, by law; details below
        rows.push(["Device", ridDeviceText(n.rid)]);
    }
    else if (iw && iw.group === 10)
    {
        // Retrofitted Android head units call themselves a bus:
        // "AndroidAP_5138", "AndroidAP_8126", vehicular type 3
        const retro = iw.vtype === 3 && /^AndroidAP_/.test(n.ssid || "");
        const adapter = carPlayAdapter(n);
        const extra = [retro ? "aftermarket head unit" : "",
                       adapter ? "wireless CarPlay adapter, " + adapter
                       : carPlay(n, true) ? "wireless CarPlay" : "",
                       androidAuto(n) ? "wireless Android Auto" : ""]
            .filter(Boolean);

        rows.push(["Device", "Vehicle" +
                   (extra.length ? " (" + extra.join(", ") + ")" : "")]);
    }
    else if (n.hp)
        rows.push(["Device", "Printer"]);
    else if (deviceTypeText(n))
    {
        const t = deviceTypeText(n);

        rows.push(["Device", escapeHTML(t[0].toUpperCase() + t.slice(1))]);
    }

    // Only a guess from what the AP sends, so it says so on top
    return rows.length
        ? "<div class='tipMaker'><div class='tipGuess'>BEST GUESS</div>" +
          rows.map(([k, v]) => "<div><span class='tipGuessKey'>" + k +
                               ":</span> " + v + "</div>").join("") +
          "</div>"
        : "";
}

/*
 * The IEEE block a vendor came from, when it is no plain OUI: the
 * firmware sends vblk 28 (MA-M) or 36 (MA-S, IAB). "MA-M F8:2B:E6:2",
 * the prefix with a BSSID's local bit cleared, as it was looked up.
 */
function vendorBlockText(mac, vblk)
{
    if ((vblk !== 28 && vblk !== 36) || !mac)
        return "";

    const hex = mac.replace(/:/g, "").toUpperCase();
    const base = (parseInt(hex.slice(0, 2), 16) & ~2)
        .toString(16).toUpperCase().padStart(2, "0") + hex.slice(2);

    return (vblk === 28 ? "MA-M " : "MA-S ") +
           base.slice(0, vblk / 4).match(/.{1,2}/g).join(":");
}

// The vendor and, from a small block, the block after it
function vendorWithBlock(name, mac, vblk)
{
    const block = vendorBlockText(mac, vblk);

    return escapeHTML(name) + (block ? " \u00b7 " + block : "");
}

// "8C:FD:F0 type 1, 4 Qualcomm (chip)", one line per OUI and meaning
function vendorOuiText(n)
{
    const lines = [];

    (n.voui || []).forEach(([oui, type, name]) =>
    {
        const key = parseInt(oui + type.toString(16).padStart(2, "0"), 16);

        const what = VENDOR_IE_NAMES[key] ||
            ((VENDOR_COMPAT_TYPES[oui] || []).includes(type)
                ? "" : WIFI_CHIP_OUIS[oui] ? "chip" : "");

        // Types with a name of their own (WMM, WPS ...) stay apart
        const same = !VENDOR_IE_NAMES[key] && lines.find(l =>
            l.oui === oui && l.name === name && l.what === what &&
            !l.named);

        if (same)
            same.types.push(type);
        else
            lines.push({oui, name, what, types: [type],
                        named: !!VENDOR_IE_NAMES[key]});
    });

    return lines.map(l => ouiColons(l.oui) + " type " + l.types.join(", ") +
        (l.name ? " " + escapeHTML(l.name) : "") +
        (l.what ? " (" + escapeHTML(l.what) + ")" : "")).join("<br>");
}


function networkTooltip(n)
{
    const f = networkCenterFreq(n);
    const w = networkWidthMHz(n);

    const join = list => list.filter(x => x).join(" \u00b7 ");

    // ---- header -----------------------------------------

    let html =
        apMakerHeader(n) +
        "<b>" + escapeHTML(ssidLabel(n)) + "</b>" +
        (n.mesh
            ? " <span style='color:#8fbf8f'>(802.11s Mesh ID, the " +
              "SSID element is empty)</span>"
            : "") +
        (n.resolved
            ? " <span style='color:#8fbf8f'>(hidden, name " +
              (n.owename
                  ? "taken from the OWE Transition element of " +
                    "its open partner BSS"
                  : "learned from a probe or association request") +
              ")</span>"
            : "") +
        "<br>" + n.bssid +
        (n.vendor ? " (" + vendorWithBlock(n.vendor, n.bssid, n.vblk) + ")"
                  : "") +
        (n.six
            ? "<br><span class='dim'>Not heard: 6 GHz, described in the " +
              "multi-link " + (n.six.from === 1 ? "association" : "probe") +
              " response of " +
              escapeHTML(apNameFor(n.six.via)) +
              (apNameFor(n.six.via) === n.six.via ? "" : " (" + n.six.via + ")") +
              ", link " + n.six.link + ", " + n.six.age + " s ago</span>"
            : n.absent
            ? "<br><span style='color:#d0a060'>Absent: not heard for " +
              timeSpanText(n.age) + ", shown as it was then</span>" +
              "<br>RSSI " + n.rssi + " dBm when last heard"
            : "<br>RSSI " + n.rssi + " dBm \u00b7 last seen " + n.age +
              " s ago") +
        (n.ntx ? "<br><span class='dim'>Nontransmitted BSSID " +
                 "(index " + n.ntx[1] + ") of the Multiple BSSID set of " +
                 escapeHTML(apNameFor(n.ntx[0])) +
                 (apNameFor(n.ntx[0]) === n.ntx[0] ? "" : " (" + n.ntx[0] + ")") +
                 ": no beacons of its own, a profile in those of that " +
                 "BSSID</span>" : "") +
        (n.apname ? "<br>AP name: " + escapeHTML(n.apname) : "") +
        (n.uuid ? "<br>UUID: " + escapeHTML(n.uuid) : "") +
        (n.vfw ? "<br>Firmware: " + escapeHTML(n.vfw) : "");

    // ---- drone ------------------------------------------

    if (n.rid)
        html += tipSection("REMOTE ID", ridRows(n.rid));

    /*
     * Two levels: what a quick look needs, in plain words, then the
     * notes, then the details by topic, folded (tipMoreOpen). What is
     * odd among the details has a note above, so the fold hides
     * figures, never a finding.
     */

    // ---- radio ------------------------------------------

    html += tipSection("RADIO", [
        ["Channel", n.channel + " · " + widthText(n) +
            (ehtWider(n) ? " for Wi-Fi 7, " + bandwidthText(n.bandwidth) +
                           " for older stations" : "") +
            " · " + Math.round(f - w / 2) + "–" +
            Math.round(f + w / 2) + " MHz" +
            // 80+80: the second segment as well
            (n.bandwidth === 8080 && n.center2
                ? " + " + (channelToFreq(n.center2) - 40) + "–" +
                  (channelToFreq(n.center2) + 40) + " MHz" : "") +
            // At 20 MHz the centre is the channel itself
            (ehtWider(n)
                ? " (centre channel " + n.eht[1] + ", " + f + " MHz)"
                : n.center !== n.channel
                ? " (centre channel " + n.center + ", " + f + " MHz)"
                : "")],
        ["Standard", join([
            stdText(n.std),
            modeList(n.modes) ? "announces " + modeList(n.modes) : "",
            n.nss ? n.nss + " spatial stream" + (n.nss > 1 ? "s" : "") : ""])],
        ["Ad-hoc", ibssText(n)],
        ["6 GHz", n.six ? sixDescribedText(n.six) : sixAnnouncedText(n)]
    ]);

    // ---- security ---------------------------------------

    const owePartner = n.owetrans
        ? (n.owessid ? escapeHTML(n.owessid)
                     : "<span class='dim'>hidden</span>") +
          " " + escapeHTML(n.owebssid)
        : "";

    // WPS goes on the security line: "WPS active, device “FBox”, …"
    const wps = [
        n.wps ? "active" : "",
        n.wpsname ? "device “" + escapeHTML(n.wpsname) + "”"
                  : "",
        wpsDeviceText(n) ? "“" + escapeHTML(wpsDeviceText(n)) +
                           "”" : ""].filter(x => x).join(", ");

    html += tipSection("SECURITY", [
        [null, join([
            escapeHTML(n.sec),
            n.akm ? "AKM " + escapeHTML(n.akm) : "",
            "cipher " + escapeHTML(cipherText(n)),
            "PMF " + pmfText(n),
            wps ? "WPS " + wps : ""])]
    ]);

    // ---- mesh -------------------------------------------

    if (n.mesh)
    {
        html += tipSection("MESH", [
            ["Peering", n.meshpeers + " peering" +
                (n.meshpeers === 1 ? "" : "s") +
                (n.meshgate ? ", mesh gate" : "") +
                (n.meshaccept ? ", accepting peers"
                              : ", not accepting peers") +
                (n.meshfwd ? ", forwarding" : "")],
            ["Path", meshPathText(n.meshpath) +
                " · metric " + meshMetricText(n.meshmetric) +
                " · auth " + meshAuthText(n.meshauth)]
        ]);
    }

    // ---- roaming, multi-link: what is there -------------

    html += tipSection("ROAMING", [
        [null, join([
            n.k ? "802.11k" : "",
            n.v || n.wnm ? "802.11v" : "",
            ftText(n) ? "802.11r" : "",
            mboText(n) ? "MBO" : "",
            ftmRangingText(n) ? "FTM" : ""])]
    ]);

    if (n.mld)
    {
        html += tipSection("MULTI-LINK", [
            ["AP MLD", n.mld +
                (n.mlolink >= 0 ? ", this is link " + n.mlolink : "") +
                linksAtOnceText(n)],
            ["Links", mldLinksText(n)]
        ]);
    }

    // ---- power ------------------------------------------

    const power = [];
    const tpeLines = [];

    if (n.cc)
        power.push("Country " + escapeHTML(n.cc));

    (n.tpe || []).forEach(t =>
    {
        const flat = tpeFlatEirp(t);

        if (flat !== null && flat >= 18)
            power.push("TPE " + flat + " dBm" +
                       (((t[0] >> 3) & 7) === 2 ? " (client)" : ""));
        else
            tpeLines.push(tpeText(t));
    });

    if (n.pwrc !== undefined)
        power.push("power constraint " + n.pwrc + " dB");

    if (n.tpc !== undefined)
        power.push("TPC " + n.tpc + " dBm");

    html += tipSection("POWER", [[null, join(power)]]);

    // ---- load -------------------------------------------

    html += tipSection("LOAD", [
        [null, join([
            n.clients + " station" + (n.clients === 1 ? "" : "s") +
                " observed",
            n.sta >= 0
                ? "BSS Load " + n.sta + " stations" +
                  (n.util >= 0 ? ", " + n.util + " % channel utilisation" +
                                 loadOverText(n) : "")
                : "no BSS load element",
            loadAvgText(n),
            "beacon " + n.bi + " TU (" + (n.bi * 1.024).toFixed(0) + " ms)" +
                (n.dtim ? ", DTIM " + dtimText(n) : "")])]
    ]);

    // ---- configuration changes ---------------------------

    html += configChangeSection(n);

    // ---- notes, then the details ------------------------

    html += tipNotes(networkNotes(n));

    // [title, rows] of each group, folded under one bar
    const more = [];

    more.push(["CAPABILITIES", [
        ["PHY", join([
            n.std === 5 ? vhtCapText(n, false) : "",
            heCapText(n), ehtCapText(n),
            (n.heop || 0) & 2 ? "co-hosted BSS (Multiple BSSID)" : ""])],
        ["Punctured", puncturedText(n)],
        ["TWT", twtText(n)],
        ["Basic rates", basicRateText(n)],
        ["Operating mode", omnText(n)],
        ["ERP", erpText(n.erp)],
        ["HT protection", htProtText(n)]
    ]]);

    more.push(["AIRTIME", [
        ["BSS colour", bssColorText(n)],
        ["Spatial reuse", escapeHTML(srText(n))],
        ["WMM", wmmText(n)],
        ["QoS Mgmt", wfaCapaText(n.wfacapa)],
        ["Admission", aacText(n)],
        ["Extended", xloadText(n)],
        ["Beacon gaps", beaconGapText(n)],
        ["Max idle", maxIdleText(n.maxidle)],
        ["Quiet", quietText(n)]
    ]]);

    more.push(["SECURITY", [
        ["Also", join([
            n.preauth ? "pre-authentication" : "",
            n.hs20 ? "Hotspot 2.0" : "",
            n.bprot ? "beacon protection" : "",
            n.h2eonly ? "SAE hash-to-element only" : "",
            n.ocvc ? "operating channel validation (OCV)" : "",
            n.extkey ? "extended key ID" : ""])],
        ["Override", escapeHTML(overrideText(n))],
        ["Interworking", escapeHTML(join([iwText(n), advText(n)]))],
        ["OWE transition", owePartner]
    ]]);

    more.push(["ROAMING", [
        ["11k", n.k ? (rrmText(n.rrm || 0) || "announced") : ""],
        ["11v", n.v || n.wnm
            ? (wnmText(n.wnm || 0) || "announced") : ""],
        ["11r", ftText(n)],
        ["MBO", escapeHTML(mboText(n))],
        ["Pilot", n.mpt === undefined ? ""
            : n.mpt ? "measurement pilot every " + n.mpt + " TU"
                    : "measurement pilot: none (interval 0)"]
    ]]);

    more.push(["FTM", [
        ["Ranging", ftmRangingText(n)],
        ["Granted", n.ftmpar ? ftmParamText(n.ftmpar) : ""],
        ["Position", n.ftmlci ? lciText(n.ftmlci) + " (LCI, as configured)" : ""],
        ["Address", n.ftmciv ? civicText(n.ftmciv) + " (Location Civic)" : ""]
    ]]);

    if (n.mld)
    {
        more.push(["MULTI-LINK", [
            ["EML", emlText(n)],
            ["MLD", mldCapText(n, true)],
            ["TTLM", escapeHTML(ttlmText(n))]
        ]]);
    }

    more.push(["POWER", tpeLines.map(l => ["Envelope", l])]);

    more.push(["DEVICE", [
        ["Vendor IEs", vendorOuiText(n)],
        ["Multiple BSSID", escapeHTML(mbssidText(n))],
        ["Members", ibssMembersText(n)],
        ["NAN", nanText(n)],
        ["Camera kit", n.camkit ? escapeHTML(camKitText(n.camkit)) : ""],
        ["Apple accessory", escapeHTML(appleAccText(n))],
        ["Multi-band", escapeHTML(multiBandText(n))],
        ["Wi-Fi Direct", escapeHTML(p2pText(n))],
        ["Printer", escapeHTML(printerText(n))]
    ]]);

    more.push(["TIME", [
        ["Up", tsfUpText(n)],
        ["Clock", apClockText(n)],
        ["Zone", n.aptz ? escapeHTML(n.aptz) : ""],
        ["Absent", absencesText(n)],
        ["Heard", timelineTipHtml(n)]
    ]]);

    // A 6 GHz BSS was never heard: it has descriptions, no frames
    more.push(["CAPTURE", [
        [null, n.six
            ? join([n.beacons + " multi-link response" +
                        (n.beacons === 1 ? "" : "s") + " describing it",
                    "known for " + timeSpanText(n.seen) +
                        (n.six.via ? " " + tipPcapLink(n.six.via,
                                                       n.six.from) : "")])
            : join([
            n.beacons + " beacon" + (n.beacons === 1 ? "" : "s"),
            "known for " + timeSpanText(n.seen),
            n.since !== undefined && n.seen - n.since >= 60
                ? "heard again for " + timeSpanText(n.since) : "",
            (n.pcapb ? "latest beacon held" : "no beacon held") +
                (n.pcapf ? ", " + n.pcapf + " further frame" +
                           (n.pcapf === 1 ? "" : "s") : "") +
                (n.pcapb || n.pcapf ? " " + tipPcapLink(n.bssid) : "")])]
    ]]);

    html += tipMore(more);

    // The details, beside which a pinned tooltip offers its graphs;
    // a 6 GHz BSS has none, the sensor never hears it
    return "<div class='tipDetails' data-bssid='" + n.bssid + "'" +
           (n.six ? " data-six='1'" : "") +
           (n.bvn ? " data-bvn='" + n.bvn + "'" : "") + ">" + html +
           "</div>";
}


/*
 * Names are cached by BSSID.
 *
 * The networks list is a snapshot of what is currently within
 * the timeout, and an AP can fall out of it briefly while the
 * sweep is on other channels. Without the cache the stations
 * view would fall back to the raw BSSID for a few seconds
 * even though the name was just known.
 */
const apNameCache = {};


// Names that came from a station rather than from a beacon
const apNameFromStation = {};


function rememberApNames()
{
    networks.forEach(n =>
    {
        if (n.ssid && n.ssid !== "<hidden>")
        {
            apNameCache[n.bssid] = n.ssid;

            // The beacon came after the station's guess
            delete apNameFromStation[n.bssid];
        }
    });
}


function rememberStationApNames(list)
{
    (list || stations).forEach(c =>
    {
        if (!c.apssid)
            return;

        // A beacon name always wins over an inferred one
        if (!apNameCache[c.bssid])
        {
            apNameCache[c.bssid] = c.apssid;
            apNameFromStation[c.bssid] = true;
        }
    });
}


function apForBSSID(bssid)
{
    return networks.find(n => n.bssid === bssid);
}


// Name for a BSSID, falling back to the cache and finally to
// the BSSID itself
function apNameFor(bssid)
{
    const ap = apForBSSID(bssid);

    if (ap && ap.ssid && ap.ssid !== "<hidden>")
        return ap.ssid;

    if (apNameCache[bssid])
        return apNameCache[bssid];

    if (ap && ap.ssid)
        return ap.ssid;

    return bssid;
}


function capsText(c)
{
    const parts = [];

    if (c.std)
        parts.push(stdShort(c.std));

    if (c.nss)
        parts.push(c.nss + "SS");

    // What the station can do, not the width of its current
    // channel; 320 MHz for instance is only possible in 6 GHz
    if (c.width)
        parts.push("up to " + c.width + " MHz" + (c.w8080 ? ", also 80+80" : ""));

    return parts.length ? parts.join(" | ") : "-";
}


/*
 * RM Enabled Capabilities, 802.11-2020 table 9-191, bit by bit.
 * The firmware passes the five octets on as one number.
 */
const RRM_BITS = [
    [0,  "link measurement"],
    [1,  "neighbor report"],
    [2,  "parallel measurements"],
    [3,  "repeated measurements"],
    [4,  "beacon passive"],
    [5,  "beacon active"],
    [6,  "beacon table"],
    [7,  "beacon reporting conditions"],
    [8,  "frame measurement"],
    [9,  "channel load"],
    [10, "noise histogram"],
    [11, "statistics"],
    [12, "LCI"],
    [13, "LCI azimuth"],
    [14, "transmit stream/category"],
    [15, "triggered transmit stream/category"],
    [16, "AP channel report"],
    [17, "RM MIB"],
    [28, "neighbor report TSF offset"],
    [29, "RCPI"],
    [30, "RSNI"],
    [31, "BSS average access delay"],
    [32, "BSS available admission capacity"],
    [33, "antenna"],
    [34, "FTM range report"],
    [35, "civic location"]
];

// The order the firmware packs them in, see wnmCapsOf()
const WNM_BITS = [
    "BSS transition management", "WNM sleep", "TIM broadcast", "proxy ARP",
    "FMS", "TFS", "DMS", "WNM notification",
    "FTM responder", "FTM initiator"
];

function rrmText(bits)
{
    // 40 bits do not fit the 32 bit operators, so divide instead
    const names = RRM_BITS
        .filter(b => Math.floor(bits / 2 ** b[0]) % 2 === 1)
        .map(b => b[1]);

    return names.length ? names.join(", ") : "";
}

function wnmText(mask)
{
    const names = WNM_BITS.filter((name, i) => mask & (1 << i));

    return names.length ? names.join(", ") : "";
}

/*
 * Multi-Link (802.11be). The firmware passes the raw fields of
 * the Basic Multi-Link element; the codings are those of the
 * EML Capabilities and MLD Capabilities subfields.
 */
function microsText(us)
{
    return us >= 1000 ? (us / 1000) + " ms" : us + " \u00b5s";
}

function emlText(x)
{
    if (!(x.mlof & 1))
        return "";

    const eml = x.eml;

    const parts = [];

    if (eml & 0x0001)
    {
        const padding    = [0, 32, 64, 128, 256][(eml >> 1) & 7];
        const transition = [0, 16, 32, 64, 128, 256][(eml >> 4) & 7];

        parts.push("EMLSR (padding " +
                   (padding === undefined ? "?" : microsText(padding)) +
                   ", transition " +
                   (transition === undefined ? "?" : microsText(transition)) +
                   ")");
    }
    else
    {
        parts.push("no EMLSR");
    }

    if (eml & 0x0080)
    {
        const delay = [0, 32, 64, 128, 256][(eml >> 8) & 7];

        parts.push("EMLMR (delay " +
                   (delay === undefined ? "?" : microsText(delay)) + ")");
    }
    else
    {
        parts.push("no EMLMR");
    }

    // 0 = none, then 128 us doubling up to 64 TU
    const timeout = (eml >> 11) & 0x0F;

    if (timeout)
        parts.push("transition timeout " +
                   microsText(timeout <= 10 ? 2 ** (timeout + 6) : 0));

    return parts.join(", ");
}

function mldCapText(x, ap)
{
    if (!(x.mlof & 2))
        return "";

    const cap = x.mldcap;

    const parts = [];

    // Bits 7-11: for an AP MLD its type, 1 an NSTR mobile AP MLD,
    // for a station the frequency separation it needs for STR
    if (ap && nstrMobileAp(x))
        parts.push("NSTR mobile AP MLD: cannot send on one link while " +
                   "receiving on the other, typically a phone's hotspot; " +
                   "beacons only on its primary link");

    const ttlm = (cap >> 5) & 3;

    parts.push("TID-to-link mapping: " +
               ["not supported", "all TIDs to one link set",
                "reserved", "per TID"][ttlm]);

    if (cap & 0x0010) parts.push("SRS");
    if (cap & 0x1000) parts.push("AAR");
    if (cap & 0x2000) parts.push("link reconfiguration");
    if (cap & 0x4000) parts.push("aligned TWT");

    // Linux stations send 0 here even when they use every link at
    // once (ath12k with 5 + 6 GHz both active), so for a station the
    // field is only a detail, not "one link at a time"
    if (!ap && mldMaxLinks(x) === 1)
        parts.push("max simultaneous links 1 (field 0, Linux " +
                   "stations send 0 even when using every link)");

    return parts.join(", ");
}

/*
 * The link IDs of an AP MLD as far as known: its APs in the table
 * and the links the RNR of one of them places in its own MLD.
 */
function mldLinkIds(n)
{
    const ids = new Set();
    const aps = networks.filter(o => o.mld === n.mld);

    aps.forEach(o => { if (o.mlolink >= 0) ids.add(o.mlolink); });

    sixGhzList.forEach(e => (e.reps || []).forEach(r =>
    {
        const m = sixMldOfRep(r);

        if (m && m.id === 0 && aps.some(o => o.bssid === r[0]))
            ids.add(m.link);
    }));

    return [...ids].sort((a, b) => a - b);
}

// "link 2 (6 GHz)": the band where the table knows it
function mldLinkName(n, link)
{
    const ap = networks.find(o => o.mld === n.mld && o.mlolink === link);

    if (ap)
        return "link " + link + " (" + bandOfChannel(ap.channel) + ")";

    const six = sixGhzList.some(e => (e.reps || []).some(r =>
    {
        const m = sixMldOfRep(r);

        return m && m.id === 0 && m.link === link &&
               networks.some(o => o.mld === n.mld && o.bssid === r[0]);
    }));

    return "link " + link + (six ? " (6 GHz)" : "");
}

/*
 * The absences of a BSS ([seconds ago last heard, seconds ago back]),
 * as times on the sensor's clock: [off, on] epoch seconds. The
 * browser's clock counts back, so the sensor needs none.
 */
function absences(n)
{
    const now = Date.now() / 1000;

    return (n.abs || []).map(([off, on]) => [now - off, now - on]);
}

// "12-07 23:02 – 12-08 06:01", local time of the sensor
function absenceText([off, on])
{
    const t = e => deviceTimeText(Math.round(e)).slice(5, 16);
    const a = t(off), b = t(on);

    return a + " \u2013 " + (a.slice(0, 5) === b.slice(0, 5) ? b.slice(6) : b);
}

// ==========================================================
// Timeline
// ==========================================================

/*
 * Which minutes a BSS was heard in, from /api/timeline: per network a
 * bit per minute over the last 24 h, per channel whether the sweep
 * listened there. Green heard, red listened to but not heard, grey
 * neither (another channel swept, BLE mode, before it was first
 * heard, before the restart). Fetched on its own, not with the poll:
 * the whole table at most once a minute while the column is shown,
 * one BSS when its tooltip asks.
 */
let timeline = new Map();       // bssid -> {at, n, ch, known, bits, chans}
let timelineAllAt = 0;
let timelineLoading = false;
let timelineImages = new Map();
let timelineAsked = new Map();  // bssid -> when its tooltip asked

const TIMELINE_COLUMN = 120;    // minutes in the column, 1 px each
const TIMELINE_STALE  = 60000;

function timelineBytes(text)
{
    return Uint8Array.from(atob(text), c => c.charCodeAt(0));
}

async function loadTimeline(bssid)
{
    if (snapshotView || timelineLoading)
        return;

    timelineLoading = true;

    try
    {
        const response = await api("/api/timeline" +
                                   (bssid ? "?b=" + bssid : ""),
            { cache: "no-store", signal: timeoutSignal(6000) });
        const d = await response.json();
        const at = Date.now();

        // Each network with the channel rows of its own answer: rows of
        // another minute would not line up
        const chans = {};

        Object.keys(d.ch || {}).forEach(c => chans[c] = timelineBytes(d.ch[c]));

        if (!bssid)
            timeline = new Map();

        (d.nets || []).forEach(e => timeline.set(e.b, {
            at: at, n: d.minutes, ch: e.ch, known: e.known,
            bits: timelineBytes(e.t), chans: chans }));

        if (!bssid)
            timelineAllAt = at;

        timelineImages = new Map();
    }
    catch (e)
    {
        // Older firmware or no answer: the column stays empty
        if (!bssid)
            timelineAllAt = Date.now();
    }
    finally
    {
        timelineLoading = false;
    }

    // The column follows with the next poll's table; a tooltip open
    // meanwhile gets its row in place, a pinned one is not redrawn
    document.querySelectorAll("#tip .tlWait").forEach(el =>
    {
        if (timeline.has(el.dataset.b))
            el.outerHTML = timelineTipText(el.dataset.b);
    });
}

function timelineFresh(bssid)
{
    const e = timeline.get(bssid);

    return e && Date.now() - e.at < TIMELINE_STALE ? e : null;
}

// 0 no data, 1 heard, 2 listened to and not heard; oldest first
function timelineStates(bssid)
{
    const e = timeline.get(bssid);

    if (!e)
        return null;

    const bit = (b, k) => (b[k >> 3] >> (k & 7)) & 1;
    const rows = Object.keys(e.chans)
        .filter(c => Number(c) === e.ch ||
                     (e.ch <= 14 && Number(c) <= 14 &&
                      Math.abs(Number(c) - e.ch) <= 2))
        .map(c => e.chans[c]);
    const out = new Uint8Array(e.n);

    for (let k = 0; k < e.n; k++)
    {
        const ago = e.n - 1 - k;

        if (ago > e.known)
            continue;

        if (bit(e.bits, k))
            out[k] = 1;
        // The minute under way is not over yet
        else if (ago > 0 && rows.some(r => bit(r, k)))
            out[k] = 2;
    }

    return out;
}

// Minutes listened to and not heard among the last span
function timelineMissed(bssid, span)
{
    const st = timelineStates(bssid);

    return st ? st.slice(-span).filter(x => x === 2).length : -1;
}

function timelineImage(bssid, span)
{
    const key = bssid + "|" + span;

    if (timelineImages.has(key))
        return timelineImages.get(key);

    const st = timelineStates(bssid);

    if (!st)
        return null;

    const canvas = document.createElement("canvas");

    canvas.width  = span;
    canvas.height = 1;

    const ctx = canvas.getContext("2d");
    const colours = ["#3a3a3a", "#3cb44b", "#d0453a"];
    const part = st.slice(-span);

    part.forEach((x, k) =>
    {
        ctx.fillStyle = colours[x];
        ctx.fillRect(k + span - part.length, 0, 1, 1);
    });

    const url = canvas.toDataURL();

    timelineImages.set(key, url);

    return url;
}

function timelineCellHtml(n)
{
    if (snapshotView)
        return "<span class='dim'>-</span>";

    if (Date.now() - timelineAllAt > TIMELINE_STALE)
        setTimeout(() => loadTimeline(), 0);

    const url = timelineImage(n.bssid, TIMELINE_COLUMN);

    return url
        ? "<img class='tlBar' alt='' src='" + url + "'>"
        : "<span class='dim'>-</span>";
}

// The TIME row of the tooltip: the last 24 h and what they add up to
function timelineTipHtml(n)
{
    if (snapshotView || n.six)
        return "";

    const e = timelineFresh(n.bssid);

    if (!e)
    {
        // Once a minute at most, also when the answer lacks it
        if (!(Date.now() - (timelineAsked.get(n.bssid) || 0) < TIMELINE_STALE))
        {
            timelineAsked.set(n.bssid, Date.now());
            setTimeout(() => loadTimeline(n.bssid), 0);
        }

        return timeline.has(n.bssid)
            ? timelineTipText(n.bssid)
            : "<span class='dim tlWait' data-b='" + n.bssid +
              "'>loading…</span>";
    }

    return timelineTipText(n.bssid);
}

function timelineTipText(bssid)
{
    const st = timelineStates(bssid);
    const heard  = st.filter(x => x === 1).length;
    const missed = st.filter(x => x === 2).length;

    return "<img class='tlBar day' alt='' src='" +
           timelineImage(bssid, st.length) + "'><br>" +
           "last 24 h: heard in " + heard + " min, not heard in " +
           missed + " min the sweep listened " +
           "<span class='dim'>(grey: no data)</span>";
}

function absencesText(n)
{
    const list = absences(n);

    return list.length
        ? list.map(absenceText).join(", ") +
          " <span class='dim'>(not heard 5 min or longer)</span>"
        : "";
}

/*
 * Off at the same time of day more than once: [off, on] minutes of
 * the day of the latest absence and how many absences on other days
 * match it within 15 min at both ends, or null
 */
function absenceSchedule(n)
{
    const list = absences(n);

    if (list.length < 2)
        return null;

    const min = e => { const t = deviceTimeText(Math.round(e));
                       return Number(t.slice(11, 13)) * 60 +
                              Number(t.slice(14, 16)); };
    const day = e => deviceTimeText(Math.round(e)).slice(0, 10);
    const near = (a, b) => Math.min(Math.abs(a - b),
                                    1440 - Math.abs(a - b)) <= 15;

    const last = list[list.length - 1];
    const same = list.filter(x => near(min(x[0]), min(last[0])) &&
                                  near(min(x[1]), min(last[1])));
    const days = new Set(same.map(x => day(x[0])));

    return days.size >= 2
        ? { off: min(last[0]), on: min(last[1]), times: same.length }
        : null;
}

/*
 * Seconds as 42 s, 9 min 40 s, 2 h 5 min or 3 d 4 h; short leaves
 * out the second unit (9 min), for a table column
 */
function timeSpanText(s, short)
{
    if (!(s >= 60))
        return s + " s";

    const u = s < 3600 ? [Math.floor(s / 60), "min", s % 60, "s"]
            : s < 86400 ? [Math.floor(s / 3600), "h",
                           Math.floor(s % 3600 / 60), "min"]
            : [Math.floor(s / 86400), "d", Math.floor(s % 86400 / 3600), "h"];

    return u[0] + " " + u[1] + (!short && u[2] ? " " + u[2] + " " + u[3]
                                               : "");
}

/*
 * The Age column: seconds while a BSS is live (it ages out after
 * 120 s); from four digits on, an absent one's, in the unit of Known
 * (17 min, 3 h, 2 d)
 */
function ageCellText(s)
{
    return s >= 1000 ? timeSpanText(s, true) : s + " s";
}

// 900 ms, 3.2 s, 9 min 40 s, 2 h 5 min
function spanText(ms)
{
    if (ms < 1000)
        return ms + " ms";

    const s = ms / 1000;

    if (s < 60)
        return (Math.round(s * 10) / 10) + " s";

    if (s < 3600)
        return Math.floor(s / 60) + " min" +
               (Math.round(s % 60) ? " " + Math.round(s % 60) + " s" : "");

    return Math.floor(s / 3600) + " h" +
           (Math.floor(s % 3600 / 60) ? " " + Math.floor(s % 3600 / 60) +
                                        " min" : "");
}

/*
 * Advertised TID-to-link mapping (ttlm): [[control, links, split, ms
 * to the switch or -1, ms of duration (left) or -1], ...]. Control
 * bits 0-1 direction (0 downlink, 1 uplink, 2 both), bit 2 back to
 * the default mapping. The links none of the TIDs is on are off.
 */
function ttlmOffLinks(n, t)
{
    return t[0] & 4 ? [] : mldLinkIds(n).filter(l => !(t[1] & (1 << l)));
}

function ttlmText(n)
{
    return (n.ttlm || []).map(t =>
    {
        const off = ttlmOffLinks(n, t);
        const on = [];

        for (let i = 0; i < 16; i++)
            if (t[1] & (1 << i))
                on.push(i);

        const what = t[0] & 4
            ? "back to the default mapping (all links)"
            : "TIDs on link" + (on.length === 1 ? " " : "s ") +
              (on.join(", ") || "none") +
              (off.length ? " (" + off.map(l => mldLinkName(n, l))
                                      .join(", ") + " off)" : "") +
              (t[2] ? ", differing per TID" : "") +
              (["; downlink only", "; uplink only", "", ""][t[0] & 3]);

        const when = t[3] >= 0 ? ", from in " + spanText(t[3]) +
                                 (t[4] >= 0 ? " for " + spanText(t[4]) : "")
                   : t[4] >= 0 ? ", " + spanText(t[4]) + " left"
                   : "";

        return what + when;
    }).join(" \u00b7 ");
}

/*
 * A Multiple BSSID set: the transmitted BSSID lists the others its
 * beacons carry (unfolded into rows of their own, see ntx), a
 * nontransmitted one names its transmitted BSSID and index
 */
function mbssidText(n)
{
    if (n.ntx)
        return "nontransmitted, index " + n.ntx[1] + " of " +
               apNameFor(n.ntx[0]) +
               (apNameFor(n.ntx[0]) === n.ntx[0] ? "" : " (" + n.ntx[0] + ")");

    if (!n.mbssid)
        return "";

    const members = networks.filter(o => o.ntx && o.ntx[0] === n.bssid)
        .sort((a, b) => a.ntx[1] - b.ntx[1])
        .map(o => (o.ssid || "<hidden>") + " (" + o.bssid + ", index " +
                  o.ntx[1] + ")");

    return "transmitted BSSID" +
        (members.length ? "; in its beacons also " + members.join(", ")
                        : "; the others not heard yet");
}

// AP MLD Type Indication 1 in the MLD Capabilities, bits 7-11
function nstrMobileAp(x)
{
    return !!(x.mlof & 2) && ((x.mldcap >> 7) & 0x1F) === 1;
}

// ", up to 2 links at once", or one at a time (EMLSR with one radio)
function linksAtOnceText(x)
{
    const k = mldMaxLinks(x);

    return !k ? "" : k === 1 ? ", one link at a time"
                             : ", up to " + k + " links at once";
}

// Up to how many links at once; the field counts one less
function mldMaxLinks(x)
{
    return (x.mlof & 2) ? (x.mldcap & 0x0F) + 1 : 0;
}

/*
 * The links of a station's multi-link request: first the one the
 * request came in on (its link ID is the AP's), then one per
 * per-STA profile with band, widest channel and address as far as
 * the profile gives them.
 */
function mloLinkList(c, ap)
{
    const macs = {};

    (c.mlomacs || []).forEach(l => macs[l.link] = l.mac);

    return [{ link: ap && ap.mlolink >= 0 ? ap.mlolink : -1,
              band: c.mloband, width: 0, mac: "", nstr: 0, req: true }]
        .concat(c.mloprof.map(p => ({
            link: p.link, band: p.band, width: p.width,
            mac: macs[p.link] || "", nstr: p.nstr, req: false })));
}

// 2, 5, 6 as the firmware sends it; 0 = the profile does not say
function bandName(b)
{
    return b ? (b === 2 ? "2.4" : b) + " GHz" : "";
}

// "6 GHz · link 2 · up to 160 MHz · 02:00:00:00:02:02"
function mloLinkText(l)
{
    return [bandName(l.band) || "band not given",
            l.link >= 0 ? "link " + l.link : "",
            l.req ? "association link" : "",
            l.width ? "up to " + l.width + " MHz" : "",
            l.mac].filter(Boolean).join(" \u00b7 ");
}

/*
 * Link pairs that cannot send on one while receiving on the other
 * (NSTR), by band: "5 + 6 GHz". A bit for a link no profile
 * describes is the association link. Several links, none flagged
 * and no EMLSR: every pair sends and receives at once (STR).
 */
function nstrText(links, c)
{
    const pairs = [];

    const name = l => bandName(l.band) || "link " + l.link;

    links.filter(l => !l.req).forEach(l =>
    {
        for (let n = 0; n < 16; n++)
        {
            if (!(l.nstr & (1 << n)))
                continue;

            const other = links.find(o => !o.req && o.link === n) ||
                          links[0];

            const pair = [name(l), name(other)].sort()
                .join(" + ").replace(/ GHz \+/, " +");

            if (!pairs.includes(pair))
                pairs.push(pair);
        }
    });

    if (pairs.length)
        return pairs.join(", ") + ", not sending on one while " +
               "receiving on the other";

    return c && links.length > 1 && !(c.eml & 1)
        ? "none, all link pairs STR"
        : "";
}

function bandOfChannel(ch)
{
    return isBand24(ch) ? "2.4 GHz" : "5 GHz";
}

/*
 * Multi-band (158), [band ID, operating class, channel, BSSID,
 * beacon interval]: a BSS of the same AP on another band, which a
 * station can move to by Fast Session Transfer. "60 GHz (802.11ad):
 * channel 2 (60.48 GHz), BSSID …, beacon 100 TU"
 */
const MULTI_BANDS = {
    0: "TV white spaces", 1: "sub-1 GHz", 2: "2.4 GHz", 3: "3.6 GHz",
    4: "5 GHz", 5: "60 GHz (802.11ad)", 6: "45 GHz", 7: "6 GHz"
};

function multiBandText(n)
{
    if (!n.mband)
        return "";

    const [band, , channel, bssid, interval] = n.mband;

    // 60 GHz channels are 2.16 GHz wide from 58.32 GHz on
    const centre = band === 5 && channel >= 1 && channel <= 8
        ? " (" + (56.16 + 2.16 * channel).toFixed(2) + " GHz)" : "";

    return (MULTI_BANDS[band] || "band " + band) + ": channel " +
           channel + centre + ", BSSID " + bssid +
           (interval ? ", beacon " + interval + " TU" : "");
}

/*
 * The 6 GHz BSSs this AP announces in its Reduced Neighbor Report,
 * one line each; the sensor cannot tune there, so they are only
 * announced, never heard.
 */
/*
 * What a Multi-Link probe or association response said of a 6 GHz
 * link (e.prof), which only its own beacons carry otherwise: width,
 * load, power, country. "" without one.
 */
function sixProfileText(e)
{
    const p = e.prof;

    if (!p)
        return "";

    return [
        p.width ? p.width + " MHz" + (p.centre ? " (centre " + p.centre + ")"
                                               : "") : "",
        p.punct ? puncturedText({eht: [p.width, p.centre, p.punct]}) : "",
        p.util >= 0 ? "BSS Load " + p.sta + " station" +
                      (p.sta === 1 ? "" : "s") + ", " + p.util +
                      " % channel utilisation" : "",
        (p.tpe || []).length ? "TPE " + p.tpe.map(tpeText).join(", ") : "",
        p.cc ? "country " + escapeHTML(p.cc) : "",
        p.bi ? "beacon " + p.bi + " TU" : "",
        "from the multi-link " +
            (p.from === 1 ? "association" : "probe") + " response of " +
            p.via + ", link " + p.link + ", " + p.age + " s ago"
    ].filter(x => x).join(" \u00b7 ");
}

/*
 * The 6 GHz Operation Information of a link described by a
 * Multi-Link response (e.prof): the regulatory AP type in bits 3-5
 * of its control octet, duplicate beacons in bit 2, minimum rate.
 */
const SIX_AP_TYPES = ["indoor AP (LPI)", "standard power AP",
                      "very low power AP", "indoor enabled AP",
                      "indoor standard power AP"];

function sixOperationText(p)
{
    if (!p || !p.primary)
        return "";

    const type = (p.ctrl >> 3) & 7;

    return [SIX_AP_TYPES[type] || "AP type " + type,
            p.ctrl & 4 ? "beacons duplicated in every 20 MHz" : "",
            p.minrate ? "minimum rate " + p.minrate + " Mbit/s" : ""]
        .filter(x => x).join(" \u00b7 ");
}

/*
 * The 6 GHz row of a described BSS's tooltip: its operation, then
 * who announces it in a Reduced Neighbor Report and the transmit PSD
 * given there, which the 6 GHz list's own tooltip had.
 */
function sixDescribedText(p)
{
    const e = p.entry;

    return [sixOperationText(p),
            e ? "announced by " + sixReporters(e).map(r =>
                    (r.name ? escapeHTML(r.name) + " (" + r.bssid + ")"
                            : r.bssid) +
                    (r.ch ? ", " + bandOfChannel(r.ch) + " ch " + r.ch : ""))
                    .join("; ") : "",
            e && e.psd !== 127 ? "transmit PSD " + (e.psd / 2) +
                                 " dBm/MHz (RNR)" : ""]
        .filter(x => x).join("<br>");
}

function sixAnnouncedText(n)
{
    return sixGhzList
        .filter(e => sixAnnouncedBy(e, n.bssid))
        .sort((a, b) => a.ch - b.ch)
        .map(e => [
            "ch " + e.ch,
            e.width ? e.width + " MHz" : "",
            e.bssid,
            e.colocated ? "co-located" : "",
            e.same ? "same SSID"
            : e.ssid ? "SSID \u201c" + escapeHTML(e.ssid) + "\u201d"
            : "other SSID" + (e.shortssid
                ? " (short SSID 0x" + (e.shortssid >>> 0).toString(16)
                      .toUpperCase().padStart(8, "0") + ", unknown)" : ""),
            e.prof ? "" : "announced only"
        ].filter(x => x).join(" \u00b7 ") +
            (e.prof ? "<br>" + sixProfileText(e) : ""))
        .join("<br>");
}

/*
 * Every link of an AP MLD this sensor knows of: the BSSIDs heard
 * with the same MLD address, plus 6 GHz BSSs that one of them
 * announces in its Reduced Neighbor Report under the same SSID.
 */
function mldLinksText(n)
{
    const links = networks
        .filter(o => o.mld === n.mld)
        .sort((a, b) => (a.mlolink - b.mlolink) || (a.channel - b.channel))
        .map(o =>
            bandOfChannel(o.channel) + " ch " + o.channel +
            (o.mlolink >= 0 ? " (link " + o.mlolink + ")" : "") +
            (o.bssid === n.bssid ? " this one" : " " + o.bssid));

    const bssids = networks.filter(o => o.mld === n.mld).map(o => o.bssid);

    sixGhzList
        .filter(e => bssids.some(b => sixAnnouncedBy(e, b)) &&
                     e.ssid === n.ssid)
        .forEach(e =>
            links.push("6 GHz ch " + e.ch +
                (e.prof && e.prof.link >= 0 ? " (link " + e.prof.link + ")" : "") +
                (e.bssid === n.bssid ? " this one"
                 : " " + e.bssid + (e.net ? " (described by a multi-link " +
                                            "response)"
                                          : " (announced only)"))));

    return links.join(", ");
}

/*
 * A multi-link station shows up once per link it transmits on,
 * each time with that link's own address. The per-STA profiles
 * of its association request name those addresses, so the extra
 * entries can be tied back to the one with the capabilities.
 * Rebuilt whenever stations or the history are loaded.
 */
let mldLinkOwner = {};

function rebuildMldLinks()
{
    const map = {};

    const all = (stations || [])
        .concat(assocHistory ? assocHistory.clients : []);

    all.forEach(c =>
    {
        (c.mlomacs || []).forEach(l =>
        {
            if (l.mac !== c.mac)
                map[l.mac] = { mld: c.mld, link: l.link, owner: c.mac };
        });
    });

    mldLinkOwner = map;

    const byMld = {};

    // Every entry that names it, once per address, newest first: a
    // device that associates again takes new random link addresses
    all.forEach(c =>
    {
        if (!c.mld || c.mld === c.mac)
            return;

        const list = byMld[c.mld] || (byMld[c.mld] = []);

        if (!list.some(o => o.mac === c.mac))
            list.push(c);
    });

    Object.values(byMld).forEach(list =>
        list.sort((a, b) => (a.seen || 0) - (b.seen || 0)));

    mldAddressOf = byMld;
}

/*
 * The station that names an address as its MLD address, by that
 * address. A multi-link device may probe under its MLD address and
 * then associate under random link addresses: the MLD address goes
 * out in the clear in its authentication and association request, so
 * the two entries are one device.
 */
let mldAddressOf = {};

// Locally administered, i.e. random or made up: bit 1 of octet 0
function macIsLocal(mac)
{
    return !!mac && (parseInt(mac.slice(0, 2), 16) & 0x02) !== 0;
}

/*
 * Random link addresses beside a globally unique MLD address: the
 * device hides behind a new address for each link and then names its
 * real one in every association request.
 */
function mldGivesAway(c)
{
    return !!c.mld && c.mld !== "00:00:00:00:00:00" &&
           macIsLocal(c.mac) && !macIsLocal(c.mld);
}

// Where a station can operate, from its operating classes
function bandsText(c)
{
    // A list of class numbers, see outOpClasses() in the firmware
    const has = cls => (c.opcl || []).includes(cls);

    const any = list => list.some(has);

    const range = (a, b) =>
        Array.from({ length: b - a + 1 }, (v, i) => a + i);

    const parts = [];

    if (any(range(81, 84)))
        parts.push("2.4 GHz");

    const unii = [];

    if (any(range(115, 117))) unii.push("1");
    if (any(range(118, 120))) unii.push("2A");
    if (any(range(121, 123))) unii.push("2C");
    if (any(range(124, 127))) unii.push("3");

    // The widest width, then 80+80 beside it: classes 130 and 135 are
    // 80+80, 129 and 134 160 MHz
    const widest = (width, c8080, c160) =>
        has(c8080) && !c160 ? "80+80" :
        width + " MHz" + (has(c8080) ? ", also 80+80" : "");

    if (unii.length)
    {
        const width =
            has(129) ? 160 :
            any([128, 130]) ? 80 :
            any([116, 117, 119, 120, 122, 123, 126, 127]) ? 40 : 20;

        parts.push("5 GHz (UNII-" + unii.join(", ") +
                   ", up to " + widest(width, 130, has(129)) + ")");
    }

    if (any(range(131, 137)))
    {
        const width =
            has(137) ? 320 :
            has(134) ? 160 :
            any([133, 135]) ? 80 :
            has(132) ? 40 : 20;

        parts.push("6 GHz (up to " + widest(width, 135, any([134, 137])) + ")");
    }
    else if (c.band6)
    {
        parts.push("6 GHz");
    }

    return parts.join(", ");
}

/*
 * The supported channels as ranges per band, e.g.
 * "2.4 GHz 1-13, 5 GHz 36-64, 100-140, 6 GHz 1-93". 2.4 and 5 GHz
 * come as a mask over the sensor's channel plan, 6 GHz as a list.
 */
function channelRuns(list, stepOf)
{
    const runs = [];

    list.forEach(ch =>
    {
        const last = runs[runs.length - 1];

        if (last && ch - last.end === stepOf(ch))
            last.end = ch;
        else
            runs.push({ start: ch, end: ch });
    });

    return runs
        .map(r => r.start === r.end ? r.start : r.start + "\u2013" + r.end)
        .join(", ");
}

function channelsText(c)
{
    const bits = c.chans || 0;

    const on = i => Math.floor(bits / 2 ** i) % 2 === 1;

    const ch24 = channels24.filter((ch, i) => on(i));
    const ch5  = channels5.filter((ch, i) => on(channels24.length + i));
    const ch6  = c.chans6 || [];

    const parts = [];

    if (ch24.length)
        parts.push("2.4 GHz " + channelRuns(ch24, () => 1));

    if (ch5.length)
        parts.push("5 GHz " + channelRuns(ch5, () => 4));

    if (ch6.length)
        parts.push("6 GHz " + channelRuns(ch6, () => 4));

    return parts.join(", ");
}

function featureText(c)
{
    const flags = [];

    if (c.k) flags.push("11k");
    if (c.v) flags.push("11v");
    if (c.r) flags.push("11r");
    if (c.wmm) flags.push("WMM");
    if (c.pmf) flags.push("PMF");
    if (c.band6) flags.push("6 GHz");
    if (c.mld) flags.push("MLO");
    else if (mldLinkOwner[c.mac]) flags.push("MLO link");
    else if (mldAddressOf[c.mac]) flags.push("MLD address");

    return flags.length ? flags.join(", ") : "none advertised";
}


/*
 * Status codes, 802.11-2020 table 9-50 and 802.11be, as hostapd
 * names them (ieee802_11_defs.h). The ones a station meets when
 * associating are worded for that; codes not listed are shown by
 * number rather than guessed at.
 */
const ASSOC_STATUS = {
    0:   "success",
    1:   "unspecified failure",
    2:   "TDLS wakeup schedule rejected, alternative given",
    3:   "TDLS wakeup schedule rejected",
    5:   "security disabled",
    6:   "unacceptable lifetime",
    7:   "not in the same BSS",
    10:  "capabilities not supported",
    11:  "reassociation denied, no association to carry over",
    12:  "association denied, reason outside the standard",
    13:  "authentication algorithm not supported",
    14:  "authentication frame out of sequence",
    15:  "authentication rejected, challenge failure",
    16:  "authentication timeout",
    17:  "denied, AP is at its station limit",
    18:  "denied, basic rates not supported",
    19:  "denied, short preamble not supported",
    22:  "denied, spectrum management required",
    23:  "denied, power capability not acceptable",
    24:  "denied, supported channels not acceptable",
    25:  "denied, short slot time not supported",
    27:  "denied, HT not supported by the station",
    28:  "R0 key holder unreachable (FT)",
    29:  "denied, PCO not supported",
    30:  "rejected temporarily, try again later",
    31:  "robust management frame policy violation",
    32:  "unspecified QoS failure",
    33:  "denied, insufficient bandwidth for QoS",
    34:  "denied, poor channel conditions",
    35:  "denied, QoS not supported by the station",
    37:  "request declined",
    38:  "invalid parameters",
    39:  "rejected with suggested changes",
    40:  "invalid element",
    41:  "invalid group cipher",
    42:  "invalid pairwise cipher",
    43:  "invalid AKM",
    44:  "unsupported RSN element version",
    45:  "invalid RSN capabilities",
    46:  "cipher suite rejected by policy",
    47:  "traffic stream not created",
    48:  "direct link not allowed",
    49:  "destination station not present",
    50:  "destination station not a QoS station",
    51:  "denied, listen interval too large",
    52:  "invalid FT action frame count",
    53:  "invalid PMKID",
    54:  "invalid mobility domain element",
    55:  "invalid fast BSS transition element",
    56:  "requested TCLAS not supported",
    57:  "insufficient TCLAS processing resources",
    58:  "try another BSS",
    59:  "GAS advertisement protocol not supported",
    60:  "no outstanding GAS request",
    61:  "GAS response not received from the server",
    62:  "timed out waiting for the GAS response",
    63:  "GAS response larger than the query limit",
    64:  "request refused by the home network",
    65:  "advertisement server unreachable",
    67:  "request refused by the subscription provider",
    68:  "request refused, unauthenticated access not supported",
    72:  "invalid RSN element contents",
    73:  "U-APSD coexistence not supported",
    74:  "U-APSD coexistence mode not supported",
    75:  "bad interval with U-APSD coexistence",
    76:  "anti-clogging token required (SAE)",
    77:  "finite cyclic group not supported (SAE)",
    78:  "cannot find alternative TBTT",
    79:  "transmission failure",
    80:  "requested TCLAS not supported",
    81:  "TCLAS resources exhausted",
    82:  "rejected, suggested BSS transition",
    83:  "rejected with schedule",
    84:  "rejected, no wakeup specified",
    85:  "success, power save mode",
    86:  "pending admitting FST session",
    87:  "performing FST now",
    88:  "pending, gap in block ack window",
    89:  "rejected, U-PID setting",
    92:  "refused for an external reason",
    93:  "refused, AP out of memory",
    94:  "rejected, emergency services not supported",
    95:  "query response outstanding",
    96:  "rejected, DSE band",
    97:  "TCLAS processing terminated",
    98:  "traffic stream schedule conflict",
    99:  "denied, band and channel suggested",
    100: "MCCAOP reservation conflict",
    101: "MAF limit exceeded",
    102: "MCCA track limit exceeded",
    103: "denied, spectrum management",
    104: "denied, VHT not supported by the station",
    105: "enablement denied",
    106: "restriction from authorized GDB",
    107: "authorization deenabled",
    112: "FILS authentication failure",
    113: "unknown authentication server",
    123: "unknown password identifier (SAE)",
    124: "denied, HE not supported by the station",
    126: "SAE hash-to-element",
    127: "SAE-PK",
    130: "denied, station affiliated with an MLD already associated"
};

function assocStatusText(code)
{
    return ASSOC_STATUS[code] || ("status " + code);
}

/*
 * What a status means beyond its name, for the notes. 30 is part
 * of normal PMF operation: the AP still holds a protected
 * association of the station and checks it with an SA Query
 * before it lets the station in again.
 */
function assocStatusHint(c)
{
    if (c.status !== 30)
        return "";

    return "the AP still holds a protected (PMF) association of " +
           "this station and checks it with an SA Query first" +
           (c.comeback
               ? "; try again in " + Math.round(c.comeback * 1.024) +
                 " ms"
               : "") +
           ". Usually the next attempt succeeds";
}


/*
 * Probing is normal; probing without ever getting anywhere is
 * not. The rate matters rather than the count, because a
 * station seen for an hour naturally has more probes than one
 * seen for a minute.
 */
function probeRate(c)
{
    const seen = Math.max(c.seen || 0, 30);

    return (c.probes || 0) * 60 / seen;
}


/*
 * snapshot: an entry of the association history, frozen at the
 * last association request. Its counters and ages stop there, so
 * the tooltip leaves them out and gives the absolute times.
 */
/*
 * Wi-Fi QoS Management from the Wi-Fi Alliance Capabilities
 * element (50:6F:9A 0x23): whether an AP or a station takes DSCP
 * policies (which traffic goes in which access category) and
 * SCS traffic descriptions. "" without the element.
 */
function wfaCapaText(capa)
{
    if (capa === undefined)
        return "";

    const parts = [];

    if (capa & 1) parts.push("DSCP policy");
    if (capa & 2) parts.push("unsolicited DSCP policy");
    // SCS: a client describes one of its flows (a call, a game) by
    // addresses, ports or DSCP and asks the AP to give it priority
    if (capa & 4) parts.push("SCS traffic description");

    return parts.length ? parts.join(", ") : "element without capabilities";
}


/*
 * RSN Selection (50:6F:9A 0x2C) of a station's association request:
 * which of the AP's RSN elements it took. The overrides are what an
 * AP offers newer clients, WPA3 with GCMP-256 say, next to the RSNE
 * older ones read.
 */
function rsnSelText(sel)
{
    if (sel === undefined)
        return "";

    return ["RSNE", "RSNE Override", "RSNE Override 2"][sel] ||
           "unknown value " + sel;
}


/*
 * Non-AP STA Regulatory Connectivity (ext 137), what a 6 GHz client
 * says of the APs it is connected to: bit 0 and 1 an indoor AP
 * (valid, yes), bit 2 and 3 a standard power AP. A client may send
 * at indoor power only while it is in reach of an indoor AP.
 */
function regConnText(v)
{
    if (v === undefined)
        return "";

    const part = (valid, yes, what) => v & valid
        ? (v & yes ? "connected to " : "not connected to ") + what : "";

    return [part(1, 2, "an indoor AP"),
            part(4, 8, "a standard power AP")].filter(x => x).join(", ") +
           " (Regulatory Connectivity)";
}

// Finite cyclic groups of SAE by number, as IANA lists them
const SAE_GROUPS = { 19: "P-256", 20: "P-384", 21: "P-521",
                     28: "brainpool P-256", 29: "brainpool P-384",
                     30: "brainpool P-512" };

/*
 * From the station's SAE commit (c.sae: group, status) and its RSNXE:
 * which group, and whether the password element is derived by
 * hash-to-element (status 126) instead of the old looping, which
 * leaks timing; 127 is SAE-PK.
 */
function saeText(c)
{
    const parts = [];

    if (c.sae)
    {
        parts.push("group " + c.sae[0] +
                   (SAE_GROUPS[c.sae[0]] ? " (" + SAE_GROUPS[c.sae[0]] + ")"
                                         : ""));
        parts.push(c.sae[1] === 126 ? "hash-to-element"
                 : c.sae[1] === 127 ? "SAE-PK"
                 : "hunting and pecking (looping)");
    }
    else if (c.h2e)
        parts.push("hash-to-element (RSNXE)");

    return parts.length
        ? parts.join(", ") + (c.sae ? " (from its commit)" : "") : "";
}

function clientTooltip(c, snapshot = false)
{
    if (c.awdlonly)
        return awdlOnlyTooltip(c.awdlonly);

    const apName = apNameFor(c.bssid);

    const join = list => list.filter(x => x).join(" \u00b7 ");

    // ---- header -----------------------------------------

    // Same guess as for APs, from the vendor elements of the
    // station's requests: often all there is behind a random MAC
    let html = apMakerHeader(c) +
               "<b>" + c.mac + "</b>" +
               (c.vendor ? " " + vendorWithBlock(c.vendor, c.mac, c.vblk)
                         : "") +
               (c.vendormld ? " (by its MLD address)" : "") + "<br>";

    html +=
        (c.assoc ? "associated with " : "seen at ") +
        (c.bssid === "00:00:00:00:00:00"
            ? "no AP (probe requests only)"
            : (apName === c.bssid
                   ? c.bssid
                   : escapeHTML(apName) + " (" + c.bssid + ")"));

    if (apNameFromStation[c.bssid])
    {
        html +=
            " <span style='color:#8fbf8f'>(name learned from a " +
            "station, no beacon of this AP was heard)</span>";
    }

    html += "<br>Channel " + c.ch + " \u00b7 RSSI " + c.rssi + " dBm" +
            (snapshot
                ? " at the last association request"
                : " \u00b7 last seen " + c.age + " s ago");

    // What it says about itself in its requests, as an AP does
    html += (c.apname ? "<br>Name: " + escapeHTML(c.apname) : "") +
            (c.uuid ? "<br>UUID: " + escapeHTML(c.uuid) : "") +
            (c.vfw ? "<br>Firmware: " + escapeHTML(c.vfw) : "");

    // ---- radio ------------------------------------------

    const owner = mldLinkOwner[c.mac];

    const chans = channelsText(c);

    html += tipSection("RADIO", [
        ["PHY", (capsText(c) === "-" ? "nothing advertised"
                 : capsText(c).split(" | ").join(" \u00b7 ")) +
            (c.sawassoc ? " (from assoc request)"
                        : " (from probe request)") +
            // Both sides can: the AP it is with runs 80+80
            (c.w8080 && c.assoc && networks.some(n => n.bssid === c.bssid &&
                n.bandwidth === 8080) ? " \u00b7 80+80 with its AP" : "")],
        ["Wi-Fi 5", c.std === 5 ? vhtCapText(c, true) : ""],
        ["Wi-Fi 6", heCapText(c)],
        ["Wi-Fi 7", ehtCapText(c)],
        ["TWT", twtText(c)],
        ["Bands", bandsText(c)],
        ["Channels", chans ? chans + " (from assoc request)" : ""],
        ["Also", join([c.wmm ? "WMM" : "", c.band6 ? "6 GHz" : ""])],
        ["Tx power", c.pwr ? c.pwr[0] + " to " + c.pwr[1] +
                             " dBm (Power Capability, from assoc request)" : ""],
        ["6 GHz AP", regConnText(c.regconn)],
        ["QoS Mgmt", wfaCapaText(c.wfacapa)],
        ["Vendor IEs", vendorOuiText(c)],
        ["Camera kit", c.camkit ? escapeHTML(camKitText(c.camkit)) : ""],
        ["Apple accessory", escapeHTML(appleAccText(c))],
        ["Wi-Fi Direct", escapeHTML(p2pText(c))],
        ["Printer", escapeHTML(printerText(c))],
        ["AWDL", awdlOfStation(c.mac)
            ? escapeHTML(awdlClassText(awdlOfStation(c.mac).cls)) +
              " \u00b7 AWDL address " + awdlOfStation(c.mac).mac : ""]
    ]);

    // ---- security ---------------------------------------

    // WPS as for an AP: the name and model from its requests
    const wps = [
        c.wpsname ? "device \u201c" + escapeHTML(c.wpsname) + "\u201d"
                  : "",
        wpsDeviceText(c) ? "\u201c" + escapeHTML(wpsDeviceText(c)) +
                           "\u201d" : ""].filter(x => x).join(", ");

    html += tipSection("SECURITY", [
        [null, join([
            c.akm ? "AKM " + escapeHTML(c.akm) : "",
            c.cipher ? "cipher " + escapeHTML(c.cipher) : "",
            c.pmf ? "PMF" : ""])],
        ["SAE", saeText(c)],
        ["WPS", wps],
        ["Selected", rsnSelText(c.rsnsel)
            ? rsnSelText(c.rsnsel) + " (RSN selection, from assoc request)"
            : ""]
    ]);

    // ---- roaming ----------------------------------------

    html += tipSection("ROAMING", [
        ["11k", c.k ? (rrmText(c.rrm || 0) || "announced") : ""],
        ["11v", c.v || c.wnm
            ? (wnmText(c.wnm || 0) || "announced") : ""],
        ["11r", c.r ? "fast transition" + (c.mdid !== undefined
            ? ", mobility domain " + mdidFullText(c.mdid) : "") : ""],
        ["FTM", stationFtmText(c)]
    ]);

    // ---- multi-link -------------------------------------

    if (c.mld)
    {
        const ap = networks.find(o => o.bssid === c.bssid);

        let mask = c.mlolinks;

        if (ap && ap.mlolink >= 0)
            mask |= 1 << ap.mlolink;

        const ids = [];

        for (let i = 0; i < 16; i++)
            if (mask & (1 << i))
                ids.push(i);

        // Since 1.68.0 the firmware sends every link with its band
        const links = c.mloprof ? mloLinkList(c, ap) : null;

        html += tipSection("MULTI-LINK", [
            ["Non-AP MLD", c.mld +
                (mldMaxLinks(c) > 1 ? linksAtOnceText(c) : "")],
            // The same device associated before or after under other
            // link addresses, tied together by the MLD address
            ["Same device", (mldAddressOf[c.mld] || [])
                .filter(o => o.mac !== c.mac)
                .map(o => o.mac).join(", ")
                    ? "also associated as " + (mldAddressOf[c.mld] || [])
                        .filter(o => o.mac !== c.mac)
                        .map(o => o.mac).join(", ")
                    : ""],
            links
                ? ["Links", links.map(mloLinkText).join("<br>")]
                : ["Requested", ids.length ? "links " + ids.join(", ") : ""],
            links ? ["NSTR", nstrText(links, c)]
                  : ["Addresses", (c.mlomacs || [])
                        .map(l => "link " + l.link + " " + l.mac).join(", ")],
            ["EML", emlText(c)],
            ["MLD", mldCapText(c)]
        ]);
    }
    else if (owner)
    {
        html += tipSection("MULTI-LINK", [
            [null, "Link " + owner.link + " of non-AP MLD " + owner.mld +
                   "; its capabilities are in the entry of " + owner.owner]
        ]);
    }
    else if (mldAddressOf[c.mac])
    {
        const links = mldAddressOf[c.mac];
        const random = links.every(l => macIsLocal(l.mac));

        html += tipSection("MULTI-LINK", [
            [null, "MLD address of " +
                   (links.length === 1 ? "" : links.length + " associations, " +
                                              "newest first: ") +
                   links.map(l => l.mac +
                       (l.bssid && l.bssid !== "00:00:00:00:00:00"
                           ? " with " + escapeHTML(apNameFor(l.bssid)) : ""))
                       .join(", ") +
                   ". The same device, which probes under this address " +
                   "and associates under " +
                   (links.length === 1
                       ? (random ? "a random" : "another") + " link address"
                       : (random ? "new random" : "other") +
                         " link addresses each time")]
        ]);
    }

    // ---- traffic ----------------------------------------

    let roaming = "";

    if (c.roams)
    {
        roaming = c.roams + " time" + (c.roams === 1 ? "" : "s") +
                  (c.roamsok ? " (" + c.roamsok + " via assoc request" +
                               (c.roamsft ? ", " + c.roamsft +
                                            " of them by fast transition"
                                          : "") + ")"
                             : "");

        // Average interval says more than the raw count
        if (c.seen > 0 && c.roams > 1)
            roaming += ", one every " + Math.round(c.seen / c.roams) +
                       " s on average";
    }

    const changes = (c.roamlog || []).map(r =>
    {
        const name = apNameFor(r.bssid);

        return r.ago + " s ago &rarr; " +
               (name === r.bssid ? r.bssid
                                 : escapeHTML(name) + " (" + r.bssid + ")") +
               (r.ft ? " [fast transition]"
                     : r.ok ? " [assoc request]" : "");
    });

    html += tipSection("TRAFFIC", snapshot ? [
        ["Requests", c.assocs + " assoc request" +
            (c.assocs === 1 ? "" : "s")],
        ["Probed SSIDs", c.ssids && c.ssids.length
            ? "(" + c.ssids.length + ", newest first) " +
              c.ssids.map(x => escapeHTML(x)).join(", ")
            : ""]
    ] : [
        ["To AP", c.up + " frames (" + bytesText(c.upb) + ")"],
        ["From AP", c.down + " frames (" + bytesText(c.downb) + ")"],
        ["Requests", c.probes + " probe request" +
            (c.probes === 1 ? "" : "s") +
            (c.assocs ? " \u00b7 " + c.assocs + " assoc request" +
                        (c.assocs === 1 ? "" : "s") : "")],
        ["Probed SSIDs", c.ssids && c.ssids.length
            ? "(" + c.ssids.length + ", newest first) " +
              c.ssids.map(x => escapeHTML(x)).join(", ")
            : ""],
        ["Short SSID list", escapeHTML(shortSsidText(c))],
        ["Roamed", roaming],
        ["BSS changes", changes.length
            ? "(newest last)<br>" + changes.join("<br>") : ""],
        ["Last peer", c.peer !== "00:00:00:00:00:00"
            ? c.peer + " (Addr3)" : ""]
    ]);

    // ---- association ------------------------------------

    let last = "";

    if (c.status >= 0)
    {
        // 30 is part of normal PMF operation, see assocStatusHint()
        const colour = c.status === 0 ? "#8fbf8f"
                     : c.status === 30 ? "#c8a050" : "#d08080";

        last = "<span style='color:" + colour + "'>" +
               assocStatusText(c.status) + " (" + c.status + ") from " +
               escapeHTML(c.statusbss) +
               (snapshot ? "" : ", " + uptimeText(c.statusago) + " ago") +
               "</span>" +
               (c.assocfail > 1
                   ? " <span class='dim'>(" + c.assocfail +
                     " rejected in total)</span>"
                   : "");
    }

    html += tipSection("ASSOCIATION", [
        ["Last", last],
        ["SSID", c.joined ? escapeHTML(c.joined) : ""],
        ["Max idle", stationIdleText(c.maxidle)],
        ["First", snapshot && c.firstepoch
            ? stampText(c.firstepoch, 0) : ""],
        ["Latest", snapshot && c.lastepoch
            ? stampText(c.lastepoch, 0) : ""]
    ]);

    // ---- capture ----------------------------------------

    html += tipSection("CAPTURE", [
        [null, join([
            c.pcapf ? c.pcapf + " frame" + (c.pcapf === 1 ? "" : "s") +
                      " in the buffer " + tipPcapLink(c.mac)
                    : "nothing in the buffer",
            snapshot ? "" : "known for " + c.seen + " s"])]
    ]);

    // The wrapper tells showTip() where the station filter's terms go
    return "<div class='staDetails'>" + html +
           tipNotes(stationNotes(c, snapshot)) + "</div>";
}


/*
 * The notes of one station, for its tooltip and the notes column:
 * elements this sensor does not decode, a rejected association,
 * probing without ever joining.
 */
/*
 * The Short SSID List of its last probe request that had one
 * (shortssids: [CRC-32, SSID of the table or ""]): the SSIDs a 6 GHz
 * scan asks for at once, by their CRC-32. One that no BSS in the
 * table has stays a number; 0 is the wildcard.
 */
function shortSsidText(c)
{
    return (c.shortssids || []).map(([crc, name]) =>
        name ? name
             : crc === 0 ? "any (wildcard)"
             : "unknown (0x" + crc.toString(16).toUpperCase()
                                  .padStart(8, "0") + ")").join(", ");
}

/*
 * Back and forth between the same two BSSIDs: at least 4 changes
 * in the last hour, each to the other one. Band steering that does
 * not settle, or two APs it cannot decide between.
 */
function pingPongText(c)
{
    const recent = (c.roamlog || []).filter(r => r.ago <= 3600);

    if (recent.length < 4)
        return "";

    const two = [...new Set(recent.map(r => r.bssid))];

    if (two.length !== 2 ||
        recent.some((r, i) => i && r.bssid === recent[i - 1].bssid))
        return "";

    const where = b =>
    {
        const n = (networks || []).find(o => o.bssid === b);
        const name = apNameFor(b);

        return (name === b ? b : name + " (" + b + ")") +
               (n ? ", " + bandOfChannel(n.channel) + " ch " + n.channel
                  : "");
    };

    return "Back and forth: " + recent.length + " changes in the last " +
        "hour between " + where(two[0]) + " and " + where(two[1]) +
        (sameDevice(two[0], two[1]) ? ", both of the same AP" : "") +
        ". Band steering that does not settle, or a station that " +
        "cannot decide";
}

function stationNotes(c, snapshot)
{
    const notes = (c.unk || []).map((code, i) =>
        ["#e070c0", unknownElementText(c, i)]);

    // The frames a note goes by, not in a snapshot: the live buffers
    // hold other ones
    const link = (addr, st) => snapshot ? "" : pcapLinkLive(addr, st);

    const pingPong = pingPongText(c);

    // Its (re)association requests, the switches between the two
    if (pingPong)
        notes.push(["#c8a050", escapeHTML(pingPong) + link(c.mac, "0,2")]);

    if (c.status > 0)
    {
        const hint = assocStatusHint(c);

        notes.push(["#c8a050", "Last association rejected by " +
                    escapeHTML(apNameFor(c.statusbss)) + ": " +
                    assocStatusText(c.status) + " (" + c.status + ")" +
                    (hint ? "; " + hint : "") +
                    // That AP's (re)association responses
                    link(c.statusbss, "1,3")]);
    }

    if (mldGivesAway(c))
    {
        const probing = (stations || []).some(o => o.mac === c.mld);

        // The maker by the MLD address: the firmware's, or the entry
        // that probes under it
        const byMld = (stations || []).find(o => o.mac === c.mld);
        const maker = c.vendormld ? c.vendor
                    : byMld && byMld.vendor && !macIsLocal(byMld.mac)
                    ? byMld.vendor : "";

        notes.push(["#c8a050", "Random link address, but the MLD address " +
                    c.mld + (maker ? " (" + escapeHTML(maker) + ")" : "") +
                    " is the device's real one and goes out in the clear " +
                    "in its authentication and association request: the " +
                    "randomisation hides nothing" +
                    (probing ? "; it also probes under it, see that entry"
                             : "") +
                    // Its authentication and (re)association requests
                    link(c.mac, "0,2,11")]);
    }

    if (!snapshot && probeRate(c) >= 20 && !c.assoc)
    {
        notes.push(["#c8a050", "Probing " + probeRate(c).toFixed(0) +
                    " times a minute without associating anywhere " +
                    "the sensor can see"]);
    }

    return notes;
}


// ==========================================================
// Network graph events
// ==========================================================

function networkAt(x, y)
{
    for (const l of graphLabels)
    {
        if (x >= l.x0 && x <= l.x1 &&
            y >= l.y0 - 4 && y <= l.y1 + 4)
        {
            return l.n;
        }
    }

    let best = null;
    let bestDist = Infinity;

    for (const h of graphHits)
    {
        if (x >= h.xl - 2 && x <= h.xr + 2 &&
            y >= h.y - 6 && y <= h.bottom)
        {
            const d = Math.abs(y - h.y);

            if (d < bestDist)
            {
                bestDist = d;
                best = h.n;
            }
        }
    }

    return best;
}


// Over the cross-hatch of a punctured BSS: that BSS, else null
function puncturedAt(x, y)
{
    const n = networkAt(x, y);

    const h = n && graphHits.find(h => h.n === n && (h.punct || []).some(
        ([x0, x1]) => x >= x0 && x <= x1 && y >= h.y - 6 && y <= h.bottom));

    return h ? n : null;
}

// The tooltip over the hatch: the puncturing first, then the BSS
function puncturedTooltip(n)
{
    return "<div class='tipSec'>PUNCTURED</div>" + puncturedText(n) +
        "<br><span class='dim'>Wi-Fi 7 sends nothing on these 20 MHz and " +
        "keeps the rest of its width (preamble puncturing).</span>" +
        "<div style='height:8px'></div>" + networkTooltip(n);
}

function loadAt(x, y)
{
    for (const r of graphLoad)
    {
        if (x >= r.x0 && x <= r.x1)
            return r;
    }

    return null;
}


/*
 * The 20 MHz channels a stretch of the hatch covers: those lying
 * inside it, give or take the 2 MHz bins, or else the one it lies
 * nearest to. "36\u201348" for a run of them, "1, 6" otherwise.
 */
function stretchChannels(f0, f1)
{
    const all = [];

    if (f1 < 3000)
    {
        for (let ch = 1; ch <= 13; ch++)
            all.push([ch, 2407 + 5 * ch]);

        all.push([14, 2484]);
    }
    else if (f0 < 5925)
    {
        for (let ch = 32; ch <= 177; ch += 4)
            all.push([ch, 5000 + 5 * ch]);
    }
    else
    {
        for (let ch = 1; ch <= 233; ch += 4)
            all.push([ch, 5950 + 5 * ch]);
    }

    let inside = all.filter(([, c]) => c - 10 >= f0 - 2 && c + 10 <= f1 + 2)
                    .map(([ch]) => ch);

    // Narrower than a channel: the one whose centre is nearest
    if (!inside.length)
    {
        const mid = (f0 + f1) / 2;

        inside = [all.reduce((a, b) =>
            Math.abs(b[1] - mid) < Math.abs(a[1] - mid) ? b : a)[0]];
    }

    if (!inside.length)
        return "";

    const step = f1 < 3000 ? 1 : 4;
    const run  = inside.every((ch, i) => !i || ch - inside[i - 1] === step);

    return (inside.length === 1 ? "channel " : "channels ") +
        (run && inside.length > 1
            ? inside[0] + "\u2013" + inside[inside.length - 1]
            : inside.join(", "));
}


/*
 * How long the stretch has been at 40 % or more, its value now and its
 * load average, from what the sensor counts per BSS: the stretch is
 * the busiest reporter at each moment, so its time is at least that of
 * the reporter over the limit longest, and each of its averages is the
 * highest of the reporters'. Firmware before it sends neither. The
 * time is plain, the loads carry the colour of the hatch.
 */
function stretchLoadText(nets, util, upTo)
{
    const over = nets.filter(n => n.uover !== undefined)
                     .sort((a, b) => b.uover - a.uover)[0];
    const avgs = nets.filter(n => Array.isArray(n.uavg) &&
                                  n.uavg.length === 3);

    let html = "";

    if (over)
        html += "At 40 % or more for " +
                (nets.length > 1 ? "at least " : "") +
                loadOverDuration(over.uover) + "<br>";

    if (avgs.length)
        html += "Actual " + (upTo ? "up to " : "") + loadValueHTML(util) +
                " %, <span title='channel utilisation averaged over 1, 5 " +
                "and 15 minutes like the Linux load average; with more " +
                "than one reporter the highest of each'>Load average " +
                [0, 1, 2].map(i => loadValueHTML(
                              Math.max(...avgs.map(n => n.uavg[i]))))
                         .join(", ") +
                " %</span> <span class='dim'>(1, 5, 15 min)</span><br>";

    return html;
}

// A load in the colour of the hatch: amber from 40 %, red from 70 %
function loadValueHTML(v)
{
    return v >= 40
        ? "<span style='color:" + loadOverColour({ util: v }) + "'>" + v +
          "</span>"
        : String(v);
}

/*
 * A reporter's own time and averages, on a line of their own under
 * it, indented: at the end of its line they broke anywhere
 */
function reporterLoadLine(n)
{
    const parts = [];

    if (n.uover !== undefined)
        parts.push("\u2265 40 % for " + loadOverDuration(n.uover));

    if (Array.isArray(n.uavg) && n.uavg.length === 3)
        parts.push("<span class='dim'>avg </span>" +
                   n.uavg.map(v => v >= 40 ? loadValueHTML(v)
                                           : "<span class='dim'>" + v +
                                             "</span>")
                         .join("<span class='dim'>, </span>"));

    return parts.length
        ? "<div style='margin:0 0 2px 1.2em;white-space:nowrap'>" +
          parts.join(" \u00b7 ") + "</div>"
        : "";
}

function loadTooltip(r)
{
    const where = r.f0 !== undefined
        ? stretchChannels(r.f0, r.f1) + " (" + Math.round(r.f0) + "\u2013" +
          Math.round(r.f1) + " MHz)"
        : "";

    let html =
        "<b>Reported airtime " + (r.parts ? "up to " : "") + r.util +
        " %</b>" + (where ? " on " + where : "") + "<br>" +
        "Busiest reporter over this stretch of spectrum.<br>";

    html += stretchLoadText(r.nets, r.util, !!r.parts);

    // Parts with another busiest reporter, lowest frequency first
    if (r.parts)
        html += r.parts.map(p => stretchChannels(p.f0, p.f1) + ": " +
                            loadValueHTML(p.util) + " %").join(", ") +
                "<br>";

    html += "<br>";

    r.nets
        .slice()
        .sort((a, b) => b.util - a.util)
        .forEach(n =>
        {
            html +=
                escapeHTML(n.ssid || "<hidden>") + " " +
                escapeHTML(n.bssid) + ": " + loadValueHTML(n.util) +
                " % (channel " +
                n.channel + ", " + widthText(n) +
                (xloadPlausible(n) ? "; " + secondaryBusyText(n) : "") +
                ")<br>" + reporterLoadLine(n);
        });

    html +=
        "<br><span class='dim'>This is the BSS Load element, " +
        "not a measurement taken here. Every AP fills it in " +
        "from its own position, and an AP that omits the " +
        "element contributes nothing, so an unhatched stretch " +
        "is not necessarily a quiet one.</span>";

    return html;
}


// What the BSSID graph shows for a network under the pointer
function graphTooltip(n, ev)
{
    const rect = document.getElementById("networkGraph").getBoundingClientRect();

    return puncturedAt(ev.clientX - rect.left, ev.clientY - rect.top)
        ? puncturedTooltip(n) : networkTooltip(n);
}


function setupNetworkGraphEvents()
{
    const canvas =
        document.getElementById("networkGraph");

    canvas.addEventListener("mousemove", ev =>
    {
        const rect = canvas.getBoundingClientRect();

        // Over a band button: what a click does, and a hand
        const button = bandButtonAt(ev.clientX - rect.left, ev.clientY - rect.top);

        canvas.style.cursor = button ? "pointer" : "";

        if (button)
        {
            showTip(bandButtonTip(button), ev.clientX, ev.clientY);
            return;
        }

        // The 6 GHz view: its BSSs, their own tooltip
        if (graphBand === "6")
        {
            const e = sixAt(ev.clientX - rect.left, ev.clientY - rect.top);
            const key = e ? e.bssid : null;

            if (key !== sixHover)
            {
                sixHover = key;
                drawNetworkGraph();
            }

            canvas.style.cursor = e ? "pointer" : "";

            if (e)
                showTip(sixTooltip(e), ev.clientX, ev.clientY, "click");
            else
                hideTip();

            return;
        }

        const n = networkAt(
            ev.clientX - rect.left,
            ev.clientY - rect.top
        );

        const newBSSID = n ? n.bssid : null;

        if (newBSSID !== hoverBSSID)
        {
            hoverBSSID = newBSSID;

            drawNetworkGraph();
            highlightTableRow();
        }

        if (!n)
        {
            const load = loadAt(
                ev.clientX - rect.left,
                ev.clientY - rect.top
            );

            if (load)
                showTip(loadTooltip(load), ev.clientX, ev.clientY, "click");
            else
                hideTip();

            return;
        }

        showTip(withScanButton(graphTooltip(n, ev), n.channel, false),
                ev.clientX, ev.clientY, "click");
    });

    canvas.addEventListener("click", ev =>
    {
        const rect = canvas.getBoundingClientRect();

        // A band button: only that band shown, or both again
        const button = bandButtonAt(ev.clientX - rect.left, ev.clientY - rect.top);

        if (button === "6off")
            return;

        if (button)
        {
            setGraphBand(graphBand === button ? "" : button);
            return;
        }

        if (graphBand === "6")
        {
            const e = sixAt(ev.clientX - rect.left, ev.clientY - rect.top);

            if (e && lastPointerType === "mouse")
                pinTip(sixTooltip(e), ev.clientX, ev.clientY);

            return;
        }

        const n = networkAt(
            ev.clientX - rect.left,
            ev.clientY - rect.top
        );

        if (n && lastPointerType === "mouse")
            pinTip(withScanButton(graphTooltip(n, ev), n.channel, true),
                   ev.clientX, ev.clientY);

        // The airtime hatch: its tooltip kept as well
        const load = !n && loadAt(ev.clientX - rect.left,
                                  ev.clientY - rect.top);

        if (load && lastPointerType === "mouse")
            pinTip(loadTooltip(load), ev.clientX, ev.clientY);
    });

    canvas.addEventListener("mouseleave", () =>
    {
        hideTip();

        if (sixHover !== null)
        {
            sixHover = null;
            drawNetworkGraph();
        }

        if (hoverBSSID !== null)
        {
            hoverBSSID = null;

            drawNetworkGraph();
            highlightTableRow();
        }
    });
}


function highlightTableRow()
{
    document.querySelectorAll("#networkTable tr").forEach(tr =>
    {
        tr.classList.toggle(
            "highlight",
            tr.dataset.bssid === hoverBSSID
        );
    });
}


// ==========================================================
// Station graph
// ==========================================================

function drawClientGraph()
{
    const canvas =
        document.getElementById("clientGraph");

    const ctx = canvas.getContext("2d");

    const size = resizeCanvas(canvas, ctx);

    const width = size.width;
    const height = size.height;

    ctx.clearRect(0, 0, width, height);

    clientHits = [];

    const groups = {};

    const shown = filteredStations();

    shown.forEach(c =>
    {
        const key = c.assoc ? c.bssid : "probe";

        if (!groups[key])
            groups[key] = [];

        groups[key].push(c);
    });

    let list = Object.keys(groups).map(key => ({
        key: key,
        bssid: key === "probe" ? "" : key,
        ap: key === "probe" ? null : apForBSSID(key),
        probeOnly: key === "probe",
        clients: groups[key].slice().sort(
            (a, b) => (b.up + b.down + b.probes) -
                      (a.up + a.down + a.probes)
        )
    }));

    list.sort((a, b) => b.clients.length - a.clients.length);

    const assocCount =
        shown.filter(c => c.assoc).length;

    document.getElementById("clientInfo").innerText =
        (stationFilterText
            ? shown.length + " of " + stations.length
            : stations.length) + " stations (" +
        assocCount + " associated) on " +
        list.filter(g => !g.probeOnly).length + " APs";

    if (!list.length)
    {
        ctx.fillStyle = "#666";
        ctx.textAlign = "center";
        ctx.font = "13px Arial";

        ctx.fillText(
            "No data or probe frames evaluated yet",
            width / 2,
            height / 2
        );

        return;
    }

    const maxGroups = 12;

    const shownGroups = list.slice(0, maxGroups);

    const cols = Math.ceil(Math.sqrt(shownGroups.length));
    const rows = Math.ceil(shownGroups.length / cols);

    const cellW = width / cols;
    const cellH = height / rows;

    shownGroups.forEach((g, i) =>
    {
        const cx = (i % cols) * cellW + cellW / 2;
        const cy = Math.floor(i / cols) * cellH + cellH / 2;

        const radius = Math.min(cellW, cellH) * 0.36;

        const color =
            g.probeOnly ? "hsla(0,0%,60%,1)"
                        : (g.ap ? colorForNetwork(g.ap, 1)
                                : colorForKey(g.bssid, 1));

        g.clients.forEach((c, k) =>
        {
            const angle =
                (k / g.clients.length) * Math.PI * 2 - Math.PI / 2;

            const x = cx + Math.cos(angle) * radius;
            const y = cy + Math.sin(angle) * radius;

            const traffic = c.up + c.down;

            ctx.strokeStyle =
                g.probeOnly ? "rgba(140,140,140,0.35)"
                            : (g.ap ? colorForNetwork(g.ap, 0.45)
                                    : colorForKey(g.bssid, 0.45));

            ctx.lineWidth =
                Math.min(5, 1 + Math.log10(1 + traffic) * 1.6);

            if (g.probeOnly)
                ctx.setLineDash([3, 3]);

            ctx.beginPath();
            ctx.moveTo(cx, cy);
            ctx.lineTo(x, y);
            ctx.stroke();

            ctx.setLineDash([]);

            c._x = x;
            c._y = y;
        });

        g.clients.forEach(c =>
        {
            const fresh = c.age < 15;

            // Radius scales logarithmically with traffic
            const traffic = c.up + c.down;

            const r =
                traffic > 0
                    ? Math.min(16, 5 + Math.log10(1 + traffic) * 4)
                    : 4.5;

            c._r = r;

            ctx.beginPath();
            ctx.arc(c._x, c._y, r, 0, Math.PI * 2);

            ctx.fillStyle =
                c.assoc
                    ? (fresh ? "rgba(0,170,255,0.75)"
                             : "rgba(90,110,125,0.6)")
                    : "rgba(190,150,60,0.7)";

            ctx.fill();

            ctx.strokeStyle = "#0a0a0a";
            ctx.lineWidth = 1;
            ctx.stroke();

            ctx.fillStyle = "#cfcfcf";
            ctx.font = "10px Arial";
            ctx.textAlign = "center";

            ctx.fillText(
                c.mac.substring(12),
                c._x,
                c._y + c._r + 11
            );

            clientHits.push({
                kind: "sta",
                obj: c,
                x: c._x,
                y: c._y,
                r: c._r + 3
            });
        });

        const label =
            g.probeOnly
                ? "Probe Requests"
                : apNameFor(g.bssid);

        ctx.font = "bold 12px Arial";

        const boxW =
            Math.max(60,
                Math.min(cellW * 0.8,
                    ctx.measureText(label).width + 16));

        const boxH = 26;

        ctx.fillStyle = "#111";
        ctx.strokeStyle = color;
        ctx.lineWidth = 2;

        ctx.beginPath();
        ctx.rect(cx - boxW / 2, cy - boxH / 2, boxW, boxH);
        ctx.fill();
        ctx.stroke();

        ctx.fillStyle = "#eee";
        ctx.textAlign = "center";

        let shortLabel = label;

        while (ctx.measureText(shortLabel).width > boxW - 10 &&
               shortLabel.length > 3)
        {
            shortLabel =
                shortLabel.substring(0, shortLabel.length - 2);
        }

        ctx.fillText(shortLabel, cx, cy + 4);

        ctx.fillStyle = "#888";
        ctx.font = "10px Arial";

        ctx.fillText(
            (g.ap ? "ch " + g.ap.channel + " | " : "") +
            g.clients.length + " STA",
            cx,
            cy + boxH / 2 + 12
        );

        clientHits.push({
            kind: "ap",
            obj: g,
            x: cx,
            y: cy,
            w: boxW,
            h: boxH
        });
    });

    if (list.length > maxGroups)
    {
        ctx.fillStyle = "#777";
        ctx.font = "11px Arial";
        ctx.textAlign = "left";

        ctx.fillText(
            "+" + (list.length - maxGroups) +
            " more groups in the table only",
            8,
            height - 6
        );
    }
}


function clientNodeAt(x, y)
{
    for (const h of clientHits)
    {
        if (h.kind === "sta")
        {
            const dx = x - h.x;
            const dy = y - h.y;

            if (dx * dx + dy * dy <= h.r * h.r)
                return h;
        }
        else
        {
            if (Math.abs(x - h.x) <= h.w / 2 &&
                Math.abs(y - h.y) <= h.h / 2)
            {
                return h;
            }
        }
    }

    return null;
}


function setupClientGraphEvents()
{
    const canvas =
        document.getElementById("clientGraph");

    canvas.addEventListener("mousemove", ev =>
    {
        const rect = canvas.getBoundingClientRect();

        const hit = clientNodeAt(
            ev.clientX - rect.left,
            ev.clientY - rect.top
        );

        if (!hit)
        {
            hideTip();
            return;
        }

        if (hit.kind !== "sta" && hit.obj.probeOnly)
        {
            showTip("<b>Unassociated stations</b><br>" +
                    hit.obj.clients.length +
                    " devices, seen through probe requests only",
                    ev.clientX, ev.clientY);
            return;
        }

        showTip(withScanButton(clientGraphTooltip(hit), clientGraphChannel(hit), false),
                ev.clientX, ev.clientY, "click");
    });

    canvas.addEventListener("click", ev =>
    {
        const rect = canvas.getBoundingClientRect();

        const hit = clientNodeAt(
            ev.clientX - rect.left,
            ev.clientY - rect.top
        );

        if (!hit || lastPointerType !== "mouse" ||
            (hit.kind !== "sta" && hit.obj.probeOnly))
            return;

        pinTip(withScanButton(clientGraphTooltip(hit), clientGraphChannel(hit), true),
               ev.clientX, ev.clientY);
    });

    canvas.addEventListener("mouseleave", hideTip);
}

// The channel of an AP or station in the client graph, if known
function clientGraphChannel(hit)
{
    if (hit.kind === "sta")
        return hit.obj.ch;

    return hit.obj.ap ? hit.obj.ap.channel : 0;
}

function clientGraphTooltip(hit)
{
    if (hit.kind === "sta")
        return clientTooltip(hit.obj);

    const g = hit.obj;

    if (g.ap)
        return networkTooltip(g.ap);

    const name = apNameFor(g.bssid);

    return "<b>" + escapeHTML(name) + "</b><br>" +
        (name === g.bssid ? "" : g.bssid + "<br>") +
        "No beacon from this AP right now<br>" +
        g.clients.length + " stations observed";
}


// ==========================================================
// BLE
// ==========================================================

function bleMatches(d)
{
    if (!bleFilterText)
        return true;

    const terms =
        filterTerms(bleFilterText);

    const haystack = [
        d.addr, d.name, d.type, d.svc,
        d.vendor, bleCompanyText(d.company, d.companyName)
    ].join(" ").toLowerCase();

    return terms.every(t => haystack.indexOf(t) >= 0);
}


function filteredBle()
{
    return bleDevices.filter(bleMatches);
}


function bleLabel(d)
{
    if (d.name)
        return d.name;

    const company = btCompanyName(d.company) || d.companyName;

    if (company)
        return company;

    return d.addr.substring(9);
}


function bleTooltip(d)
{
    let html =
        "<b>" + escapeHTML(bleLabel(d)) + "</b><br>" +
        d.addr + " (" + escapeHTML(d.type) + ")<br>";

    if (d.vendor && d.type === "public")
        html += "OUI: " + escapeHTML(d.vendor) + "<br>";

    html +=
        "RSSI " + d.rssi + " dBm (Peak " + d.peak + ")<br>";

    if (d.tx !== 127)
    {
        html += "TX Power: " + d.tx + " dBm";

        // Rough path loss, ignoring antenna gain
        html += " | path loss approx. " + (d.tx - d.rssi) + " dB<br>";
    }

    if (d.company !== 65535)
    {
        html += "Company ID: 0x" +
            d.company.toString(16).toUpperCase().padStart(4, "0");

        const company = btCompanyName(d.company) || d.companyName;

        if (company)
            html += " (" + escapeHTML(company) + ")";

        html += "<br>";
    }

    if (d.svc)
        html += "Service: " + escapeHTML(d.svc) + "<br>";

    html +=
        "Advertisements: " + d.adv +
        " (" + d.rate + "/s)<br>" +
        "last seen " + d.age + " s ago" +
        " | known for " + d.seen + " s";

    return html;
}


function drawBleGraph()
{
    const canvas = document.getElementById("bleGraph");

    const ctx = canvas.getContext("2d");

    const size = resizeCanvas(canvas, ctx);

    const width = size.width;
    const height = size.height;

    ctx.clearRect(0, 0, width, height);

    bleHits = [];

    const list =
        filteredBle()
            .slice()
            .sort((a, b) => b.rssi - a.rssi)
            .slice(0, 22);

    if (!list.length)
    {
        ctx.fillStyle = "#666";
        ctx.textAlign = "center";
        ctx.font = "13px Arial";

        ctx.fillText(
            scanMode === "ble"
                ? "No advertisements received yet"
                : "BLE mode not active",
            width / 2,
            height / 2
        );

        return;
    }

    const left = 150;
    const right = width - 60;
    const top = 14;
    const bottom = height - 22;

    const RSSI_MIN = -100;
    const RSSI_MAX = -20;

    function xForRSSI(r)
    {
        let v = (r - RSSI_MIN) / (RSSI_MAX - RSSI_MIN);

        v = Math.max(0, Math.min(1, v));

        return left + v * (right - left);
    }

    // Grid
    ctx.font = "10px Arial";
    ctx.textAlign = "center";

    for (let r = RSSI_MIN; r <= RSSI_MAX; r += 20)
    {
        const x = xForRSSI(r);

        ctx.strokeStyle = "#292929";
        ctx.lineWidth = 1;

        ctx.beginPath();
        ctx.moveTo(x, top);
        ctx.lineTo(x, bottom);
        ctx.stroke();

        ctx.fillStyle = "#777";
        ctx.fillText(r + " dBm", x, bottom + 14);
    }

    const rowHeight =
        Math.min(24, (bottom - top) / list.length);

    list.forEach((d, i) =>
    {
        const y = top + i * rowHeight;
        const h = Math.max(6, rowHeight - 5);

        const x = xForRSSI(d.rssi);
        const xPeak = xForRSSI(d.peak);

        const fresh = d.age < 10;

        // Peak as a bright tick
        ctx.strokeStyle = "rgba(255,144,48,0.8)";
        ctx.lineWidth = 1.5;

        ctx.beginPath();
        ctx.moveTo(xPeak, y);
        ctx.lineTo(xPeak, y + h);
        ctx.stroke();

        ctx.fillStyle = colorForKey(d.addr, fresh ? 0.55 : 0.25);

        ctx.fillRect(left, y, x - left, h);

        ctx.strokeStyle = colorForKey(d.addr, 0.9);
        ctx.lineWidth = 1;
        ctx.strokeRect(left, y, x - left, h);

        ctx.fillStyle = "#ddd";
        ctx.font = "11px Arial";
        ctx.textAlign = "right";

        let label = bleLabel(d);

        if (label.length > 22)
            label = label.substring(0, 22) + "\u2026";

        ctx.fillText(label, left - 8, y + h - 1);

        ctx.fillStyle = "#999";
        ctx.textAlign = "left";

        ctx.fillText(d.rssi + " dBm", x + 6, y + h - 1);

        bleHits.push({
            d: d,
            x0: 0, x1: right,
            y0: y, y1: y + h
        });
    });
}


function setupBleGraphEvents()
{
    const canvas = document.getElementById("bleGraph");

    canvas.addEventListener("mousemove", ev =>
    {
        const rect = canvas.getBoundingClientRect();

        const x = ev.clientX - rect.left;
        const y = ev.clientY - rect.top;

        const hit = bleHits.find(h =>
            x >= h.x0 && x <= h.x1 && y >= h.y0 && y <= h.y1);

        if (!hit)
        {
            hideTip();
            return;
        }

        showTip(bleTooltip(hit.d), ev.clientX, ev.clientY);
    });

    canvas.addEventListener("mouseleave", hideTip);
}


const bleColumns = [
    { key: "addr",        label: "Address",  type: "str" },
    { key: "type",        label: "Type",     type: "str" },
    { key: "name",        label: "Name",     type: "str" },
    { key: "companyName", label: "Company",  type: "str" },
    { key: "vendor",      label: "Vendor (OUI)", type: "str", hidden: true },
    { key: "svc",         label: "Service",  type: "str", hidden: true },
    { key: "rssi",        label: "RSSI",     type: "num" },
    { key: "peak",        label: "Peak",     type: "num" },
    { key: "tx",          label: "TX",       type: "num" },
    { key: "rate",        label: "Adv/s",    type: "num" },
    { key: "adv",         label: "Adverts",  type: "num" },
    { key: "age",         label: "Age",      type: "num" },
    { key: "seen",        label: "Known for", type: "num", hidden: true }
];


function bleCellText(d, key)
{
    // A random address carries no OUI
    if (key === "vendor")
        return d.type !== "public" ? "-"
             : d.vendor || d.addr.substring(0, 8);

    if (key === "seen")
        return d.seen + " s";

    if (key === "rssi" || key === "peak")
        return d[key] + " dBm";

    if (key === "tx")
        return d.tx === 127 ? "-" : d.tx + " dBm";

    if (key === "age")
        return tableAge("ble|" + d.addr, d.age) + " s";

    if (key === "companyName")
        return bleCompanyText(d.company, d.companyName);

    return d[key] || "-";
}


function setBleSort(key)
{
    if (bleSortKey === key)
    {
        bleSortDir = -bleSortDir;
    }
    else
    {
        bleSortKey = key;

        const col = bleColumns.find(c => c.key === key);

        bleSortDir = (col && col.type === "num") ? -1 : 1;
    }

    buildBleHead();
    updateBleTable();
}


function buildBleHead()
{
    const thead = document.getElementById("bleHead");

    const tr = document.createElement("tr");

    shownColumns("ble", bleColumns).forEach(c =>
    {
        const th = document.createElement("th");

        th.innerHTML =
            c.label +
            (bleSortKey === c.key
                ? " <span class='arrow'>" +
                  (bleSortDir > 0 ? "\u25B2" : "\u25BC") +
                  "</span>"
                : "");

        th.onclick = () => setBleSort(c.key);

        tr.appendChild(th);
    });

    thead.innerHTML = "";
    thead.appendChild(tr);
}


function updateBleTable()
{
    const tbody = document.getElementById("bleTable");

    const col = bleColumns.find(c => c.key === bleSortKey);

    const list = filteredBle().slice();

    list.sort((a, b) =>
    {
        const va = a[bleSortKey];
        const vb = b[bleSortKey];

        if (col && col.type === "num")
            return (parseFloat(va) - parseFloat(vb)) * bleSortDir;

        return String(va).localeCompare(
            String(vb),
            undefined,
            { numeric: true, sensitivity: "base" }
        ) * bleSortDir;
    });

    tbody.innerHTML = "";

    list.forEach(d =>
    {
        const tr = document.createElement("tr");

        tr.innerHTML =
            shownColumns("ble", bleColumns).map(c =>
                "<td>" + escapeHTML(String(bleCellText(d, c.key))) +
                "</td>"
            ).join("");

        tickAgeCell(tr, shownColumns("ble", bleColumns),
                    () => bleCellText(d, "age"));

        tr.addEventListener("mouseenter", ev =>
        {
            showTip(bleTooltip(d), ev.clientX, ev.clientY, true);
        });

        tr.addEventListener("mousemove", ev =>
        {
            showTip(bleTooltip(d), ev.clientX, ev.clientY, true);
        });

        tr.addEventListener("mouseleave", hideTip);

        pinOnClick(tr, () => bleTooltip(d));

        tbody.appendChild(tr);
    });

    document.getElementById("bleInfo").innerText =
        list.length + " of " + bleDevices.length + " devices" +
        (bleStats
            ? " | " + bleStats.frames + " advertisements" +
              (bleStats.drops ? ", " + bleStats.drops + " dropped" : "")
            : "");
}


// ==========================================================
// IEEE 802.15.4
// ==========================================================

let zbData = null;

let zbSortKey = "frames";
let zbSortDir = -1;

let zbHits = [];


function zbTypeText(t)
{
    if (t === 0) return "beacon";
    if (t === 1) return "data";
    if (t === 2) return "ack";
    if (t === 3) return "command";

    return "type " + t;
}


function drawZbSpectrum()
{
    const canvas = document.getElementById("zbSpectrum");

    const ctx = canvas.getContext("2d");

    const size = resizeCanvas(canvas, ctx);

    const width = size.width;
    const height = size.height;

    ctx.clearRect(0, 0, width, height);

    const left = 58;
    const right = width - 15;
    const top = 28;
    const bottom = height - 42;

    const graphHeight = bottom - top;

    const F_MIN = 2398;
    const F_MAX = 2487;

    /*
     * The energy detect floor of this radio sits around -105
     * to -110 dBm, well below the -100 dBm used for the Wi-Fi
     * views. Cutting the scale there turned every quiet
     * channel into a zero height bar, which looked exactly
     * like no data at all.
     */
    const RSSI_MIN = -115;
    const RSSI_MAX = -20;

    function xForFreqMHz(f)
    {
        const v =
            (Math.max(F_MIN, Math.min(F_MAX, f)) - F_MIN) /
            (F_MAX - F_MIN);

        return left + v * (right - left);
    }

    function yForRSSI(r)
    {
        let v = (r - RSSI_MIN) / (RSSI_MAX - RSSI_MIN);

        v = Math.max(0, Math.min(1, v));

        return bottom - v * graphHeight;
    }

    // Overlapping Wi-Fi channels in the background
    if (document.getElementById("zbOverlay").checked)
    {
        [[1, 2412], [6, 2437], [11, 2462]].forEach(w =>
        {
            const x0 = xForFreqMHz(w[1] - 11);
            const x1 = xForFreqMHz(w[1] + 11);

            ctx.fillStyle = "rgba(0,120,190,0.10)";
            ctx.fillRect(x0, top, x1 - x0, bottom - top);

            ctx.strokeStyle = "rgba(0,150,230,0.35)";
            ctx.lineWidth = 1;
            ctx.strokeRect(x0, top, x1 - x0, bottom - top);

            ctx.fillStyle = "rgba(120,190,230,0.8)";
            ctx.font = "11px Arial";
            ctx.textAlign = "center";

            ctx.fillText(
                "Wi-Fi " + w[0],
                (x0 + x1) / 2,
                top - 8
            );
        });
    }

    // Grid
    ctx.font = "11px Arial";
    ctx.textAlign = "left";

    for (let r = RSSI_MAX; r >= RSSI_MIN; r -= 20)
    {
        const y = yForRSSI(r);

        ctx.strokeStyle = "#292929";
        ctx.lineWidth = 1;

        ctx.beginPath();
        ctx.moveTo(left, y);
        ctx.lineTo(right, y);
        ctx.stroke();

        ctx.fillStyle = "#777";
        ctx.fillText(r + " dBm", 4, y + 4);
    }

    // Mark the measured noise floor of the radio
    ctx.fillStyle = "#555";
    ctx.fillText("-115 dBm", 4, yForRSSI(RSSI_MIN) + 4);

    ctx.strokeStyle = "#444";

    ctx.beginPath();
    ctx.moveTo(left, bottom);
    ctx.lineTo(right, bottom);
    ctx.stroke();

    if (!zbData || !zbData.channels.length)
    {
        ctx.fillStyle = "#666";
        ctx.font = "13px Arial";
        ctx.textAlign = "center";

        ctx.fillText(
            "Waiting for the first sweep",
            (left + right) / 2,
            (top + bottom) / 2
        );

        return;
    }

    const maxFrames =
        Math.max(1, ...zbData.channels.map(c => c.frames));

    zbHits = [];

    zbData.channels.forEach(c =>
    {
        // 2 MHz wide, drawn a little wider to stay visible
        const x0 = xForFreqMHz(c.freq - 1.4);
        const x1 = xForFreqMHz(c.freq + 1.4);

        const current = (c.ch === zbData.current);
        const locked = (c.ch === zbData.locked);

        zbHits.push({
            ch: c.ch,
            x0: xForFreqMHz(c.freq - 2.5),
            x1: xForFreqMHz(c.freq + 2.5),
            y0: top,
            y1: bottom + 32
        });

        if (locked)
        {
            ctx.fillStyle = "rgba(255,200,80,0.10)";
            ctx.fillRect(x0 - 4, top, x1 - x0 + 8, bottom - top);

            ctx.strokeStyle = "rgba(255,200,80,0.7)";
            ctx.lineWidth = 1;
            ctx.strokeRect(x0 - 4, top, x1 - x0 + 8, bottom - top);
        }

        // Energy detect level
        if (c.ed !== 127)
        {
            // Always leave a visible sliver, even at the floor
            const y = Math.min(yForRSSI(c.ed), bottom - 2);

            ctx.fillStyle = current
                ? "rgba(120,200,255,0.55)"
                : "rgba(70,130,180,0.45)";

            ctx.fillRect(x0, y, x1 - x0, bottom - y);

            ctx.strokeStyle = "rgba(140,210,255,0.9)";
            ctx.lineWidth = 1;
            ctx.strokeRect(x0, y, x1 - x0, bottom - y);
        }

        // Strongest decoded frame
        if (c.max > -127)
        {
            const y = yForRSSI(c.max);

            ctx.strokeStyle = "rgba(255,144,48,0.95)";
            ctx.lineWidth = 2;

            ctx.beginPath();
            ctx.moveTo(x0 - 2, y);
            ctx.lineTo(x1 + 2, y);
            ctx.stroke();
        }

        // Frame count as a small bar above the axis
        if (c.frames > 0)
        {
            const h = 14 * (c.frames / maxFrames);

            ctx.fillStyle = "rgba(120,220,120,0.8)";
            ctx.fillRect(x0, bottom + 2, x1 - x0, h);
        }

        ctx.fillStyle = current ? "#fff" : "#999";
        ctx.font = current ? "bold 10px Arial" : "10px Arial";
        ctx.textAlign = "center";

        ctx.fillText(c.ch, (x0 + x1) / 2, bottom + 30);
    });

    ctx.fillStyle = "#666";
    ctx.font = "10px Arial";
    ctx.textAlign = "right";

    ctx.fillText(
        "blue = energy detect, orange = strongest frame, " +
        "green = frame count",
        right,
        top - 8
    );
}


let zbWaterfallData = null;


function setZbScan(mode)
{
    // Switch the panes right away, the device follows
    if (zbData)
    {
        zbData.scan = mode;
        applyZbScanUI();
    }

    zbWaterfallData = null;

    queueCommand("/api/mode?zbscan=" + mode);
}


function applyZbScanUI()
{
    const energy = (zbData && zbData.scan === 1);

    document.getElementById("zbScanFramesBtn")
        .classList.toggle("active", !energy);

    document.getElementById("zbScanEnergyBtn")
        .classList.toggle("active", energy);

    document.getElementById("zbFramesPane").style.display =
        energy ? "none" : "block";

    document.getElementById("zbEnergyPane").style.display =
        energy ? "block" : "none";
}


async function updateZbWaterfall()
{
    if (!zbData || zbData.scan !== 1 || scanMode !== "zb")
        return;

    try
    {
        const range =
            document.getElementById("zbRange").value;

        const response =
            await api("/api/zbwaterfall?range=" + range,
                        { cache: "no-store", signal: timeoutSignal(4000) });

        zbWaterfallData = await response.json();

        document.getElementById("zbRateInfo").innerText =
            zbWaterfallData.rate + " sweeps/s, " +
            zbWaterfallData.rows.length + " rows shown";

        drawZbWaterfall();
    }
    catch (e)
    {
        console.log(e);
    }
}


function drawZbWaterfall()
{
    const canvas = document.getElementById("zbWaterfall");

    const ctx = canvas.getContext("2d");

    const size = resizeCanvas(canvas, ctx);

    const width = size.width;
    const height = size.height;

    ctx.clearRect(0, 0, width, height);

    if (!zbWaterfallData || !zbWaterfallData.rows.length)
        return;

    const rows = zbWaterfallData.rows;

    // Same frequency mapping as the spectrum above
    const left = 58;
    const right = width - 15;

    const F_MIN = 2398;
    const F_MAX = 2487;

    function xForFreqMHz(f)
    {
        const v =
            (Math.max(F_MIN, Math.min(F_MAX, f)) - F_MIN) /
            (F_MAX - F_MIN);

        return left + v * (right - left);
    }

    const rowHeight = height / rows.length;

    for (let y = 0; y < rows.length; y++)
    {
        const values = rows[y].v;

        for (let c = 0; c < values.length; c++)
        {
            const level = values[c];

            if (level === 127)
                continue;

            const freq = 2405 + 5 * c;

            const x0 = xForFreqMHz(freq - 2.5);
            const x1 = xForFreqMHz(freq + 2.5);

            // Floor at -115 dBm, same as the spectrum
            let v = (level + 115) / 95;

            v = Math.max(0, Math.min(1, v));

            let rr, gg, bb;

            if (v < 0.33)
            {
                const t = v / 0.33;

                rr = 0;
                gg = Math.round(40 + 80 * t);
                bb = Math.round(80 + 120 * t);
            }
            else if (v < 0.66)
            {
                const t = (v - 0.33) / 0.33;

                rr = Math.round(50 + 205 * t);
                gg = Math.round(120 + 100 * (1 - t));
                bb = Math.round(200 * (1 - t));
            }
            else
            {
                const t = (v - 0.66) / 0.34;

                rr = 255;
                gg = Math.round(100 * (1 - t));
                bb = 0;
            }

            ctx.fillStyle =
                "rgb(" + rr + "," + gg + "," + bb + ")";

            ctx.fillRect(
                x0,
                y * rowHeight,
                Math.ceil(x1 - x0) + 1,
                Math.ceil(rowHeight) + 1
            );
        }
    }

    // Wi-Fi channel edges on top
    if (document.getElementById("zbOverlay").checked)
    {
        [[1, 2412], [6, 2437], [11, 2462]].forEach(w =>
        {
            const x0 = xForFreqMHz(w[1] - 11);
            const x1 = xForFreqMHz(w[1] + 11);

            ctx.strokeStyle = "rgba(255,255,255,0.25)";
            ctx.lineWidth = 1;
            ctx.setLineDash([4, 4]);

            ctx.beginPath();
            ctx.moveTo(x0, 0);
            ctx.lineTo(x0, height);
            ctx.moveTo(x1, 0);
            ctx.lineTo(x1, height);
            ctx.stroke();

            ctx.setLineDash([]);

            ctx.fillStyle = "rgba(220,235,245,0.7)";
            ctx.font = "11px Arial";
            ctx.textAlign = "center";

            ctx.fillText("Wi-Fi " + w[0], (x0 + x1) / 2, 12);
        });
    }
}


function setupZbEvents()
{
    const canvas = document.getElementById("zbSpectrum");

    canvas.addEventListener("click", async ev =>
    {
        if (!zbData)
            return;

        const rect = canvas.getBoundingClientRect();

        const x = ev.clientX - rect.left;
        const y = ev.clientY - rect.top;

        const hit = zbHits.find(h =>
            x >= h.x0 && x <= h.x1 && y >= h.y0 && y <= h.y1);

        if (!hit)
            return;

        // Clicking the locked channel again resumes the sweep
        const target = (zbData.locked === hit.ch) ? -1 : hit.ch;

        queueCommand("/api/mode?zbch=" + target);
    });
}


const zbColumns = [
    { key: "addr",   label: "Address", type: "str" },
    { key: "pan",    label: "PAN ID",  type: "str" },
    { key: "ch",     label: "Channel", type: "num" },
    { key: "rssi",   label: "RSSI",    type: "num" },
    { key: "lqi",    label: "LQI",     type: "num" },
    { key: "type",   label: "Last frame", type: "num" },
    { key: "frames", label: "Frames",  type: "num" },
    { key: "age",    label: "Age",     type: "num" }
];


function zbCellText(n, key)
{
    if (key === "rssi")
        return n.rssi + " dBm";

    if (key === "age")
        return tableAge("zb|" + n.addr, n.age) + " s";

    if (key === "type")
        return zbTypeText(n.type);

    if (key === "addr")
        return n.addr + (n.ext ? " (ext)" : "");

    return n[key];
}


function setZbSort(key)
{
    if (zbSortKey === key)
    {
        zbSortDir = -zbSortDir;
    }
    else
    {
        zbSortKey = key;

        const col = zbColumns.find(c => c.key === key);

        zbSortDir = (col && col.type === "num") ? -1 : 1;
    }

    buildZbHead();
    updateZbTable();
}


function buildZbHead()
{
    const thead = document.getElementById("zbHead");

    const tr = document.createElement("tr");

    shownColumns("zb", zbColumns).forEach(c =>
    {
        const th = document.createElement("th");

        th.innerHTML =
            c.label +
            (zbSortKey === c.key
                ? " <span class='arrow'>" +
                  (zbSortDir > 0 ? "\u25B2" : "\u25BC") +
                  "</span>"
                : "");

        th.onclick = () => setZbSort(c.key);

        tr.appendChild(th);
    });

    thead.innerHTML = "";
    thead.appendChild(tr);
}


function updateZbTable()
{
    const tbody = document.getElementById("zbTable");

    if (!zbData)
        return;

    const col = zbColumns.find(c => c.key === zbSortKey);

    const list = zbData.nodes.slice();

    list.sort((a, b) =>
    {
        const va = a[zbSortKey];
        const vb = b[zbSortKey];

        if (col && col.type === "num")
            return (va - vb) * zbSortDir;

        return String(va).localeCompare(
            String(vb),
            undefined,
            { numeric: true, sensitivity: "base" }
        ) * zbSortDir;
    });

    tbody.innerHTML = "";

    list.forEach(n =>
    {
        const tr = document.createElement("tr");

        tr.innerHTML =
            shownColumns("zb", zbColumns).map(c =>
                "<td>" + escapeHTML(String(zbCellText(n, c.key))) +
                "</td>"
            ).join("");

        tickAgeCell(tr, shownColumns("zb", zbColumns),
                    () => zbCellText(n, "age"));

        tbody.appendChild(tr);
    });

    const pans = new Set(list.map(n => n.pan));

    let info;

    if (!zbData.available)
    {
        info = "IEEE 802.15.4 is not compiled into this core build";
    }
    else
    {
        info =
            list.length + " nodes in " + pans.size + " PANs | " +
            zbData.frames + " frames" +
            " | " + zbData.edok + " energy readings" +
            (zbData.edfail ? ", " + zbData.edfail + " failed" : "") +
            ", rx armed " + zbData.rxarmed + "x" +
            (zbData.drops ? ", " + zbData.drops + " dropped" : "") +
            (zbData.rxerrors
                ? ", " + zbData.rxerrors + " rx errors"
                : "") +
            " | channel " + zbData.current +
            (zbData.locked >= 0
                ? " (locked, click again to resume sweeping)"
                : " (sweeping, click a channel to lock onto it)");

        if (zbData.scan === 0 && !zbData.frames)
        {
            info +=
                " | nothing decoded yet, the energy detect bars" +
                " work without traffic";
        }

        if (zbData.note)
            info += " | " + zbData.note;
    }

    document.getElementById("zbInfo").innerText = info;
}


// ==========================================================
// Network table
// ==========================================================

/*
 * Fixed widths in px, padding included. With automatic layout
 * the browser re-measured the columns on every update, and the
 * whole table shifted sideways whenever a longer vendor name or
 * a three-digit age appeared. SSID takes whatever is left.
 */
const columns = [
    { key: "ssid",      label: "SSID",     type: "str" },
    { key: "bssid",     label: "BSSID",    type: "str", width: 132 },
    { key: "vendor",    label: "Vendor",   type: "str", width: 148 },
    { key: "band",      label: "Band",     type: "str", width: 60 },
    { key: "channel",   label: "Channel",  type: "num", width: 78 },
    { key: "bandwidth", label: "Width",    type: "num", width: 64 },
    { key: "nss",       label: "NSS",      type: "num", width: 54 },
    { key: "sec",       label: "Security", type: "str", width: 126 },
    { key: "std",       label: "Standard", type: "num", width: 96 },
    { key: "caps",      label: "Capabilities", type: "str", width: 120 },
    { key: "clients",   label: "Stations", type: "num", width: 76 },
    { key: "rssi",      label: "RSSI",     type: "num", width: 76 },
    { key: "seen",      label: "Known",    type: "num", width: 70,
      hidden: true },
    { key: "since",     label: "Seen for", type: "num", width: 76,
      hidden: true },
    { key: "age",       label: "Age",      type: "num", width: 60 },
    { key: "tl",        label: "Timeline 2h", type: "num", width: 132,
      hidden: true }
];


/*
 * A single number for the notes column.
 *
 * The weights are a judgement, not a measurement: one red
 * outranks any number of amber, one amber any number of blue.
 * That is the order someone scanning the table wants, but it
 * is worth knowing that the number itself means nothing.
 */
function noteScore(n)
{
    return noteScoreOf(networkNotes(n));
}


function noteScoreOf(notes)
{
    let red = 0, amber = 0, pink = 0, blue = 0;

    notes.forEach(note =>
    {
        if (note[0] === "#d08080") red++;
        else if (note[0] === "#c8a050") amber++;
        else if (note[0] === "#e070c0") pink++;
        else blue++;
    });

    // Red outweighs any number of amber, amber any number of blue,
    // blue any number of pink: an unknown element is the least a
    // reader has to act on
    return red * 1000000 + amber * 10000 + blue * 100 + pink;
}


/*
 * BSS colour (802.11ax): HE stations ignore frames of another
 * colour for spatial reuse. An AP switches when it finds a
 * neighbour on the channel using its colour, announcing the new
 * one over a few beacons; bcc is [new colour, seconds since, how
 * many switches seen].
 */
/*
 * Spatial Reuse Parameter Set (sr, ext 39, 11ax): SR Control, bit 0
 * PSR disallowed, 1 non-SRG OBSS PD disallowed, 2 non-SRG offset
 * present, 3 SRG information present. A client hearing another BSS
 * (another colour) below the OBSS PD level, -82 dBm plus the offset,
 * may take it for noise and send, at lower power; without an offset
 * up to -62 dBm. The SRG, the BSSs of one operator, has levels of its
 * own and is named by a colour bitmap and a partial BSSID bitmap.
 */
function srText(n)
{
    const s = n.sr;

    if (!s || !s.length)
        return "";

    const c = s[0];
    let at = 1;
    const parts = [];
    const nonSrg = c & 4 ? s[at++] : null;

    parts.push(c & 2 ? "OBSS PD off for other BSSs"
               : "OBSS PD up to " + (nonSrg !== null ? nonSrg - 82 : -62) +
                 " dBm for other BSSs");

    if ((c & 8) && at + 18 <= s.length)
    {
        const colours = [];
        let partial = 0;

        for (let i = 0; i < 64; i++)
        {
            if (s[at + 2 + (i >> 3)] & (1 << (i & 7)))
                colours.push(i);

            if (s[at + 10 + (i >> 3)] & (1 << (i & 7)))
                partial++;
        }

        parts.push("SRG " + (s[at] - 82) + " to " + (s[at + 1] - 82) +
                   " dBm" +
                   (colours.length ? ", colours " +
                       colours.map(k => k + srgHeardText(n, k)).join(", ")
                    : "") +
                   (partial ? ", " + partial + " partial BSSID" +
                              (partial > 1 ? "s" : "") : ""));
    }

    parts.push(c & 1 ? "PSR disallowed" : "PSR allowed");

    return parts.join(" \u00b7 ");
}

// " (Office)": who on the same channel uses an SRG colour
function srgHeardText(n, colour)
{
    const names = [...new Set(sameChannelNets(n)
        .filter(o => o.color && o.color[0] === colour)
        .map(o => o.ssid || o.bssid))];

    return names.length ? " (" + names.slice(0, 2).join(", ") +
                          (names.length > 2 ? ", \u2026" : "") + ")" : "";
}

function bssColorText(n)
{
    const parts = [];

    if (n.color)
        parts.push(n.color[0] + (n.color[1] ? " (disabled)" :
                                 n.color[0] === 0 ? " (none)" : ""));

    if (n.bcc)
        parts.push("switch to " + n.bcc[0] + " announced " +
                   uptimeText(n.bcc[1]) + " ago" +
                   (n.bcc[2] > 1 ? ", " + n.bcc[2] + " switches seen" : ""));

    return parts.join(" \u00b7 ");
}


/*
 * BSS Max Idle Period (90): how long the AP keeps a station that
 * sends nothing associated; a sleeping station has to send a
 * keep-alive within it. Units of 1000 TU, 1.024 s.
 */
// [asked, options, granted, options] of a station
function stationIdleText(v)
{
    if (!v)
        return "";

    return [v[0] ? "asks " + maxIdleText(v.slice(0, 2)) : "",
            v[2] ? "AP grants " + maxIdleText(v.slice(2, 4)) : ""]
        .filter(x => x).join(" \u00b7 ");
}


function maxIdleText(v)
{
    if (!v || !v[0])
        return "";

    return Math.round(v[0] * 1.024) + " s" +
        (v[1] & 1 ? ", protected keep-alive" : "");
}


/*
 * The beacon timestamp runs from when the BSS started, usually
 * when the AP booted. Some APs start it elsewhere, so anything
 * beyond three years is not taken for an uptime.
 */
function tsfUpText(n)
{
    if (n.tsfup === undefined)
        return "";

    const up = n.tsfup > 3 * 365 * 86400
        ? "timer not counting from the start"
        : "\u2248 " + uptimeText(n.tsfup) + " (beacon timestamp)";

    return up + (n.tsfreset
        ? ", reset " + uptimeText(n.tsfreset[1]) + " ago" +
          (n.tsfreset[0] > 1 ? " (" + n.tsfreset[0] + " resets seen)" : "")
        : "");
}


/*
 * An IBSS has no AP: its stations take turns sending the beacon,
 * all with the same BSSID. The ATIM window is how long they stay
 * awake after each beacon to announce buffered frames.
 */
function ibssText(n)
{
    if (!n.ibss)
        return "";

    return "IBSS, no access point: the stations send the beacons " +
        "in turn" +
        (n.atim === undefined ? ""
            : n.atim ? ", ATIM window " + n.atim + " TU"
            : ", ATIM window 0 (no power save)");
}


/*
 * The channels an ad-hoc network's other members were heard on,
 * besides the one of the member the row shows. "ibssm" from the
 * firmware: [address, channel, RSSI, seconds ago, 1 for the shown one].
 */
function ibssOtherChannels(n)
{
    return [...new Set((n.ibssm || []).map(m => m[1]))]
        .filter(ch => ch !== n.channel)
        .sort((a, b) => a - b);
}


// One line per member, the shown one marked
function ibssMembersText(n)
{
    return (n.ibssm || [])
        .slice()
        .sort((a, b) => b[4] - a[4] || a[1] - b[1] || b[2] - a[2])
        .map(([mac, ch, rssi, ago, shown]) =>
            mac + " \u00b7 channel " + ch + " \u00b7 " + rssi + " dBm \u00b7 " +
            ago + " s ago" + (shown ? " (shown)" : ""))
        .join("<br>");
}


/*
 * The same idea as the Features column on the stations page,
 * for the AP side. Only things a client would act on: what it
 * can use for roaming, and whether management frames are
 * protected. Anything odd about the BSS lives in the notes
 * column, not here.
 */
function apCapsText(n)
{
    const flags = [];

    // No AP at all: a client joins it differently
    if (n.ibss) flags.push("Ad-hoc");

    if (n.k) flags.push("11k");
    if (n.v) flags.push("11v");
    if (n.r) flags.push("11r");

    if (n.mfpr) flags.push("PMF req");
    else if (n.mfpc) flags.push("PMF");

    if (n.hs20) flags.push("HS2.0");
    if (n.preauth) flags.push("Pre-Auth");
    if (n.owetrans) flags.push("OWE-TM");
    if (n.wps) flags.push("WPS");
    if (n.mbssid) flags.push("MBSSID");
    if (n.mld) flags.push("MLO");

    return flags.length ? flags.join(", ") : "-";
}


function cellValue(n, key)
{
    if (key === "tl")
        return timelineMissed(n.bssid, TIMELINE_COLUMN);

    if (key === "band")
        return n.six ? "6" : isBand24(n.channel) ? "2.4" : "5";

    if (key === "notes")
        return noteScore(n);

    if (key === "caps")
        return apCapsText(n);

    if (key === "bandwidth")
        return networkWidthMHz(n);

    return n[key];
}


function meshPathText(id)
{
    if (id === 0) return "HWMP";
    if (id === 1) return "vendor specific";

    return "id " + id;
}


function meshMetricText(id)
{
    if (id === 0) return "airtime";
    if (id === 1) return "vendor specific";

    return "id " + id;
}


function meshAuthText(id)
{
    if (id === 0) return "none";
    if (id === 1) return "SAE";
    if (id === 2) return "802.1X";

    return "id " + id;
}


/*
 * NAN (Wi-Fi Aware) beacons come from a cluster ID, 50:6F:9A:01:xx:xx,
 * not from an AP. They carry no SSID and would look like a hidden
 * network otherwise.
 */
function isNan(n)
{
    return /^50:6F:9A:01:/i.test(n.bssid || "");
}

/*
 * The NAN element of a cluster beacon, [master preference, random
 * factor, the anchor master's preference and random factor, hops to
 * the anchor master], -1 where the attribute was missing. A master
 * preference of 0 means the device cannot become master; 0 hops
 * means the sender is the anchor master itself.
 * "master preference 128, random factor 37 · anchor master 2 hops away
 * (preference 254, random factor 9)"
 */
function nanText(n)
{
    if (!Array.isArray(n.nan))
        return "";

    const [pref, rand, amPref, amRand, hops] = n.nan;
    const parts = [];

    if (pref >= 0)
        parts.push("master preference " + pref +
                   (pref === 0 ? " (not master capable)" : "") +
                   ", random factor " + rand);

    if (amPref >= 0)
        parts.push(hops === 0
            ? "is the anchor master"
            : "anchor master " + hops + " hop" + (hops > 1 ? "s" : "") +
              " away (preference " + amPref + ", random factor " +
              amRand + ")");

    return parts.join(" \u00b7 ");
}

function ssidLabel(n)
{
    return isNan(n) ? "NAN cluster (Wi-Fi Aware)" : n.ssid;
}

function cellText(n, key)
{
    if (key === "ssid")
    {
        if (isNan(n))
            return ssidLabel(n);

        if (n.mesh)
            return n.ssid + " [mesh]";

        return n.resolved ? (n.ssid + " *") : n.ssid;
    }

    if (key === "band")
        return netBandText(n);

    // An ad-hoc network heard on other channels as well: "11 (+1, 44)"
    if (key === "channel" && ibssOtherChannels(n).length)
        return n.channel + " (+" + ibssOtherChannels(n).join(", ") + ")";

    if (key === "bandwidth")
        return widthText(n);

    if (key === "nss")
        return n.nss ? n.nss + "SS" : "-";

    if (key === "std")
    {
        /*
         * The highest generation is the last entry of the list
         * anyway, so spelling it out twice only costs width.
         * Without a list the short form still has to carry it.
         */
        const list = modeList(n.modes);

        return list ? n.std + "  \u00b7  " + list : stdShort(n.std);
    }

    if (key === "caps")
        return apCapsText(n);

    // Not heard: this sensor cannot receive 6 GHz
    if (key === "rssi")
        return n.six ? "-" : n.rssi + " dBm";

    if (key === "age")
        return ageCellText(tableAge("net|" + n.bssid, n.age));

    if (key === "seen")
        return timeSpanText(tableAge("netseen|" + n.bssid, n.seen), true);

    // Older firmware sends no since: as long as known
    if (key === "since")
        return timeSpanText(tableAge("netsince|" + n.bssid,
                                     n.since !== undefined ? n.since : n.seen),
                            true);

    if (key === "clients")
        return n.sta >= 0 ? (n.clients + " (" + n.sta + ")") : n.clients;

    if (key === "sec")
    {
        let s = n.sec;

        if (n.mfpr)
            s += " +PMF";

        return s;
    }

    return n[key];
}


function setSort(key)
{
    if (sortKey === key)
    {
        sortDir = -sortDir;
    }
    else
    {
        sortKey = key;

        const col = columns.find(c => c.key === key);

        sortDir = (col && col.type === "num") ? -1 : 1;
    }

    buildTableHead();
    updateNetworkTable();
}


/*
 * The notes of one BSS boiled down to a few characters.
 *
 * The table cannot carry the texts, but it can say that there
 * is something to read, and of which kind, so the eye finds
 * the rows worth hovering over.
 */
function noteBadges(n)
{
    // Its graphs recorded on the sensor without a viewer
    const kept = n.wk
        ? " <span class='wkBadge' title='graphs recorded on the sensor " +
          "(Settings, Capture)'>" + GRAPH_ICON + "</span>" : "";

    return noteBadgesBase(n) + kept;
}

// A small line chart, in the colour of the text around it
const GRAPH_ICON = "<svg viewBox='0 0 24 24' aria-hidden='true'>" +
    "<path d='M3 19h18 M4 15l5-6 4 4 7-8' fill='none' " +
    "stroke='currentColor' stroke-width='2.5' stroke-linecap='round' " +
    "stroke-linejoin='round'/></svg>";

function noteBadgesBase(n)
{
    const badges = noteBadgesOf(networkNotes(n));

    if (!n.cfgn)
        return badges;

    // A changed configuration is neither good nor bad: no colour.
    // Dimmed for a BSS that does not ring the bell.
    const delta = n.cfgmute
        ? "<span class='dim' title='configuration changed, " +
          "not notified'>\u0394</span>"
        : "<span title='configuration changed'>\u0394</span>";

    return networkNotes(n).length ? badges + " " + delta : delta;
}


/*
 * The configuration changes the sensor saw, newest first:
 * [seconds ago, what, from, to]. A restart has the uptime it
 * ended as "from".
 */
/*
 * The CHANGES section, with the checkbox whether this BSS rings the
 * bell beside its title (kept on the sensor); also without changes
 * for a BSS that was muted, so it can be turned back on.
 */
function configChangeSection(n)
{
    const rows = configChangeRows(n);

    if (!rows.length && !n.cfgmute)
        return "";

    const notify = snapshotView ? "" :
        " <label class='tipNotify'><input type='checkbox'" +
        (n.cfgmute ? "" : " checked") +
        " onclick='event.stopPropagation()'" +
        " onchange='window.setCfgNotify(\"" + n.bssid + "\", this.checked)'>" +
        " notify about changes</label>";

    return "<div class='tipSec'>CHANGES" + notify + "</div>" + tipRows(rows);
}

/*
 * The 6 GHz links whose BSS Parameters Change Count (RNR) rose at
 * least three times within the last hour, from the changes kept:
 * [{link, rises, span seconds}]
 */
function sixLinkRises(n)
{
    if (!n.cfgch)
        return [];

    const fromBell = snapshotView ? [] : cfgList.changes
        .filter(c => c[2] === n.bssid)
        .map(c => [c[1], c[4], c[5], c[6]]);

    const list = fromBell.length > n.cfgch.length ? fromBell : n.cfgch;
    const links = {};

    list.forEach(([ago, what, from, to]) =>
    {
        const a = what === "6 GHz link parameters" &&
                  /^link (\d+): (\d+)$/.exec(from);
        const b = a && /^link (\d+): (\d+)$/.exec(to);

        if (!b || a[1] !== b[1] || ago > 3600)
            return;

        const l = links[a[1]] || (links[a[1]] = { link: +a[1], rises: 0,
                                                  span: 0 });

        // Counted modulo 256, by its own steps
        l.rises += (+b[2] - +a[2] + 256) % 256;
        l.span   = Math.max(l.span, ago);
    });

    return Object.values(links).filter(l => l.rises >= 3);
}

function configChangeRows(n)
{
    if (!n.cfgch)
        return [];

    // The bell's list keeps more of them, 64 for all BSSs together
    const fromBell = snapshotView ? [] : cfgList.changes
        .filter(c => c[2] === n.bssid)
        .map(c => [c[1] + Math.round((Date.now() - cfgFetchAt) / 1000),
                   c[4], c[5], c[6]]);

    const list = (fromBell.length > n.cfgch.length ? fromBell : n.cfgch)
        .slice().sort((a, b) => a[0] - b[0]);

    // What came in together shares one row
    const rows = [];

    list.forEach(([ago, what, from, to]) =>
    {
        const last = rows[rows.length - 1];
        const text = configChangeText(what, from, to);

        if (last && Math.abs(last.ago - ago) <= 2)
            last[1] += "<br>" + text;
        else
            rows.push(Object.assign([agoSpan(secondsText(ago) + " ago", ago,
                                             Date.now()), text],
                                    { ago: ago }));
    });

    if (n.bvn > 1)
        rows.push([null, "<span class='dim'>" + n.bvn + " versions of " +
            "the beacon kept: Beacons tab of the pinned tooltip</span>"]);

    const older = n.cfgn - list.length;

    if (older > 0)
        rows.push([null, "<span class='dim'>" + older + " earlier change" +
            (older === 1 ? "" : "s") + " no longer kept, " + n.cfgn +
            " since the sensor started</span>"]);

    return rows;
}


function noteBadgesOf(notes)
{
    if (!notes.length)
        return "<span class='dim'>-</span>";

    // Left to right by weight: unknown, state of the air, odd,
    // worth fixing
    const groups = [
        ["#e070c0", "?"],
        ["#7aaed0", "%"],
        ["#c8a050", "!"],
        ["#d08080", "\u2715"]
    ];

    return groups
        .map(g =>
        {
            const count =
                notes.filter(note => note[0] === g[0]).length;

            if (!count)
                return "";

            // Beyond four the row would get wider than it is worth
            return "<span style='color:" + g[0] + "'>" +
                   g[1].repeat(Math.min(count, 4)) +
                   (count > 4 ? "+" : "") + "</span>";
        })
        .filter(x => x)
        .join(" ");
}


function buildTableHead()
{
    const thead =
        document.getElementById("networkHead");

    const tr = document.createElement("tr");

    shownColumns("networks", columns).forEach(c =>
    {
        const th = document.createElement("th");

        th.innerHTML =
            c.label +
            (sortKey === c.key
                ? " <span class='arrow'>" +
                  (sortDir > 0 ? "\u25B2" : "\u25BC") +
                  "</span>"
                : "");

        if (c.key === "clients")
        {
            th.title =
                "Observed stations (BSS load figure from the AP)";
        }

        if (c.width)
            th.style.width = c.width + "px";

        th.onclick = () => setSort(c.key);

        tr.appendChild(th);
    });

    const thNotes = document.createElement("th");

    thNotes.innerHTML =
        "\u26a0" +
        (sortKey === "notes"
            ? " <span class='arrow'>" +
              (sortDir > 0 ? "\u25B2" : "\u25BC") +
              "</span>"
            : "");

    thNotes.title =
        "Hints that the tooltip spells out. Pink is an element this " +
        "sensor does not decode, blue the current state of the " +
        "air, amber something odd but harmless, red something that " +
        "should be fixed. Sorting weights one red above any number " +
        "of amber, one amber above any number of blue and one blue " +
        "above any number of pink.";

    thNotes.onclick = () => setSort("notes");

    thNotes.style.width = "50px";

    tr.appendChild(thNotes);

    const th = document.createElement("th");

    th.innerHTML = "pcap";
    th.title =
        "What of this AP is in the capture buffer right now, " +
        "as a pcap file for Wireshark. The newest beacon is " +
        "always held, further frames are probe responses and " +
        "whatever else is enabled. The count is a snapshot: the " +
        "ring drops its oldest entries once it is full.";

    th.style.cursor = "default";
    th.style.width = "88px";

    tr.appendChild(th);

    thead.innerHTML = "";
    thead.appendChild(tr);
}


let sixGhzList = [];


function sixAgeKey(e)
{
    return "six|" + e.bssid + "|" + e.ch + "|" + (e.ssid || "");
}

/*
 * A row of the 6 GHz list in the columns of the BSSID table. A BSS a
 * Multi-Link probe response described in full (e.net) fills them as
 * a heard one does, but RSSI; one only announced in a Reduced
 * Neighbor Report has name, address, channel and width.
 */
function sixRowHtml(e)
{
    const n = e.net;
    const td = x => "<td>" + x + "</td>";
    const cell = key => n ? escapeHTML(String(cellText(n, key))) : "-";

    return td((e.ssid ? escapeHTML(e.ssid)
                      : "<span class='dim'>unknown</span>") +
              (e.same ? " <span class='dim'>(same SSID)</span>" : "")) +
        td(escapeHTML(e.bssid)) +
        td(n ? cell("vendor") : escapeHTML(e.vendor || "-")) +
        td("6 GHz") +
        td(e.ch) +
        td(n ? cell("bandwidth")
             : (e.width ? e.width + " MHz" : "-") +
               (sixWidths(e).length ? " <span class='dim'>(" +
                   sixWidths(e).join(" / ") + ")</span>" : "")) +
        td(cell("nss")) +
        td(cell("sec")) +
        td(cell("std")) +
        td(cell("caps")) +
        td(n ? cell("clients") : "-") +
        td(sixReporterCell(e)) +
        td("") +
        td("") +
        td((n ? noteBadges(n) : "") +
           (sixDisabled(e)
               ? " <span class='sixDisabled' title='" +
                 escapeHTML(sixDisabledText) + "'>disabled</span>"
               : sixTtlmOff(e)
               ? " <span class='sixDisabled' title='" +
                 escapeHTML(sixTtlmText) + "'>off (TTLM)</span>" : "") +
           sixDiscoveryButton(e));
}

/*
 * Discovery: the APs of the same MLD that a Multi-Link probe request
 * can go to, those in the table with a Multi-Link element that
 * announce this BSS. 5 GHz first, then 2.4 GHz, each by RSSI.
 */
function sixProbeCandidates(e)
{
    const rssi = o => o.rssi || -127;

    // Its own MLD (0), or that of one of its nontransmitted BSSIDs
    // (1 to 254), which the request names; not 255, another one.
    // That nontransmitted BSSID itself first: asked directly, it
    // describes its own MLD (hostapd ignores the MLD ID otherwise)
    const own = sixAnnouncingMlds(e)
        .filter(o => { const m = sixMldOf(e, o.bssid);
                       return !m || m.id !== 255; });
    const ntx = networks.filter(o => o.mld && o.ntx && !o.six &&
        (e.reps || []).some(r =>
        {
            const m = sixMldOfRep(r);

            return m && m.id === o.ntx[1] && m.id > 0 && r[0] === o.ntx[0];
        }));
    const order = (a, b) => (netIs24(a) - netIs24(b)) || (rssi(b) - rssi(a));

    // A nontransmitted BSSID the AP's RNR names by another address:
    // that one first, the AP uses it
    const direct = [];

    ntx.sort(order).forEach(o =>
    {
        if (o.ntxrnr)
            direct.push(Object.assign({}, o, { to: o.ntxrnr[0] }));

        direct.push(o);
    });

    return direct.concat(own.sort(order));
}

/*
 * A nontransmitted BSSID whose address in the RNR of another link of
 * its AP MLD is not the one its index gives (ntxrnr: [that address,
 * the AP whose RNR says so])
 */
function ntxRnrText(n)
{
    const by = apNameFor(n.ntxrnr[1]);

    return "Address differs: the RNR of " + by +
        (by === n.ntxrnr[1] ? "" : " (" + n.ntxrnr[1] + ")") +
        " names this link " + n.ntxrnr[0] + ", but index " + n.ntx[1] +
        " of the Multiple BSSID set of " + n.ntx[0] + " gives " + n.bssid +
        ". A client that goes by the index addresses the wrong one; " +
        "Discovery asks both";
}

// The key of a Discovery candidate: its BSSID, or with to the
// address an RNR names it by
const sixCandKey = o => o.to ? o.bssid + ">" + o.to : o.bssid;

// The APs in the table that announce it and send a Multi-Link element
function sixAnnouncingMlds(e)
{
    return networks.filter(o => o.mld && !o.six &&
                                sixAnnouncedBy(e, o.bssid));
}

/*
 * 6 GHz BSSID -> { at: when the last request went, next: the
 * candidate the next click takes }. Without an answer each click
 * takes the next one, after the last the first again.
 */
const sixProbes = {};

// The sensor's last multi-link probe request: {bssid, ago, answered}
let mlProbeLast = null;

/*
 * On every row, greyed out once a multi-link response has described
 * the BSS or while no AP MLD that announces it is there to ask; the
 * label then says why, the title more. A description goes out of
 * date when the link's BSS Parameters Change Count in the RNR moves
 * (prof.stale): then it may be asked again, the title says why.
 * Not passive: the title says so, and lists the candidates.
 */
function sixDiscoveryButton(e)
{
    // No AP announces it any more: nobody to ask
    if (e.absent)
        return " <button class='small sixDiscover' disabled title='Absent: " +
               "no AP announces it any more, so there is none to ask'>" +
               "absent</button>";

    const list = sixProbeCandidates(e);
    const p = sixProbes[e.bssid];
    const fresh = e.prof && !e.prof.stale;
    const waiting = p && !fresh && Date.now() - p.at < 6000;
    const noAnswer = p && !waiting && !fresh;
    const ap = list.length ? list[(p ? p.next : 0) % list.length] : null;
    const mlds = sixAnnouncingMlds(e);

    const why = fresh
        ? "Already described by a multi-link " +
          (e.prof.from === 1 ? "association" : "probe") + " response."
        : !mlds.length
        ? "Not multi-link: no AP announcing it on 2.4 or 5 GHz sends a " +
          "Multi-Link element, so there is no AP MLD to ask."
        : !ap
        ? "Not a link of an MLD of the announcing APs (MLD ID 255 in " +
          "their RNR): a multi-link probe to them would not describe it."
        : "";

    // The last request went to the one before and was answered:
    // only without this link
    const prev = p && list.length ? list[(p.next - 1 + list.length) %
                                         list.length] : null;
    const without = noAnswer && prev && mlProbeLast &&
        mlProbeLast.answered &&
        mlProbeLast.bssid === (prev.to || prev.bssid);

    const label = waiting ? "waiting\u2026"
        : without && ap ? "answered without it, try " +
                          bandOfChannel(ap.channel) + " ch " + ap.channel
        : noAnswer && ap ? "no answer, try " + bandOfChannel(ap.channel) +
                           " ch " + ap.channel
        : !fresh && !mlds.length ? "no multi-link"
        : !fresh && !ap ? "other MLD"
        : "Discovery";

    const where = o =>
    {
        const m = sixMldOf(e, o.bssid);

        return bandOfChannel(o.channel) + " ch " + o.channel + " " +
               (o.to || o.bssid) +
               (o.to ? " (nontransmitted BSSID, as its AP's RNR names it)"
                : o.ntx ? " (nontransmitted BSSID" +
                          (o.ntxrnr ? ", as its index gives it)" : ")")
                : m && m.id ? " (MLD ID " + m.id + ")" : "");
    };

    const title = why ||
        (e.prof && e.prof.stale
            ? "Changed since its description: the AP MLD announces a " +
              "new BSS Parameters Change Count for this link.\n" : "") +
        (without
            ? "The last request was answered, but without this link: " +
              "the AP described only the links of another MLD.\n" : "") +
        "Warning: not passive. The sensor sends one multi-link probe " +
        "request from a random address to " + where(ap) +
        ", and the AP sees a client probing it. Its answer describes " +
        "this 6 GHz BSS in full and goes into that AP's capture, the " +
        "request too.\nCandidates, one per click while none answers: " +
        list.map((o, i) => (i + 1) + ". " + where(o)).join(", ");

    const quoted = escapeHTML(title).replace(/'/g, "&#39;");

    return " <span class='sixDiscoverWrap' title='" + quoted + "'>" +
        "<button class='small sixDiscover'" +
        (why || waiting ? " disabled" : "") +
        " title='" + quoted + "'" +
        (why ? "" : " onclick=\"event.stopPropagation(); sixDiscover('" +
                    e.bssid + "', '" + sixCandKey(ap) + "')\"") + ">" +
        label + "</button></span>";
}

async function sixDiscover(six, ap)
{
    const e = sixGhzList.find(x => x.bssid === six);
    const list = e ? sixProbeCandidates(e) : [];
    const i = Math.max(0, list.findIndex(o => sixCandKey(o) === ap));
    const cand = list[i];

    sixProbes[six] = { at: Date.now(), next: i + 1 };
    updateSixTable();

    try
    {
        // The MLD the link belongs to, as the AP's RNR numbers it; a
        // nontransmitted BSSID asked directly is its own MLD (0)
        const bssid = cand ? cand.bssid : ap;
        const m = e ? sixMldOf(e, bssid) : null;

        const response = await api("/api/mlprobe?bssid=" + bssid +
                                   (cand && cand.to ? "&to=" + cand.to : "") +
                                   (m && m.id ? "&mldid=" + m.id : ""),
                                   { cache: "no-store" });

        if (!response.ok)
        {
            sixProbes[six].at = 0;
            alert("Discovery: " + (await response.text()));
        }
    }
    catch (err)
    {
        sixProbes[six].at = 0;
    }

    // The answer, if any, with the next lists; once more after the
    // button gave up waiting
    setTimeout(updateNetworks, 1500);
    setTimeout(() => { updateNetworks(); updateSixTable(); }, 6500);
}

function updateSixTable()
{
    const tbody = document.getElementById("sixTable");

    tbody.innerHTML = "";

    const all = sixShown().slice();
    const list = all.filter(matchesSixFilter);

    list.sort((a, b) => a.ch - b.ch);

    list.forEach(e =>
    {
        const tr = document.createElement("tr");

        tr.innerHTML = sixRowHtml(e);

        tickCell(tr.cells[tr.cells.length - 3],
                 () => timeSpanText(tableAge("sixseen|" + sixAgeKey(e),
                                             e.seen), true));
        tickCell(tr.cells[tr.cells.length - 2],
                 () => ageCellText(tableAge(sixAgeKey(e), e.age)));

        // Over the Discovery button its own title shows, not the
        // BSS tooltip on top of it
        const overButton = ev => ev.target.closest &&
                                 ev.target.closest(".sixDiscoverWrap");

        tr.addEventListener("mouseenter", ev =>
        {
            if (overButton(ev))
                return hideTip();

            showTip(sixTooltip(e), ev.clientX, ev.clientY, true);
        });

        tr.addEventListener("mousemove", ev =>
        {
            if (overButton(ev))
                return hideTip();

            showTip(sixTooltip(e), ev.clientX, ev.clientY, true);
        });

        tr.addEventListener("mouseleave", hideTip);

        pinOnClick(tr, () => sixTooltip(e));

        tbody.appendChild(tr);
    });

    document.getElementById("sixInfo").innerText = showAbsent
        ? (list.length < all.length ? list.length + " of " + all.length
                                    : list.length) +
          " absent, no longer announced, as last announced"
        : list.length < all.length
            ? list.length + " of " + all.length + " BSS announced out of " +
              "band match the filter"
        : list.length
            ? list.length + " BSS announced out of band" +
              (list.some(e => e.net)
                  ? ", " + list.filter(e => e.net).length +
                    " described in full by a multi-link response"
                  : "")
            : "none announced by any AP in range";
}


/*
 * The APs that announce a 6 GHz BSS, often one per band of the same
 * device: from the network table while one is there, else from what
 * the entry kept of it, since the table ages out after two minutes
 * (sooner when it is full), the 6 GHz list as well. Firmware
 * before 3.1.15 sends only the last one (reporter, repssid, repch),
 * before 1.72.1 only its address. 2.4 GHz first, then by channel.
 */
const SIX_OPCLASS_WIDTH =
    { 131: 20, 132: 40, 133: 80, 134: 160, 135: 80, 136: 20, 137: 320 };

function sixReporters(e)
{
    const raw = e.reps && e.reps.length
        ? e.reps.map(r => ({ bssid: r[0], ssid: r[1], ch: r[2],
                             opclass: r[3], mld: sixMldOfRep(r) }))
        : [{ bssid: e.reporter, ssid: e.repssid || "",
             ch: e.repch || 0, opclass: e.opclass, mld: null }];

    return raw.map(r =>
    {
        const live = networks.find(o => o.bssid === r.bssid);
        const known = apNameFor(r.bssid);

        return {
            bssid: r.bssid,
            name: known !== r.bssid ? known : r.ssid,
            ch: live ? live.channel : r.ch,
            width: SIX_OPCLASS_WIDTH[r.opclass] || 0,
            mld: r.mld,
            gone: !live
        };
    }).sort((a, b) => a.ch - b.ch);
}

/*
 * The MLD Parameters of one announcement, from 3.2.18 on: [.., age,
 * MLD ID, link ID, BSS Parameters Change Count, disabled], or -1 in
 * place of the MLD ID when the RNR gives none. MLD ID 0 is the
 * announcing AP's own MLD, 1 to 254 the MLD of a nontransmitted
 * BSSID of its Multiple BSSID set, 255 another one.
 */
function sixMldOfRep(r)
{
    return r.length > 8 && r[5] >= 0
        ? { id: r[5], link: r[6], bpcc: r[7], disabled: !!r[8] } : null;
}

function sixMldOf(e, bssid)
{
    const r = (e.reps || []).find(x => x[0] === bssid);

    return r ? sixMldOfRep(r) : null;
}

// ", link 2 of its MLD", ", MLD of its nontransmitted BSSID 1" ...
function sixMldText(m)
{
    if (!m)
        return "";

    return (m.id === 0 ? ", link " + m.link + " of its MLD"
            : m.id === 255 ? ", link " + m.link + " of another AP MLD"
            : ", link " + m.link + " of the MLD of its nontransmitted " +
              "BSSID " + m.id) +
        (m.disabled ? ", disabled" : "");
}

// An AP of its own MLD says this link is disabled at the moment
function sixDisabled(e)
{
    return (e.reps || []).some(r =>
    {
        const m = sixMldOfRep(r);

        return m && m.id === 0 && m.disabled;
    });
}

// An AP of its own MLD has no TID on this link: off by TTLM for now
function sixTtlmOff(e)
{
    return (e.reps || []).some(r =>
    {
        const m = sixMldOfRep(r);
        const ap = m && m.id === 0 && networks.find(o => o.bssid === r[0]);

        return !!ap && (ap.ttlm || []).some(t =>
            t[3] < 0 && !(t[0] & 4) && !(t[1] & (1 << m.link)));
    });
}

const sixTtlmText =
    "Link off: its AP MLD maps no traffic to it for now " +
    "(TID-to-link mapping)";

function sixAnnouncedBy(e, bssid)
{
    return e.reps && e.reps.length
        ? e.reps.some(r => r[0] === bssid)
        : e.reporter === bssid;
}

// The widths the announcing APs give, when they do not agree
function sixWidths(e)
{
    const w = [...new Set(sixReporters(e).map(r => r.width)
                                         .filter(x => x))];

    return w.length > 1 ? w.sort((a, b) => a - b) : [];
}

// "Hall · 2.4 GHz ch 11, 5 GHz ch 100": one line per name, so the
// bands of one device share it; dim "gone" when one left the table
function sixReporterCell(e)
{
    const lines = new Map();

    sixReporters(e).forEach(r =>
    {
        const name = r.name || r.bssid;

        if (!lines.has(name))
            lines.set(name, []);

        lines.get(name).push(
            (r.ch ? " " + bandOfChannel(r.ch) + " ch " + r.ch : "") +
            (r.gone ? " <span class='dim'>(gone)</span>" : ""));
    });

    // Without a channel (firmware before 1.72.1) "(gone)" follows
    // the name directly
    return [...lines].map(([name, parts]) =>
        escapeHTML(name) +
        parts.map((x, i) =>
            x.startsWith(" <span") ? x
            : (i ? "," : " \u00b7") + x).join(""))
        .join("<br>");
}

/*
 * The CRC-32 of an SSID's bytes, as the RNR's short SSID (802.11
 * 9.4.2.170.3): what a station compares before it probes
 */
function shortSsidOf(ssid)
{
    let crc = 0xFFFFFFFF;

    for (const b of new TextEncoder().encode(ssid))
    {
        crc ^= b;

        for (let k = 0; k < 8; k++)
            crc = crc & 1 ? (crc >>> 1) ^ 0xEDB88320 : crc >>> 1;
    }

    return (crc ^ 0xFFFFFFFF) >>> 0;
}

/*
 * A 6 GHz BSS described by a multi-link response, against what the
 * RNRs of the announcing APs say of it: channel, width by operating
 * class, short SSID, the same-SSID flag. Stations that go by the RNR
 * (all that scan 6 GHz without probing everywhere) act on it, so a
 * mismatch sends them to the wrong channel, width or SSID. One text
 * per mismatch, for amber notes.
 */
// "Office (2.4 GHz ch 1) and Office (5 GHz ch 36)"
function sixReporterList(list)
{
    return listText(list.map(r =>
        (r.name || r.bssid) + (r.ch ? " (" + bandOfChannel(r.ch) +
                                      " ch " + r.ch + ")" : "")));
}

function sixRnrClasses(e)
{
    return e.reps && e.reps.length ? e.reps.map(r => r[3]) : [e.opclass];
}

// 802.11be-2024, 11.49, NOTE 2: for a 320 MHz BSS the RNR should give
// one of the classes 131-134, which every 6 GHz station knows
function sixRnrClass137Text(n)
{
    const e = n.six && n.six.entry;

    if (!e || !n.eht || n.eht[0] !== 320 ||
        !sixRnrClasses(e).includes(137))
        return "";

    const by = sixReporters(e).filter(r => r.width === 320);

    return "RNR" + (by.length ? " of " + sixReporterList(by) : "") +
           " gives operating class 137 (320 MHz): allowed, but " +
           "802.11be recommends one of 131–134, because stations " +
           "of earlier revisions may not know 137 and pass the BSS by";
}

function sixRnrMismatches(n)
{
    const e = n.six && n.six.entry;

    if (!e)
        return [];

    const out = [];
    const reps = sixReporters(e);
    const who = sixReporterList;

    // Channel: the primary in the profile's HE 6 GHz Operation
    if (n.six.primary && e.ch && n.six.primary !== e.ch)
        out.push("RNR puts it on channel " + e.ch + ", its multi-link " +
                 "profile on primary channel " + n.six.primary +
                 ": stations that go by the RNR look on the wrong channel");

    // Width: 802.11be-2024, 11.49: the operating class's channel
    // spacing must not exceed the BSS bandwidth (the EHT one where
    // there is EHT); a narrower class is fine, and NOTE 2 even
    // recommends 131-134 over 137 for a 320 MHz BSS. 135 is 80+80,
    // 160 MHz.
    const he   = n.bandwidth || 0;
    const eht  = n.eht ? n.eht[0] : 0;
    const full = eht || he;
    const wrong = new Map();

    sixRnrClasses(e).forEach(oc =>
    {
        const w = SIX_OPCLASS_WIDTH[oc] || 0;

        if (w && full && w > full)
            wrong.set(oc, w);
    });

    wrong.forEach((w, oc) =>
    {
        const by = reps.filter(r => r.width === w);

        out.push("RNR" + (by.length ? " of " + who(by) : "") +
                 " gives operating class " + oc + ", " + w + " MHz, " +
                 "but its multi-link profile says " + full + " MHz" +
                 (eht ? " (EHT)" : "") +
                 ": the class may not be wider than the BSS, stations " +
                 "that go by the RNR expect a width it does not use");
    });

    // Short SSID: the CRC-32 of the SSID it actually has
    const ssid = n.ssid && n.ssid !== "<hidden>" ? n.ssid : "";
    const shortSsid = (e.shortssid || 0) >>> 0;

    if (ssid && shortSsid && shortSsidOf(ssid) !== shortSsid)
        out.push("RNR gives short SSID 0x" +
                 shortSsid.toString(16).padStart(8, "0") +
                 ", but “" + ssid + "” has 0x" +
                 shortSsidOf(ssid).toString(16).padStart(8, "0") +
                 ": stations that filter by short SSID pass it by");

    // Same SSID flag against the announcing APs' SSIDs
    const repSsids = (e.reps && e.reps.length
                      ? e.reps.map(r => r[1]) : [e.repssid])
                     .filter(x => x && x !== "<hidden>");

    if (ssid && repSsids.length)
    {
        const anySame = repSsids.includes(ssid);
        const allSame = repSsids.every(x => x === ssid);

        if (e.same && !anySame)
            out.push("RNR marks it as the same SSID as the announcing " +
                     "AP (" + listText(repSsids.map(x =>
                         "“" + x + "”")) + "), but it is " +
                     "“" + ssid + "”");
        else if (!e.same && allSame)
            out.push("RNR does not mark it as the same SSID, although " +
                     "it is “" + ssid + "” like the announcing " +
                     "AP: stations looking for “" + ssid + "” " +
                     "may skip it");
    }

    return out;
}

const sixDisabledText =
    "Link disabled: its AP MLD announces it but has it switched off " +
    "for now (Disabled Link Indication in the RNR)";

function sixTooltip(e)
{
    // Described in full by a Multi-Link probe response: as a network
    if (e.net)
        return networkTooltip(e.net) +
            (sixDisabled(e) ? "<div>" + sixDisabledText + "</div>" : "") +
            (sixTtlmOff(e) ? "<div>" + sixTtlmText + "</div>" : "");

    const reps = sixReporters(e);
    const widths = sixWidths(e);

    let html =
        "<b>" + escapeHTML(e.ssid || "unknown SSID") + "</b><br>" +
        e.bssid + "<br>" +
        (e.absent
            ? "<span style='color:#d0a060'>Absent: not announced for " +
              timeSpanText(e.age) + ", shown as it was then</span><br>"
            : "") +
        "6 GHz channel " + e.ch + " | " + e.freq + " MHz" +
        (widths.length ? " | " + widths.join(" or ") + " MHz wide"
         : e.width ? " | " + e.width + " MHz wide" : "") + "<br>" +
        "Operating class " + e.opclass + "<br>";

    const span = sixSpanText(e);

    if (span)
        html += "<span class='dim'>" + span + "</span><br>";

    if (e.moved)
        html += "<span class='dim'>Described on ch " + e.moved.ch +
                (e.moved.width ? " (" + e.moved.width + " MHz)" : "") +
                " " + e.moved.age + " s ago, before a channel change: " +
                "out of date</span><br>";

    if (e.psd !== 127)
        html += "Transmit PSD: " + (e.psd / 2) + " dBm/MHz<br>";

    html += "Announced by" + (reps.length > 1 ? ":<br>" : " ") +
        reps.map(r =>
            (r.name ? escapeHTML(r.name) + " (" + r.bssid + ")"
                    : r.bssid) +
            (r.ch ? ", " + bandOfChannel(r.ch) + " ch " + r.ch : "") +
            (widths.length && r.width ? ", " + r.width + " MHz" : "") +
            sixMldText(r.mld) +
            (r.gone && reps.length > 1
                ? " <span class='dim'>(gone)</span>" : ""))
        .join("<br>") + "<br>";

    if (widths.length)
    {
        html +=
            "<span class='dim'>The announcing APs give different " +
            "widths; the table shows the last one heard.</span><br>";
    }

    if (reps.some(r => r.gone))
    {
        html +=
            "<span class='dim'>" +
            (reps.length > 1 ? "An AP marked gone is" : "That AP is") +
            " no longer in the network table: pushed out by newer " +
            "ones when the table is full, while this list still " +
            "holds its announcement.</span><br>";
    }

    html +=
        (e.colocated
            ? "Co-located with the announcing AP"
            : "Not marked as co-located") + "<br>";

    if (e.same)
        html += "Carries the same SSID as the announcing AP<br>";

    if (e.unsolicited)
    {
        html +=
            "Sends unsolicited probe responses, so clients find " +
            "it faster<br>";
    }

    if (sixDisabled(e))
        html += sixDisabledText + "<br>";

    if (sixTtlmOff(e))
        html += sixTtlmText + "<br>";

    if (!e.ssid && e.shortssid)
    {
        html +=
            "Short SSID 0x" +
            (e.shortssid >>> 0).toString(16).toUpperCase() +
            ", no known network hashes to it<br>";
    }

    if (e.prof)
        html += "<div class='tipSec'>LINK PROFILE</div>" +
                sixProfileText(e).split(" \u00b7 ").join("<br>") + "<br>";

    html +=
        e.reports + " reports | last " + e.age + " s ago";

    return "<div class='sixDetails'>" + html + "</div>";
}


// The capture of a BSS or station from its tooltip's CAPTURE, the
// same file as the table row's link; clickable once the tooltip is
// kept open
// A note's link to the frames it goes by; none in a snapshot, the
// live buffers hold other ones
function pcapLinkLive(addr, subtype)
{
    return snapshotView ? "" : " " + tipPcapLink(addr, subtype);
}

// subtype: only those management frames, e.g. 5 the probe
// responses, "0,2" association and reassociation requests
function tipPcapLink(addr, subtype)
{
    return "<a class='dl' target='_blank' " +
           "onclick='return apiLink(event, this)' " +
           "href='/api/pcap?ta=" + addr +
           (subtype !== undefined ? "&st=" + subtype : "") +
           "'>[pcap]</a>";
}

// The cells of a network's row: the chosen columns, notes, pcap
function networkRowHtml(n)
{
    return shownColumns("networks", columns).map(c =>
            "<td>" + (c.key === "tl"
                ? timelineCellHtml(n)
                : escapeHTML(String(cellText(n, c.key)))) + "</td>"
        ).join("") +
        "<td>" + noteBadges(n) + "</td>" +
        "<td>" +
        (n.pcapb || n.pcapf
            ? "<a class='dl' target='_blank' " +
              "onclick='return apiLink(event, this)' " +
              "href='/api/pcap?ta=" + n.bssid + "'>" +
              (n.pcapb ? "beacon" : "frames") +
              (n.pcapf ? " +" + n.pcapf : "") + "</a>"
            : "<span class='dim'>none</span>") +
        "</td>";
}

function updateNetworkTable()
{
    const tbody =
        document.getElementById("networkTable");

    const col =
        (sortKey === "notes")
            ? { key: "notes", type: "num" }
            : columns.find(c => c.key === sortKey);

    // The table follows the graph's band button as well; in the
    // Absent view the absent networks instead
    const list = showAbsent ? shownAbsent()
                            : filteredNetworks().filter(inShownBand);

    list.sort((a, b) =>
    {
        const va = cellValue(a, sortKey);
        const vb = cellValue(b, sortKey);

        // Equal values (one SSID, many BSSIDs) keep a fixed order
        return (col && col.type === "num"
                    ? (va - vb) * sortDir
                    : String(va).localeCompare(
                          String(vb),
                          undefined,
                          { numeric: true, sensitivity: "base" }
                      ) * sortDir) ||
               a.bssid.localeCompare(b.bssid);
    });

    tbody.innerHTML = "";

    list.forEach(n =>
    {
        const tr = document.createElement("tr");

        tr.dataset.bssid = n.bssid;

        if (n.absent)
            tr.classList.add("absentRow");

        tr.innerHTML = networkRowHtml(n);

        tickAgeCell(tr, shownColumns("networks", columns),
                    () => cellText(n, "age"));
        tickAgeCell(tr, shownColumns("networks", columns),
                    () => cellText(n, "seen"), "seen");
        tickAgeCell(tr, shownColumns("networks", columns),
                    () => cellText(n, "since"), "since");

        tr.addEventListener("mouseenter", ev =>
        {
            hoverBSSID = n.bssid;

            drawNetworkGraph();
            highlightTableRow();

            showTip(networkTooltip(n), ev.clientX, ev.clientY, true);
        });

        tr.addEventListener("mousemove", ev =>
        {
            showTip(networkTooltip(n), ev.clientX, ev.clientY, true);
        });

        tr.addEventListener("mouseleave", () =>
        {
            hideTip();

            hoverBSSID = null;

            drawNetworkGraph();
            highlightTableRow();
        });

        pinOnClick(tr, () => networkTooltip(n));

        tbody.appendChild(tr);
    });

    const band = shownGraphBand();
    const cap  = liveData && liveData.netcap;
    const info = document.getElementById("filterInfo");

    // Red once every slot is taken: further networks are not kept
    const total = cap && networks.length >= cap
        ? "<span class='atCap' title='The sensor holds no more than " +
          cap + " networks: further ones are not kept until an old " +
          "one ages out'>" + networks.length + "</span>"
        : String(networks.length);

    // In the Absent view one count, from the list it loaded
    const absentAll = absentNetworks.filter(n =>
        !networks.some(o => o.bssid === n.bssid)).length;

    info.innerHTML =
        (showAbsent
            ? (absentLoading && !absentNetworks.length
                ? "loading the absent networks\u2026"
                : (list.length === absentAll ? absentAll
                   : list.length + " of " + absentAll) +
                  " absent networks" +
                  (list.length === absentAll ? "" : band
                      ? " shown, " + (band === "24" ? "2.4" : "5") +
                        " GHz only" : " match"))
            : (list.length === networks.length
                ? total + " networks"
                : list.length + " of " + total + " networks " +
                  (band ? "shown, " + (band === "24" ? "2.4" : "5") +
                          " GHz only" : "match")) +
              (absentCount ? ", " + absentCount + " absent" : "")) +
        (cap ? ", " + cap + " slots" : "") +
        (absentMissing && filterText === absentMissing
            ? "<br><span style='color:#d0a060'>" + absentMissing +
              " is no longer held: its slot went to another network</span>"
            : "");

    const btn = document.getElementById("absentBtn");

    btn.classList.toggle("on", showAbsent);
    btn.innerText = showAbsent ? "Back to live"
                  : "Absent" + (absentCount ? " (" + absentCount + ")" : "");
    btn.disabled = !!snapshotView;
}


// ==========================================================
// Station table
// ==========================================================

// Fixed widths as in the network table; AP takes what is left
const clientColumns = [
    { key: "mac",    label: "Station", type: "str", width: 132 },
    { key: "vendor", label: "Vendor",  type: "str", width: 156 },
    { key: "ap",     label: "AP",      type: "str" },
    { key: "ch",     label: "Channel", type: "num", width: 74 },
    { key: "rssi",   label: "RSSI",    type: "num", width: 76 },
    { key: "up",     label: "To AP",   type: "num", width: 80 },
    { key: "down",   label: "From AP", type: "num", width: 80 },
    { key: "probes", label: "Probes",  type: "num", width: 70 },
    { key: "std",    label: "PHY",     type: "num", width: 64 },
    { key: "nss",    label: "NSS",     type: "num", width: 56 },
    { key: "width",  label: "Max width", type: "num", width: 92 },
    { key: "feat",   label: "Features", type: "str", width: 170 },
    { key: "age",    label: "Age",     type: "num", width: 60 },
    { key: "notes",  label: "\u26a0",  type: "num", width: 50 }
];

/*
 * The history keeps a snapshot taken at the last association
 * request. Counters and ages in it stop there and drift apart
 * from the live table, so they are left out: what the history
 * is for is what the station could do and where it joined.
 */
const histColumns = [
    { key: "mac",    label: "Station", type: "str", width: 132 },
    { key: "vendor", label: "Vendor",  type: "str", width: 156 },
    { key: "ap",     label: "AP at association", type: "str" },
    { key: "ch",     label: "Channel", type: "num", width: 74 },
    { key: "rssi",   label: "RSSI",    type: "num", width: 76 },
    { key: "std",    label: "PHY",     type: "num", width: 64 },
    { key: "nss",    label: "NSS",     type: "num", width: 56 },
    { key: "width",  label: "Max width", type: "num", width: 92 },
    { key: "feat",   label: "Features", type: "str", width: 170 },
    { key: "assocs", label: "Assocs",  type: "num", width: 72 },
    { key: "last",   label: "Last association", type: "num", width: 150 },
    { key: "notes",  label: "\u26a0",  type: "num", width: 50 }
];


function clientValue(c, key, snapshot = false)
{
    if (key === "notes")
        return noteScoreOf(stationNotes(c, snapshot));

    if (key === "last")
        return c.lastepoch || 0;

    if (key === "feat")
        return featureText(c);

    if (key === "ap")
    {
        if (c.awdlonly)
            return "AWDL only";

        if (!c.assoc && c.bssid === "00:00:00:00:00:00")
            return "-";

        return apNameFor(c.bssid);
    }

    return c[key];
}


function clientCellText(c, key)
{
    // The maker by the MLD address behind a random link address
    if (key === "vendor" && c.vendormld)
        return c.vendor + " (MLD)";

    if (key === "last")
        return c.lastepoch ? stampText(c.lastepoch, 0) : "-";

    if (key === "rssi")
        return c.rssi + " dBm";

    if (key === "age")
        return tableAge("sta|" + c.mac, c.age) + " s";

    if (key === "std")
        return c.std ? stdShort(c.std) : "-";

    if (key === "nss")
        return c.nss ? c.nss + "SS" : "-";

    if (key === "width")
        return c.width ? (c.w8080 ? c.width + "/80+80" : c.width + " MHz") : "-";

    return clientValue(c, key);
}


/*
 * Sort column and direction of one station table. The history
 * starts with the newest association; a key a table does not have
 * sorts it by address.
 */
function clientSortFor(columns, history)
{
    if (history && !clientSortChosen)
        return ["last", -1];

    if (!columns.find(c => c.key === clientSortKey))
        return ["mac", 1];

    return [clientSortKey, clientSortDir];
}


function setClientSort(key)
{
    clientSortChosen = true;

    if (clientSortKey === key)
    {
        clientSortDir = -clientSortDir;
    }
    else
    {
        clientSortKey = key;

        const col = clientColumns.concat(histColumns)
            .find(c => c.key === key);

        clientSortDir = (col && col.type === "num") ? -1 : 1;
    }

    buildClientHead();
    updateClientTable();
    fillAssocHistory();
}


function buildClientHead()
{
    ["clientHead", "clientHeadProbe", "clientHeadHist"].forEach(id =>
    {
        const thead = document.getElementById(id);

        const tr = document.createElement("tr");

        const columns =
            id === "clientHeadHist" ? histColumns : clientColumns;

        const [key, dir] =
            clientSortFor(columns, id === "clientHeadHist");

        shownColumns(columns === histColumns ? "history" : "stations",
                     columns).forEach(c =>
        {
            const th = document.createElement("th");

            th.innerHTML =
                c.label +
                (key === c.key
                    ? " <span class='arrow'>" +
                      (dir > 0 ? "\u25B2" : "\u25BC") +
                      "</span>"
                    : "");

            if (c.key === "up" || c.key === "down")
                th.title = "Frame counts, byte counts in the tooltip";

            if (c.key === "notes")
                th.title =
                    "Hints that the tooltip spells out. Pink is an " +
                    "element this sensor does not decode, amber " +
                    "something odd: a rejected association, probing " +
                    "without ever joining. Sorting puts amber above " +
                    "any number of pink.";

            if (c.key === "rssi" && id === "clientHeadHist")
                th.title = "As heard with the association request";

            if (c.key === "width")
                th.title =
                    "Widest channel the station supports, from its " +
                    "capability elements. Not the width of the " +
                    "channel it is on: 320 MHz exists in 6 GHz only.";

            if (c.width)
                th.style.width = c.width + "px";

            th.onclick = () => setClientSort(c.key);

            tr.appendChild(th);
        });

        const th = document.createElement("th");

        th.innerHTML = "pcap";
        th.title =
            "Frames of this station in the capture buffer right " +
            "now, as a pcap file for Wireshark. A station found " +
            "through data frames alone has nothing here, since " +
            "only management frames are recorded.";

        th.style.cursor = "default";
        th.style.width = "92px";

        tr.appendChild(th);

        thead.innerHTML = "";
        thead.appendChild(tr);
    });
}


function fillClientTable(tbodyId, list, columns = clientColumns,
                         snapshot = false)
{
    const tbody = document.getElementById(tbodyId);

    const [sortKey, sortDir] = clientSortFor(columns, snapshot);

    const col = columns.find(c => c.key === sortKey);

    list.sort((a, b) =>
    {
        const va = clientValue(a, sortKey, snapshot);
        const vb = clientValue(b, sortKey, snapshot);

        return (col && col.type === "num"
                    ? (va - vb) * sortDir
                    : String(va).localeCompare(
                          String(vb),
                          undefined,
                          { numeric: true, sensitivity: "base" }
                      ) * sortDir) ||
               a.mac.localeCompare(b.mac);
    });

    tbody.innerHTML = "";

    list.forEach(c =>
    {
        const tr = document.createElement("tr");

        // Green marks a station whose capabilities come from a
        // real association request, not just a probe
        if (c.assocs > 0)
            tr.classList.add("assocSeen");

        tr.innerHTML =
            shownColumns(columns === histColumns ? "history" : "stations",
                         columns).map(col2 =>
                "<td>" +
                (col2.key === "notes"
                    ? noteBadgesOf(stationNotes(c, snapshot))
                    : escapeHTML(String(clientCellText(c, col2.key)))) +
                "</td>"
            ).join("") +
            "<td>" +
            (c.pcapf
                ? "<a class='dl' target='_blank' " +
                  "onclick='return apiLink(event, this)' " +
                  "href='/api/pcap?ta=" + c.mac + "'>" +
                  c.pcapf + " frame" + (c.pcapf === 1 ? "" : "s") +
                  "</a>"
                : "<span class='dim'>none</span>") +
            "</td>";

        tickAgeCell(tr, shownColumns(columns === histColumns
                                         ? "history" : "stations", columns),
                    () => clientCellText(c, "age"));

        tr.addEventListener("mouseenter", ev =>
        {
            showTip(clientTooltip(c, snapshot), ev.clientX, ev.clientY, true);
        });

        tr.addEventListener("mousemove", ev =>
        {
            showTip(clientTooltip(c, snapshot), ev.clientX, ev.clientY, true);
        });

        tr.addEventListener("mouseleave", hideTip);

        pinOnClick(tr, () => clientTooltip(c, snapshot));

        tbody.appendChild(tr);
    });
}


/*
 * The station filter, like the one for BSSIDs: every word has to
 * match somewhere in what the table and the tooltip say about a
 * station, its address, vendor and AP, probed SSIDs, capabilities,
 * security, the guessed maker and chip, its vendor elements and
 * unknown elements. Graph, both live tables and the history follow.
 */
function stationMatches(c)
{
    if (!stationFilterText)
        return true;

    const terms =
        filterTerms(stationFilterText);

    const m = apMakers(c);

    const haystack = [
        c.mac,
        c.vendor,
        vendorBlockText(c.mac, c.vblk),
        c.bssid !== "00:00:00:00:00:00" ? c.bssid : "",
        c.bssid ? apNameFor(c.bssid) : "",
        c.apssid,
        c.joined,
        (c.ssids || []).join(" "),
        c.std ? "wifi" + c.std + " " + stdText(c.std) : "",
        capsText(c),
        bandsText(c),
        channelsText(c),
        c.akm, c.cipher, c.pmf ? "pmf" : "",
        c.wmm ? "wmm" : "",
        c.wfacapa !== undefined
            ? "qos management " + wfaCapaText(c.wfacapa) : "",
        c.rsnsel !== undefined
            ? "rsn selection " + rsnSelText(c.rsnsel) : "",
        c.k ? "11k " + rrmText(c.rrm || 0) : "",
        c.v || c.wnm ? "11v " + wnmText(c.wnm || 0) : "",
        c.r ? "11r" : "",
        c.ftm ? "ranging" : "",
        c.twt ? "twt " + twtText(c) : "",
        c.hecap ? heCapText(c) : "",
        c.vhtcap ? vhtCapText(c, true) + (c.vhtcap & 2 ? " mumimo" : "") : "",
        c.roamsft ? "fast transition ft roam" : "",
        c.maxidle ? "max idle" : "",
        c.mld ? "mlo mld " + c.mld : "",
        mldAddressOf[c.mac] ? "mld address mlo " +
            mldAddressOf[c.mac].map(l => l.mac).join(" ") : "",
        // Its other associations under the same MLD address
        c.mld && mldAddressOf[c.mld]
            ? mldAddressOf[c.mld].map(l => l.mac).join(" ") : "",
        c.assoc ? "associated" : "probing",
        m.makers.join(" "),
        m.chips.map(x => x + " chip").join(" "),
        (c.voui || []).map(v => v[2]).join(" "),
        c.apname ? "name " + c.apname : "",
        c.uuid ? "uuid " + c.uuid : "",
        c.vfw ? "firmware " + c.vfw : "",
        c.camkit ? "camera kit " + c.camkit : "",
        c.p2p || c.wfd !== undefined ? "wi-fi direct p2p " + p2pText(c) : "",
        deviceTypeText(c) ? "device " + deviceTypeText(c) : "",
        c.hp ? "printer " + printerText(c) : "",
        c.wpsname ? "wps device " + c.wpsname : "",
        c.wpsdev ? "wps " + wpsDeviceText(c) : "",
        c.acc ? "apple accessory carplay headunit " + appleAccText(c) : "",
        stationNotes(c, false).map(x => x[1].replace(/<[^>]*>/g, "")).join(" "),
        awdlOf(c) ? "awdl apple " + awdlClassText(awdlOf(c).cls) : ""
    ].join(" ").toLowerCase();

    return terms.every(t => termMatches(t, c, haystack, STATION_FILTER_KEYS) ||
                            inTooltipText(t, c, clientTooltip));
}


function filteredStations()
{
    return stations.filter(stationMatches);
}


function clearStationFilter()
{
    document.getElementById("stationFilter").value = "";

    stationFilterText = "";

    updateClientTable();
    drawClientGraph();
    fillAssocHistory();
}


function updateClientTable()
{
    /*
     * Two lists: stations for which a BSS is known, and those
     * only ever seen probing. A station keeps its entry when it
     * finally associates, it simply moves over.
     */
    const shown = filteredStations();

    const assoc = shown.filter(c => c.assoc);
    const awdl  = awdlOnlyStations().filter(stationMatches);
    const probe = shown.filter(c => !c.assoc).concat(awdl);

    fillClientTable("clientTable", assoc);
    fillClientTable("clientTableProbe", probe);

    const withAssocReq =
        assoc.filter(c => c.assocs > 0).length;

    document.getElementById("clientAssocInfo").innerText =
        assoc.length + " stations, " + withAssocReq +
        " with a captured association request";

    document.getElementById("clientProbeInfo").innerText =
        probe.length + " stations" +
        (awdl.length ? ", " + awdl.length + " of them over AWDL only" : "");

    document.getElementById("assocTabCount").innerText =
        "(" + assoc.length + ")";

    document.getElementById("probeTabCount").innerText =
        "(" + probe.length + ")";
}


/*
 * AWDL device class from the Version TLV. iPhone, iPad and Watch
 * share one.
 */
function awdlClassText(cls)
{
    return {
        1: "Mac (macOS)",
        2: "iPhone, iPad or Watch (iOS, watchOS)",
        8: "Apple TV (tvOS)"
    }[cls] || (cls >= 0 ? "Apple, class " + cls : "Apple, class not sent");
}

// The AWDL sender that named this station as its own address
function awdlOfStation(mac)
{
    return awdlDevices.find(d => d.sta === mac);
}

// The AWDL sender of a station row, an AWDL-only one included
function awdlOf(c)
{
    return c.awdlonly || awdlOfStation(c.mac);
}

/*
 * AWDL senders that name no station seen: an iPhone on no Wi-Fi
 * network gives its AWDL address as its own and sends nothing
 * else under it. They get a row of their own among the stations
 * not associated, so that their tooltip can be looked at, in a
 * snapshot too.
 */
function awdlOnlyStations()
{
    return awdlDevices
        .filter(d => !stations.some(c => c.mac === d.sta ||
                                         c.mac === d.mac))
        .map(d => ({
            mac: d.mac, vendor: "", bssid: "00:00:00:00:00:00",
            assoc: 0, ch: d.ch, rssi: d.rssi, age: d.age,
            seen: d.seen, up: 0, down: 0, probes: 0, std: 0, nss: 0,
            width: 0, pcapf: 0, awdlonly: d
        }));
}

// "10.0" from the Version TLV, major and minor in the nibbles
function awdlVersionText(ver)
{
    return ver ? (ver >> 4) + "." + (ver & 15) : "";
}

function awdlOnlyTooltip(d)
{
    const zero = "00:00:00:00:00:00";

    return "<b>" + d.mac + "</b> AWDL address<br>" +
        "Only heard over AWDL (Apple Wireless Direct Link), no Wi-Fi " +
        "frame of its own under this address<br>" +
        "Channel " + d.ch + " \u00b7 RSSI " + d.rssi + " dBm \u00b7 " +
        "last seen " + d.age + " s ago" +
        tipSection("AWDL", [
            ["Device", escapeHTML(awdlClassText(d.cls))],
            ["Version", awdlVersionText(d.ver)],
            ["Country", escapeHTML(d.cc || "")],
            ["Wi-Fi", d.bssid && d.bssid !== zero
                ? "on " + escapeHTML(apNameFor(d.bssid)) +
                  (apNameFor(d.bssid) === d.bssid ? "" : " (" + d.bssid + ")") +
                  (d.bch ? ", channel " + d.bch : "")
                : (d.bssid ? "on no network" : "")],
            ["Station", d.sta && d.sta !== d.mac
                ? d.sta + " (not seen)" : ""],
            ["Frames", d.frames + " AWDL frame" + (d.frames === 1 ? "" : "s") +
                ", first " + d.seen + " s ago"]
        ]);
}


// The station table shown; the choice is kept in this browser
function showStationPane(id)
{
    document.querySelectorAll(".stationPane").forEach(e =>
        e.classList.toggle("active", e.id === id));

    document.querySelectorAll(".subTab").forEach(e =>
        e.classList.toggle("active", e.dataset.pane === id));

    try
    {
        localStorage.setItem("stationPane", id);
    }
    catch (e)
    {
    }
}


function escapeHTML(text)
{
    return String(text)
        .replaceAll("&", "&amp;")
        .replaceAll("<", "&lt;")
        .replaceAll(">", "&gt;")
        .replaceAll('"', "&quot;");
}


// ==========================================================
// HTTP updates
// ==========================================================

async function updateLive()
{
    if (paused || scanMode !== "wifi")
        return;

    try
    {
        const response =
            await api("/api/live",
                        { cache: "no-store", signal: timeoutSignal(4000) });

        liveData = await response.json();

        // Fast sweep: keep the click until the device agrees
        if (fastWanted !== null)
        {
            if (liveData.fast === (fastWanted ? 1 : 0))
            {
                fastWanted  = null;
                fastRetries = 0;
            }
            else if (++fastRetries > 3)
            {
                fastRetries = 0;

                sendFastSweep(fastWanted);
            }
        }
        else
        {
            document.getElementById("fastSweep").checked =
                (liveData.fast === 1);
        }

        // Capture settings, same idea
        if (capWanted !== null)
        {
            if (liveData.capture === (capWanted.on ? 1 : 0) &&
                liveData.capmask === capWanted.mask)
            {
                capWanted  = null;
                capRetries = 0;
            }
            else if (++capRetries > 3)
            {
                capRetries = 0;

                sendCapture(capWanted);
            }
        }
        else
        {
            document.getElementById("captureOn").checked =
                (liveData.capture === 1);

            document.getElementById("capBeacons").checked =
                (liveData.capmask & 1) !== 0;

            document.getElementById("capProbes").checked =
                (liveData.capmask & 2) !== 0;

            document.getElementById("capAssoc").checked =
                (liveData.capmask & 4) !== 0;

            document.getElementById("capOther").checked =
                (liveData.capmask & 8) !== 0;
        }

        document.getElementById("captureInfo").innerText =
            (lastCommandError ? "[" + lastCommandError + "] " : "") +
            "cmd " + cmdSent + " sent" +
            (cmdFailed ? ", " + cmdFailed + " failed" : "") +
            (pendingCommands.length
                ? ", " + pendingCommands.length + " queued"
                : "") +
            " | types 0x" +
            Number(liveData.capmask).toString(16).toUpperCase() +
            (liveData.capture ? "" : " (capture off)") + " | " +
            liveData.pcapcount +
            (liveData.pcapcap !== undefined
                ? " of " + liveData.pcapcap + " frames + " +
                  liveData.assoc + "/" + liveData.assoccap
                : " frames (" + kB(liveData.pcapbytes) + ") + " +
                  liveData.assoc) +
            " assoc + " + liveData.beacons + " beacons, " +
            liveData.pcaptotal + " captured in total" +
            (lastStatus && lastStatus.utc
                ? " | clock " + lastStatus.utc + " " +
                  (lastStatus.tzlabel || "UTC")
                : "");

        syncChannelBoxes(liveData.chans);

        updateScanInfo();

        // The channel is shown in the badge next to the
        // version, the status line is only for transient
        // messages now
        if (!lastCommandError)
            clearStatus();

        drawSpectrum();
    }
    catch (e)
    {
        showOffline();
    }
}


async function updateHistory()
{
    if (paused || scanMode !== "wifi" || !liveData)
        return;

    try
    {
        const range =
            document.getElementById("historyTime").value;

        const response =
            await api(
                "/api/history?range=" + range,
                { cache: "no-store" }
            );

        historyData = await response.json();

        drawWaterfall();
        drawSpectrum();
    }
    catch (e)
    {
        console.log(e);
    }
}


async function updateNetworks()
{
    if (paused || scanMode !== "wifi")
        return;

    try
    {
        const response =
            await api("/api/networks",
                        { cache: "no-store", signal: timeoutSignal(4000) });

        const result = await response.json();

        networks = result.networks.map(fixP2pListen);
        absentCount = result.absent || 0;
        sixGhzList = result.sixghz || [];
        mlProbeLast = result.mlprobe || null;

        // A 6 GHz BSS parsed from a Multi-Link probe response: a
        // network of its own, with what the response said beside it
        sixGhzList.forEach(sixDropMoved);
        sixGhzList.forEach(e =>
        {
            if (e.net)
                e.net.six = Object.assign({ ch: e.ch, entry: e }, e.prof);
        });

        networks.forEach(n =>
        {
            tickAnchor("net|" + n.bssid, n.age);
            tickAnchor("netseen|" + n.bssid, n.seen);
            tickAnchor("netsince|" + n.bssid,
                       n.since !== undefined ? n.since : n.seen);
        });
        sixGhzList.forEach(e =>
        {
            tickAnchor(sixAgeKey(e), e.age);
            tickAnchor("sixseen|" + sixAgeKey(e), e.seen);
        });

        rememberApNames();

        updateNetworkTable();
        updateSixTable();

        drawNetworkGraph();

        highlightTableRow();

        if (showAbsent && Date.now() - absentLoadedAt > 10000)
            loadAbsent();
    }
    catch (e)
    {
        console.log(e);
    }
}

// The absent networks, for the table below the live ones
async function loadAbsent()
{
    // A snapshot would answer with its live networks
    if (snapshotView)
        return;

    absentLoadedAt = Date.now();
    absentLoading = true;

    try
    {
        const response = await api("/api/networks?absent=1",
            { cache: "no-store", signal: timeoutSignal(4000) });
        const result = await response.json();

        absentNetworks = result.networks.map(fixP2pListen)
            .map(n => Object.assign(n, { absent: true }));

        // The 6 GHz entries no longer announced, as the live ones are
        // read; a described one's network absent as well
        absentSix = (result.sixghz || [])
            .map(e => Object.assign(e, { absent: true }));
        absentSix.forEach(sixDropMoved);
        absentSix.forEach(e =>
        {
            if (e.net)
            {
                e.net.six = Object.assign({ ch: e.ch, entry: e }, e.prof);
                e.net.absent = true;
                e.net.age = e.age;
            }
        });
    }
    catch (e)
    {
        console.log(e);
    }

    absentLoading = false;

    updateNetworkTable();
    updateSixTable();
    drawNetworkGraph();
}

// The 6 GHz entries to show: in the Absent view the absent ones, not
// announced again meanwhile
function sixShown()
{
    if (!showAbsent)
        return sixGhzList;

    const live = new Set(sixGhzList.map(e => e.bssid));

    return absentSix.filter(e => !live.has(e.bssid));
}

/*
 * The Absent view: graph and table show the absent networks only, as
 * last heard; the button and a second click go back to live
 */
function setAbsentShown(on)
{
    showAbsent = on;

    if (!on)
    {
        absentNetworks = [];
        absentSix = [];
    }

    updateNetworkTable();
    updateSixTable();
    drawNetworkGraph();

    return on ? loadAbsent() : Promise.resolve();
}

function toggleAbsent()
{
    absentMissing = null;

    return setAbsentShown(!showAbsent);
}

window.toggleAbsent = toggleAbsent;

// The absent ones shown: not back in the table meanwhile
function shownAbsent()
{
    if (!showAbsent)
        return [];

    const live = new Set(networks.map(n => n.bssid));

    return absentNetworks.filter(n => !live.has(n.bssid) &&
                                      matchesFilter(n) && inShownBand(n));
}


async function updateClients()
{
    if (paused || scanMode !== "wifi")
        return;

    try
    {
        const response =
            await api("/api/clients",
                        { cache: "no-store", signal: timeoutSignal(4000) });

        const result = await response.json();

        stations = result.clients;
        awdlDevices = result.awdl || [];

        stations.forEach(c => tickAnchor("sta|" + c.mac, c.age));

        rememberStationApNames();

        rebuildMldLinks();

        updateClientTable();

        drawClientGraph();
    }
    catch (e)
    {
        console.log(e);
    }
}


function fillAssocHistory()
{
    const tbody = document.getElementById("assocHistTable");
    const info  = document.getElementById("assocHistInfo");

    const count = document.getElementById("histTabCount");

    if (!assocHistory)
    {
        tbody.innerHTML = "";
        info.innerText  = "";
        count.innerText = "";

        return;
    }

    const shown = assocHistory.clients.filter(stationMatches);

    // Own columns without the counters, same tooltips and pcap links
    fillClientTable("assocHistTable", shown, histColumns, true);

    count.innerText = "(" + shown.length + ")";

    const stamps = assocHistory.clients
        .map(c => c.lastepoch)
        .filter(e => e > 1600000000);

    const newest = stamps.length ? Math.max(...stamps) : 0;

    info.innerText =
        assocHistory.clients.length + " of " +
        assocHistory.slots + " slots" +
        (newest ? ", last association " + stampText(newest, 0) : "") +
        (assocHistory.dropped
            ? ", " + assocHistory.dropped +
              " older entries overwritten"
            : "");
}


/*
 * Absolute time once the clock has been set, an age before
 * that. A permanent record is worth little with relative
 * timestamps only.
 */
function stampText(epoch, ago)
{
    if (epoch > 1600000000)
    {
        // Shift, then read back as UTC, so the device offset
        // applies rather than whatever the browser sits in
        const d = new Date((epoch + tzOffsetSeconds(epoch)) * 1000);

        return d.toISOString().slice(0, 16).replace("T", " ");
    }

    return uptimeText(ago) + " ago";
}


/*
 * The daylight saving rules of the firmware, by the same index:
 * [start month, week, minutes, end month, week, minutes, in UTC].
 * Each switch falls on the nth Sunday of its month, 5 for the
 * last; the minutes are UTC where the flag is set, local standard
 * time otherwise.
 */
const DST_RULES = [
    null,
    [3, 5, 60, 10, 5, 60, true],
    [3, 2, 120, 11, 1, 60, false],
    [10, 1, 120, 4, 1, 120, false],
    [9, 5, 120, 4, 1, 120, false],
];

// The UTC epoch of a switch in the given year
function dstSwitch(year, month, week, minutes, utc, tz)
{
    const first = Date.UTC(year, month - 1, 1) / 1000;
    const sunday = 1 + (7 - new Date(first * 1000).getUTCDay()) % 7;
    const length = new Date(Date.UTC(year, month, 0)).getUTCDate();
    const day = week === 5
        ? (sunday + 28 <= length ? sunday + 28 : sunday + 21)
        : sunday + 7 * (week - 1);

    return first + (day - 1) * 86400 + minutes * 60 - (utc ? 0 : tz * 60);
}

// The offset in force at an epoch, now without one, in seconds
// "2026-10-29 12:04:41" in the sensor's timezone, as its utc field
function deviceTimeText(epoch)
{
    return new Date((epoch + tzOffsetSeconds(epoch)) * 1000)
        .toISOString().slice(0, 19).replace("T", " ");
}

function tzOffsetSeconds(epoch)
{
    const tz = (lastStatus && lastStatus.tz) || 0;
    const r = DST_RULES[(lastStatus && lastStatus.dst) || 0];

    if (epoch === undefined)
        epoch = Date.now() / 1000;

    if (!r || epoch < 1600000000)
        return tz * 60;

    const year = new Date((epoch + tz * 60) * 1000).getUTCFullYear();
    const start = dstSwitch(year, r[0], r[1], r[2], r[6], tz);
    const end = dstSwitch(year, r[3], r[4], r[5], r[6], tz);
    const summer = r[0] < r[3] ? epoch >= start && epoch < end
                               : epoch >= start || epoch < end;

    return (tz + (summer ? 60 : 0)) * 60;
}


// ==========================================================
// IE catalog
// ==========================================================

let catalogData = null;


function setCatalog(on)
{
    queueCommand("/api/catalog?enable=" + (on ? 1 : 0), () =>
        updateCatalog(true));
}

window.setCatalog = setCatalog;


function clearCatalog()
{
    if (!confirm("Discard the IE catalog and its pcap file?"))
        return;

    queueCommand("/api/catalogclear", () => updateCatalog(true));
}

window.clearCatalog = clearCatalog;


/*
 * Vendor specific elements by OUI and type, as far as known:
 * Wireshark's dissector and hostapd's ieee802_11_defs.h.
 */
const VENDOR_IE_NAMES = {
    0x0050F201: "WPA", 0x0050F202: "WMM", 0x0050F204: "WPS",
    0x00A04000: "Apple Device IE, accessory such as CarPlay",
    0x04DF690A: "Car Connectivity Consortium, car head unit",
    0x30FF8368: "camera kit status (Xiongmai/AltoBeam)",
    0x000B8601: "Aruba AP element (subtype 4 is ARM)",
    0x000C4200: "MikroTik radio name",
    0x08000900: "HP printer info",
    0x00904C04: "Broadcom VHT (2.4 GHz 256-QAM)",
    0x00137401: "QCA HE Capabilities (pre-802.11ax)",
    0x00137402: "QCA HE Operation (pre-802.11ax)",
    0x00904C33: "HT Capabilities (pre-802.11n)",
    0x00904C34: "HT Information (pre-802.11n)",
    0x506F9A09: "P2P (Wi-Fi Direct)", 0x506F9A0A: "Wi-Fi Display",
    0x506F9A10: "Hotspot 2.0 Indication", 0x506F9A12: "OSEN",
    0x506F9A23: "Wi-Fi Alliance Capabilities (QoS Management)",
    0xFA0BBC0D: "Drone Remote ID (ASTM F3411)",
    0x506F9A13: "NAN (Wi-Fi Aware)", 0x506F9A16: "MBO-OCE", 0x506F9A1A: "DPP",
    0x506F9A1E: "DPP Configurator Connectivity",
    0x506F9A1B: "Multi-AP (EasyMesh)",
    0x506F9A1C: "OWE Transition Mode",
    0x506F9A29: "RSNE Override", 0x506F9A2A: "RSNE Override 2",
    0x506F9A2B: "RSNXE Override", 0x506F9A2C: "RSN Selection",
    0x00037F01: "Atheros Advanced Capability",
    0x00409603: "Cisco CCX version", 0x00409614: "Cisco CCX client MFP",
    0x0050F211: "Microsoft Network Cost",
    0x5C5B3501: "Mist AP name",
    0x00A05704: "LANCOM device UUID", 0x00A05708: "LANCOM AP name",
    0x00301A01: "Firmware version"
};

/*
 * Short maker names for the OUIs of vendor elements, for the list
 * of what the sensor reads: an element without a name of its own
 * shows as "<maker> proprietary". MAKER_NAMES and WIFI_CHIP_OUIS
 * are asked first.
 */
const VENDOR_IE_MAKERS = {
    "0000F0": "Samsung", "0012FB": "Samsung", "001632": "Samsung",
    "30CDA7": "Samsung", "000393": "Apple", "0017F2": "Apple",
    "00040E": "AVM", "000456": "Cambium", "001349": "Zyxel",
    "001392": "Ruckus", "001F41": "Ruckus", "00146C": "NETGEAR",
    "00156D": "Ubiquiti", "00180A": "Cisco Meraki", "004096": "Cisco",
    "001C62": "LG", "003192": "TP-Link", "0050F2": "Microsoft",
    "00A057": "LANCOM", "743170": "Arcadyan", "94BBAE": "Husqvarna",
    "C83A6B": "Roku", "F832E4": "ASUS", "AC853D": "HUAWEI",
    "000B82": "Grandstream", "04DF69": "Car Connectivity Consortium",
    "30FF83": "Xiongmai/AltoBeam (unregistered OUI)",
    "506F9A": "Wi-Fi Alliance", "08863B": "Belkin (Linksys)",
    "A41162": "Arlo"
};

// "00-00-00-00" for the misplaced suite of a network
function suiteBadText(n)
{
    return [24, 16, 8, 0].map(s => ((n.suitebad[1] >>> s) & 255)
        .toString(16).toUpperCase().padStart(2, "0")).join("-");
}


// "Apple proprietary" for a vendor element without a name
function vendorIeName(key)
{
    const name = VENDOR_IE_NAMES[key >>> 0];

    if (name)
        return name;

    const oui = ouiText(key).replace(/:/g, "");

    if (NO_MAKER_OUIS.includes(oui))
        return "proprietary, the OUI names no maker";

    const maker = MAKER_NAMES[oui] || WIFI_CHIP_OUIS[oui] ||
                  VENDOR_IE_MAKERS[oui];

    return maker ? maker + " proprietary"
                 : "proprietary, OUI without a known maker";
}


// "00:17:F2" from the upper three bytes of a key
function ouiText(key)
{
    return [key >>> 24, (key >>> 16) & 255, (key >>> 8) & 255]
        .map(b => b.toString(16).toUpperCase().padStart(2, "0"))
        .join(":");
}


function catalogName(e)
{
    const vendor = e.vn ? " (" + escapeHTML(e.vn) + ")" : "";

    switch (e.k)
    {
        case 0: return ["Element", escapeHTML(elementName(e.id))];
        case 1: return ["Element", escapeHTML(elementName(256 + e.id))];
        case 2: return ["Vendor", ouiText(e.id) + " type " +
                                  (e.id & 255) +
                                  (VENDOR_IE_NAMES[e.id >>> 0]
                                      ? " " + VENDOR_IE_NAMES[e.id >>> 0]
                                      : "") + vendor];
        case 3: return ["AKM", ouiText(e.id) + " suite " +
                               (e.id & 255) + vendor];
        default: return ["Cipher", ouiText(e.id) + " suite " +
                                   (e.id & 255) + vendor];
    }
}


/*
 * How many devices sent it besides the example: the catalog keeps
 * frames of up to ten senders per row. " (+3 more senders)"
 */
function senderText(e)
{
    const others = (e.snd || 1) - 1;

    if (e.sndmore)
        return " (+" + others + " or more senders)";

    return others > 0
        ? " (+" + others + " more sender" + (others > 1 ? "s" : "") + ")"
        : "";
}


/*
 * The element split into the catalog's columns, so a narrow
 * screen need not squeeze it all into one: [type, number or OUI,
 * vendor, vendor type or suite number, name]. Unescaped text.
 */
function catalogCells(e)
{
    const vendor = e.vn || "";

    // Decoded in part but kept in the catalog, as the firmware says
    const reads = (catalogData && catalogData.reads) || {};
    const part = (reads.part || [107]).includes(e.id);
    const vpart = (reads.vpart || [0x00A04000]).includes(e.id >>> 0);

    switch (e.k)
    {
        case 0: return ["Element", String(e.id), "", "",
                        (IE_NAMES[e.id] || "unnamed") +
                        (part ? " (parsed)" : "")];
        case 1: return ["Element", "ext " + e.id, "", "",
                        IE_EXT_NAMES[e.id] || "unnamed"];
        case 2: return ["Vendor", ouiText(e.id), vendor, e.id & 255,
                        (VENDOR_IE_NAMES[e.id >>> 0] || "") +
                        (vpart ? " (parsed)" : "")];
        case 3: return ["AKM", ouiText(e.id), vendor, e.id & 255, ""];
        default: return ["Cipher", ouiText(e.id), vendor, e.id & 255,
                         ""];
    }
}


/*
 * [epoch, clock source, boot]: a real time when the sensor had
 * a clock, otherwise the boot and the time since it.
 */
function catalogTime(t)
{
    if (t[1] === 0)
        return "boot " + t[2] + ", +" +
               (t[0] < 60 ? t[0] + " s" : uptimeText(t[0]));

    return new Date((t[0] + tzOffsetSeconds(t[0])) * 1000).toISOString()
        .replace("T", " ").substring(0, 19);
}


/*
 * Catalog order, chosen by clicking a column head like in the
 * network and station tables: type and number by default. A time
 * is [at, clock, boot]; "at" is UTC once the clock was set and
 * the seconds since the start before, so boot first, then "at".
 * Each order is ascending; numbers and times start descending.
 */
const CATALOG_ORDER = {
    type:   (a, b) => a.k - b.k || a.id - b.id,
    id:     (a, b) => a.k - b.k || a.id - b.id,
    sub:    (a, b) => catalogCells(a)[3] - catalogCells(b)[3],
    name:   (a, b) => catalogCells(a)[4].localeCompare(catalogCells(b)[4]),
    vendor: (a, b) => (a.vn || "").localeCompare(b.vn || ""),
    in:     (a, b) => a.in - b.in,
    count:  (a, b) => a.n - b.n,
    first:  (a, b) => a.f[2] - b.f[2] || a.f[0] - b.f[0],
    last:   (a, b) => a.l[2] - b.l[2] || a.l[0] - b.l[0],
    mac:    (a, b) => a.mac.localeCompare(b.mac),
    ch:     (a, b) => a.ch - b.ch,
    frames: (a, b) => a.fr - b.fr
};

const CATALOG_DESC_FIRST = ["count", "first", "last", "frames"];

let catalogSortKey = "id";
let catalogSortDir = 1;

try
{
    const saved = (localStorage.getItem("catalogSort") || "").split(":");

    if (CATALOG_ORDER[saved[0]])
    {
        catalogSortKey = saved[0];
        catalogSortDir = saved[1] === "-1" ? -1 : 1;
    }
}
catch (e)
{
    // Private mode or storage disabled, not important
}

function setCatalogSort(key)
{
    if (catalogSortKey === key)
        catalogSortDir = -catalogSortDir;
    else
    {
        catalogSortKey = key;
        catalogSortDir = CATALOG_DESC_FIRST.includes(key) ? -1 : 1;
    }

    try
    {
        localStorage.setItem("catalogSort",
                             catalogSortKey + ":" + catalogSortDir);
    }
    catch (e)
    {
        // Private mode or storage disabled, not important
    }

    fillCatalog();
}

// Arrow in the head of the sorted column
function catalogHeadArrows()
{
    document.querySelectorAll("#catalogHead th[data-sort]").forEach(th =>
    {
        if (!th.dataset.label)
        {
            th.dataset.label = th.innerText;
            th.onclick = () => setCatalogSort(th.dataset.sort);
        }

        th.innerHTML = escapeHTML(th.dataset.label) +
            (th.dataset.sort === catalogSortKey
                ? " <span class='arrow'>" +
                  (catalogSortDir > 0 ? "\u25B2" : "\u25BC") + "</span>"
                : "");
    });
}


function fillCatalog()
{
    const d = catalogData;

    if (!d)
        return;

    document.getElementById("catalogEnable").checked = d.enabled === 1;

    catalogHeadArrows();

    const rows = d.entries.slice().sort((a, b) =>
        CATALOG_ORDER[catalogSortKey](a, b) * catalogSortDir ||
        CATALOG_ORDER.id(a, b));

    document.getElementById("catalogTable").innerHTML = rows.map(e =>
    {
        const name = catalogName(e)[1];
        const cells = catalogCells(e).map(c => escapeHTML(String(c)));

        return "<tr>" +
            cells.map(c => "<td title=\"" + c + "\">" + c + "</td>")
                .join("") +
            "<td>" + seenInText(e.in) + "</td>" +
            "<td>" + e.n + "</td>" +
            "<td>" + catalogTime(e.f) + "</td>" +
            "<td>" + catalogTime(e.l) + "</td>" +
            "<td title='" + escapeHTML(e.ssid) + "'>" + e.mac +
                (e.ssid ? " " + escapeHTML(e.ssid) : "") +
                senderText(e) + "</td>" +
            "<td>" + e.ch + "</td>" +
            "<td>" + e.fr + "</td>" +
            "<td>" + (e.fr
                ? "<a class='dl' target='_blank' download='" +
                  catalogFileName(e, name) + "' " +
                  "onclick='return apiLink(event, this)' " +
                  "href='/api/catalog.pcap?k=" + e.k + "&id=" +
                  e.id + "'>pcap</a>"
                : "") + "</td>" +
            "</tr>";
    }).join("") ||
        "<tr><td colspan='13' class='small'>" +
        (d.enabled ? "Nothing unknown seen yet."
                   : "Recording is off.") + "</td></tr>";

    // Static, filled once
    const reads = document.getElementById("catalogReadsBody");

    if (d.reads && !reads.dataset.done)
    {
        reads.innerHTML = catalogReadsHTML(d.reads);
        reads.dataset.done = "1";
    }

    document.getElementById("catalogInfo").innerText =
        " \u00b7 " + d.entries.length + " of " + d.max + " rows" +
        (d.lost ? ", " + d.lost + " sightings lost, table full" : "");

    document.getElementById("catalogStore").innerText =
        d.fs
            ? "pcap " + Math.round(d.pcap / 1024) + " of " +
              Math.round(d.pcapmax / 1024) + " kB, flash " +
              Math.round(d.used / 1024) + " of " +
              Math.round(d.total / 1024) + " kB used"
            : "no file system, nothing is kept";

    // A snapshot's own frames, and what did not fit into it
    const kept = snapshotView && snapshotView.catalogframes;

    if (kept)
        document.getElementById("catalogStore").innerText +=
            " \u00b7 this snapshot keeps " + kept.frames.length + " frames" +
            (kept.cut ? ", " + kept.cut + " left out" : "");
}


/*
 * "What this sensor reads", from the lists the firmware sends with
 * the catalog: element numbers by how far they are read, vendor
 * elements by OUI and type, AKM and cipher suites with their names.
 */
function catalogReadsHTML(r)
{
    const el = id => id + " " + (IE_NAMES[id] || "unnamed");
    const ext = id => "ext " + id + " " + (IE_EXT_NAMES[id] || "unnamed");
    const vendor = key => ouiText(key) + " type " + (key & 255) + " " +
        vendorIeName(key);
    const suite = ([key, name]) =>
        ouiText(key) + " " + (key & 255) + " " + name;

    const groups = [
        ["Decoded and shown",
         r.dec.filter(id => !r.part.includes(id)).map(el)
             .concat(r.decx.map(ext))],
        ["Decoded in part, still catalogued",
         r.part.map(el).concat(r.vpart.map(vendor))],
        ["Recognised, not shown",
         r.pass.map(el).concat(r.passx.map(ext))],
        ["Vendor elements decoded", r.vend.map(vendor)],
        ["Vendor elements reviewed, content not shown",
         (r.vrev || []).map(vendor)],
        ["AKM suites with a name", r.akm.map(suite)],
        ["Cipher suites with a name", r.cipher.map(suite)]
    ];

    // No heading for a group the firmware leaves empty
    return groups.filter(([, items]) => items.length).map(([title, items]) =>
        "<div class='readsGroup'>" + title + " (" + items.length + ")</div>" +
        items.map(t => "<span class='readsItem'>" + escapeHTML(t) +
                       "</span>").join("")).join("") +
        "<div class='readsGroup'>Everything else</div>" +
        "<span class='readsItem'>goes into the table above when " +
        "heard while recording is on. The OUI of every vendor " +
        "element, listed here or not, names maker or chip under " +
        "BEST GUESS in the network tooltip.</span>";
}


/*
 * The firmware's file name for one entry plus the element's name,
 * "element-ie73-20-40-bss-intolerant-channel-report.pcap".
 */
function catalogFileName(e, name)
{
    const hex = (e.id >>> 8).toString(16).toUpperCase().padStart(6, "0");

    const base =
        e.k === 0 ? "element-ie" + e.id
        : e.k === 1 ? "element-ext" + e.id
        : "element-" + ["vendor", "akm", "cipher"][e.k - 2] + "-" +
          hex + "-" + (e.id & 255);

    // The name without its number, OUI, type and vendor
    const words = name.replace(/<[^>]*>|&[a-z]+;/g, "")
        .replace(/\([^)]*\)/g, "")
        .replace(/^[0-9A-F:]+ (type|suite) [0-9]+/i, "")
        .replace(/^(ext )?[0-9]+ /, "")
        .toLowerCase()
        .replace(/[^a-z0-9]+/g, "-")
        .replace(/^-+|-+$/g, "");

    return base + (words && words !== "unnamed" ? "-" + words : "") +
           ".pcap";
}


// The catalog's state for the System table on the settings page
function catalogSystemText(c)
{
    if (!c)
        return "";

    if (!c.fs)
        return "no file system, nothing is kept";

    return (c.enabled ? "recording" : "off") + ", " +
           c.rows + " of " + c.max + " rows, flash " +
           Math.round(c.used / 1024) + " of " +
           Math.round(c.total / 1024) + " kB used";
}


async function updateCatalog(force)
{
    if (!force && (paused || scanMode !== "wifi"))
        return;

    try
    {
        const response =
            await api("/api/catalog",
                        { cache: "no-store", signal: timeoutSignal(4000) });

        catalogData = await response.json();

        fillCatalog();
    }
    catch (e)
    {
        console.log(e);
    }
}


async function updateAssocHistory()
{
    if (paused || scanMode !== "wifi")
        return;

    try
    {
        const response =
            await api("/api/assochistory",
                        { cache: "no-store", signal: timeoutSignal(4000) });

        assocHistory = await response.json();

        // Its BSSIDs may be long gone from the live tables
        rememberStationApNames(assocHistory.clients);

        rebuildMldLinks();

        fillAssocHistory();
    }
    catch (e)
    {
        console.log(e);
    }
}


/*
 * Seen most: /api/blehits, at most every BLE_HITS_POLL_MS. Firmware
 * without it answers 404, and the box stays hidden.
 */
const BLE_HITS_POLL_MS = 10000;

let bleHitsAt = 0;

async function updateBleHits()
{
    if (Date.now() - bleHitsAt < BLE_HITS_POLL_MS)
        return;

    bleHitsAt = Date.now();

    const box = document.getElementById("bleHitsBox");

    let d;

    try
    {
        const r = await api("/api/blehits",
                            { cache: "no-store", signal: timeoutSignal(4000) });

        d = r.ok ? await r.json() : null;
    }
    catch (e)
    {
        return;
    }

    if (!d || !Array.isArray(d.devices))
    {
        box.style.display = "none";
        return;
    }

    box.style.display = "";
    fillBleHits(d);
}

// Hits per hour as one block character each, the highest full
function hoursSpark(hours)
{
    const top = Math.max(...hours);
    const bars = "\u2581\u2582\u2583\u2584\u2585\u2586\u2587\u2588";

    return top
        ? hours.map(h => h ? bars[Math.min(7, Math.floor(h * 8 / (top + 1)))]
                           : "\u00b7").join("")
        : "";
}

function fillBleHits(d)
{
    const list = d.devices.slice().sort((a, b) =>
        b.hits - a.hits || b.adv - a.adv);

    document.getElementById("bleHitsInfo").innerText =
        " " + list.length + " of up to " + d.max + " devices, a hit " +
        "after " + Math.round(d.gap / 60) + " min of silence";

    const when = t => t ? escapeHTML(deviceTimeText(t)) : "-";

    document.getElementById("bleHitsTable").innerHTML = list.map(x =>
        "<tr>" +
        "<td>" + escapeHTML(x.addr) + "</td>" +
        "<td>" + escapeHTML(x.type) + "</td>" +
        "<td>" + escapeHTML([x.name,
                             btCompanyName(x.company) || x.companyName,
                             x.vendor].filter(Boolean).join(", ") || "-") +
            "</td>" +
        "<td>" + x.hits + "</td>" +
        "<td>" + x.adv + "</td>" +
        "<td>" + when(x.first) + "</td>" +
        "<td>" + (x.ago >= 0 && x.ago < 90 ? "now" : when(x.last)) + "</td>" +
        "<td style='font-family:monospace' title='" +
            x.hours.map((h, i) => i + " h: " + h).join(", ") + "'>" +
            hoursSpark(x.hours) + "</td>" +
        "<td><a class='dl' target='_blank' " +
            "onclick='return apiLink(event, this)' " +
            "href='/api/pcap?src=ble&ta=" + x.addr + "'>pcap</a></td>" +
        "</tr>").join("");
}

function clearBleHits()
{
    if (!confirm("Clear the counts of every device seen?"))
        return;

    queueCommand("/api/blehitsclear", () =>
    {
        bleHitsAt = 0;
        updateBleHits();
    });
}

window.clearBleHits = clearBleHits;


async function updateBle()
{
    if (scanMode === "zb")
        return;

    try
    {
        const response =
            await api("/api/ble",
                        { cache: "no-store", signal: timeoutSignal(4000) });

        const result = await response.json();

        bleDevices = result.devices;

        bleDevices.forEach(d => tickAnchor("ble|" + d.addr, d.age));

        bleStats = {
            frames: result.frames,
            drops: result.drops
        };

        document.getElementById("bleActive").checked =
            (result.active === 1);

        if (scanMode === "ble")
        {
            clearStatus();
        }

        updateBleTable();

        drawBleGraph();

        updateBleHits();
    }
    catch (e)
    {
        console.log(e);
    }
}


let deviceOnline = false;

let lastStatus = null;


async function updateStatus()
{
    try
    {
        const response =
            await api("/api/status",
                        { cache: "no-store", signal: timeoutSignal(3000) });

        const st = await response.json();

        lastStatus = st;

        deviceOnline = true;

        checkChanges(st);

        updateFromStatus(st);

        // The sensor answers again: drop "Not connected" or
        // "Connection lost", whichever view is open
        clearOfflineText();

        // Scan state last and padded, so the badge keeps its
        // width while the sweep runs
        document.getElementById("version").innerText =
            "v" + st.version +
            // Web clients mean nothing over USB; same width either way
            (snapshotView ? " |  snapshot"
             : usbLink ? " |   via USB"
                       : " | " + String(st.clients).padStart(2) +
                         (st.clients === 1 ? " client " : " clients")) +
            " | scan: " + st.scan;

        const serverMode =
            st.mode === 1 ? "ble"
                          : (st.mode === 2 ? "zb" : "wifi");

        if (serverMode !== scanMode)
        {
            scanMode = serverMode;

            // Stay on the settings page if that is what is open
            if (uiPage !== "settings")
                uiPage = scanMode;

            applyModeUI();

            // Pull fresh data for the mode we just landed in
            if (scanMode === "wifi")
            {
                updateLive();
                updateNetworks();
                updateClients();
            }
            else if (scanMode === "ble")
            {
                updateBle();
            }
            else
            {
                updateZb();
            }
        }

        if (scanMode !== "wifi")
        {

        }
    }
    catch (e)
    {
        deviceOnline = false;

        showOffline();
    }
}


async function updateZb()
{
    if (scanMode !== "zb")
        return;

    try
    {
        const response =
            await api("/api/zb",
                        { cache: "no-store", signal: timeoutSignal(4000) });

        zbData = await response.json();

        (zbData.nodes || []).forEach(n => tickAnchor("zb|" + n.addr, n.age));

        if (scanMode === "zb")
        {
            clearStatus();
        }

        applyZbScanUI();

        updateZbTable();

        drawZbSpectrum();
    }
    catch (e)
    {
        console.log(e);
    }
}


// ==========================================================
// Settings page
// ==========================================================

function kB(bytes)
{
    return (bytes / 1024).toFixed(1) + " kB";
}


/*
 * How long the load has been at 40 % or more (amber, red from 70 %
 * on, one time for both), counted by the sensor: dips under 30 s
 * do not end it. Firmware before it sends no uover.
 */
function loadOverText(n)
{
    if (n.uover === undefined)
        return "";

    return " <span style='color:" + loadOverColour(n) + "'>(\u2265 40 % for " +
           loadOverDuration(n.uover) + ")</span>";
}

// Amber, red from 70 %, as the hatch
function loadOverColour(n)
{
    return n.util >= 70 ? "#d08080" : "#c8a050";
}

function loadOverDuration(s)
{
    return s < 60 ? s + " s" : uptimeText(s).replace(/ 0 s$/, "");
}

// The load average, 1, 5 and 15 min, as "load average 45, 38, 30 %"
function loadAvgText(n)
{
    if (!Array.isArray(n.uavg) || n.uavg.length !== 3)
        return "";

    return "<span title='channel utilisation averaged over 1, 5 and " +
           "15 minutes, like the Linux load average'>load average " +
           n.uavg.join(", ") + " %</span>";
}

function uptimeText(seconds)
{
    const d = Math.floor(seconds / 86400);
    const h = Math.floor((seconds % 86400) / 3600);
    const m = Math.floor((seconds % 3600) / 60);
    const sec = seconds % 60;

    if (d)
        return d + " d " + h + " h " + m + " min";

    if (h)
        return h + " h " + m + " min " + sec + " s";

    return m + " min " + sec + " s";
}


/*
 * Times that count on by themselves. The sensor's answers come one
 * to five seconds apart, their seconds cut to whole ones, so ages
 * and clocks shown as sent stood still or jumped by two and more.
 * Each value keeps the moment it was 0 on this page's clock, in the
 * middle of the second it was sent with, and moves it only when an
 * answer is more than 2 s off (a reset, a clock set, a tab asleep).
 * A cell given a text function is looked at five times a second and
 * written when its text changed: each value turns at its own moment
 * within the second, and a timer once a second running close to that
 * moment showed it standing still, then jumping by two.
 */
const tickOrigins = new Map();
const tickCells = new Map();
let tickFrozenAt = null;
let tickRounds = 0;

function tickClock()
{
    return performance.now() / 1000;
}

function tickAnchor(key, value)
{
    const now = tickClock();
    const o = tickOrigins.get(key);

    if (o === undefined || Math.abs(now - o.origin - value - 0.5) > 2)
        tickOrigins.set(key, { origin: now - value - 0.5, seen: now });
    else
        o.seen = now;
}

// The value counted on from its anchor, as sent without one
function tickValue(key, value, at)
{
    const o = tickOrigins.get(key);

    if (o === undefined)
        return value;

    return Math.max(0, Math.floor((at || tickClock()) - o.origin));
}

/*
 * An age in a table: as sent in a snapshot, standing still while
 * paused, as the tables do
 */
function tableAge(key, value)
{
    return snapshotView ? value : tickValue(key, value, tickFrozenAt);
}

function tickCell(td, text)
{
    td.textContent = text();
    tickCells.set(td, text);
}

// The Age or Last seen column of a table row, if it is shown
// ==========================================================
// Columns of the tables, chosen per browser
// ==========================================================

/*
 * Each table lists its columns once (bleColumns, columns, ...); the
 * ones marked hidden are offered but not shown until picked. The
 * pick is kept in this browser, keyed by the table, as the column
 * keys in the order of the list; none kept: the defaults.
 */
const COLUMN_KEY = "wlanscout.columns.";

const columnPicks = {};

function shownColumns(table, all)
{
    if (!(table in columnPicks))
    {
        let pick = null;

        try
        {
            pick = JSON.parse(localStorage.getItem(COLUMN_KEY + table));
        }
        catch (e)
        {
        }

        columnPicks[table] = Array.isArray(pick) ? pick : null;
    }

    const pick = columnPicks[table];
    const list = pick ? all.filter(c => pick.includes(c.key))
                      : all.filter(c => !c.hidden);

    return list.length ? list : all.filter(c => !c.hidden);
}

function setColumnPick(table, keys)
{
    columnPicks[table] = keys;

    try
    {
        if (keys)
            localStorage.setItem(COLUMN_KEY + table, JSON.stringify(keys));
        else
            localStorage.removeItem(COLUMN_KEY + table);
    }
    catch (e)
    {
    }
}

// What to redraw after a change, per table
const COLUMN_TABLES = {
    networks: { heads: ["networkHead"], all: () => columns,
                redraw: () => { buildTableHead(); updateNetworkTable(); } },
    stations: { heads: ["clientHead", "clientHeadProbe"],
                all: () => clientColumns,
                redraw: () => { buildClientHead(); updateClientTable(); } },
    history:  { heads: ["clientHeadHist"], all: () => histColumns,
                redraw: () => { buildClientHead(); fillAssocHistory(); } },
    ble:      { heads: ["bleHead"], all: () => bleColumns,
                redraw: () => { buildBleHead(); updateBleTable(); } },
    zb:       { heads: ["zbHead"], all: () => zbColumns,
                redraw: () => { buildZbHead(); updateZbTable(); } }
};

// A Columns button above each table, with a list to tick
function initColumnChoosers()
{
    Object.entries(COLUMN_TABLES).forEach(([table, t]) =>
        t.heads.forEach(id =>
    {
        const head = document.getElementById(id);
        const tableEl = head && head.closest("table");

        if (!tableEl)
            return;

        const box = document.createElement("div");

        tableEl.dataset.colTable = table;
        box.className = "colChooser";
        box.dataset.table = table;
        box.innerHTML =
            "<button class='small colBtn' title='Choose the columns'>" +
            "Columns \u25BE</button><div class='colPanel'></div>";

        tableEl.before(box);

        box.querySelector(".colBtn").onclick = ev =>
        {
            ev.stopPropagation();

            const panel = box.querySelector(".colPanel");
            const open = !panel.classList.contains("open");

            document.querySelectorAll(".colPanel.open")
                .forEach(p => p.classList.remove("open"));

            if (open)
            {
                fillColumnPanel(table, panel);
                panel.classList.add("open");
            }
        };
    }));

    Object.entries(STATIC_COLUMN_TABLES).forEach(([table, tbodyId]) =>
    {
        const tbody = document.getElementById(tbodyId);
        const tableEl = tbody && tbody.closest("table");

        if (!tableEl)
            return;

        tableEl.id = tableEl.id || "colTable-" + table;

        const box = document.createElement("div");

        tableEl.dataset.colTable = table;
        box.className = "colChooser";
        box.dataset.table = table;
        box.innerHTML =
            "<button class='small colBtn' title='Choose the columns'>" +
            "Columns \u25BE</button><div class='colPanel'></div>";

        tableEl.before(box);

        box.querySelector(".colBtn").onclick = ev =>
        {
            ev.stopPropagation();

            const panel = box.querySelector(".colPanel");
            const open = !panel.classList.contains("open");

            document.querySelectorAll(".colPanel.open")
                .forEach(p => p.classList.remove("open"));

            if (open)
            {
                fillStaticColumnPanel(table, tableEl, panel);
                panel.classList.add("open");
            }
        };

        applyHiddenColumns(table, tableEl);
    });

    document.addEventListener("click", ev =>
    {
        if (!ev.target.closest(".colPanel"))
            document.querySelectorAll(".colPanel.open")
                .forEach(p => p.classList.remove("open"));
    });
}

function fillColumnPanel(table, panel)
{
    const t = COLUMN_TABLES[table];
    const all = t.all();
    const shown = shownColumns(table, all).map(c => c.key);

    panel.innerHTML =
        all.map(c =>
            "<label><input type='checkbox' value='" + c.key + "'" +
            (shown.includes(c.key) ? " checked" : "") + "> " +
            escapeHTML(c.label) + "</label>").join("") +
        "<button class='small colDefault'>Default</button> " +
        "<button class='small colWidths'>Default widths</button>";

    panel.querySelector(".colWidths").onclick = () =>
        t.heads.forEach(id =>
            resetColumnWidths(document.getElementById(id).closest("table")));

    panel.onchange = () =>
    {
        const keys = [...panel.querySelectorAll("input:checked")]
            .map(i => i.value);

        // One column at least
        setColumnPick(table, keys.length ? keys : null);
        t.redraw();
        fillColumnPanel(table, panel);
    };

    panel.querySelector(".colDefault").onclick = () =>
    {
        setColumnPick(table, null);
        t.redraw();
        fillColumnPanel(table, panel);
    };
}


/*
 * The tables whose head is in the markup, or built apart from the
 * rows: a column is hidden by its position, through a style rule, so
 * their code stays as it is. A row spanning the table (a group
 * heading) is left alone. Kept per browser as the hidden positions.
 */
const STATIC_COLUMN_TABLES = {
    six:     "sixTable",
    catalog: "catalogTable",
    blehits: "bleHitsTable",
    stores:  "storeTable",
    log:     "logTable",
    tasks:   "cpuTasks",
    alloc:   "allocTable"
};

// Hidden at first: the heads marked data-hidden
function defaultHiddenColumns(table)
{
    const el = document.getElementById(STATIC_COLUMN_TABLES[table]);
    const t = el && el.closest("table");

    return t ? [...t.querySelectorAll("thead tr:first-child th")]
        .map((th, i) => th.hasAttribute("data-hidden") ? i : -1)
        .filter(i => i >= 0) : [];
}

function hiddenColumns(table)
{
    try
    {
        const v = JSON.parse(localStorage.getItem(COLUMN_KEY + table));

        return Array.isArray(v) ? v : defaultHiddenColumns(table);
    }
    catch (e)
    {
        return defaultHiddenColumns(table);
    }
}

function applyHiddenColumns(table, tableEl)
{
    const id = "colHide-" + table;
    let style = document.getElementById(id);

    if (!style)
    {
        style = document.createElement("style");
        style.id = id;
        document.head.appendChild(style);
    }

    style.textContent = hiddenColumns(table).map(i =>
        "#" + tableEl.id + " tr > :nth-child(" + (i + 1) + "):not([colspan])")
        .join(",\n") + (hiddenColumns(table).length
            ? " { display: none; }" : "");
}

function fillStaticColumnPanel(table, tableEl, panel)
{
    const heads = [...tableEl.querySelectorAll("thead tr:first-child th")];
    const hidden = hiddenColumns(table);

    panel.innerHTML =
        heads.map((th, i) =>
            "<label><input type='checkbox' value='" + i + "'" +
            (hidden.includes(i) ? "" : " checked") + "> " +
            escapeHTML(th.innerText.replace(/[\u25B2\u25BC]/g, "").trim() ||
                       "(buttons)") +
            "</label>").join("") +
        "<button class='small colDefault'>Default</button> " +
        "<button class='small colWidths'>Default widths</button>";

    panel.querySelector(".colWidths").onclick = () =>
        resetColumnWidths(tableEl);

    // null: the default again; an empty list shows every column
    const save = list =>
    {
        try
        {
            if (list)
                localStorage.setItem(COLUMN_KEY + table, JSON.stringify(list));
            else
                localStorage.removeItem(COLUMN_KEY + table);
        }
        catch (e)
        {
        }

        applyHiddenColumns(table, tableEl);
        fillStaticColumnPanel(table, tableEl, panel);
    };

    panel.onchange = () =>
    {
        const off = [...panel.querySelectorAll("input:not(:checked)")]
            .map(i => Number(i.value));

        // One column at least, else the default
        save(off.length < heads.length ? off : null);
    };

    panel.querySelector(".colDefault").onclick = () => save(null);
}


/*
 * Column widths: the right edge of a column head is dragged, a
 * double click there gives the column its own width back. Kept per
 * browser and table, by the column's label, so a width stays with
 * its column when others are hidden or the head is built anew. The
 * widths are a style rule per table, which also cuts a cell that
 * no longer fits with an ellipsis.
 */
const WIDTH_KEY = "wlanscout.widths.";

function tableKey(tableEl)
{
    if (tableEl.dataset.colTable)
        return tableEl.dataset.colTable;

    const tbody = tableEl.querySelector("tbody[id]");

    return tbody ? tbody.id : tableEl.id;
}

function columnWidths(key)
{
    try
    {
        const v = JSON.parse(localStorage.getItem(WIDTH_KEY + key));

        return v && typeof v === "object" ? v : {};
    }
    catch (e)
    {
        return {};
    }
}

function saveColumnWidths(key, widths)
{
    try
    {
        if (Object.keys(widths).length)
            localStorage.setItem(WIDTH_KEY + key, JSON.stringify(widths));
        else
            localStorage.removeItem(WIDTH_KEY + key);
    }
    catch (e)
    {
    }
}

function headLabel(th)
{
    return th.innerText.replace(/[\u25B2\u25BC]/g, "").trim() ||
           "#" + th.cellIndex;
}

function headCells(tableEl)
{
    const row = tableEl.querySelector("thead tr");

    return row ? [...row.cells] : [];
}

function applyColumnWidths(tableEl)
{
    const key = tableKey(tableEl);
    const widths = columnWidths(key);
    const id = "colWidth-" + tableEl.id;
    let style = document.getElementById(id);

    if (!style)
    {
        style = document.createElement("style");
        style.id = id;
        document.head.appendChild(style);
    }

    style.textContent = headCells(tableEl).map((th, i) =>
    {
        const w = widths[headLabel(th)];

        return w
            ? "#" + tableEl.id + " tr > :nth-child(" + (i + 1) +
              "):not([colspan]) { width: " + w + "px !important; " +
              "min-width: " + w + "px; max-width: " + w + "px; " +
              "overflow: hidden; text-overflow: ellipsis; }"
            : "";
    }).join("\n");
}

function addResizeHandles(tableEl)
{
    headCells(tableEl).forEach(th =>
    {
        if (th.querySelector(".colResize"))
            return;

        const grip = document.createElement("div");

        grip.className = "colResize";
        grip.title = "Drag for the width, double click for the default";
        th.appendChild(grip);

        // Not a click on the head: that sorts
        grip.addEventListener("click", ev => ev.stopPropagation());

        grip.addEventListener("dblclick", ev =>
        {
            ev.stopPropagation();

            const key = tableKey(tableEl);
            const widths = columnWidths(key);

            delete widths[headLabel(th)];
            saveColumnWidths(key, widths);
            applyColumnWidths(tableEl);
        });

        grip.addEventListener("pointerdown", ev =>
        {
            ev.preventDefault();
            ev.stopPropagation();

            const key = tableKey(tableEl);
            const label = headLabel(th);
            const startX = ev.clientX;
            const startW = th.offsetWidth;

            grip.classList.add("dragging");
            grip.setPointerCapture(ev.pointerId);

            const move = e =>
            {
                const widths = columnWidths(key);

                widths[label] = Math.max(30,
                    Math.round(startW + e.clientX - startX));
                saveColumnWidths(key, widths);
                applyColumnWidths(tableEl);
            };

            const up = () =>
            {
                grip.classList.remove("dragging");
                grip.removeEventListener("pointermove", move);
                grip.removeEventListener("pointerup", up);
                grip.removeEventListener("pointercancel", up);
            };

            grip.addEventListener("pointermove", move);
            grip.addEventListener("pointerup", up);
            grip.addEventListener("pointercancel", up);
        });
    });
}

// Every table with a head; heads built anew get their handles again
function initColumnResize()
{
    document.querySelectorAll("table").forEach((tableEl, n) =>
    {
        const head = tableEl.querySelector("thead");

        if (!head)
            return;

        tableEl.id = tableEl.id || "table-" + n;

        const refresh = () =>
        {
            addResizeHandles(tableEl);
            applyColumnWidths(tableEl);
        };

        refresh();

        new MutationObserver(refresh).observe(head,
            { childList: true, subtree: true, characterData: true });
    });
}

function resetColumnWidths(tableEl)
{
    saveColumnWidths(tableKey(tableEl), {});
    applyColumnWidths(tableEl);
}


// ==========================================================
// Bluetooth company names, fetched by the browser on request
// ==========================================================

/*
 * The sensor names 13 company identifiers; the Bluetooth SIG's list
 * has about 4000. Only when ticked in the BLE view does this browser
 * fetch it, from the SIG's public repository (a copy at Nordic
 * Semiconductor as fallback), and keep it for a week, so it also
 * works offline. Nothing about the devices is sent anywhere.
 */
const BT_COMPANY_SOURCES = [
    ["https://bitbucket.org/bluetooth-SIG/public/raw/main/assigned_numbers/" +
     "company_identifiers/company_identifiers.yaml", "yaml"],
    ["https://raw.githubusercontent.com/NordicSemiconductor/" +
     "bluetooth-numbers-database/master/v1/company_ids.json", "json"]
];
const BT_COMPANY_KEY   = "wlanscout.btCompanies";
const BT_COMPANY_ON    = "wlanscout.btCompaniesOn";
const BT_COMPANY_DAYS  = 7;

let btCompanies = null;              // id → name, null without the list

function btCompanyName(id)
{
    return btCompanies && id !== 65535 ? btCompanies[id] || "" : "";
}

// The company of a BLE device: the SIG's name, the sensor's, or hex
function bleCompanyText(id, sensorName)
{
    if (id === undefined || id === 65535)
        return "-";

    return btCompanyName(id) || sensorName ||
           "0x" + id.toString(16).toUpperCase().padStart(4, "0");
}

function parseBtCompanies(text, kind)
{
    const names = {};

    if (kind === "json")
        JSON.parse(text).forEach(e => names[e.code] = e.name);
    else
        for (const m of text.matchAll(
                 /value:\s*0x([0-9A-Fa-f]+)\s*\n\s*name:\s*'((?:[^']|'')*)'/g))
            names[parseInt(m[1], 16)] = m[2].replace(/''/g, "'");

    if (Object.keys(names).length < 100)
        throw new Error("not a company list");

    return names;
}

function btCompaniesOn()
{
    try
    {
        return localStorage.getItem(BT_COMPANY_ON) === "1";
    }
    catch (e)
    {
        return false;
    }
}

function btCompanyInfo(text)
{
    const el = document.getElementById("btCompanyInfo");

    if (el)
        el.innerText = text;
}

// The stored list now, a fresh one when it is older than a week
async function loadBtCompanies(force = false)
{
    if (!btCompaniesOn())
    {
        btCompanies = null;
        btCompanyInfo("");
        return;
    }

    let stored = null;

    try
    {
        stored = JSON.parse(localStorage.getItem(BT_COMPANY_KEY));
    }
    catch (e)
    {
    }

    if (stored && stored.names)
    {
        btCompanies = stored.names;
        btCompanyInfo(Object.keys(btCompanies).length + " names");
    }

    if (!force && stored &&
        Date.now() - stored.at < BT_COMPANY_DAYS * 86400000)
        return;

    let lastError = null;

    for (const [url, kind] of BT_COMPANY_SOURCES)
    {
        try
        {
            const r = await fetch(url, { cache: "no-store" });

            if (!r.ok)
                throw new Error("HTTP " + r.status);

            btCompanies = parseBtCompanies(await r.text(), kind);

            try
            {
                localStorage.setItem(BT_COMPANY_KEY, JSON.stringify(
                    { at: Date.now(), names: btCompanies }));
            }
            catch (e)
            {
            }

            btCompanyInfo(Object.keys(btCompanies).length + " names");
            updateBleTable();
            return;
        }
        catch (e)
        {
            lastError = e;
        }
    }

    btCompanyInfo((btCompanies ? "kept the stored list; " : "") +
                  "not fetched: " + (lastError.message || lastError));
}

function setBtCompanies(on)
{
    try
    {
        if (on)
            localStorage.setItem(BT_COMPANY_ON, "1");
        else
        {
            localStorage.removeItem(BT_COMPANY_ON);
            localStorage.removeItem(BT_COMPANY_KEY);
        }
    }
    catch (e)
    {
    }

    loadBtCompanies(on).then(() => updateBleTable());
}

window.setBtCompanies = setBtCompanies;


function tickAgeCell(tr, columns, text, key = "age")
{
    const i = columns.findIndex(c => c.key === key);

    if (i >= 0 && tr.cells[i])
        tickCell(tr.cells[i], text);
}

function tickAll()
{
    const now = tickClock();

    tickFrozenAt = paused ? (tickFrozenAt || now) : null;

    tickCells.forEach((text, td) =>
    {
        if (!td.isConnected)
        {
            tickCells.delete(td);
            return;
        }

        const t = text();

        if (td.textContent !== t)
            td.textContent = t;
    });

    // Anchors of what went away, once a minute
    if (++tickRounds % 300 === 0)
        tickOrigins.forEach((o, key) =>
        {
            if (now - o.seen > 600)
                tickOrigins.delete(key);
        });
}

setInterval(tickAll, 200);


function fillRows(tbodyId, rows)
{
    const tbody = document.getElementById(tbodyId);

    tbody.innerHTML = "";

    rows.forEach(r =>
    {
        const tr = document.createElement("tr");

        // An optional third entry turns the value into a link; a
        // function as value is a time counting on, see tickCell()
        const value = escapeHTML(String(
            typeof r[1] === "function" ? r[1]() : r[1]));

        tr.innerHTML =
            "<td>" + escapeHTML(r[0]) + "</td>" +
            "<td>" +
            (r[2]
                ? "<a class=\"dl\" href=\"" + escapeHTML(r[2]) + "\"" +
                  " target=\"_blank\" rel=\"noopener\">" + value + "</a>"
                : value) +
            "</td>";

        if (typeof r[1] === "function")
            tickCell(tr.cells[1], () => String(r[1]()));

        tbody.appendChild(tr);
    });
}


/*
 * Firmware update: the file goes to /api/ota, the sensor writes
 * it into its other slot and restarts; the page waits until the
 * new version answers and reloads.
 */
let otaBusy = false;

// Settings, Network; a build without Ethernet has no "net"
function fillNetwork(sys)
{
    const net = sys.net;

    if (!net)
    {
        fillRows("netTable", [["Ethernet", "not in this build, " +
                               "the sensor answers on USB only"]]);
        fillRows("dhcpTable", []);
        setHint("hintNetwork", "USB only");
        return;
    }

    // What the firmware would ask DHCP for now, see buildHostname()
    const hostnameFor = (name, mac) =>
    {
        const part = (name || "").toLowerCase()
            .replace(/[^a-z0-9]+/g, "-").replace(/^-+|-+$/g, "")
            .substring(0, 32).replace(/-+$/, "");

        return "wlanscout-" + (part ||
            (mac || "").replace(/:/g, "").toLowerCase().slice(-6));
    };

    fillRows("netTable", [
        ["Address", net.ip +
            (net.static ? " (static fallback)" : " (DHCP)")],
        ["Gateway", net.gw],
        ["Subnet mask", net.mask],
        ["DNS", net.dns],
        ["MAC", net.eth === 0 ? "no W5500" : net.mac],
        ["Hostname", net.hostname
            ? net.hostname +
              (net.hostname !== hostnameFor(sys.sensor, net.mac)
                  ? " (the new name follows after a restart)" : "")
            : ""],
        ["Link", net.link
            ? (net.speed + " Mbps, " +
               (net.duplex ? "full duplex" : "half duplex"))
            : "down"]
    ]);

    fillRows("dhcpTable", [
        ["DHCP client", net.dhcpstate]
    ].concat(net.lease ? [["DHCP lease", leaseText(net.lease)]] : [],
             [["Failed DHCP attempts", net.dhcptries]]));

    setHint("hintNetwork", net.link ? net.ip : "link down");
}

function otaInfoText(o)
{
    if (!o)
        return "not from the page in this build: new firmware goes in " +
               "through the board's download mode";

    if (!o.other)
        return "not possible: the partition table has one firmware " +
               "slot (a sensor from before 1.53.0), a full install " +
               "with the flasher or esptool brings the second";

    return "running from " + o.slot +
           (o.pending ? " (new, not confirmed yet)" : "") +
           " \u00b7 " + o.other + ": " +
           (o.prev ? "v" + o.prev : "empty") +
           (o.failed ? " (did not start properly, rolled back)" : "") +
           " \u00b7 slots of " + (o.size / 1048576).toFixed(2) + " MB";
}

function showOta(o)
{
    document.getElementById("otaInfo").innerText = otaInfoText(o);

    // A build without OTA has no "ota" at all: no upload, the rest stays
    for (const id of ["otaUpdateLabel", "otaUpdateRow"])
        document.getElementById(id).style.display = o ? "" : "none";

    const back = document.getElementById("otaRollback");

    back.style.display = o && o.rollback && !otaBusy ? "" : "none";
    back.innerText = "Back to v" + ((o && o.prev) || "?");
}

/*
 * keep and pcap for /api/reboot and /api/ota: whether the sensor
 * saves its data before the restart, see "keep data" in Settings ->
 * System. Firmware before 3.3.28 ignores both.
 */
function keepQuery()
{
    const keep = document.getElementById("keepData");
    const pcap = document.getElementById("keepPcap");

    if (keep && !keep.checked)
        return "keep=0";

    return "keep=1" + (pcap && pcap.checked ? "&pcap=1" : "");
}

// "restarting", or what the sensor does first
function restartText()
{
    const keep = document.getElementById("keepData");

    return keep && keep.checked ? "saving data, restarting" : "restarting";
}

function otaStatus(text)
{
    const status = document.getElementById("otaStatus");

    status.innerText = text;

    // On a phone it sits below the buttons, out of sight while
    // uploading
    if (text && uiPage === "settings" && window.innerWidth <= 700)
        status.scrollIntoView({ block: "nearest" });
}

// Polls until the sensor answers with the expected version
function waitForFirmware(version, since, lost)
{
    api("/api/system", { cache: "no-store", signal: timeoutSignal(3000) })
        .then(r => r.json())
        .then(sys =>
        {
            if (!version || sys.version === version)
            {
                // Over USB a reload would drop the link, which only a
                // tap on USB opens again
                if (usbReconnect)
                {
                    usbReconnect = false;
                    otaBusy = false;
                    otaStatus("v" + sys.version + " running");
                    // It started without a clock, and no page load
                    // follows to hand it over
                    sendBrowserTime();
                    updateSystem();
                    updateStatus();
                    return;
                }

                otaStatus("v" + sys.version + " running, reloading");
                setTimeout(() => location.reload(), 1000);
            }
            else
                throw new Error("still v" + sys.version);
        })
        .catch(() =>
        {
            const secs = Math.round((Date.now() - since) / 1000);

            if (secs > 120)
            {
                otaBusy = false;
                usbReconnect = false;
                otaStatus(lost ||
                          "no answer with v" + version + " after 2 min; " +
                          "a firmware that does not start goes back " +
                          "to the previous one on its own");
                return;
            }

            otaStatus("restarting, waiting " + secs + " s");
            setTimeout(() => waitForFirmware(version, since, lost), 2000);
        });
}

function uploadFirmware(given)
{
    // A firmware fetched from GitHub, else the chosen file
    const file = given instanceof Blob ? given
                                       : document.getElementById("otaFile").files[0];

    if (!file)
    {
        otaStatus("choose wlanscout.ino.bin first");
        return;
    }

    if (otaBusy ||
        !confirm("Write " + file.name + " (" +
                 Math.round(file.size / 1024) + " kB) and restart " +
                 "the sensor?"))
        return;

    otaBusy = true;

    if (usbLink)
    {
        uploadFirmwareUsb(file);
        return;
    }

    const form = new FormData();

    form.append("firmware", file, file.name);

    const xhr = new XMLHttpRequest();

    xhr.upload.onprogress = e =>
    {
        if (e.lengthComputable)
            otaStatus("uploading " +
                      Math.round(100 * e.loaded / e.total) + " %");
    };

    xhr.onload = () =>
    {
        let answer = {};

        try { answer = JSON.parse(xhr.responseText); } catch (e) { }

        if (!answer.ok)
        {
            otaBusy = false;
            otaStatus("refused: " + (answer.error || "HTTP " + xhr.status));
            return;
        }

        otaStatus("v" + answer.version + " written, " + restartText());
        setTimeout(() => waitForFirmware(answer.version, Date.now()), 3000);
    };

    xhr.onerror = () =>
    {
        otaBusy = false;
        otaStatus("upload failed, connection lost");
    };

    xhr.open("POST", "/api/ota?" + keepQuery());
    xhr.send(form);
}

/*
 * New firmware from GitHub Pages: firmware/version.json of the public
 * repository names the newest release with size and SHA-256, the
 * browser asks for it (the sensor itself often has no internet and no
 * TLS): when the page starts (firmware from 3.2.1 names its board in
 * /api/status) or else when Settings opens, again after six hours,
 * and with the button. The answer is kept for the browser tab, so a
 * reload does not ask again. A newer release is pinned in the bell
 * and turns the update button green. The image is fetched on a click
 * and written on another, the same way as a chosen file. A browser
 * without internet gets no answer and shows nothing.
 */
const UPDATE_URL = "https://oposum01.github.io/wlanscout/firmware/";

let sensorFirmware = "";   // the version the sensor reports
let sensorBoard = "";      // its BOARD_ID, "" before 2.8.19
let sensorHasOta = true;   // updates from the page built in

/*
 * The releases of a board below UPDATE_URL, as tools/make_release.py
 * puts them; the Waveshare kit's (and any firmware before 2.8.19 that
 * names no board) at the top.
 */
const BOARD_DIRS = { "xiao": "xiao/" };

function updateBase()
{
    return UPDATE_URL + (BOARD_DIRS[sensorBoard] || "");
}

/*
 * The flasher (flash.html) with the sensor's board and version: it
 * writes the firmware through the chip's download mode, for a build
 * without updates from the page (the XIAO). Next to the static page,
 * or the published one for the sensor's own page.
 */
function flasherUrl()
{
    const base = isStaticPage()
        ? "flash.html"
        : UPDATE_URL.replace(/firmware\/$/, "") + "flash.html";

    return base + "?board=" + encodeURIComponent(sensorBoard || "kit") +
           "&running=" + encodeURIComponent(sensorFirmware);
}

async function openFlasher()
{
    if (!confirm("Open the flasher? It writes the firmware through the " +
                 "board's download mode; the board restarts afterwards. " +
                 "This page lets go of USB, press USB again when done."))
        return;

    if (usbLink)
    {
        const link = usbLink;

        usbLink = null;
        await link.close();
        showUsbState("handed to the flasher");
    }

    location.href = flasherUrl();
}

window.openFlasher = openFlasher;
let updateLatest = null;   // version.json, once asked
let updateFile = null;     // the image fetched for it

// a newer than b, "2.10.0" after "2.9.3"
function versionNewer(a, b)
{
    const x = String(a).split(".").map(Number);
    const y = String(b).split(".").map(Number);

    for (let i = 0; i < Math.max(x.length, y.length); i++)
        if ((x[i] || 0) !== (y[i] || 0))
            return (x[i] || 0) > (y[i] || 0);

    return false;
}

function updateText(text)
{
    document.getElementById("otaUpdate").innerText = text;
}

function showUpdateButtons()
{
    const newer = !!updateLatest && !!sensorFirmware &&
        versionNewer(updateLatest.version, sensorFirmware);

    const fetchBtn = document.getElementById("otaFetch");
    const install = document.getElementById("otaInstall");

    // Green while there is something newer to install
    [fetchBtn, install, document.getElementById("otaFlasher")]
        .forEach(b => b.classList.toggle("updateReady", newer));

    // Without updates from the page the flasher does it, which fetches
    // the release itself
    fetchBtn.style.display = newer && !updateFile && sensorHasOta
                             ? "" : "none";
    install.style.display = newer && updateFile && sensorHasOta
                            ? "" : "none";

    const flasher = document.getElementById("otaFlasher");

    flasher.style.display = !sensorHasOta && sensorFirmware && !snapshotView
                            ? "" : "none";
    flasher.innerText = newer ? "Update to v" + updateLatest.version +
                                " in download mode"
                              : "Update in download mode";

    if (updateLatest)
    {
        fetchBtn.innerText = "Download v" + updateLatest.version;
        install.innerText = "Install v" + updateLatest.version;
    }

    refreshBellUpdate();
}

/*
 * The last answer of the update check in this browser tab, per board:
 * {board, at, info}, info null when GitHub was not reachable. Asked
 * again after UPDATE_RECHECK_MS.
 */
const UPDATE_RECHECK_MS = 6 * 3600 * 1000;

function updateAsked()
{
    try
    {
        const kept = JSON.parse(sessionStorage.getItem("wlanscout.updateAsked"));

        return kept && kept.board === sensorBoard &&
               Date.now() - kept.at < UPDATE_RECHECK_MS ? kept : null;
    }
    catch (e)
    {
        return null;
    }
}

function keepUpdateAnswer(info)
{
    try
    {
        sessionStorage.setItem("wlanscout.updateAsked", JSON.stringify(
            { board: sensorBoard, at: Date.now(), info: info }));
    }
    catch (e)
    {
    }
}

// Ask unless this tab already knows the answer, or take that one
function updateCheckDue()
{
    if (snapshotView || !sensorFirmware)
        return;

    const kept = updateAsked();

    if (!kept)
    {
        checkFirmwareUpdate(false);
        return;
    }

    if (kept.info && (!updateLatest || updateLatest.version !== kept.info.version))
    {
        updateLatest = kept.info;
        updateFile = null;
    }

    showUpdateButtons();
}

/*
 * From /api/status: the running firmware and, from 3.2.1, its board,
 * so the check can run before Settings is opened.
 */
function updateFromStatus(st)
{
    if (snapshotView || !st.version || st.boardid === undefined)
        return;

    const changed = st.version !== sensorFirmware ||
                    st.boardid !== sensorBoard || !!st.ota !== sensorHasOta;

    sensorFirmware = st.version;
    sensorBoard = st.boardid;
    sensorHasOta = !!st.ota;

    // Every status answer: only on a change, or once the kept answer
    // is six hours old
    if (changed || !updateAsked())
        updateCheckDue();
}

async function checkFirmwareUpdate(manual)
{
    if (snapshotView)
    {
        if (manual)
            updateText("not while a snapshot is shown");
        return;
    }

    // Marked before the answer, so the status polls do not ask twice
    keepUpdateAnswer(updateLatest);

    if (manual)
        updateText("asking GitHub \u2026");

    try
    {
        const response = await fetch(updateBase() + "version.json",
            { cache: "no-store", signal: timeoutSignal(8000) });

        if (!response.ok)
            throw new Error("HTTP " + response.status);

        const info = await response.json();

        if (!info.version)
            throw new Error("no version");

        if (!updateLatest || updateLatest.version !== info.version)
            updateFile = null;

        updateLatest = info;
        keepUpdateAnswer(info);

        updateText(versionNewer(info.version, sensorFirmware)
            ? "v" + info.version + " available, this sensor runs v" +
              sensorFirmware
            : (manual ? "v" + sensorFirmware + " is the newest release" : ""));
    }
    catch (e)
    {
        updateLatest = null;
        updateFile = null;
        keepUpdateAnswer(null);

        if (manual)
            updateText("GitHub not reachable from this browser (" +
                       e.message + ")");
    }

    showUpdateButtons();
}

async function fetchFirmwareUpdate()
{
    const info = updateLatest;

    if (!info)
        return;

    updateText("downloading v" + info.version + " \u2026");

    try
    {
        const response = await fetch(updateBase() + "wlanscout.ino.bin?v=" +
                                     encodeURIComponent(info.version),
                                     { cache: "no-store" });

        if (!response.ok)
            throw new Error("HTTP " + response.status);

        const blob = await response.blob();

        // Pages can be a moment behind with one of the two files
        if (info.size && blob.size !== info.size)
            throw new Error(blob.size + " bytes instead of " + info.size +
                            ", try again in a minute");

        // Only in a secure context: the sensor's own page is plain http
        let checked = false;

        if (info.sha256 && window.crypto && crypto.subtle)
        {
            const digest = await crypto.subtle.digest("SHA-256",
                await blob.arrayBuffer());
            const hex = [...new Uint8Array(digest)]
                .map(b => b.toString(16).padStart(2, "0")).join("");

            if (hex !== info.sha256)
                throw new Error("SHA-256 differs from version.json");

            checked = true;
        }

        updateFile = new File([blob], "wlanscout.ino.bin");

        updateText("v" + info.version + " downloaded, " +
                   Math.round(blob.size / 1024) + " kB" +
                   (checked ? ", SHA-256 checked" : ""));
    }
    catch (e)
    {
        updateFile = null;
        updateText("download failed: " + e.message);
    }

    showUpdateButtons();
}

function installFirmwareUpdate()
{
    if (updateFile)
        uploadFirmware(updateFile);
}

/*
 * The same over USB: the bytes behind "PUT /api/ota?len=N", see
 * usbApiRequest() in the firmware. The sensor restarts, comes back
 * as a new USB device and is taken up again (the "connect" handler);
 * the requests from then on also confirm the new firmware, which
 * otherwise goes back to the previous one after five minutes.
 */
async function uploadFirmwareUsb(file)
{
    try
    {
        const bytes = new Uint8Array(await file.arrayBuffer());

        const response = await usbLink.request(
            "/api/ota?len=" + bytes.length + "&" + keepQuery(), bytes,
            { timeout: 300000,
              progress: (done, all) => otaStatus("uploading over USB " +
                  Math.round(100 * done / all) + " %") });

        const answer = await response.json();

        if (!answer.ok)
            throw new Error(answer.error);

        usbReconnect = true;

        otaStatus("v" + answer.version + " written, " + restartText());
        setTimeout(() => waitForFirmware(answer.version, Date.now()), 3000);
    }
    catch (e)
    {
        otaBusy = false;
        otaStatus("refused: " + (e.message || e));
    }
}

function rollbackFirmware()
{
    const back = document.getElementById("otaRollback").innerText;

    if (otaBusy || !confirm(back + " and restart the sensor?"))
        return;

    otaBusy = true;
    usbReconnect = !!usbLink;

    api("/api/otarollback", { cache: "no-store" })
        .then(r => r.json())
        .then(answer =>
        {
            if (!answer.ok)
                throw new Error(answer.error);

            otaStatus("restarting");
            setTimeout(() => waitForFirmware("", Date.now()), 4000);
        })
        .catch(e =>
        {
            otaBusy = false;
            otaStatus("rollback failed: " + e.message);
        });
}

// The same firmware started again
function rebootSensor()
{
    if (otaBusy || !confirm("Reboot the sensor?"))
        return;

    otaBusy = true;
    usbReconnect = !!usbLink;

    api("/api/reboot?" + keepQuery(), { cache: "no-store" })
        .then(r => r.json())
        .then(answer =>
        {
            if (!answer.ok)
                throw new Error(answer.error);

            otaStatus(restartText());
            setTimeout(() => waitForFirmware("", Date.now(),
                "no answer after 2 min"), 4000);
        })
        .catch(e =>
        {
            otaBusy = false;
            otaStatus("reboot failed: " + e.message);
        });
}

/*
 * Backup: the file the sensor keeps across a restart, as a download
 * named after the sensor and the moment. Restore: back up to the
 * sensor, which restarts into it. Both need 3.3.35.
 */
async function backupSensor()
{
    if (otaBusy || backupRunning)
        return;

    const pcap = document.getElementById("keepPcap");

    backupRunning = true;
    otaStatus("taking a backup, do not reload the page");

    try
    {
        let name = "sensor";

        try
        {
            const sys = await (await api("/api/system",
                                         { cache: "no-store" })).json();

            name = sys.sensor || sys.sensorid || name;
        }
        catch (e) { }

        const response = await api("/api/backup" +
                                   (pcap && pcap.checked ? "?pcap=1" : ""),
                                   { cache: "no-store" });

        if (!response.ok)
            throw new Error((await response.text()).trim());

        const blob = await response.blob();
        const when = new Date();
        const two  = n => String(n).padStart(2, "0");

        saveBlob(blob, "wlanscout-" +
                 name.replace(/[^A-Za-z0-9._-]+/g, "_") + "-" +
                 when.getFullYear() + "-" + two(when.getMonth() + 1) + "-" +
                 two(when.getDate()) + "-" + two(when.getHours()) +
                 two(when.getMinutes()) + ".wlsbak");

        otaStatus("backup saved, " + Math.round(blob.size / 1024) + " kB");
    }
    catch (e)
    {
        otaStatus("backup failed: " + (e.message || e));
    }
    finally
    {
        backupRunning = false;
    }
}

async function restoreSensor(input)
{
    const file = input.files[0];

    input.value = "";

    if (!file || otaBusy ||
        !confirm("Restore " + file.name + "?\n\nThe sensor restarts " +
                 "with the backup's data; what it collected since is " +
                 "dropped."))
        return;

    otaBusy = true;
    otaStatus("uploading the backup");

    try
    {
        const bytes = new Uint8Array(await file.arrayBuffer());
        const url   = "/api/restore?len=" + bytes.length;

        const response = usbLink
            ? await usbLink.request(url, bytes, { timeout: 300000 })
            : await apiUpload(url, bytes);

        const answer = await response.json();

        if (!answer.ok)
            throw new Error(answer.error);

        usbReconnect = !!usbLink;

        otaStatus("backup restored, restarting");
        setTimeout(() => waitForFirmware("", Date.now(),
            "no answer after 2 min"), 4000);
    }
    catch (e)
    {
        otaBusy = false;
        otaStatus("restore failed: " + (e.message || e));
    }
}

window.backupSensor  = backupSensor;
window.restoreSensor = restoreSensor;

window.uploadFirmware   = uploadFirmware;
window.rollbackFirmware = rollbackFirmware;
window.rebootSensor      = rebootSensor;


async function updateSystem()
{
    if (uiPage !== "settings")
        return;

    try
    {
        const response =
            await api("/api/system",
                        { cache: "no-store", signal: timeoutSignal(4000) });

        const sys = await response.json();

        // The times below count on between two answers
        tickAnchor("sys|uptime", sys.uptime);

        if (sys.now !== undefined)
            tickAnchor("sys|now", sys.now);

        if (sys.ntpago >= 0)
            tickAnchor("sys|ntpago", sys.ntpago);

        if (sys.clockapago !== undefined)
            tickAnchor("sys|clockapago", sys.clockapago);

        sensorFirmware = sys.version || "";
        sensorBoard = sys.boardid || "";
        sensorHasOta = !!sys.ota;

        // Older firmware names no board in /api/status: asked here
        updateCheckDue();

        const modeName =
            sys.counters.mode === 1 ? "BLE"
                : (sys.counters.mode === 2 ? "802.15.4" : "Wi-Fi");

        // Firmware that can remember the mode says so
        const keep = sys.counters.keepmode;

        document.getElementById("keepModeBox").style.display =
            keep === undefined ? "none" : "";

        if (keep !== undefined)
            document.getElementById("keepMode").checked = keep === 1;

        const clockName = () =>
            sys.clock === 2 ? "NTP"
                : sys.clock === 1 ? "browser"
                : sys.clock === 3
                    ? "Wi-Fi time advertisement " +
                      (sys.clockapn
                          ? "(median of " + sys.clockapn + " APs)"
                          : "of " + sys.clockap) +
                      ", set " +
                      uptimeText(tickValue("sys|clockapago",
                                           sys.clockapago)) + " ago"
                : "not set";

        const tzField = document.getElementById("tzSelect");

        if (tzField && document.activeElement !== tzField)
            tzField.value = sys.tzauto ? "auto" : String(sys.tz || 0);

        const dstField = document.getElementById("dstSelect");

        if (dstField && document.activeElement !== dstField)
            dstField.value = String(sys.dst || 0);

        const nameField = document.getElementById("sensorName");

        if (document.activeElement !== nameField)
            nameField.value = sys.sensor || "";

        const adjustText =
            Math.abs(sys.ntpadjust) >= 1000
                ? (sys.ntpadjust / 1000).toFixed(1) + " s"
                : sys.ntpadjust + " ms";

        const syncText = () =>
            sys.ntpsync
                ? (sys.ntpsync + " " + (sys.tzlabel || "UTC") + ", " +
                   uptimeText(tickValue("sys|ntpago", sys.ntpago)) + " ago" +
                   (sys.ntpadjust
                       ? ", corrected by " + adjustText
                       : ", first sync"))
                : "never";

        // The log shows times in the display offset, so say which
        document.getElementById("logTimeHead").innerText =
            "Time (" + (sys.tzlabel || "UTC") + ")";

        fillRows("sysTable", [
            ["Sensor id", sensorIdText(sys)],
            ["Sensor name", sys.sensor || "not set"],
            ...(sys.board ? [["Board", boardText(sys)]] : []),
            ["Scanner mode", modeName],
            ["Uptime", () => uptimeText(tickValue("sys|uptime", sys.uptime))],
            ["Boot", sys.boot ? "#" + sys.boot + " since the first start" : ""],
            ["Source", "github.com/Oposum01/wlanscout",
                "https://github.com/Oposum01/wlanscout"],
            ["Author", "jf [at] simonwunderlich . de",
                "https://www.simonwunderlich.de/"]
        ]);

        fillRows("fwTable", [["Firmware", "v" + sys.version]]);

        fillRows("timeTable", [
            ["Device time", sys.now === undefined
                ? sys.utc + " " + (sys.tzlabel || "UTC")
                : () => deviceTimeText(tickValue("sys|now", sys.now)) + " " +
                        (sys.tzlabel || "UTC")],
            ...(sys.tzauto ? [["Timezone", tzAutoText(sys)]] : []),
            ["Clock source", clockName],
            ["NTP server", sys.ntpserver +
                (sys.ntpdhcp ? " from DHCP (option 42), the public " +
                               "servers as fallback" : "") +
                ", asked every " +
                Math.round(sys.ntpinterval / 60) + " min"],
            ["Last clock sync", syncText],
            ["Clock corrections", sys.ntpcount +
                " above 50 ms since start" +
                (sys.uptime > 3600
                    ? ", one every " +
                      (sys.ntpcount
                          ? (sys.uptime / 3600 / sys.ntpcount).toFixed(1)
                          : "-") + " h"
                    : "")]
        ]);

        setHint("hintSensor", "v" + sys.version);

        showOta(sys.ota);

        fillNetwork(sys);

        fillCpu(sys);

        fillCrash(sys);

        const mem = sys.mem;

        fillRows("memTable", [
            ["Internal heap free", kB(mem.heap) +
                " of " + kB(mem.heaptotal)],
            ["Internal heap minimum since boot", kB(mem.heapmin)],
            ["Largest free internal block", kB(mem.block)],
            ["PSRAM free", kB(mem.psramfree) +
                " of " + kB(mem.psramtotal)],
            ["OUI entries", ouiCountText(sys)]
        ]);

        // Allocations
        const head = document.getElementById("allocHead");

        head.innerHTML =
            "<tr><th>Buffer</th><th>Size</th><th>Located in</th></tr>";

        const tbody = document.getElementById("allocTable");

        tbody.innerHTML = "";

        let sumPsram = 0;
        let sumInternal = 0;

        // The capture stores with their buttons are in the Capture tab
        const stores = {};

        sys.alloc.slice().sort((x, y) => y.bytes - x.bytes).forEach(a =>
        {
            stores[a.name] = a;

            if (a.psram)
                sumPsram += a.bytes;
            else
                sumInternal += a.bytes;

            const tr = document.createElement("tr");

            tr.innerHTML =
                "<td>" + escapeHTML(a.name) + "</td>" +
                "<td>" + kB(a.bytes) + "</td>" +
                "<td>" + (a.psram ? "PSRAM" : "internal") + "</td>";

            tbody.appendChild(tr);
        });

        const trSum = document.createElement("tr");

        trSum.innerHTML =
            "<td><b>Total</b></td>" +
            "<td><b>" + kB(sumPsram + sumInternal) + "</b></td>" +
            "<td>" + kB(sumPsram) + " PSRAM, " +
            kB(sumInternal) + " internal</td>";

        tbody.appendChild(trSum);

        const c = sys.counters;
        const p = sys.pcap;

        const maskText = [];

        if (p.mask & 1) maskText.push("beacons and probe responses");
        if (p.mask & 2) maskText.push("probe requests");
        if (p.mask & 4) maskText.push("association requests");
        if (p.mask & 8) maskText.push("action, auth and deauth");

        fillRows("idTable", [
            ["Export schema", "/api/export, schema 1"]
        ]);

        fillRows("cntTable", [
            ["Sweeps completed", c.sweeps],
            ["Channels selected", c.selected],
            ["Channels in the current plan", c.plan +
                (c.fast ? " (fast sweep)" : " (standard sweep)")],
            ["Management frames dropped", c.mgmtdrops],
            ["Data frames dropped", c.datadrops],
            ["Frames with a bad FCS", c.fcs]
        ]);

        fillRows("capTable", [
            ["Capture", p.enabled ? "on" : "off"],
            ["Captured frame types",
                (maskText.length ? maskText.join(", ") : "none") +
                " (0x" +
                Number(p.mask).toString(16).toUpperCase() + ")"],
            ["Frames captured in total", p.total],
            p.cap !== undefined
                ? ["Buffer reserved", kB(p.slot * p.cap) +
                      ", " + p.slot + " bytes per slot"]
                : ["Buffer reserved", kB(p.mem + p.assocmem) +
                      " now, in chunks of " + kB(p.chunk) +
                      ", growing while PSRAM allows"],
            ["IE catalog", catalogSystemText(sys.catalog)]
        ]);

        fillStores(p, stores);

        fillWatchList(sys.watch);

        setHint("hintCapture", p.total + " frames");
    }
    catch (e)
    {
        console.log(e);
    }

    await updateLog();
}


/*
 * Settings, Capture, Graphs recorded: from /api/system's watch,
 * [bssid, kept, epoch, up, samples] each.
 */
function fillWatchList(list)
{
    const tbody = document.getElementById("watchTable");

    list = list || [];

    document.getElementById("watchInfo").innerText =
        "(" + list.length + " of 4)";

    if (!list.length)
    {
        tbody.innerHTML = "<tr><td class='dim'>none; the Graphs tab of a " +
            "pinned tooltip records one</td></tr>";
        return;
    }

    tbody.innerHTML = list.map(([bssid, kept, epoch, up, count]) =>
    {
        const n = networks.find(x => x.bssid === bssid);
        const since = epoch
            ? stampText(epoch)
            : uptimeText(up) + " after the start";

        return "<tr><td>" + (n && n.ssid ? escapeHTML(n.ssid) + " "
                                         : "") +
            "<span class='dim'>" + bssid + "</span></td>" +
            "<td>" + (kept ? "kept, also without a viewer"
                           : "while its tab is open") + "</td>" +
            "<td>since " + since + ", " + count + " points</td>" +
            "<td style='text-align:right'>" +
            (snapshotView ? ""
             : "<button class='small' onclick=\"window.viewWatch('" +
               bssid + "')\">" + (watchViewOf(bssid) ? "Hide" : "View") +
               "</button> ") +
            "<button class='small' onclick=\"apiDownload('/api/watch?bssid=" +
            bssid + "&csv=1')\">CSV</button> " +
            "<button class='small' onclick=\"uiAction(window.stopWatch, '" +
            bssid + "')\">stop</button></td></tr>";
    }).join("");

    placeWatchView(list);
}

// Ends a recording, a kept one as well
async function stopWatch(bssid)
{
    await api("/api/watch?bssid=" + bssid + "&keep=0&stop=1",
              { cache: "no-store" });

    if (graphWatch && graphWatch.bssid === bssid)
        graphWatch.keep = false;

    updateSystem();
}

window.stopWatch = stopWatch;

/*
 * View: a recording's graphs right in Settings, Capture, in a row
 * under its own, the same as the Graphs tab of its tooltip; a second
 * View (now Hide) closes them. One at a time, like the tooltip: it is
 * the page's graphWatch, so it fetches and draws the same way, and
 * closing it ends this viewer only, a kept recording goes on.
 */
let watchViewBox = null;

function watchViewOf(bssid)
{
    return graphWatch && graphWatch.box === watchViewBox &&
           (!bssid || graphWatch.bssid === bssid);
}

function viewWatch(bssid)
{
    const open = watchViewOf(bssid);

    if (watchViewOf())
        stopGraphWatch();

    if (!open)
    {
        // The tooltip's graphs stop, a page has one watch
        hideTip();

        watchViewBox = document.createElement("div");
        watchViewBox.className = "watchView";
        startGraphWatch(bssid, watchViewBox);
    }

    updateSystem();
}

window.viewWatch = viewWatch;

// Under its row again whenever the list is drawn anew; gone with it
function placeWatchView(list)
{
    if (!watchViewOf())
        return;

    const i = list.findIndex(x => x[0] === graphWatch.bssid);

    if (i < 0)
    {
        stopGraphWatch();
        return;
    }

    const tr = document.createElement("tr");
    const td = document.createElement("td");

    td.colSpan = 4;
    td.appendChild(watchViewBox);
    tr.appendChild(td);

    document.getElementById("watchTable").rows[i].after(tr);

    // Drawn while detached the canvases had no width
    drawGraphWatch();
}

// Leaving Settings, Capture closes it
function closeWatchView()
{
    if (watchViewOf())
        stopGraphWatch();
}


/*
 * A frame log in Settings, Capture: [text, fill 0..1]. The logs grow
 * in chunks, so the bar shows the memory taken of the most they may
 * take. Firmware before them had a fixed number of slots, cap, and
 * the page still talks to it over USB.
 */
function logFill(count, bytes, mem, max, dropped, cap, noun, extra,
                 oldExtra)
{
    if (cap !== undefined)
        return [count + " of " + cap + oldExtra, cap ? count / cap : 0];

    return [count + noun + " (" + kB(bytes) + "), " + kB(mem) +
                " taken of up to " + kB(max) + extra +
                (dropped ? ", " + dropped + " older ones dropped" : ""),
            max ? mem / max : 0];
}


/*
 * The capture stores of Settings, Capture: how full, how big, and
 * the buttons to download or empty them. Only these hold captured
 * data; the history has station records, no frames to download.
 */
function fillStores(p, stores)
{
    const rows = [
        ["Frames in the ring", "pcap ring", "ring",
            logFill(p.count, p.bytes, p.mem, p.max, p.dropped, p.cap,
                    " frames", "", " (" + kB(p.bytes) + " of frame data)")],
        ["Beacons held, newest per AP", "beacon slots", "beacons",
            [p.beacons + " of " + p.beaconslots +
                 " slots (" + p.beacontotal + " seen in total)",
             p.beaconslots ? p.beacons / p.beaconslots : 0]],
        ["Association requests in their own ring", "assoc ring", "assoc",
            logFill(p.assoc, p.assocbytes, p.assocmem, p.assocmax,
                    p.assocdropped, p.assoccap, " requests",
                    ", " + p.assoctotal + " captured in total",
                    " (" + p.assoctotal + " captured in total)")],
        ["Association history", "assoc history", "history", null]
    ];

    // Firmware that keeps BLE advertisements
    if (p.ble !== undefined)
        rows.splice(rows.length - 1, 0, ["BLE advertisements", "BLE log",
            "ble", logFill(p.ble, p.blebytes, p.blemem, p.blemax,
                           p.bledropped, undefined, " advertisements",
                           "", "")]);

    // Firmware that keeps beacon versions
    if (p.bv !== undefined)
        rows.splice(2, 0, ["Beacon versions, each content kept",
            "beacon versions", "versions",
            logFill(p.bv, p.bvbytes, p.bvmem, p.bvmax, p.bvdropped,
                    undefined, " beacons", "", "")]);

    const tbody = document.getElementById("storeTable");

    tbody.innerHTML = "";

    rows.forEach(([label, buffer, what, fill]) =>
    {
        const a = stores[buffer];
        const tr = document.createElement("tr");

        tr.innerHTML =
            "<td>" + label + "</td>" +
            "<td style='white-space:normal'>" +
            (fill
                ? fill[0] +
                  "<div class='fillBar'><i style='width:" +
                  Math.min(100, Math.round(fill[1] * 100)) +
                  "%'></i></div>"
                : "") +
            "</td>" +
            "<td>" + (a ? kB(a.bytes) : "") + "</td>" +
            "<td style='text-align:right'>" +
            (what !== "history"
                ? "<button class='small' onclick=\"" +
                  "apiDownload('/api/pcap?src=" + what +
                  "')\">download all</button> "
                : "") +
            "<button class='small' onclick=\"uiAction(" +
            "window.clearBuffer, '" + what + "')\">clear</button>" +
            "</td>";

        tbody.appendChild(tr);
    });
}


const DST_NAMES = ["", "Europe", "North America", "Australia, south-east",
                   "New Zealand"];

// Where the timezone came from in auto mode
function tzAutoText(sys)
{
    if (!sys.tzcc)
        return (sys.tzlabel || "UTC") + " as last set, until more " +
               "than half of at least five APs send the same country code";

    const from = sys.tzcc + ", the country code of " +
                 sys.tzccn + " of " + sys.tzccof + " APs";

    if (!sys.tzccok)
        return from + ", has several timezones: pick one above";

    return (sys.tzlabel || "UTC") +
           (sys.dst ? ", daylight saving of " + DST_NAMES[sys.dst] : "") +
           ", from " + from;
}


// The vendor table's size, the MA-M and MA-S/IAB blocks apart; before
// 2.8.5 the firmware counted the 24-bit OUIs only and sent no split
function ouiCountText(sys)
{
    if (sys.oui28 === undefined)
        return String(sys.oui);

    return sys.oui + " (MA-L " + (sys.oui - sys.oui28 - sys.oui36) +
           ", MA-M " + sys.oui28 + ", MA-S/IAB " + sys.oui36 + ")";
}


// The id and where it comes from; older firmware does not say
function sensorIdText(sys)
{
    if (!sys.sensorid)
        return "-";

    const eth = sys.net && sys.net.eth;

    return sys.sensorid +
        (eth === 1 ? " (MAC of the W5500)" :
         eth === 0 ? ", derived from the chip, no W5500" : "");
}

// The board the firmware is built for, with its flash and PSRAM
function boardText(sys)
{
    const mb = bytes => Math.round(bytes / 1048576) + " MB";
    const psram = sys.mem && sys.mem.psramtotal;

    return sys.board +
        (sys.flash ? ", " + mb(sys.flash) + " flash" : "") +
        (psram ? ", " + mb(psram) + " PSRAM" : ", no PSRAM");
}


async function setTimezone(minutes)
{
    queueCommand("/api/mode?tz=" + encodeURIComponent(minutes));
}


window.setTimezone = setTimezone;


async function setDst(rule)
{
    queueCommand("/api/mode?dst=" + encodeURIComponent(rule));
}


window.setDst = setDst;


function saveSensorName()
{
    const name = document.getElementById("sensorName").value;

    queueCommand("/api/mode?name=" + encodeURIComponent(name));
}


// "820 ms", "1.9 s", "350 µs"
function durationText(us)
{
    if (us >= 1000000)
        return (us / 1000000).toFixed(1) + " s";

    if (us >= 1000)
        return Math.round(us / 1000) + " ms";

    return us + " µs";
}

// The lease as lwIP holds it: state, time, what is left, renewals
function leaseText(l)
{
    const min = sec => Math.round(sec / 60) + " min";
    let text = l.state;

    if (l.time !== undefined)
        text += ", " + min(l.time) + " from " + l.server +
                ", " + min(l.left) + " left";

    if (l.renew !== undefined)
        text += ", next renewal in " + min(l.renew);

    // Right after a start nothing was renewed yet
    if (!l.renewals)
        return text + ", not renewed since start";

    return text + ", renewed " +
           (l.renewals === 1 ? "once" : l.renewals + " times") +
           " since start";
}

/*
 * The core dump the last crash left in flash, until it is
 * deleted. It is decoded on a PC with esp-coredump and the .elf
 * of the firmware that crashed.
 */
// A core dump waits: the Event log tab says so in red, it may be hidden
let crashWaiting = false;

function logHint(total)
{
    const el = document.getElementById("hintLog");

    if (!el)
        return;

    if (total !== undefined)
        el.dataset.total = total;

    el.innerText = crashWaiting ? "crash"
        : el.dataset.total !== undefined
            ? el.dataset.total + " since start" : "";
    el.classList.toggle("setAlert", crashWaiting);
}

function fillCrash(sys)
{
    const box = document.getElementById("crashBox");
    const c   = sys.crash;

    crashWaiting = !!c;
    logHint();

    if (!c)
    {
        box.style.display = "none";
        box.innerHTML = "";
        return;
    }

    box.style.display = "";
    box.innerHTML =
        "<b>Core dump of the last crash</b><br>" +
        escapeHTML(c.cause) + " in task " + escapeHTML(c.task) +
        " at " + escapeHTML(c.pc) + " (return address " +
        escapeHTML(c.ra) + ")<br>" +
        "<span class='small'>" +
        (c.same ? "Written by the firmware running now"
                : "Written by another firmware than the one running now") +
        " (ELF " + escapeHTML(c.elf) + "), " + kB(c.size) +
        ". Decode it with esp-coredump and the .elf of that firmware." +
        "</span><br>" +
        "<button onclick=\"apiDownload('/api/coredump')\">" +
        "Download core dump</button> " +
        "<button onclick='deleteCoreDump()'>Delete</button>";
}

function deleteCoreDump()
{
    if (!confirm("Delete the core dump?"))
        return;

    queueCommand("/api/coredump?erase=1", () => updateSystem());
}

window.deleteCoreDump = deleteCoreDump;

/*
 * Answers the sensor gave up because the client stopped reading
 * or closed the connection: [count, seconds since the last, client]
 */
function givenUpText([count, ago, who])
{
    return !count ? "none since start"
        : count + " since start, the last " + secondsText(ago) +
          " ago to " + who;
}

// One of the loop arrays: [round, request, its path, queue fill]
function requestText(l)
{
    return l[1] ? durationText(l[1]) + " (" + l[2] + ")" : "-";
}

/*
 * The CPU section of Settings from /api/system: load, temperature,
 * longest loop() round and request, the management queue, and the
 * tasks with their share and stack. Older firmware sends none of
 * it, the section then says so.
 */
function fillCpu(sys)
{
    const l = sys.loop;
    const q = l ? l.queue : 0;

    document.getElementById("cpuInfo").innerText =
        sys.cpu ? "last " + sys.cpu.win + " s" : "";

    setHint("hintDiag", sys.cpu
        ? "CPU " + Math.round(sys.cpu.load / 10) + " %" : "");

    fillRows("cpuTable", !l ? [["CPU", "not reported by this firmware"]] : [
        ["Load", sys.cpu ? (sys.cpu.load / 10).toFixed(1) + " %"
                         : "first value after 10 s"],
        ["Chip temperature", sys.temp !== undefined
            ? sys.temp.toFixed(1) + " °C" : "-"],
        ["Longest loop() round", durationText(l.win[0]) +
            " (last 10 s), " + durationText(l.boot[0]) + " since start"],
        ["Longest request", requestText(l.win) + " (last 10 s), " +
            requestText(l.boot) + " since start"],
        ["Management queue, highest fill", l.win[3] + " of " + q +
            " (last 10 s), " + l.boot[3] + " since start" +
            (l.boot[3] >= q ? ": it ran full, frames were dropped" : "")]
    ].concat(l.givenup ? [["Answers given up", givenUpText(l.givenup)]] : []));

    const tbody = document.getElementById("cpuTasks");

    tbody.innerHTML = "";

    ((sys.cpu && sys.cpu.tasks) || []).forEach(
        ([name, share, stack, lo, hi]) =>
    {
        const tr = document.createElement("tr");

        // Lowest and highest share of a window since the start, from
        // 3.3.27 on
        tr.innerHTML =
            "<td>" + escapeHTML(name) + "</td>" +
            "<td>" + (share / 10).toFixed(1) + " %</td>" +
            "<td>" + (lo === undefined ? "-"
                      : (lo / 10).toFixed(1) + "–" + (hi / 10).toFixed(1) +
                        " %") + "</td>" +
            "<td>" + stack + " bytes</td>";

        tbody.appendChild(tr);
    });
}


// The page of the event log shown, 0 the newest
let logPage = 0;

const LOG_PAGE_SIZE = 20;

let logEntries = [];

// An entry's age counts on, see tickAnchor()
function logAgeKey(e)
{
    return "log|" + e.boot + "|" + e.at + "|" + e.who + "|" + e.text;
}

function logAgeText(e)
{
    return e.ago >= 0
        ? uptimeText(tickValue(logAgeKey(e), e.ago)) + " ago" : "";
}

function showLogPage(page)
{
    const pages = Math.max(1, Math.ceil(logEntries.length / LOG_PAGE_SIZE));

    logPage = Math.min(Math.max(0, page), pages - 1);

    const tbody = document.getElementById("logTable");

    tbody.innerHTML = "";

    logEntries.slice(logPage * LOG_PAGE_SIZE, (logPage + 1) * LOG_PAGE_SIZE)
        .forEach(e =>
    {
        const tr = document.createElement("tr");

        tr.innerHTML =
            "<td>" + escapeHTML(e.at) + "</td>" +
            // -1: an earlier boot whose time is not known
            "<td>" + logAgeText(e) + "</td>" +
            "<td>" + escapeHTML(e.who) + "</td>" +
            "<td>" + escapeHTML(e.text) + "</td>";

        tickCell(tr.cells[1], () => logAgeText(e));

        tbody.appendChild(tr);
    });

    // One page needs no choice
    const pager = document.getElementById("logPages");

    pager.innerHTML = "";

    if (pages < 2)
        return;

    const button = (label, to, active, disabled) =>
    {
        const b = document.createElement("button");

        b.innerText = label;
        b.disabled = disabled;

        if (active)
            b.classList.add("active");

        b.onclick = () => showLogPage(to);

        pager.appendChild(b);
    };

    button("\u2039 newer", logPage - 1, false, logPage === 0);

    for (let i = 0; i < pages; i++)
        button(String(i + 1), i, i === logPage, false);

    button("older \u203a", logPage + 1, false, logPage === pages - 1);
}

window.showLogPage = showLogPage;

async function updateLog()
{
    try
    {
        const response =
            await api("/api/log",
                        { cache: "no-store", signal: timeoutSignal(4000) });

        const log = await response.json();

        // The page stays when new entries come in on top
        logEntries = log.entries;

        logEntries.forEach(e =>
        {
            if (e.ago >= 0)
                tickAnchor(logAgeKey(e), e.ago);
        });

        showLogPage(logPage);

        document.getElementById("logInfo").innerText =
            log.entries.length + " shown, kept across restarts; " +
            log.total + " since the last start";

        logHint(log.total);
    }
    catch (e)
    {
        console.log(e);
    }
}


// ==========================================================
// Initialization
// ==========================================================

createChannels();

loadChannelPlan();

updateScanInfo();

buildTableHead();
buildClientHead();
buildBleHead();
buildZbHead();
initColumnChoosers();
initColumnResize();

document.getElementById("btCompanies").checked = btCompaniesOn();
loadBtCompanies();

setupNetworkGraphEvents();
setupClientGraphEvents();
setupBleGraphEvents();
setupZbEvents();

document.getElementById("zbRange").addEventListener(
    "change",
    () => { zbWaterfallData = null; }
);

document.getElementById("bleFilter").addEventListener("input", ev =>
{
    bleFilterText = ev.target.value.trim();

    updateBleTable();
    drawBleGraph();
});

document.querySelectorAll(".channelBox input").forEach(
    e => e.addEventListener("change", updateScanInfo)
);

document.getElementById("stationFilter").addEventListener("input", ev =>
{
    stationFilterText = ev.target.value.trim();

    updateClientTable();
    drawClientGraph();
    fillAssocHistory();
});

document.getElementById("filter").addEventListener("input", ev =>
{
    filterText = ev.target.value.trim();

    updateNetworkTable();
    drawNetworkGraph();
    updateSixTable();
});

/*
 * One request at a time.
 *
 * The device runs a single-threaded web server behind a W5500
 * with a handful of sockets. Half a dozen independent timers
 * firing in parallel exhausted those sockets, requests were
 * left hanging and the page stopped refreshing by itself.
 * Polling sequentially in one loop keeps exactly one request
 * in flight.
 */
function sleep(ms)
{
    return new Promise(r => setTimeout(r, ms));
}


// Counted up before each round: -1 makes the first round 0, which
// fetches everything at once instead of the tables only in round 4
let pollTick = -1;


async function pollLoop()
{
    for (;;)
    {
        pollTick++;

        pollBusy = true;

        await drainCommands();

        await updateStatus();

        if (uiPage === "settings")
        {
            await updateSystem();

            if (pollTick % 10 === 0)
                await updateSnapshots();
        }
        else if (!paused && deviceOnline)
        {
            if (scanMode === "wifi")
            {
                await updateLive();

                if (pollTick % 4 === 0)
                {
                    await updateNetworks();
                    await updateClients();
                    await updateHistory();
                }

                // Changes rarely, so it need not share the fast lane
                if (pollTick % 20 === 0)
                    await updateAssocHistory();

                if (pollTick % 10 === 0 &&
                    document.getElementById("catalogView")
                        .classList.contains("active"))
                {
                    await updateCatalog();
                }
            }
            else if (scanMode === "ble")
            {
                await updateBle();
            }
            else
            {
                await updateZb();

                if (zbData && zbData.scan === 1)
                    await updateZbWaterfall();
            }
        }

        pollBusy = false;

        await sleep(500);
    }
}

const timeRanges = [
    [120000,   "2 min"],
    [1800000,  "30 min"],
    [3600000,  "1 h"],
    [7200000,  "2 h"],
    [14400000, "4 h"],
    [28800000, "8 h"],
    [86400000, "24 h"]
];

const rangeSelect = document.getElementById("historyTime");

timeRanges.forEach(r =>
{
    const opt = document.createElement("option");

    opt.value = r[0];
    opt.text = r[1];

    rangeSelect.appendChild(opt);
});

rangeSelect.addEventListener("change", () =>
{
    updateHistory();
    drawSpectrum();
});

document.getElementById("spectrumLegend").innerHTML =
    "<span style='color:#00aaff'>&#9632;</span> live " +
    "<span style='color:#ff9030'>&#9632;</span> max hold " +
    "<span style='color:#9aa'>&#9632;</span> average " +
    "(over the selected time range)";

window.addEventListener("resize", () =>
{
    drawSpectrum();
    drawWaterfall();
    drawNetworkGraph();
    drawClientGraph();
    drawBleGraph();
    drawZbSpectrum();
    drawZbWaterfall();
});

applyModeUI();

/*
 * The panel starts collapsed from the markup. Only reopen it
 * when it was explicitly left open, so a failure anywhere in
 * here can no longer end with it expanded.
 */
try
{
    if (localStorage.getItem("scanPanelOpen") === "1")
        toggleScanPanel(true);
}
catch (e)
{
    // Private mode or storage disabled, stay collapsed
}

// WebUSB needs a secure context, which the sensor's own http page
// is not: the button only shows on a static https copy
if (navigator.usb && isStaticPage())
    document.getElementById("usbBtn").style.display = "";

if (navigator.serial && isStaticPage())
    document.getElementById("serialBtn").style.display = "";

// Red until connected
if ((navigator.usb || navigator.serial) && isStaticPage())
    ["usbBtn", "serialBtn"].forEach(id =>
        document.getElementById(id).classList.toggle("unlinked", !usbLink));

try
{
    const pane = localStorage.getItem("stationPane");

    if (pane && document.getElementById(pane))
        showStationPane(pane);
}
catch (e)
{
    // Private mode or storage disabled, Associated stays
}

/*
 * Puts each table of the page into a scrolling .tableWrap. The
 * tooltip builds its own small tables later and is left alone.
 */
function wrapTables()
{
    document.querySelectorAll("table").forEach(t =>
    {
        if (t.parentElement.classList.contains("tableWrap"))
            return;

        const wrap = document.createElement("div");

        wrap.className = "tableWrap";

        t.parentNode.insertBefore(wrap, t);
        wrap.appendChild(t);
    });
}

wrapTables();

// Hand the browser clock over, so the pcap carries real
// timestamps instead of time since boot
function sendBrowserTime()
{
    queueCommand("/api/time?epoch=" + Math.floor(Date.now() / 1000));
}

// A static copy has no sensor yet: it sends the time on connecting
if (!isStaticPage())
    sendBrowserTime();

/*
 * Always land in Wi-Fi mode when the page is opened. An
 * exclusive mode left running from an earlier session is
 * confusing, and the Wi-Fi views are the ones most people
 * want to see first.
 */
setMode("wifi");

pollLoop();

</script>

</body>

</html>

)HTML";

#endif // INDEX_HTML_H
