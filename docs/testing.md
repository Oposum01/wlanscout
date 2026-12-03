# Tests

`tests/` holds browser tests for the web page in
`source/wlanscout/index_html.h`. They
run on a PC, no sensor needed: the page is cut out of `index_html.h`,
loaded into a Playwright browser, and every `/api/...` request is
answered from the JSON files in `tests/fixtures/`.

```
python3 -m venv .venv
.venv/bin/pip install -r tests/requirements.txt
.venv/bin/python -m playwright install firefox
.venv/bin/python -m pytest -n auto tests
```

The tests marked *compiled on the PC* cut functions out of the firmware
with g++ by their first line. They read it through `tests/sketch.py`,
which joins `config.h`, `wlanscout.ino` and the numbered tabs in the
order Arduino does, so a function can move between files.

Firefox is the default. On phones the page runs in Chrome, so a change
for the phone is worth a run with `--engine chromium` as well.
`--browser-path /usr/bin/chromium` uses an installed browser instead of
the one Playwright downloads.

`-n auto` (pytest-xdist) runs the tests on all CPU cores, each worker
with a browser of its own; the tests need no server or port, so they
do not get in each other's way. With 24 cores a run takes about
25 seconds per browser, one after the other (without `-n`) over two
minutes in Firefox.

A few tests rely on timing that does not hold up beside a dozen other
browsers. They are listed in `SERIAL` in `tests/conftest.py`
(`test_eventlog.py`, `test_graph_pin.py`, `test_graphs.py`): with `-n` the workers leave
them out, and the run starts them on their own right after the
parallel part, with the same browser; a failure there fails the run.
Without `-n` they run with the rest.

Each test file says in its first lines what it covers; by area:

| Area | Files (`tests/test_*.py`) |
|------|-------|
| Firmware compiled on the PC with g++ (see above) | `arp_check`, `beacon_versions`, `ble_capture`, `broken_elements`, `cfg_extras`, `console`, `csa_wide`, `device_type`, `double_reset`, `eht_caps`, `framelog`, `ftm`, `history`, `json_utf8`, `load_over`, `multiband`, `oui_blocks`, `protected_mgmt`, `radiotap`, `six_name`, `station_ids`, `tsf`, `vht_width`, `watch` |
| Network table, tooltip, notes, IE catalog | `airtime`, `awdl`, `beacon_gaps`, `beacon_tab`, `bss_extras`, `bv_diff`, `catalog`, `drone`, `dtim`, `elements`, `filter_help`, `ibss`, `interworking`, `makers`, `mdid`, `multilink`, `order`, `pin`, `probe_tsf`, `six_announced`, `sixghz`, `suitebad`, `tooltip`, `twins`, `wfa` |
| Stations | `stations`, `station_notes` |
| Configuration changes and the bell | `bell`, `config_changes` |
| Graphs, spectrum, layout, phone, columns | `band_buttons`, `columns`, `graph`, `graph_pin`, `graphs`, `layout`, `ticking`, `touch` |
| Settings, time, snapshots, event log | `capture_logs`, `cpu`, `crash`, `dst`, `eventlog`, `flush`, `keep_mode`, `lease`, `reboot`, `settings_tabs`, `snapshot` |
| USB, updates, flasher, release, build switches | `build_features`, `flasher`, `page_gz`, `release`, `rx_path`, `static`, `update`, `usb` |

The fixtures are made up: locally administered MACs (`02:00:00:…`),
documentation addresses (`192.0.2.x`), invented SSIDs. Real captures
do not belong there. A test can swap one before the page loads:

```python
def test_something(app):
    app.api["networks"]["networks"][0]["iw"] = "030A03"
    app.open()
    ...
```

## Checking the parsers against Wireshark

`tools/check_against_tshark.py` runs the firmware's element parsers on
the host and compares them with tshark, frame by frame:

```sh
python3 tools/check_against_tshark.py capture.pcap [more.pcap ...]
```

It cuts the parser functions out of the sketch's files unchanged, builds
them with g++ and feeds them every beacon, probe response, probe request
and (re)association request of the captures. Compared are the AKMs and
ciphers, the spatial streams, the radio measurement and WNM bits, the
operating classes and the Multi-Link fields. It also lists the AKM and
cipher numbers the firmware has no name for and the elements it does
not know at all, with Wireshark's name for each. A capture downloaded
from the sensor is the natural input; any capture with radiotap or raw
802.11 frames works. Frames cut off by the capture are skipped.

Needs tshark, editcap and g++. The exit status is 1 if anything
differs, so it can run before every release.
