# Wi-Fi views

## The four Wi-Fi views

The tabs under the header switch between them:

| View | Shows |
|------|-------|
| [BSSIDs](#bssids) | every network over the spectrum it occupies, at the height of its signal, and the [network table](#reading-the-network-table) under it |
| [Stations](stations.md) | which client sits on which AP, and the station tables |
| [RSSI spectrum](#rssi-spectrum) | the receive level per channel over time, as a curve and a waterfall |
| [IE catalog](#ie-catalog) | elements this firmware does not decode yet, kept across reboots |

What is notable about a network, and what changed in its configuration,
is under [Anomaly hints and the bell](anomalies.md).

![Spectrum views](images/04-view-tabs.png)

### BSSIDs

**BSSIDs** is the frequency-accurate view: every BSS
drawn over the spectrum it actually occupies, at the height of its RSSI,
grouped into panels per band. OFDM (802.11a/g and everything after)
is flat over the channel with steep edges, a trapeze; an 802.11b-only
BSS sends DSSS, whose spectrum is a bell 22 MHz wide, strongest at the
centre and falling away to either side, and is drawn as one.

The band headings *2.4 GHz* and *5 GHz* are buttons (a hover says what
a click does): one shows only that band across the whole width, for a
phone held upright, the lit one both again. The network table below
follows it ("4 of 9 networks shown, 2.4 GHz only"), the station table
and the 6 GHz list do not; the sweep stays as it is, the browser keeps
the choice. Clicking a shape keeps its tooltip open, as a click on a
table row does (so does clicking an AP or station in the station
graph). Its *scan only channel 36* button narrows the sweep to that
channel, see [Sweep and reception](sweep.md#the-sweep). This is the
view the network table belongs to.

At the right end of the heading line is a **6 GHz** button, greyed out
until an AP on 2.4 or 5 GHz announces a 6 GHz BSS. It switches the
graph to the 6 GHz BSSs as announced (Reduced Neighbor Report,
multi-link responses), across the European range, channels 1 to 93
(5925-6425 MHz), or the whole band once one surely lies beyond; faint lines
mark the fixed 80 and 160 MHz blocks. The sensor does not hear 6 GHz,
so there is no RSSI: every BSS has the same height, the width and
centre from a multi-link description where there is one, else from a
described BSS on the same channel that the same AP announces (the
nontransmitted BSSIDs of a Multiple BSSID set), else from the
operating class around the primary channel. 320 MHz channels overlap
(320-1 and 320-2) and class 137 does not say which one: such a BSS is
drawn dashed, on 320-1, or on 320-2 where 320-1 would leave the
European range and the announcing AP's Country element is a European
one; its tooltip says so. Such a guess never widens the axis to the
whole band. Subchannels a described BSS leaves out (preamble
puncturing, from its EHT Operation element) are cross-hatched as on
5 GHz; an RNR does not carry them, so an announced-only BSS is drawn
whole. A hover shows its tooltip
from the 6 GHz list, a click keeps it open. In this view the 6 GHz
button reads *Back to 2.4/5 GHz* and goes back.
Below the graph only the 6 GHz list remains, the network table of 2.4
and 5 GHz is hidden until the button goes back. The choice is not kept
over a reload.

![The 6 GHz view: a 160 MHz BSS on channel 1, two BSSIDs of one AP at 320 MHz, dashed since class 137 leaves 320-1 or 320-2 open](images/36-sixghz-graph.png)

#### Special shapes

An 802.11b-only BSS is drawn as the DSSS bell described above:

![Example: an 802.11b-only AP drawn as the DSSS bell](images/30-dsss-bell.png)

*Example: an AP on channel 11 that sends 802.11b only. It is drawn as
a bell, not as a trapeze; its tooltip says Wi-Fi 1 (802.11b) with
11 Mbit/s as the only basic rate.*

An 80+80 MHz BSS gets its second 80 MHz drawn as well, dashed and
labelled *2nd 80* with its centre channel in the panel of its range,
which is widened for it, filtered to the network alone as well; the
tooltip's Channel row names both ranges.

![Example: an 80+80 MHz AP on 36 with its second segment on 155, dashed](images/32-80plus80.png)

*Example: a Wi-Fi 6 AP on channel 36 with 80+80 MHz. The first 80 MHz
(36–48) is drawn solid, the second (149–161, centre 155) dashed with
2nd 80 in the panel of the upper 5 GHz channels; the Channel row in
the tooltip gives both ranges.*

A Wi-Fi 7 BSS that leaves 20 MHz subchannels out of its width
(preamble puncturing, from the EHT Operation element) keeps its whole
trapeze, the subchannels left out cross-hatched in its colour, with
the marker of the [airtime hatch](#reported-airtime-hatch) in that
colour at their top right, and a *Punctured* row in CAPABILITIES (the
channels, their frequencies and the Disabled Subchannel Bitmap of the
EHT Operation, e.g. `40 left out (5190–5210 MHz), bitmap 0x0002`); over the
hatch the tooltip starts with what is left out. An AP may also
puncture dynamically, leaving a subchannel out while other BSSs load
it and taking it back afterwards; the graph shows what the last beacon
says. Each switch rings the bell, and an AP that does this all day is
*flapping*, see [Configuration changes and the
bell](anomalies.md#configuration-changes-and-the-bell).

![Example: a Wi-Fi 7 AP on 36/160 leaving out 44 and 48](images/29-puncturing.png)

A Wi-Fi 7 AP may also run wider for Wi-Fi 7 stations than for the
others: HT, VHT and HE Operation say 80 MHz, EHT Operation 160 MHz
around another centre. Table, graph and filter take the wider one; the
Channel row in RADIO gives both, e.g. *64 · 160 MHz for Wi-Fi 7, 80 MHz
for older stations · 5170–5330 MHz (centre channel 50)*. A subchannel
punctured there then lies within the trapeze as well. The filter finds
such a BSS by either width, `160mhz` and `80mhz`.

*Example: a Wi-Fi 7 AP on channel 36 with 160 MHz that leaves out 44
and 48. The trapeze still spans 36–64, the two subchannels are
cross-hatched with the marker at their top; with the mouse over the
hatch the tooltip starts with PUNCTURED, and RADIO has the Punctured
row.*

#### Reported airtime hatch

The hatched background of the BSSIDs view is reported airtime from
the BSS Load element. That value is about the primary 20 MHz channel,
yet without more a BSS covers its whole width with it, so an 80 MHz BSS
on 5 GHz hatches all 80 MHz. An AP that also sends the
[Extended BSS Load](#load) element gives each of its secondary 20, 40
and 80 MHz its own value, and the tooltip adds them to that AP's line —
but only if every secondary its width has is filled in. A secondary
20 MHz at 96 % next to 0 for the secondary 40, or numbers for a 20 MHz
BSS that has no secondary at all, are left out of the hatch, and the
BSS tooltip marks them *Note: implausible load*.

The band is binned at 2 MHz and the busiest reporter wins per bin.
Amber from 40 %, red from 70 %, and denser the higher the load, rising
evenly from 40 to 100 % so a red stretch is never fainter than an amber
one. One badge in the corner of each hatched stretch, red when any part
of it is. Hovering it names the
channels in the stretch, e.g. *channels 36–48 (5170–5250 MHz)* for an
80 MHz BSS on 36, and the contributors with their channel and width.
Where the busiest reporter changes within a stretch, a 160 MHz BSS
with a busier 80 MHz one on its upper half, the tooltip says *up to*
the highest and lists the parts, e.g. *channels 100–112: 87 %,
channels 116–128: 100 %*. A click on the hatch keeps the tooltip
open, as on a BSS.

The tooltip also says how long the stretch has
been at 40 % or more, through red without starting anew, and its *load
average* over 1, 5 and 15 min as on Linux (see [Load](#load)). The
sensor counts both per BSS; with more than one reporter the time is
*at least* that of the one over 40 % longest, as the busiest may have
taken turns, and each average the highest of theirs. Every reporter's
line has its own.

This is **not** a measurement the sensor made. Every AP fills the
element in from its own position, two APs on one channel can
legitimately disagree, and an AP that omits the element contributes
nothing — so an unhatched stretch is not necessarily a quiet one.

![BSS load hatching](images/07-bss-load.png)

### RSSI spectrum

**RSSI spectrum** plots the receive level per channel, with **max hold**
and a dashed **average** over the selected time range, and below it a
**waterfall** — one column per scanned channel, equal column width, time
running from top to bottom. The range is selectable from 2 minutes to
24 hours. The short ranges come from one row per sweep, as long as
those reach back far enough (about 14 minutes with three channels,
over 3 hours with all of them); the longer ones from one row per
5 seconds, the mean of the sweeps in it, so they reach back the same
time whatever the channel plan. How many hours of those the sensor
keeps is set at boot from the PSRAM free then, 24 at most and 8 at
least.

The difference between the two views is claim versus observation. The
first draws what the beacons *say* about channel occupancy: a 160 MHz
BSS is drawn 160 MHz wide whether or not it ever transmits that wide.
The second shows what the radio *actually received* over time — which
channels carried traffic, how strong it was, and how that changed.

> **This is not a spectrum analyser.** Every RSSI value comes from an
> 802.11 frame the radio decoded; frames that fail the FCS (the frame's
> checksum) are discarded before they are counted. A microwave oven, a
> video sender or an analog camera transmits no 802.11 frames and is
> therefore **invisible in both views** — a channel ruined by one of
> them shows up as empty, not as busy. What such interference does cause
> is a rise in dropped and FCS-failed frames and a fall in the counts of
> the APs on that channel, which is an indirect hint at best. > Raw
> power regardless of protocol, in 2.4 GHz only, is the [802.15.4 energy
> waterfall](ieee802154.md); a real spectrum from a second ESP32-C5 is
> in the [Outlook](outlook.md).

Resolution is per channel, not per subcarrier: one value per dwell, so
the waterfall is as fine as the channel plan and no finer.

![RSSI spectrum and waterfall](images/05-rssi-waterfall.png)

### Stations and IE catalog

**Stations** draws the station graph: which client sits on
which AP, and how much each has been heard.

**IE catalog** keeps the elements this firmware does not decode yet,
recorded by chance in the field, so that they can be looked into later
and decoded in a next version, see [below](#ie-catalog).

---

## Reading the network table

![Network table](images/06-network-table.png)

**Order.** The table starts sorted by SSID, BSSIDs of one SSID by
address, so rows stay where they are while RSSI and counters change. A
click on a column head sorts by it (RSSI for instance), a second click
reverses the order.

### Filter and Flush

**The filter** above the graph narrows table and graph alike, the 6 GHz
table and its graph too (an announced BSS by what its tooltip says:
SSID, BSSID, channel, width, the announcing APs). Every
word has to match somewhere, and it searches more than the columns:
everything the tooltip says, the folded details included, so a word
the tooltip marks is one the filter finds. So
`eirp` lists the APs that send a power envelope, `mlo 5ghz` the 5 GHz
links of AP MLDs, `dfs` those on DFS channels, `ch:36 80mhz` what it
says. Matching is by substring and ignores case, word by word:
`pmf required` finds *pmf* in one place and *required* in another, a
note saying "PMF not required" included. Words in quotes match only
together and in that order: `"no bss load element"` finds that line,
not the four words scattered over the tooltip; an open quote runs to
the end, so it works while typing. Terms of the form key:value
are compared exactly instead: `ch:1` is channel 1, not 11 or 100,
`pmf:required` what it says; `80mhz` and
`wifi6` are spellings the filter adds so that a channel number or a
width does not also hit every MAC address that contains the digits.

Some of the terms the filter adds itself, the **?** beside it lists them
all:

| Term | Finds |
|------|-------|
| `ch:36` | channel, exactly |
| `80mhz` | width (`20mhz` … `320mhz`) |
| `5ghz` | band, or `2.4ghz` |
| `wifi7` | standard (`wifi4` … `wifi7`) |
| `wpa3` | security as in the table (`open`, `owe`, `wpa2-eap` …) |
| `sae` | AKM (`psk`, `eap`, `owe` …) |
| `pmf:required` | PMF required, or `pmf:capable`, `pmf:off` |
| `mlo` | multi-link (Wi-Fi 7) |
| `changed` | configuration changed (the bell) |
| `collision` | BSS colour also used by another device on the channel |
| `mbssid` | in a Multiple BSSID set, both sides (`nontransmitted`: the BSSIDs without beacons of their own) |

Beyond these, any word of a tooltip line or a note works too: `tkip`,
`evil twin`, `dfs`, a manufacturer or an AP name.

A network's tooltip marks the filter's words in yellow where they are
in its text, and scrolls down to the first one if it is further down
than the tooltip shows. A word the filter adds itself marks what it
stands for: `mlo` the MULTI-LINK section and *MLD*, `wifi7` *Wi-Fi 7*,
`80mhz` *80 MHz*, `2ss` *2 spatial streams*, `ibss` *ad-hoc*, `ranging`
*FTM*, `mbssid` *Multiple BSSID*. Terms of the form key:value mark nothing. A hit in the folded
details puts a yellow dot after *N more* and marks the topics that hold
it (*Device*, say), so it is not missed while they are folded.

**Flush**, at the right end of the filter row above the graph's top
right corner, empties the network table on the sensor, after asking:
every BSSID with all it learned (beacon counts, first seen, BSS load,
elements) and the 6 GHz list go, and both fill again from what is
heard next — useful after moving the sensor or before a measurement
that should start clean. Otherwise an AP stays until it has been
silent for two minutes, the absent ones with it. The capture buffers, the association history
and the IE catalog stay; they have their own buttons. While a
snapshot is shown, Flush is greyed out: there is no live table to
empty until *Back to live*.

**Absent (N)**, left of Flush: a BSS silent for two minutes leaves the
table and the graph, but the sensor keeps what it knew until a new BSS
needs the slot, of its 250 the one absent longest first. The button
switches graph and table to those only, as they were when last heard:
dashed in the graph at their last RSSI, without the load hatch, Age
the time since. The filter, the band buttons and the columns apply as
usual; the button, now *Back to live*, goes back. The 6 GHz list
below and the 6 GHz graph show the same way only the 6 GHz entries no
AP announces any more (their Discovery button greyed out, *absent*).
Heard again, a BSS carries on where it was (Known, counters, the
bell's comparison). A click in the bell on a BSS no longer in the table
switches to Absent, one on a live BSS back; one no longer held at all
is said so under the filter. A restart of the sensor or Flush empties
them too.

### Columns

**Columns ▾** above every table shows or hides columns; the choice is
kept in this browser, *Default* brings back the original set. The
filter still searches every field. The network, station, BLE and
802.15.4 tables also offer columns that are hidden at first. A column's
width follows its head's right edge when dragged; a double click there,
or *Default widths* in the list, gives it back.

**Known** (hidden at first) says how long the sensor has known the
BSS, absences included, **Seen for** (hidden at first) how long it has
heard it since its last absence of 5 min or more, **Age** how long
ago it last heard it, in seconds; an absent BSS from 1000 s on in
minutes, hours or days. From a minute on Known and Seen for count in
minutes, from an hour in hours, from a day in days; the tooltip's
CAPTURE row gives the
second unit as well (*known for 1 h 6 min*).

**Timeline 2h** (hidden at first) draws the last 2 h of a BSS, one pixel
a minute: green heard in that minute, red the sweep listened on its
channel (on 2.4 GHz on one within two) and did not hear it, grey no
data — another channel swept, BLE mode, before it was first heard or
before the restart. Sorted, it puts the BSSs missed most often first.
The tooltip's TIME has the same for 24 h under *Heard*. A weak BSS
that comes and goes shows as a red-green comb long before it goes
absent. The sensor keeps a bit per minute and network (45 kB for
250); the page fetches it on its own, at most once a minute while the
column is shown, and not in a snapshot.

**Standard** shows the Wi-Fi generation and, after a middle dot, every
PHY generation the BSS announces — `6 · b/g/n/ax` rather than just
Wi-Fi 6. An 802.11ax AP on 2.4 GHz normally still carries the DSSS rates
of 802.11b for legacy clients, and whether it does is worth seeing:
those rates cost airtime for everyone on the channel.

The set is derived from the rate elements and the capability elements:

| Mode | Criterion |
|------|-----------|
| b | DSSS/CCK rates 1/2/5.5/11 Mbit/s, channel ≤ 14 |
| g | OFDM rates or the ERP element, channel ≤ 14 |
| a | OFDM rates, channel > 14 |
| n | HT Capabilities (45) |
| ac | VHT Capabilities (191), channel > 14 only |
| ax | HE Capabilities (ext ID 35) |
| be | EHT Capabilities (ext ID 108) |

**NSS** is the number of spatial streams the AP can receive, the
highest of what its HT, VHT, HE and EHT capabilities say: the HT Rx MCS
bitmask, the VHT and HE Rx MCS maps (VHT only on 5 GHz, where it is
802.11ac rather than a vendor extension) and the Rx max NSS of the EHT
MCS and NSS set. It is the same reading the
station tables use, so an AP and its clients can be compared directly —
a 4SS AP with 2SS clients will never see more than two streams in use.
`-` means none of the elements was there, which is the case for
802.11a/b/g-only BSSs.

**Capabilities** lists what a client would act on: `11k`, `11v`, `11r`,
`PMF` or `PMF req`, `HS2.0`, `Pre-Auth`, `OWE-TM`, `WPS`, `MBSSID`,
`MLO`, and first `Ad-hoc` for an IBSS.

**Vendor** comes from the OUI of the BSSID. APs often derive further
BSSIDs from their base MAC by setting the locally administered bit, so
for such a BSSID the vendor is taken from the AP's MLD address, or else
from the OUI with that bit cleared and shown with `(local)`; only
without either is it `randomised (LAA)`. A locally administered
station address is taken as random.

**The notes column**, between Age and pcap, carries the anomaly hints,
see [Anomaly hints](anomalies.md#anomaly-hints).

### Tooltip

**With a mouse** the tooltip follows the pointer. A click on a table row
pins it where it is, outlined in blue: it then takes the mouse, so its
links (a drone's map link, the maker, a pcap) can be clicked and its
text selected, it scrolls, and it stays while the pointer moves on,
until its ✕, Escape or a click outside it. The tooltip says so at its
foot. A click on a link in the row itself does not pin.

**On a phone** a tap on a row or a shape opens its tooltip; a tap
anywhere else, or on the ✕ in its corner, closes it. The tooltip stays
on screen at any page width; one taller than the screen scrolls inside.
It stays put while the tables are drawn anew underneath, live or in a
snapshot: the mouse events a phone browser keeps sending where the
finger was are ignored once the tap is over.

**The Graphs tab.** A pinned tooltip (or a phone's) has two tabs,
*Details* and *Graphs*; the tooltip under the mouse shows them
already, Graphs dashed, and it works once the row is clicked.

- **What it records.** Only opening the Graphs tab makes the sensor
  record anything: every 5 s the RSSI of the BSS's beacons and probe
  responses (average, and the band from lowest to highest), the channel
  utilisation and stations of its BSS Load element, and the stations
  the sensor itself sees on it, up to 24 hours in a ring. The curves
  start with what the tooltip said when the tab opened; the page
  fetches what came since every 5 s.
- **When it stops.** Back to Details, the ✕ or another tooltip stops
  it, and a sensor nobody asks stops after 3 min (a closed browser,
  say); a background tab polls about once a minute and keeps it. Should
  the sensor have dropped it anyway, or restarted, the tab starts anew
  and says which.
- **Keep recording without this tab** makes the sensor go on alone: the
  tab and the browser can close, and after a restart the sensor begins
  again (the samples start anew, they live in RAM). Such a BSS has a
  small chart symbol beside its notes in the network table; Settings →
  Capture, *Graphs recorded*, lists every recording with *View* (its graphs
  in a row under it, as in the Graphs tab; *Hide* or leaving Capture
  closes them, a kept recording goes on), *CSV* (one line
  per 5 s step) and *stop*.
- **Limits.** Up to four BSSs are recorded at once, from any number of
  browsers. While the sweep is on other channels a step has no beacon:
  the curves break there, and the tab says how many such steps there
  were; for whole curves use *scan only channel* in the BSS's tooltip
  in the graph. A snapshot has no graphs.

![The Graphs tab](images/33-graphs-tab.png)

**The Beacons tab**, beside it with firmware that keeps beacon versions
([Capture](capture.md)), lists them newest first: when each was first
heard, whether it became the current one again, and what changed from
the one before, element by element: `+` added, `−` gone, `~` changed,
with the octets of both. What changes with every beacon is left out, as
on the sensor; *pcap* downloads exactly these beacons for Wireshark.

### Tooltip sections

The tooltip is laid out in sections, each with a dim heading and
label / value rows; a section without anything to say is left out, so
a plain Wi-Fi 4 BSS stays short. Under the SSID come BSSID and
vendor (from a small IEEE block with the block after it, *Flextronics
Computin · MA-M F8:2B:E6:2*), RSSI and age, then the AP's own name
when it sends one (Cisco's element 133, which LANCOM and others use
too, MikroTik's radio name, which DD-WRT sends as well, the name
in Mist's vendor element, or in LANCOM's, with the UUID set on
the device under it) and its firmware version.

Top right, under *BEST GUESS*, stand the manufacturer of the device,
its Wi-Fi chip and its type, as far as the elements give them away;
routers are left out:

| Device shown | Recognised from |
|--------------|-----------------|
| Manufacturer, Chip | the vendor elements, see [Maker from the vendor elements](#maker-from-the-vendor-elements) |
| *Device: Vehicle* | an AP in a vehicle; also Interworking venue group 10 |
| *Device: Printer* | HP's element |
| *Device: Drone* | Remote ID |
| *Device: TV*, printer, set-top box, game console … | the device type from WPS or Wi-Fi Direct |
| display | a Miracast sink without a device type, or with only *computer, unknown* |
| *Device: Car (head unit, Mercedes MBUX)*, BMW, Audi, Ford, Škoda, VW, SEAT, Fiat, Toyota, Mazda | a car's head unit by the SSID it ships with, some also by the maker's OUI |
| car maker as manufacturer, *Porsche · HARMAN* | the brand in the model field of Apple's Device IE, before the supplier |
| *Module: AUMOVIO (telematics)*, Visteon … | a module made for cars, by the BSSID's OUI |
| *Vehicle (aftermarket head unit)* | an `AndroidAP_` calling itself a bus |
| chip *Arkmicro* | a CarPlay dongle: its SoC maker |
| *wireless CarPlay adapter, Magic AutoBox* | a box retrofitted for wireless CarPlay, by the model in Apple's Device IE |
| *wireless Android Auto* | an `AndroidAuto_` on a vehicle or from Alps Alpine's OUI |
| with wireless CarPlay, *Vehicle (wireless CarPlay)* | a car or Wi-Fi Direct carrying Apple's Device IE |
| Xbox, Microsoft as maker | the link to its controllers |
| Nintendo | its own suites |

A maker named by a vendor element goes by one short name for all its
OUIs, *TP-Link*, *Samsung*, *HUAWEI*, where the IEEE registry spells it
in several ways or cuts it off after 20 characters; the Vendor column
keeps the registry's name. Then:

The tooltip has two levels. On top an overview in plain words, then
the notes, then the details, folded under a blue bar that counts them
and names their topics, *▸ 24 more · Capabilities · Airtime · …*.
Whatever is odd among them has a note above, so the fold hides
numbers, never a finding. They start folded, hovering always; in a
tooltip kept open by a click (or a tap) the bar unfolds them, and the
tooltip moves up as far as it would reach past the screen.

| Section | Holds |
|---------|-------|
| REMOTE ID | only for a drone: status, height, altitudes, speed and heading, map links to drone and pilot, EU class, self-ID text, age of the report |
| RADIO | channel, width, the occupied range; standard with the announced generations and spatial streams; ad hoc; the 6 GHz BSSs it announces |
| SECURITY | security, AKM (the login method: PSK, SAE, EAP …), ciphers and PMF, WPS |
| MESH | peerings and path selection of an 802.11s mesh BSS |
| ROAMING | what it offers: 802.11k, v, r, MBO, FTM |
| MULTI-LINK | the AP MLD and its links |
| POWER | country, Tx power envelope, power constraint, TPC report |
| LOAD | stations observed, BSS load, beacon interval, the DTIM period (every how many beacons the AP sends buffered broadcasts) with buffered group traffic and the stations with frames waiting (TIM) |
| CHANGES | the configuration changes, eight per BSS, the old value struck through, and AP restarts with how long it had been up, see [Configuration changes and the bell](anomalies.md#configuration-changes-and-the-bell) |
| NOTES | the coloured hints |

The details:

| Section | Holds |
|---------|-------|
| CAPABILITIES | what the VHT/HE/EHT capabilities say beyond the standard, co-hosted BSS, puncturing, TWT, the basic rates, the operating mode, ERP, HT protection |
| AIRTIME | BSS colour, spatial reuse, the WMM parameters, QoS Management, available admission capacity, extended BSS load, the beacon gaps, BSS Max Idle Period, Quiet intervals |
| SECURITY | pre-authentication, Hotspot 2.0, beacon protection, OCV, extended key ID, the RSNE/RSNXE Override, Interworking, the OWE transition partner |
| ROAMING | the 11k, 11v and 11r detail (with the mobility domain), MBO-OCE (cellular data aware, OCE, channels to avoid), the measurement pilot interval |
| FTM | Fine Timing Measurement seen with this BSSID as the responder, see below |
| MULTI-LINK | EML and MLD capabilities, TID-to-link mapping |
| POWER | Tx power envelopes that are no single figure |
| DEVICE | vendor elements, Multiple BSSID, ad-hoc members, NAN, camera kit, Apple accessory, Multi-band, Wi-Fi Direct, printer |
| TIME | the AP's uptime from the beacon timestamp and when that last went back, the AP's clock from its Time Advertisement, its time zone |
| CAPTURE | beacons heard, how long the BSS is known, what is in the capture buffer, with a *[pcap]* link to it (the row's file; clickable once the tooltip is kept open) |

**Nontransmitted BSSIDs.** With Multiple BSSID only one BSSID of a
radio sends beacons; the others are profiles in them, each with its
own SSID and whatever else differs. The sensor unfolds each profile
into a row of its own, its address from its index, channel, RSSI and
age from the transmitted BSSID; the tooltip says *Nontransmitted
BSSID (index 1) of the Multiple BSSID set of …*, and the *Multiple
BSSID* row in the details (DEVICE) of the transmitted BSSID lists the
members. The filter finds both sides with `mbssid`, the bell watches
each like any BSS. Its capture link and frame count take in the
transmitted BSSID's beacons and probe responses, which carry its
profile, besides the probe requests sent to it. When the RNR of
another link of its AP MLD names it by another address than its
index gives, an amber note says so (*Address differs*), and the
frames to and from that address count for it too.

#### What RADIO and SECURITY show

What the beacons say about the radio and about the AP itself, in the
overview or in the details (CAPABILITIES, AIRTIME, DEVICE):

- channel, width, the occupied range, the centre if it is not the
  channel itself
- standard with the announced generations and spatial streams, and
  what the capabilities say beyond them; TWT; the basic rates
- ad hoc (IBSS) with its ATIM window; NAN (master preference, anchor
  master and hops)
- QoS Management: DSCP policy, SCS traffic description (a client asks
  for priority for one of its flows, a call for instance; from the
  Wi-Fi Alliance Capabilities element)
- the BSS colour and announced switches, spatial reuse; Multiple BSSID
- the 6 GHz BSSs it announces (channel, width, BSSID, co-located, SSID)
- Multi-band: the same AP on another band for Fast Session Transfer,
  60 GHz (802.11ad) with its channel and centre, BSSID and beacon
  interval (filter `60ghz`, `wigig` or `multi-band`)
- the vendor elements (OUI, types, owner; one line per OUI unless a
  type has a name of its own)
- the operating mode (width and streams in use)
- what devices say about themselves: the Apple accessory (manufacturer,
  model, name), Wi-Fi Direct (group owner, persistent group, cross
  connection, device name) and Miracast, an HP printer's model, a
  wireless camera kit's status

SECURITY, the first line in the overview, the rest in the details:

- security, AKM, ciphers, PMF and, on the same line, WPS with the
  device name, manufacturer and model it announces; the config methods
  and AP Setup Locked are kept from the probe responses, a beacon
  without them does not clear them
- pre-authentication, Hotspot 2.0, beacon protection, operating
  channel validation (OCV: both sides confirm the channel in the
  handshake, against a man in the middle on another channel) and
  extended key ID (a new pairwise key without a gap); only what is
  announced, nothing is missed
- the RSNE/RSNXE Override: the security offered to Wi-Fi 7 clients
  beside the RSN element for all others
- Interworking (access network type, Internet, venue, HESSID) and the
  Advertisement Protocol (ANQP …)
- the OWE transition partner

#### Remote ID

**Drones** that broadcast Remote ID over Wi-Fi (ASTM F3411, the
vendor element `FA:0B:BC` type 13 in their beacons, an SSID like
`RID-…`) are required by law to send it for anyone to read, the
pilot's position included. The sensor decodes the message pack:
aircraft type, status, position, altitudes (GNSS and barometric),
height above takeoff or ground, speed, heading and climb rate, the
pilot's position and altitude, the EU class and the self-ID text.
Of the serial number only the manufacturer code is kept (1581 is
DJI); the serial itself and the operator ID are not read. The
positions each have a [map] link to OpenStreetMap, marked with the
external-link icon. An emergency reported by the drone is a red note;
`drone` or `remote id` in the filter finds them.

#### Maker from the vendor elements

Many drivers add vendor specific elements (221) of their own to every
beacon, and the OUI in them tells whose they are. Only the elements
count: the vendor of the BSSID already stands beside the address and is
not repeated. These OUIs belong to the chip maker and show as *Chip*:

| OUI | Chip |
|-----|------|
| `00:90:4C` (Epigram), `00:10:18` | Broadcom |
| `8C:FD:F0`, `00:03:7F` (Atheros) | Qualcomm |
| `00:0C:43`, `00:0C:E7` | MediaTek |
| `00:E0:4C` | Realtek |
| `00:26:86` | Quantenna |
| `00:09:86` (Metalink) | MaxLinear/Lantiq |
| `00:50:43` | Marvell |
| `18:FE:34` | Espressif |
| `00:1C:51` | Celeno |
| `40:45:DA` | Unisoc (Spreadtrum) |
| `00:02:5B` | CSR (Qualcomm) |

- Any other OUI names the device maker, AVM or Ubiquiti for instance.
- A few OUIs came with a takeover and are shown under today's name:
  `00:0B:86` Aruba (HPE), `00:19:77` Aerohive (Extreme), `00:A0:F8`
  Extreme WiNG, `14:22:DB` eero (Amazon), `00:0F:7D` Xirrus (Cambium).
  DJI sends under `44:32:44`, ASCII "D2D", which has no registry entry.
- MikroTik (`00:0C:42`) counts only when the BSSID is MikroTik's too,
  DD-WRT sends that element as well. NeXT's `00:00:0F` and LVL7's
  `00:02:BC` (software, not the device) give no maker.
- Left out: the elements everybody sends, from Microsoft (WPA, WMM,
  WPS), the Wi-Fi Alliance and the IEEE; Broadcom's 256-QAM-in-2.4-GHz
  element (Epigram type 4) and its pre-802.11n HT elements, which other
  chips copy so that Broadcom clients understand them.
- Apple's Device IE (`00:A0:40` type 0) does not name the maker either:
  it is sent by accessories made for Apple devices, car head units with
  wireless CarPlay for instance. Its own fields are decoded instead —
  name, manufacturer and model, e.g. `My SEAT 4624`, `SEAT`, `SE3821` —
  and the manufacturer field shows top right as *Manufacturer: SEAT*.
- Apple's hotspot element (`00:17:F2` type 6) counts only beside a
  Broadcom element: some other phones copy it, so that Apple devices
  take them for a personal hotspot. Apple's other types always count.
  The copy beside a Qualcomm, MediaTek or Unisoc element, or an SSID
  starting with `ap_mishare_`, gives *Manufacturer: Xiaomi*.

Up to six vendor elements are kept per BSS, collected over beacons and
probe responses. An AP that sends none of its own shows nothing there;
the BSSID's OUI under the SSID is then all there is.

An AP whose Interworking element (107) gives venue group 10 shows
*Device: Vehicle* there as well. The venue type, such as *Bus* or
*Train*, is in the SECURITY section only: not every AP sets it, and
what is set is not always right.

#### Radio

**Standard row.** Beyond streams and width it adds, for a Wi-Fi 5 AP,
what VHT Capabilities say (256-QAM or not, MU-MIMO for Wave 2 or none
for Wave 1, then SU beamformer); for Wi-Fi 6 what HE Capabilities say
(1024-QAM, UL MU-MIMO, MU or SU beamformer, DCM) and a co-hosted BSS of
a Multiple BSSID group; for Wi-Fi 7 what EHT Capabilities say beyond
the streams: 4096-QAM, 320 MHz (6 GHz), restricted TWT, EPCS priority
access, SCS traffic description (left to the QoS Mgmt row when the
Wi-Fi Alliance element says it too).

**TWT row.** Target Wake Time from HE Capabilities (responder,
requester, broadcast, required by the AP per HE Operation) and the
broadcast schedules of the TWT element, every so many ms for so many,
restricted TWT for low latency.

**Basic rates** are listed in full, not just the lowest one. Every
station has to support all of them to associate, and the lowest is
what beacons and management frames are sent at — so a BSS still
carrying 1 and 2 Mbit/s occupies the channel far longer per frame than
one starting at 6. The anomaly hint only fires at 2 Mbit/s and below;
the list shows what the whole set looks like.

<a id="bss-colour"></a>**BSS colour** comes from HE Operation. It lets
stations tell their own BSS's frames from others' on the channel and
so allows spatial reuse. An 802.11ax AP switches its colour when it
notices another BSS on the channel using the same one (a collision,
an amber note), and announces the new colour over a few beacons (BSS
Color Change Announcement); the tooltip shows the switch and how many
were seen, two or more are a blue note. Colour 0 is no colour: the
tooltip shows *0 (none)*, spatial reuse stays off, a blue note says
so, and it is never a collision.

**Spatial reuse** (AIRTIME, ext 39, Wi-Fi 6) says how far the AP lets
its clients ignore other BSSs: a frame of another colour heard below
the OBSS PD level may be taken for noise and sent over at lower power.
The row gives that level for other BSSs (up to −62 dBm without an
offset, or *off*), the spatial reuse group (the BSSs of one operator)
with its own range, its colours, those heard on the channel with their
names, and the number of partial BSSIDs, and whether PSR is allowed.

**Ad-hoc networks (IBSS)** have no access point: their stations take
turns sending the beacon, all with the same BSSID, and the capability
field says IBSS instead of ESS. In practice they are mostly the setup
mode of a device such as a printer, older displays and cameras, or
mesh nodes that run batman-adv over ad-hoc. The tooltip's *Ad-hoc*
line adds the ATIM window from the IBSS Parameter Set (element 6): how
long the stations stay awake after a beacon to announce buffered
frames, 0 when none of them sleeps. The filter finds them with `ibss`
or `adhoc`.

Every member sends from its own address, and one BSSID can be in use
on several channels at once: Open Mesh's APs run their backbone as the
cell `02:CA:FE:CA:CA:40`, an MR900 on 11 and 44, an A60 on 11, another
on 1, three cells in truth. The members are equals, none leads the
cell, so the row shows the beacons of the member this sensor hears
best: another takes its place when it arrives 6 dB stronger or the
shown one has not been heard for 30 s. A sensor elsewhere may show
another member. The *Channel* column adds the channels of
the others, `11 (+1, 44)`, and the tooltip's *Members* lists each with
channel, signal and when it was heard last. Configuration changes,
restarts and beacon gaps are not tracked for an IBSS: another member
shown, or its clock, is no change. The pcap link takes the frames
that carry the BSSID in Addr3, from every member.

**NAN clusters.** Beacons of NAN (Wi-Fi Aware) clusters, sent from a
cluster ID `50:6F:9A:01:xx:xx` by phones for Nearby Share and the like,
are listed as *NAN cluster (Wi-Fi Aware)* instead of a hidden network.
Their tooltip has a NAN line from the NAN element: the sender's master
preference and random factor, and how many hops away the cluster's
anchor master is (*is the anchor master* when it is the sender itself).
Every device in the cluster beacons under the cluster ID, each from its
own address, with sync beacons (512 TU, time units of 1.024 ms) and
discovery beacons (100 TU), often on channel 6 and 149 both. Channel,
standard and interval therefore alternate by design: a cluster gets no
configuration changes, but it keeps beacon versions under its ID
(*Beacons* tab), so changed elements can still be compared; each
version's sender is in the frame. Neither the beacon interval nor the
ranks in the NAN element (master preference, random factor, anchor
master, hops), which change by themselves, make a version.

**Not an access point.** A device that beacons without being an AP, an
Xbox's link to its controllers or a Wi-Fi Direct device waiting to be
found (SSID `DIRECT-`, not yet a group), shows *Wi-Fi Direct* or *Xbox
Wireless* as its security instead of WEP and gets a blue *Not an
access point* note in place of the notes about an AP's hidden SSID,
basic rates, Country element and old standard.

#### Roaming: 11k and 11v

`11k` and `11v` in the table only say that the elements are there. The
ROAMING section of the details spells out what is behind them:

- **11k** — the bits of the RM Enabled Capabilities
  element (70): link measurement, neighbor report, beacon passive,
  active and table mode, channel load, noise histogram, statistics,
  LCI, RCPI, RSNI and the rest of 802.11-2020 table 9-191. Beacon
  report support is what an AP or controller needs to ask a client
  which APs it hears, and neighbor report is what lets the client ask
  the AP in return.
- **11v** — the WNM features picked from Extended Capabilities (127): BSS
  transition management, WNM sleep, TIM broadcast, proxy ARP, FMS, TFS,
  DMS, WNM notification, plus FTM responder and initiator. BSS
  transition management is the one that matters for steering: without
  it, an AP cannot ask a client to move. It is not to be confused with
  beacon table measurement, which is a beacon report mode in the 11k
  line.
- **11r** — the Mobility Domain ID and whether FT also goes over the
  DS. The ID is a field of two octets: Wireshark reads them as a number,
  0x2B4A, hostapd's `mobility_domain` takes them in the order sent,
  `4a2b`; the tooltip gives both, the filter finds a domain by either,
  `mdid:4a2b` or `mdid:2b4a`.

The same lines appear in the station tooltip, read from the client's
requests.

#### Fine Timing Measurement

A station measures its distance to an AP (802.11mc) from the time FTM
frames take, for positioning indoors (Wi-Fi RTT on Android). FTM
responder and initiator in the 11v line only say that a device can;
the FTM section appears once the sensor has seen the frames themselves,
Public Action frames sent to and from the BSSID: the requests and the
stations ranging, the FTM frames the AP sent, the parameters it granted
(frames per burst, bursts, period, ASAP, format and bandwidth), and the
position (LCI: latitude, longitude, altitude or floor) and address
(Location Civic) it gives a station that asks for them; both have a
[map] link to OpenStreetMap, the address searched by street, city and
country. That is what was configured on the AP, and any station can ask
for it, which a blue note points out. The station tooltip has the same
from the other side: which responders it ranges with, how often,
whether it asked for position or address. `ranging` in the filter
finds BSSs and stations with FTM frames seen, `ftm responder` those
that only announce it. (Decoded from the standard, not yet from frames
of a real responder.)

The ESP32-C5 receives 20 MHz frames only, so it sees part of the
ranging at most. Ranging likes 80 MHz or more, as a wider channel
times more precisely: the FTM frames of a burst go out in the format
and bandwidth agreed, 80 MHz VHT for instance, and 802.11az and
802.11bk (up to 320 MHz) measure with wide frames anyway. The sensor
sees the requests and whatever is sent in 20 MHz and misses the rest.
Position and address come in the AP's FTM frames, so LCI and Location
Civic may well never be captured at all.

#### Multi-link (Wi-Fi 7)

An 802.11be AP can run several links — 2.4, 5 and 6 GHz — as one
logical device, the AP MLD. Each link has its own BSSID; an MLD address
ties them together. The AP announces this in the Basic Multi-Link
element (255/107) of every beacon, and `MLO` in the Capabilities column
marks it. The tooltip shows the detail, here for the 5 GHz link of an
OpenWrt AP MLD with links on 2.4, 5 and 6 GHz:

![Multi-link AP](images/15-mlo-ap.png)

- **MLD links** are all BSSIDs heard with the same MLD address, sorted
  by link ID, plus 6 GHz BSSs one of them announces under the same SSID
  in its Reduced Neighbor Report, marked *announced only*: see
  [6 GHz](sweep.md#6-ghz). The sensor cannot hear 6 GHz, but a
  multi-link station that asks with a Multi-Link probe request, or
  associates for several links, gets the whole description of the
  6 GHz link in the probe or association response on 2.4 or 5 GHz.
  The sensor reads it from there: width and centre from the link's own
  EHT or HE Operation (which may say 320 MHz where the RNR's class says
  160), BSS Load, Tx power envelope, country and beacon interval. The
  6 GHz row then says where it came from and how long ago instead of
  *announced only*, and the 6 GHz list's tooltip has it under LINK
  PROFILE.
- **Up to n links at once** is the Maximum Number Of Simultaneous Links
  field plus one; the field counts one less.
- **EML** is the enhanced multi-link mode: EMLSR (one radio listening on
  several links and switching to one for the exchange) with padding and
  transition delay, EMLMR (several radios) with its delay, and the
  transition timeout.
- **MLD** lists TID-to-link mapping negotiation (not supported, all TIDs
  to one link set, or per TID), SRS, AAR, link reconfiguration and
  aligned TWT, and an NSTR mobile AP MLD (AP MLD Type Indication): an
  AP that cannot send on one link while receiving on the other,
  typically a phone's hotspot, with beacons on its primary link only.
- **TTLM** is the TID-to-link mapping the AP MLD advertises: which
  links the traffic identifiers are on, the links left out named as
  off, from when (switch time against the beacon's clock) and for how
  long (expected duration); or the return to the default mapping.

An AP removing a link sends a Reconfiguration Multi-Link element beside
the Basic one, a blue note. The station side is under
[Stations](stations.md#multi-link-stations).

#### Power

The POWER section keeps the figures on one line as long as they need
no reading:
`Country DE · TPE 23 dBm · power constraint 3 dB · TPC 12 dBm`. The power constraint (element 32) is how many dB the AP
keeps below the limit of its Country element; the TPC report
(element 35) is the power the beacon actually went out with, the most
direct sign of what the AP is set to.

**Tx power envelope** is the Transmit Power Envelope element (195): the
highest power the AP allows on its channel, and with it the limit its
clients are held to. It comes in four kinds — local or regulatory-client
limit, each either as EIRP (the power radiated, the antenna's gain
included) per channel width (20, 40, 80, 160, 320 MHz) or as PSD (power
spectral density, per MHz) per 20 MHz subchannel, the form 6 GHz uses.
An AP can send more than one. A plain EIRP that is the same for every
width and at least 18 dBm is shown as `TPE 23 dBm` on that line;
anything else gets an Envelope row of its own, up to two, in the details
(POWER):

```
Envelope   local EIRP 20 MHz 23 dBm, 40 MHz 20 dBm, 80 MHz 17 dBm
Envelope   regulatory client PSD 11 dBm/MHz on all 4 subchannels
```

A PSD subchannel the AP forbids is shown as `off`, one without a limit
as `no limit`. Category 1, which addresses subordinate devices in
6 GHz, is marked as such. An envelope or a TPC report below 18 dBm is
an amber note.

#### Load

**The station count comes twice.** One figure is what the AP reports in
its BSS Load element, the other is how many stations this sensor has
actually seen frames from on that BSS. They answer different questions
and routinely disagree: the AP knows all of its clients, the sensor only
those within its own range and only on the channels it visits, so its
number is normally the lower one. An AP that reports no BSS Load at all
leaves only the observed count.

**How long and on average.** While the AP's utilisation is at 40 % or
more, the amber mark of the hatch, the line says for how long, e.g.
*(≥ 40 % for 3 min 20 s)*, amber, red from 70 %. Going on into red does
not start it anew, and a dip under 40 % ends it only after 30 s, since
the value jumps from beacon to beacon. After it comes the *load average*
as on Linux, the utilisation averaged over 1, 5 and 15 min: *load
average 45, 38, 30 %* is a load on the rise. The sensor counts both
itself, open page or not, from the first beacon it heard with the
element; a BSS that drops the element starts anew.

**Extended BSS Load** (element 193, from VHT on) is the *Extended* row
in the details (AIRTIME): MU-MIMO capable stations, how often spatial streams go unused and
how busy the secondary 20, 40 and 80 MHz channels were — the part of a
wide channel the primary-channel utilisation does not see, and what
the [airtime hatch](#reported-airtime-hatch) draws. Secondary channels
are listed only as far as the BSS is wide. Many APs send the element
with every field zero; then the row is left out.

**ERP** (element 42, 2.4 GHz) gets a row once it says more than
"802.11g": `802.11b station present`, `protection on`, `long preamble`.
Either of the first two is an amber note. Broadcom APs send the same
content a second time as element 47, the number from the 802.11g
draft; that one is passed over.

**HT protection** is the mode from the HT Operation element: none,
non-member (legacy devices on the channel outside the BSS), 20 MHz (an
HT client limited to 20 MHz in a 20/40 BSS) or non-HT mixed (a client
without HT associated), with *OBSS non-HT stations present* when the
AP says so. Non-member and non-HT mixed are a blue note.

**WMM** lists the EDCA parameters the AP gives its clients, voice
first: AIFSN, contention window and TXOP limit per access category,
and U-APSD when offered. What the AP uses itself is not in the beacon.
Usual are VO 2, 3–7; VI 2, 7–15; BE 3, 15–1023; BK 7, 15–1023. An
AIFSN below 2, or best effort or background as aggressive as voice,
is an amber note.

#### Time

**Up** is the beacon timestamp: the AP's microsecond timer, which runs
from when the BSS started, normally when the AP booted. When it goes
back, the AP or at least its radio restarted; in the last hour that is
a blue note. Some APs start the timer elsewhere; beyond three years it
is not taken for an uptime.

The AP's clock comes from its Time Advertisement (element 69), with how
far it is from the sensor's, `+15 s against the sensor`, plus the POSIX
time zone of element 98 (`CET-1CEST,M3.5.0,M10.5.0/3`). A sensor
without NTP or a browser sets its own clock from these, see
[Installation](install.md). Some APs send the time zone only in probe
responses; the last one heard is kept.

#### Security

Security covers WEP, WPA, WPA2, WPA3, OWE and OSEN. OSEN is the
Hotspot 2.0 onboarding network, carried in a WFA vendor element rather
than in RSN.

**Enhanced Open** is deployed as a pair of BSSs: an open one that legacy
clients can still use, and an OWE one that does not broadcast its name.
Each beacon names its partner in the OWE Transition element, so the
hidden half can be shown under its real name — which is the only way to
learn it. That source comes from a beacon of the same AP rather than
from station traffic, so it outranks a probe-derived guess and is
labelled separately in the tooltip.

---

## IE catalog

The pink `?` in the notes column of the network table marks elements
the firmware does not know yet (see [Anomaly hints](anomalies.md#anomaly-hints)).
Those marks belong to the networks the table holds, and a network
leaves the table some time after it was last heard, its marks with it.
To find out what the firmware still misses out in the field, the
**IE catalog** view keeps a catalog across reboots. Switch on
*Record, kept across reboots*, put the sensor in a backpack with a
power bank and walk or drive around; it needs no network. Fast sweep
over all channels is the setting to use, beacons are only heard on the
channel being swept, probe requests of stations on any.

![IE catalog](images/17-ie-catalog.png)

Every beacon, probe response, probe request and (re)association request
is searched for

- elements the firmware does not know (the same list the pink marks
  use),
- vendor specific elements it neither decodes nor has gone through
  yet (see *What this sensor reads* below),
- AKM and cipher suites it has no name for, in RSN and WPA elements.

Such a frame with the Protected bit set is skipped, here and in the
network table: these frames are never encrypted, so one with the bit is
something else in their shape (a ZTE device sends "beacons" of
ciphertext), and its bytes would read as elements of random numbers.

Each finding is one row: type; number (element number, `ext 12` for
an extension, the OUI for vendor elements and suites); the OUI's
owner; subtype (vendor type or suite number); its Wireshark name where
known, e.g. `RSNE Override` for `50:6F:9A` type 41; the frame types it
came in, a counter, first and last sighting, one example — sender and
SSID —, the channel it was heard on and the number of stored frames.
The element's bytes are in the pcap. Up to 256 rows. A click on a
column head sorts by it, a second click reverses the order, as in the
other tables. The default is by element number; *First seen* puts what
turned up last on top. The choice is kept in the browser.

Below the table, *What this sensor reads* (closed at first) lists the
other side: the elements decoded and shown, those decoded only in part
and therefore still catalogued, those recognised but deliberately not
shown (Power Capability, QoS Capability …), the vendor elements decoded, the vendor
elements gone through by hand whose content is not shown, and the AKM
and cipher suites that have a name. A vendor element is listed by OUI
and type with its name, or, where no name is published, as
proprietary to the maker of the OUI (*Apple proprietary*): a new type
of a known OUI, or a new OUI, still goes into the catalog. The OUI of
every vendor element names maker or chip under *BEST GUESS* either way.
The firmware sends these lists with the catalog, so they always match
the firmware running.

The first three frames of each sender carrying a finding go into a
pcap file of up to 1 MB, for up to ten senders per row, so a second
or third device with the same element brings samples of its own; the
*Example* column says how many more senders there were. The pcap link
at the end of a row downloads every stored frame that carries that
element; *Download all frames* gets the whole file. Worth opening in
Wireshark before writing a parser.

Nothing is catalogued from a frame with a known element of a length
the standard does not allow (element 72 with 8 octets instead of 1,
say) or with a second SSID element, not even what comes before it:
the device uses the numbers its own way, or the frame is garbage that
passed the FCS check, and where it starts cannot be told.

After a firmware update, the first start removes the rows of what is
decoded now or passed over since, and of frames that no longer count, with the frames stored only for them; the event log says
how much went. This cannot be undone, so *Download all frames* first
if the old frames matter.

New rows are saved within five seconds, counters every five minutes,
so a power cut costs at most the last counts. Times are real once the
sensor has a clock — NTP, the browser, or an AP's Time Advertisement;
before that a time is shown as `boot 3, +2 min 10 s`. The boot counter
is kept in NVS; the settings page shows the current boot under Sensor
and the catalog state under Capture.
