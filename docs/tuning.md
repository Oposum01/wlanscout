# Tuning and troubleshooting

What to do when something does not work first, then the limits the
firmware is built with.

## Troubleshooting

### Ethernet sensor

**No web interface, no address.** Read the serial console on the
**UART** port at 115200 baud. The startup messages, including the
Ethernet init and the allocation table, scroll past once, so open the
console first and then press the **reset button**. With an address the
console says `ETH GOT IP` and the address. Without one the W5500
transmit path may be wedged; the firmware reinitialises the interface
after two failed DHCP attempts, which recovers it in about a second.

**Unreachable for a while, then back by itself.** The event log shows
what the lease did. The first lease is logged with its server and time,
and so is a renewal the server did not answer at once, the step to
rebinding and a lease that ended. A renewal that goes through on the
first try is only counted; Settings → Network shows the count, the state
and the time left in the *DHCP lease* row. Once lwIP has dropped the
address it is logged as lost, and the same recovery as without a lease
starts: two attempts, then the interface is reinitialised.

**Link up, but no answer, not even to ping or ARP.** The W5500's
transmit path can wedge while the link stays up: the switch shows the
port up, nothing looks wrong on the serial console, and the address
would only go once the lease has run out, up to 90 minutes later. So
once a minute, while DHCP gave an address, the firmware asks the gateway
by ARP; after three checks without an answer, three to four minutes, it
reinitialises the interface, and the event log says "gateway … did not
answer ARP 3 times". The serial console counts the misses. Not on the
static fallback, which may have no gateway. Type `ethreinit` and Enter
on the serial console (115200 baud) to take the interface down and up
again at once, without waiting for the check; the event log notes it.

