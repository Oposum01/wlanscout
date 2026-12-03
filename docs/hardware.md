# Hardware

The firmware runs in three set-ups, the same as in the
[README](../README.md#three-ways-to-build-it):

- **[Ethernet sensor](#ethernet-sensor)**: the Waveshare [ESP32-C5-WIFI6-KIT](https://docs.waveshare.com/ESP32-C5-WIFI6-KIT)
  with a W5500 Ethernet module, left in place and looked at in any
  browser
- **[Phone sensor](#phone-sensor)**: the same Waveshare
  ESP32-C5-WIFI6-KIT alone, on the back of a phone over USB
- **[XIAO phone sensor](#xiao-phone-sensor)**: the
  [Seeed Studio XIAO ESP32-C5](https://www.seeedstudio.com/Seeed-Studio-XIAO-ESP32C5-p-6609.html)
  on the back of a phone over USB

The two boards first, then each set-up with its wiring and its case,
and at the end what the flash and PSRAM hold on each board.

## Boards

| | Waveshare [ESP32-C5-WIFI6-KIT](https://docs.waveshare.com/ESP32-C5-WIFI6-KIT) | [Seeed Studio XIAO ESP32-C5](https://www.seeedstudio.com/Seeed-Studio-XIAO-ESP32C5-p-6609.html) |
|---|---|---|
| used in | Ethernet sensor, phone sensor | XIAO phone sensor |
| flash, PSRAM | 16 MB (N16R8) or 32 MB (N32R8), 8 MB | 8 MB, 8 MB (quad) |
| antenna | on the board | u.FL only, attach one before scanning |
| USB-C | two: **USB** and **UART**, see [below](#usb-ports-of-the-waveshare-esp32-c5-wifi6-kit) | one, the chip's own USB |
| W5500 Ethernet | yes | none, USB only |
| the page in the firmware | yes, on port 80 | no, from the static site |
| status LED (GPIO 27) | RGB, green ok, red failed | yellow, two short blinks ok, one long failed |
| BOOT (GPIO 28) | snapshot, held at start: download mode | the same |
| GPIO 26 | W5500 CS | the board's battery measurement, left alone |
| firmware, file system, limits | see [Memory](#memory) | |

This one was used for the Waveshare ESP32-C5-WIFI6-KIT:
[Amazon](https://www.amazon.de/dp/B0GDFY22Q1).

> **PSRAM is mandatory.** A board without PSRAM, such as the
> **ESP32-C5-Mini**, will not run this firmware — the allocations fail
> at startup and nothing comes up. Check the part number before
> ordering: both boards here carry 8 MB of PSRAM, several otherwise
> identical C5 boards carry none.

### USB ports of the Waveshare ESP32-C5-WIFI6-KIT

| Port   | Goes to | Used for |
|--------|---------|----------|
| **UART** | CH343 USB-to-serial bridge, GPIO 11/12 | the serial log (115200 baud), uploading from the Arduino IDE |
| **USB**  | the chip's own USB Serial/JTAG, GPIO 13/14 | the sensor on a phone over WebUSB and flashing from the phone ([Sensor on a phone over USB](usb.md)); uploading from a PC works here too |

Next to them, **BOOT** (GPIO 28) takes a snapshot when pressed while
the sensor runs, and the RGB LED (GPIO 27) answers, see
[Snapshots](settings.md#snapshots); held while the board starts it
enters the download mode instead.

Either port powers the board. A plain serial terminal on the **USB**
port resets the chip when it opens it (RTS); the page sets DTR only
and leaves it running.

### Seeed Studio XIAO ESP32-C5

The Seeed Studio XIAO ESP32-C5 runs the full feature set but Ethernet.
Its firmware is a build of its own, see [XIAO
build](install.md#xiao-build); every table limit is the same as on the
Waveshare ESP32-C5-WIFI6-KIT ([Tuning](tuning.md)).

- **Antenna:** without one the board sees next to nothing. The FPC
  antenna in the box is called 2.4 GHz in one Seeed table and
  2.4/5 GHz in another; for 5 GHz a dual-band antenna is the safe pick.
- **GPIO 26** switches the board's battery measurement (ADC on GPIO 6)
  and is left alone, unlike on the Waveshare ESP32-C5-WIFI6-KIT (W5500 CS).
- **Updates** take only an image of the same build: each image names
  its board (`kit` or `xiao`), and one built for more flash than the board has is refused
  too. An upload from the page is checked by the sensor itself, and
  *Check for new firmware* asks the Seeed Studio XIAO ESP32-C5's own release
  (`firmware/xiao/`). The option with one slot has no updates from the
  page: *Settings → Sensor → Update in download mode* opens the
  flasher, which checks the image and the board before it writes
  ([Flashing from the phone](usb.md#flashing-from-the-phone)).

## Ethernet sensor

The Waveshare ESP32-C5-WIFI6-KIT with a W5500 Ethernet module on SPI
([this W5500 module](https://www.amazon.de/dp/B0FB94KPVT) was used).
Wire it to 3.3 V and GND and to these pins:

| Signal | GPIO |
|--------|------|
| SCLK   | 23   |
| MOSI   | 24   |
| MISO   | 25   |
| CS     | 26   |
| RST    | 4    |
| INT    | not connected (`-1`, the driver polls the link over SPI) |

The pins are defines in `config.h`.

> **Keep the wires short: 10 cm Dupont wires**
> ([these](https://www.amazon.de/dp/B0HFQQRCCF) were used). The W5500
> takes its 3.3 V and the 10 MHz SPI over the same loose wires; with
> 20 cm wires it reset itself every few hours to days (registers back
> at their defaults, link down for two seconds).
> The firmware notices that within a second and reinitialises the
> interface ("the W5500 reset by itself" in the event log), see
> [Tuning](tuning.md).

> **Direct connection to a PC:** the W5500 does not support auto-MDI/MDI-X
> (datasheet 5.5.6). A straight cable works to a switch or router; for a
> PC or another W5500 you need a crossover cable, unless the other end
> has working auto-MDI/MDI-X. Not every laptop does.

### Its case

In [`3d-printed-housing/`](../3d-printed-housing/), as OpenSCAD source
and printable STLs: `esp32c5_w5500_v31.scad` with
`esp32c5_w5500_v31_tray.stl` and `esp32c5_w5500_v31_hood.stl`. The
boards sit in pockets that follow their outlines, the ESP32-C5 with its
components down, the USB-C ports and the RJ45 at the front. They are
wired directly, with the wires kept at least 15 mm from the antenna.
The hood snaps over the tray without screws. RESET and BOOT are pressed
through flexure tongues in the floor, engraved underneath. The comment
block at the top of the `.scad` file describes the layout and the
measurements to check before printing.

![The Ethernet sensor in its case, closed and open](images/02-hardware.jpg)

## Phone sensor

The Waveshare ESP32-C5-WIFI6-KIT alone, its **USB** port in the phone,
the page in Chrome on the phone over WebUSB: see [Sensor on a phone over
USB](usb.md). No W5500 is needed; with one wired up the same board is an
Ethernet sensor again.

### Its case

`esp32-c5-magsafe-case-v7.scad` with
`esp32-c5-magsafe-case-base-v7.stl` and
`esp32-c5-magsafe-case-lid-v7.stl` in
[`3d-printed-housing/`](../3d-printed-housing/), a MagSafe case for the
back of a phone. The metal ring is glued into the recess on the
underside; these [MagSafe metal rings](https://www.amazon.de/dp/B0DH217VB7)
were used. The lid snaps on and has flexure buttons for RESET and the
snapshot (BOOT), *USB* and *Serial* stand below the ports.

![The MagSafe case on the back of a phone: closed, lid off, and the underside with the ring and a short angled USB-C cable](images/23-phone-sensor.jpg)

This case is a compromise for the radio. Espressif recommends at least
15 mm clearance around the PCB antenna in all directions
([ESP32-C5 PCB layout design](https://docs.espressif.com/projects/esp-hardware-design-guidelines/en/latest/esp32c5/pcb-layout-design.html)).
Here the board lies about 1.5 mm above the phone's back, and the steel
ring runs right under the antenna. Expect weaker signals and fewer
networks than from the Ethernet sensor or the bare board held away
from the phone.

It is adapted from
[Biscuit – DIY MagSafe case, ESP32-C5 Waveshare](https://makerworld.com/de/models/2590419-biscuit-diy-magsafe-case-esp32-c5-waveshare)
by [Dtmcnamara](https://makerworld.com/de/@Dtmcnamara), licensed under
[CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/).
These three files are under the same licence, not under the GPL of the
rest of wlanscout: free to share and adapt, with credit, not for
commercial use, and changes under the same licence. The `.scad` file
lists what was changed.

Not on a phone, the bare board also fits the
[Waveshare ESP32-C5 case](https://makerworld.com/de/models/1974552-waveshare-esp32-c5-case)
on MakerWorld.

## XIAO phone sensor

The Seeed Studio XIAO ESP32-C5 with an antenna on its u.FL connector, in
the phone the same way as the Waveshare ESP32-C5-WIFI6-KIT: see [Sensor
on a phone over USB](usb.md). What differs on the board is under [Seeed
Studio XIAO ESP32-C5](#seeed-studio-xiao-esp32-c5).

### Its case

`xiao_c5_case-v3.scad` with `xiao_c5_bottom-v3.stl` and
`xiao_c5_lid-v3.stl` in [`3d-printed-housing/`](../3d-printed-housing/),
derived from the Waveshare ESP32-C5-WIFI6-KIT's MagSafe case, with the
same ring recess underneath. The board sits at the front with its USB-C
port at the edge; its FPC antenna is slid under the tabs on the lid's
underside, behind the board, and its cable plugs into the board's U.FL
connector. The lid has flexure buttons for the snapshot (BOOT, camera
pictogram, left seen from the USB end) and RESET (right); a T-shaped pad
on its underside, between the buttons' tongues, presses on the board's
RF shield and holds the board down. Print the lid upside down
(`part = "lid_print"`), no support needed. Derived from the MagSafe
case, these three files are under CC BY-NC-SA 4.0 as well.

![The XIAO case open: the board in the bottom part, the FPC antenna under the tabs of the lid](images/34-xiao-case.jpg)

## Memory

The flash keeps what survives a restart, the PSRAM is working memory.
The Seeed Studio XIAO ESP32-C5's option with one firmware slot is
described under [XIAO build](install.md#xiao-build).

| | Waveshare ESP32-C5-WIFI6-KIT | Seeed Studio XIAO ESP32-C5 | Seeed Studio XIAO ESP32-C5 with one slot (`XIAO_ONE_SLOT=1`) |
|---|---|---|---|
| flash | 16 MB | 8 MB | 8 MB |
| firmware | two slots of 6.25 MB: an update goes into the one not running | two slots of 3.25 MB, the same way | one slot of 3.25 MB: new firmware through the download mode |
| LittleFS: IE catalog, snapshots, event log, BLE hits | 3.4 MB | 1.4 MB | 4.625 MB |
| settings (NVS), boot selection, core dump | 20 kB, 8 kB, 64 kB | the same | the same |
| partition table | `partitions.csv` | `partitions_xiao.csv` | `partitions_xiao_1slot.csv` |
| PSRAM | 8 MB, about 3.7 MB taken at boot, the capture rings grow into the rest ([Tuning](tuning.md)) | the same | the same |
| IE catalog frames per snapshot | up to 256 kB | up to 128 kB | as the Waveshare ESP32-C5-WIFI6-KIT |
| IE catalog pcap file, at most | 1 MB | 320 kB | as the Waveshare ESP32-C5-WIFI6-KIT |
| free before a snapshot is written (the oldest go first), snapshots kept | 512 kB, up to 10; fewer once the catalog's pcap file fills, its frames going into each one | 256 kB, about 7 of 100 kB with a full catalog but few frames, 10 with an empty one, 2–3 with the catalog's pcap file full or every table full | as the Waveshare ESP32-C5-WIFI6-KIT |

The smaller limits of the Seeed Studio XIAO ESP32-C5 follow the size of
its file system, so the option with one slot gets those of the Waveshare
ESP32-C5-WIFI6-KIT.
