# ESP32-C5 wlanscout+

**A passive 802.11 survey sensor, with BLE and 802.15.4.**

A passive 2.4 and 5 GHz survey tool on an ESP32-C5 board. It sweeps
the band in promiscuous mode, decodes 802.11 management frames, and
serves a self-contained web interface: over a W5500 Ethernet module to
any browser, or to a phone on its USB-C port
([three ways to build it](#three-ways-to-build-it)). The
`+` stands for the two other protocols: the same radio also scans
Bluetooth Low Energy advertisements and IEEE 802.15.4, one mode at a
time.

Everything runs on the device. No cloud, no app store, no external
dependencies beyond the Arduino core.

![firmware](https://img.shields.io/badge/firmware-3.3.0-blue)
![licence](https://img.shields.io/badge/licence-GPL--2.0--only_+_linking_exception-blue)

![Wi-Fi overview](docs/images/01-wifi-overview.png)

- **Wi-Fi** — a BSSID table with full security and PHY detail, the
  stations on every AP and a graph of which client is on which AP; next
  to them an RSSI spectrum per channel with its average, the highest
  level seen (max-hold) and a waterfall history
  - **[Anomaly hints](docs/anomalies.md)** — misconfigurations and oddities per BSS, from a
    missing Country element to SAE without PMF, and configuration
    changes of a running AP with the old value
  - **Wi-Fi 7 multi-link** — AP and station MLDs, decoded from beacons
    and association requests:
    - all links of an MLD by band and link ID, including 6 GHz links
      the AP only announces
    - EMLSR and EMLMR with their padding and transition delays
    - the link pairs a station cannot use at the same time (NSTR)
    - TID-to-link mapping and the other MLD capabilities
  - **Association history** — the full capability set of every client
    that joined while the sensor was listening, kept after it goes quiet
  - **IE catalog** — every element, vendor element and suite the
    firmware does not decode yet, collected across reboots with example
    frames as pcap, to take along on a walk and look at in Wireshark
- **BLE** — advertisement scan with RSSI chart, device table, company
  identifiers, active and passive modes
- **IEEE 802.15.4** — frame capture with node table, or an energy-detect
  waterfall that shows everything in the 2.4 GHz band that is not
  802.11: microwave ovens, video senders, hopping Bluetooth links
- **Capture** — management frames kept in PSRAM and downloadable as
  libpcap with radiotap headers, per BSSID, per station, per buffer or
  as a whole
- **Export** — a single JSON document with everything the sensor knows,
  designed to be merged across several sensors covering one area
- **Snapshots** — a press on the board's BOOT button, or on the camera
  button in the page, keeps the moment on flash, named if wanted, to be
  looked at later with the same tables and tooltips; exported as files
  and imported on any sensor
- **Phone over USB-C** — without Ethernet, the board on a phone and the
  same page in Chrome over WebUSB, installable as an app that also
  starts offline; the firmware can be flashed from the phone as well

---

## Why this project

For Wi-Fi professionals working where **not every AP is theirs**:
apartment blocks, shared office floors, event venues, campuses. It
shows which client sits on which BSS, what each side can do and where
the airtime goes, unattended on Ethernet for days, with nothing but a
browser to look at.

**This is not a hacker tool.** There is no deauthentication, no
injection, no frame forging, no handshake capture aimed at cracking, no
WPS attack, no evil twin. In scanner mode the radio only receives, and
everything shown is something a device in range broadcast on its own.

More on the motivation, the intended use and related tools in
[Background](docs/background.md).

---

## Three ways to build it

The same firmware runs in three set-ups. Pick one first; everything
below is sorted by it.

| | **Ethernet sensor** | **Phone sensor** | **XIAO phone sensor** |
|---|---|---|---|
| | <img src="docs/images/40-variant-ethernet.jpg" width="260" alt="The Waveshare ESP32-C5-WIFI6-KIT with the W5500 in its case, lid off"> | <img src="docs/images/41-variant-phone.jpg" width="260" alt="The Waveshare ESP32-C5-WIFI6-KIT in its MagSafe case on the back of a phone, lid off"> | <img src="docs/images/42-variant-xiao.jpg" width="260" alt="The Seeed Studio XIAO ESP32-C5 in its MagSafe case, open, the FPC antenna in the lid"> |
| for | leaving it in place, unattended for days | walking around with a phone | the same, smaller |
| board | Waveshare [ESP32-C5-WIFI6-KIT](https://docs.waveshare.com/ESP32-C5-WIFI6-KIT) | Waveshare [ESP32-C5-WIFI6-KIT](https://docs.waveshare.com/ESP32-C5-WIFI6-KIT) | [Seeed Studio XIAO ESP32-C5](https://www.seeedstudio.com/Seeed-Studio-XIAO-ESP32C5-p-6609.html) |
| plus | W5500 Ethernet module, 7 short Dupont wires | a short USB-C cable | a short USB-C cable and an antenna on its u.FL connector |
| looked at | in any browser on the network | in Chrome on the phone, over USB | in Chrome on the phone, over USB |
| power | USB-C power supply | the phone | the phone |
| case | [`esp32c5_w5500_v31`](3d-printed-housing/) | [`esp32-c5-magsafe-case-v7`](3d-printed-housing/), MagSafe | [`xiao_c5_case-v3`](3d-printed-housing/), MagSafe |

The phone sensors show everything the Ethernet sensor shows. The
Waveshare ESP32-C5-WIFI6-KIT can switch between both: with the W5500 wired up it
is an Ethernet sensor, plugged into a phone it is a phone sensor, with
the same firmware.

**PSRAM is required.** Both boards carry 8 MB; C5 boards without it,
such as the ESP32-C5-Mini, do not run this firmware. Check the part
number before ordering.

### What to buy

- **Waveshare ESP32-C5-WIFI6-KIT** with 16 MB flash and 8 MB PSRAM
  (N16R8; [this one](https://www.amazon.de/dp/B0GDFY22Q1) was used) —
  for the Ethernet sensor and the phone sensor
  - optional, for the Ethernet sensor: a **W5500 Ethernet module**
    ([this one](https://www.amazon.de/dp/B0FB94KPVT) was used) and
    **10 cm Dupont wires** ([these](https://www.amazon.de/dp/B0HFQQRCCF))
- **Seeed Studio XIAO ESP32-C5** (8 MB flash, 8 MB PSRAM) — for the XIAO
  phone sensor. It has no antenna on the board, only a u.FL connector;
  the FPC antenna in the box may be 2.4 GHz only, a dual-band one is
  the safe pick
  ([Seeed Studio XIAO ESP32-C5](docs/hardware.md#seeed-studio-xiao-esp32-c5))
- optional, for either MagSafe case, Waveshare ESP32-C5-WIFI6-KIT or
  Seeed Studio XIAO ESP32-C5: a **MagSafe metal ring**
  ([these](https://www.amazon.de/dp/B0DH217VB7))

Wiring, memory, the cases and their printing in
[Hardware](docs/hardware.md).

---

## Quick start

The firmware goes onto every board the same way, from a phone or a PC
with Chrome, no software to install: the flasher
**<https://oposum01.github.io/wlanscout/flash.html>**.

1. Open the flasher in Chrome and plug the board in. On the
   Waveshare ESP32-C5-WIFI6-KIT it is the USB-C port marked **USB**, not the one
   marked UART; the Seeed Studio XIAO ESP32-C5 has only one.
2. Pick the board under **Board**, leave **Full install** and tap
   **Flash firmware**.
3. When it is done, unplug the board once and plug it back in, or press
   its reset button once.

Instead of the flasher, esptool with the images in `firmware/` works as
well (`FLASH.txt` says which file goes where), or a build from source,
see below.

### Phone sensor and XIAO phone sensor

1. Open the app **<https://oposum01.github.io/wlanscout/>** in Chrome on
   the phone and install it from the menu (*Install app*); it then also
   starts without a network.
2. Plug the board into the phone, start the app, tap **USB** and allow
   the board.

![The board in its MagSafe case on the back of a phone, closed, and the underside of the case with the ring and a short angled USB-C cable](docs/images/43-phone-sensor-closed-ring.jpg)

Details, also for a PC instead of a phone, in
[Sensor on a phone over USB](docs/usb.md).

### Ethernet sensor

1. Wire up the W5500 as in the [pin table](docs/hardware.md) and connect
   it to a switch.
2. Power the board over USB-C and read the address off the serial
   console (port **UART**, 115200 baud); without DHCP it is
   `192.168.1.1` ([First start](docs/install.md#first-start-of-the-ethernet-sensor)).
3. Open `http://<address>/` in a browser.

### Updates

From the page: *Settings → Sensor → Firmware → Check for new
firmware* looks for the release for that board. Or again with the
flasher, then with **Update the firmware only**; settings, IE catalog
and snapshots stay either way.

### Building from source

For the Waveshare ESP32-C5-WIFI6-KIT: install **esp32 by Espressif
Systems** (3.3.0 or later) in the Arduino Boards Manager, open
`source/wlanscout/wlanscout.ino`, select **ESP32C5 Dev Module** with
Flash Size **16MB (128Mb)**, Partition Scheme **Custom** and PSRAM
**Enabled**, then upload. Step by step in
[Installation](docs/install.md), also with
[arduino-cli and releases](docs/install.md#arduino-cli-and-releases)
and the [build for the Seeed Studio XIAO ESP32-C5](docs/install.md#xiao-build).

---

## Documentation

[`docs/README.md`](docs/README.md) lists every page. To begin with:
[Hardware](docs/hardware.md) for the boards and the wiring,
[Sensor on a phone over USB](docs/usb.md),
[Wi-Fi views](docs/wifi-views.md) for what the page shows, and
[Tuning and troubleshooting](docs/tuning.md) when something does not
work. Ideas not built yet are in [Outlook](docs/outlook.md); how the
repository and the firmware are laid out, in
[Internals](docs/internals.md).

---

## How this was built

The firmware, the web interface and this documentation were written with
[Claude](https://claude.ai), Anthropic's AI assistant, and tested on
real hardware; more in [Background](docs/background.md#how-this-was-built).

**Feedback is very welcome** — issues, corrections, captures that are
decoded wrongly, and above all cases worth flagging as an anomaly that
are not in the list yet.

---

## Licence

**GNU General Public License v2.0 only** (GPL-2.0-only) with a linking
exception for the firmware, so it may be linked with ESP-IDF and the
Arduino core: [`LICENSE`](LICENSE),
[`LINKING-EXCEPTION`](LINKING-EXCEPTION). The two MagSafe cases, for
the Waveshare ESP32-C5-WIFI6-KIT and the Seeed Studio XIAO ESP32-C5, are
CC BY-NC-SA 4.0. Why the exception, the SPDX tags, contributions and
the vendor table's data: [`LICENSING.md`](LICENSING.md).

Copyright (C) 2026 Dr.-Ing. Simon Wunderlich Systementwicklung &
Beratung (<https://www.simonwunderlich.de/>). Written by Jan Fuchs
<jf [at] simonwunderlich . de> as work for Simon Wunderlich. Source:
<https://github.com/Oposum01/wlanscout>.