`w5500` prints what the W5500 itself says, its registers and socket 0
([how to read them](internals.md#w5500-registers)); with `W5500_DUMPS`
also on every missed answer, every DHCP attempt without a lease and
every "no link" line. `help` lists the commands. On the Waveshare
ESP32-C5-WIFI6-KIT the terminal has to keep DTR and RTS off: through
the CH343 they drive the board's reset and BOOT.

![Ethernet with the DHCP lease](images/26-settings-net.png)

**The W5500 resetting by itself.** The W5500 has been seen to reset on
its own, with 20 cm wires to the module (none since 10 cm ones): every
register back to its default, MAC address zero, socket closed, and the
PHY negotiating again, so the switch logs the port down and up within
two seconds. The ESP-IDF driver does not notice and nothing gets through
until the interface is reinitialised. The firmware reads the MAC address
back once a second and reinitialises at once when it is zero; the event
log says "the W5500 reset by itself", and with `W5500_DUMPS` the serial
console shows the registers (`[w5500] reset by itself`).

**Link flaps without touching the cable.** The driver polls the link
over SPI because `W5500_INT` is `-1`. Wiring the interrupt pin and
setting the define makes link detection event-driven.

**Not answering for a few minutes while the page was open over a VPN.**
Switching the VPN off sends the sensor no reset, the client's packets
just stop. An answer under way then waits for room on every piece it
writes; the sensor gives it up once a piece has made no progress for 2
s; the serial console says "[tx] answer to … given up after … kB, the
client stopped reading", and Settings counts them under CPU. While it
waits, loop() reads no frames and the management queue (96 frames) runs
over, so a few hundred frames can be lost. Closing the tab first avoids
even that.

### All sensors

**After a crash.** The event log names the task, the address and the
cause, and Settings → Event log offers the core dump. It is decoded on
a PC with [esp-coredump](https://github.com/espressif/esp-coredump) (`pip install
esp-coredump`) and the `.elf` of the very firmware that crashed — the
build directory's `wlanscout.ino.elf`; the box says whether that is the
one running now, and the file name carries the start of its ELF SHA-256:

```
esp-coredump --chip esp32c5 info_corefile -t raw \
    -c wlanscout-coredump-3fa1c0de.bin \
    --gdb ~/.arduino15/packages/esp32/tools/riscv32-esp-elf-gdb/*/bin/riscv32-esp-elf-gdb \
    build/wlanscout.ino.elf
```

The gdb is the one the Arduino board package brings. It prints the
backtrace down to the source line, the registers and every task with
the stack it used. Without the matching `.elf` only the raw addresses are
left, so keep it for every firmware that is handed out.

**Dropped frames climbing fast.** *Management frames dropped* and *Data
frames dropped* under Settings → Capture count frames discarded because
the queue was full, meaning `loop()` could not keep up. Raising
`MGMT_QUEUE_SIZE` costs only PSRAM.

**Nothing in the 802.15.4 view.** The energy detect floor of this radio
sits around -105 to -110 dBm. If the bars are there but flat, nothing is
transmitting. If `energy readings` stays at 0 while `rx armed` counts
up, energy detect is not working on this build.

---

## Tuning

The limits are defines, most of them in `wlanscout.ino`, the others in
the numbered tabs next to it (named in the table), the board and its
features in `config.h`. The tables live in PSRAM, so raising them
costs nothing but PSRAM.

| Define | Default | Notes |
|--------|---------|-------|
| `MAX_NETWORKS` | 250 | BSSIDs held; the page shows the count in red once the table is full |
| `MAX_SIXG_BSS` | 40 | 6 GHz BSSs known from neighbour reports |
| `MAX_CLIENTS` | 100 | stations held |
| `MAX_ASSOC_HISTORY` | 120 | permanent association record (`02_model.ino`) |
| `CFG_CHANGES`, `CFG_EVENTS` | 8, 64 | configuration changes per BSS, in the bell |
| `CATALOG_MAX` | 256 | IE catalog rows (`14_catalog.ino`) |
| `LOG_ENTRIES` | 80 | event log (`02_model.ino`) |
| `SNAP_KEEP` | 10 | snapshots kept (`32_snapshots.ino`) |
| `WATCH_MAX` | 4 | BSSs with graphs at once |
| `MGMT_QUEUE_SIZE` | 96 | management frames waiting for the parser |
| `MGMT_PARSE_MAX` | 2304 | octets the parser sees and the rings keep; the largest MMPDU |
| `MGMT_FRAME_MAX` | 1536 | octets kept per beacon in the beacon slots |
| `MAX_BEACON_SLOTS` | `MAX_NETWORKS` | one beacon per BSSID |
| `FRAME_CHUNK_BYTES` | 64 kB | the step the capture rings grow in |
| `RING_CHUNKS_MAX`, `RING_RESERVE` | 80, 1 MB | main capture ring, at most 5 MB; PSRAM it leaves free |
| `ASSOC_CHUNKS_MAX`, `ASSOC_RESERVE` | 24, 512 kB | association request ring, at most 1.5 MB |
| `BV_CHUNKS_MAX`, `BV_RESERVE` | 16, 512 kB | beacon versions, at most 1 MB |
| `BV_KEEP` | 8 | beacon versions per BSS |
| `BV_VOLATILE_CHANGES`, `BV_VOLATILE_MS` | 4, 60 s | changes of an element that make it volatile |
| `MAX_BLE_DEVICES` | 80 | BLE devices in the live table |
| `BLE_CHUNKS_MAX`, `BLE_RESERVE` | 16, 512 kB | BLE advertisements, at most 1 MB |
| `BLE_HITS_MAX` | 512 | BLE devices counted, about 50 kB |
| `BLE_HIT_GAP_MS` | 5 min | silence after which a device counts again |
| `ZB_MAX_NODES`, `ED_HISTORY_SIZE` | 40, 20000 | 802.15.4 nodes, energy waterfall rows |
| `HISTORY_FINE_ROWS` | 2400 | waterfall rows per sweep, for the short ranges |
| `HISTORY_STEP_MS` | 5000 | one waterfall row per step for the long ranges |
| `HISTORY_SPAN_MS` | 24 h | the most the rows per step reach back, sized at boot |
| `CHANNEL_DWELL_MS` | 120 | dwell per channel |
| `NETWORK_TIMEOUT_MS` | 120000 | how long an AP stays after its last beacon |
| `FILTER_CONTROL_FRAMES` | 1 | drop ACK and RTS/CTS before the callback |
| `WIFI_RX_BUFFERS` | 16 | receive buffers the WiFi driver may hold, about 2.3 kB of internal RAM each; Arduino's 32 let bursts take up to 74 kB |
| `HEAP_LOG` | 0 | a `[heap]` line on the console every 15 s: heap, its low, largest block, PSRAM, drops, Ethernet state, mode |
| `W5500_DUMPS` | 0 | the W5500's registers on the console with every missed ARP answer, lost link, missed lease and self-reset; `w5500` shows them anyway |
| `DHCP_MAX_ATTEMPTS` | 6 | before the static fallback |
| `ETH_STATIC_IP` | 192.168.1.1 | the fallback address |

`FILTER_CONTROL_FRAMES` is worth knowing about: without it every
acknowledgement reaches the callback, and in a busy environment the
resulting interrupt load competes with the SPI traffic to the W5500.
Control frames only ever contributed to the RSSI average.

PSRAM at boot, about 3.7 MB of 8 on the Waveshare ESP32-C5-WIFI6-KIT; the rest is there
for the capture rings and the beacon versions to grow into, up to their
reserves:

```
waterfall, 5 s         810.0 kB      networks               746.1 kB
energy history         390.6 kB      beacon slots           380.9 kB
beacon versions, index 261.7 kB      mgmt queue             217.5 kB
waterfall, sweeps      112.5 kB      assoc history           95.6 kB
stations                78.1 kB      pcap ring               64.0 kB
assoc ring              64.0 kB      beacon versions         64.0 kB
BLE log                 64.0 kB      smaller tables          89.9 kB
outside the list       264.7 kB
```

Settings → Diagnostics lists every allocation with its current size,
the capture rings included.
