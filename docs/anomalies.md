# Anomaly hints and the bell

What the sensor finds notable about a network, by colour, and the
configuration changes it keeps track of. Where the values come from is
under [Wi-Fi views](wifi-views.md).

## Anomaly hints

Everything notable about a BSS lives in the tooltip rather than in a
column of its own, with the notes column between Age and pcap carrying
the count: `?` pink, `%` blue, `!` amber, `✕` red, always in that order,
repeated per finding and capped at four with a `+`. The column sorts by
weight, one red above any number of amber, one amber above any number of
blue, one blue above any number of pink. In the tooltip the notes come
in the same order: red first, then amber, blue, and pink last, and so do
the sections below. A note that goes by frames other than the BSS's
own beacon ends in a *[pcap]* link to them, while the buffers still
hold them: the other BSS of a colour collision or of an SSID with
stronger security, the probe responses with timestamp 0, the RNR and
the description of a 6 GHz link, both sides of a nontransmitted BSSID
named by two addresses; for a station the AP's rejecting responses and
its own (re)association requests. A configuration change adds a `Δ`, see
[Configuration changes and the
bell](#configuration-changes-and-the-bell).

![Tooltip with hints](images/08-network-tooltip.png)

### Red — worth fixing

- timestamp 0 in every probe response, at least three and none with a
  time, while the beacons carry the AP's timer: 802.11 has the TSF
  timer in that field in probe responses as well, and some OpenWrt APs
  leave it empty. Such a 0 is no restart and no uptime; the filter
  finds them with `probetsf0`
- two devices sending as one BSSID: every device has its own beacon
  timer, and copying a MAC address does not copy it. Two timers taking
  turns under one BSSID mean a second device: a cloned MAC address, an
  evil twin, or two APs set to the same BSSID. An AP's restart is no
  twin. It also goes to the bell, as *two clocks*
  ([how it is told](internals.md#two-clocks-behind-one-bssid))
- weaker security than the other BSSs of the same SSID on other
  devices, where at least two of them agree, two thirds of them: WPA2
  where they run WPA2-EAP, WPA2 where they run WPA2/WPA3. A client
  looking for the network may log in here: an evil twin with its own
  BSSID, or an AP left behind with an old setting. Maker and model are
  not compared, networks are built from mixed hardware
- an AP refusing new associations through MBO (*Association
  Disallowed*, with the reason, e.g. maximum number of stations
  reached)
- an emergency reported by a drone
- WEP; with no SSID it may as well be the proprietary link of a device
  that is no AP
- TKIP
- SAE without PSK alongside it and PMF not required. In transition mode
  (SAE beside PSK) PMF cannot be required, since the PSK clients the
  mode exists for cannot do it, so MFPR = 0 is correct there and not
  flagged
- SAE while PMF is not even supported (neither this nor the one above
  for an 802.11s mesh point: WPA3 mandates PMF for access points, a
  mesh secures its peering with SAE and AMPE and wpa_supplicant leaves
  PMF off there by default; that is a blue note instead)
- 40 MHz Intolerant set by a BSS that runs 40 MHz in 2.4 GHz itself: it
  pushes every neighbour down to 20 MHz and keeps the width (without
  the 40 MHz the bit alone stays amber)
- WPS with a PIN method and AP Setup Locked not set
- WPS state "not configured"

### Amber — odd but harmless

*Security*

- Wi-Fi 7 without SAE-EXT-KEY, GCMP-256 or beacon protection, on a
  PSK or SAE network: Wi-Fi 7 asks for WPA3 with all three, and many
  Wi-Fi 7 clients connect as Wi-Fi 6 on one link without them, no
  multi-link. The RSNE Override and Override 2 count, together, it is
  where many APs offer them; OpenWrt puts SAE-EXT-KEY into Override 2
  for multi-link
- hidden SSID: it protects nothing, every client that joins sends the
  name in clear and keeps probing for it wherever it goes (not for a
  mesh, a NAN cluster or the hidden OWE half of a transition pair)
- WPS present, with the config methods it offers
- WPA3 transition mode
- pre-authentication announced without an 802.1X AKM: it runs 802.1X
  ahead of a roam, so with PSK or SAE alone it does nothing
- a cipher or AKM suite under an OUI that does not belong in its
  element (00-00-00-00 anywhere, 00-0F-AC in the WPA element,
  00-50-F2 in the RSN element): a firmware fault of the AP, seen in
  the WPA element of cable routers; the filter finds *broken suite*
- an open network without OWE: everything in clear; the note advises
  OWE (Enhanced Open), with an open transition network beside it for
  older clients if need be. Not for the open half of an OWE pair or a
  mesh
- a Wi-Fi Direct group bridged to the infrastructure network (cross
  connection)

*Radio and PHY*

- a 6 GHz BSS not as announced: once a multi-link probe or
  association response describes it in full, its channel, width,
  SSID and short SSID are checked against the RNR of every AP that
  announces it. A primary channel other than the RNR's, an operating
  class wider than the BSS (its EHT width where there is EHT; 135,
  80+80, counts as 160; a narrower class is allowed, 802.11be-2024
  11.49), a short SSID that is not the CRC-32 of its SSID, or
  a Same SSID flag that does not fit the announcing AP's SSID each
  give a note: stations that scan 6 GHz by the RNR look on the wrong
  channel, expect the wrong width or pass the BSS by
- a 320 MHz 6 GHz BSS announced with operating class 137: allowed,
  but 802.11be-2024 (11.49, NOTE 2) recommends one of 131–134,
  which stations of earlier revisions know; a blue note
- BSS colour collision: another device's BSS on the same channel uses
  the same colour (BSSs of one device and colour 0 do not count), see
  [BSS colour](wifi-views.md#bss-colour); `collision` in the filter, the bell has a
  switch as *BSS colour*

  ![A colour collision with another AP on channel 36](images/31-colour-collision.png)

- 40 MHz in 2.4 GHz
- VHT elements in a 2.4 GHz beacon (a vendor extension for 256-QAM, not
  802.11ac), or the same wrapped in Broadcom's vendor element (00:90:4C
  type 4); in a Wi-Fi 6 BSS only for older Broadcom clients, HE brings
  256-QAM in 2.4 GHz anyway
- HT Greenfield announced
- 40 MHz Intolerant
- a 2.4 GHz channel in neither 1, 6, 11 nor 1, 5, 9, 13 (2, 3, 4, 7,
  8, 10, 12): it overlaps the networks on both sides, which cannot
  share the airtime with it
- a 5 GHz beacon naming another channel than the one it is heard on
  (radios with a frequency converter, or set up by hand): once eight
  beacons in a row came on the same other channel, the network is shown
  there and the note names both; a change of the announced channel is
  still listed under Changes
- a 6 GHz link whose change count (RNR) rose at least three times
  within the last hour: each rise is a critical update of that link's
  beacon, which multi-link clients read again. The 2.4 and 5 GHz
  beacons do not say which element changed; two
  [Discovery](sweep.md#6-ghz) answers after a rise do. Some APs for
  instance add and drop their MU EDCA Parameter Set on 6 GHz and change
  its timer, several times a minute
- beacon interval other than 100 TU (time units of 1.024 ms, so about
  102 ms)
- no Country element
- DTIM period above 3 (every how many beacons the AP sends buffered
  broadcasts): broadcast and multicast wait that many beacon intervals
  for stations in power save, so ARP, mDNS and the like answer late; the
  filter finds a period with `dtim:3`, `dtim:10` … - beacons faster than
  their interval: of at least ten gaps between two beacons heard back to
  back on the BSS's own channel, more than a fifth under half an
  interval. A late beacon makes the next one early, but hardly ever that
  early; many such gaps mean a second sender under the BSSID, a cloned
  address or software sending beacons of its own beside the AP (an ESP32
  using `esp_wifi_80211_tx()` beside its SoftAP). AIRTIME in the details then shows the
  gaps and the shortest, the filter finds them with `fastbeacons` - Tx
  power envelope below 18 dBm EIRP (the power radiated) at 20 MHz: it
  binds the clients, and usually the AP runs at reduced power as well;
  an AP that lowers only its own power and leaves the envelope alone
  does not show up here. See [Power](wifi-views.md#power) - TPC report
  below 18 dBm, see [Power](wifi-views.md#power) - admission control
  required (WMM ACM bit) for a class: clients without ADDTS fall back to
  a lower class there - multi-link split: one device (BSSIDs alike but
  for the locally administered bit, or within a block of sixteen) runs
  several bands, each as an AP MLD of its own with a single link, where
  one AP MLD with a link per band was meant. The links of one AP MLD
  share SSID and security, so separate names per band, or WPA2 on one
  band and WPA3 on another, keep them apart; the note says which of the
  two it is. Clients then get no multi-link across the bands. Only for
  MLDs that each name themselves link 0 and sit on different bands: a
  guest network beside the main one on the same radio is an MLD of its
  own by design, and a link 1 has a link 0 somewhere that is just not
  heard. A lone AP MLD with one link is not flagged either, its other
  link may be on a channel that is not swept.

*Rates and legacy*

- lowest basic rate at or below 2 Mbit/s: 802.11b rates, with the
  advice to switch 802.11b off unless 802.11b devices still need it
- no rate marked basic: the BSS requires nothing of its clients,
  control frames fall back to the PHY's mandatory rates and the AP
  picks the beacon rate itself
- ERP protection on: OFDM frames go out behind RTS/CTS or CTS-to-self,
  for an 802.11b station of the AP's own or one in an overlapping BSS
- 802.11b station associated (ERP Non-ERP Present) without protection:
  its DSSS frames at 1 to 11 Mbit/s still take a lot of airtime
- no 802.11n (802.11b, a or g alone): old rates that take more airtime
  from everyone; the note advises replacing the device

*Consistency across an SSID*

- compared with the other BSSs of its SSID on other devices (two of
  them at least, two thirds agreeing): PMF not required where they
  require it, the Country element missing or other than theirs, or
  another mobility domain than theirs with 802.11r — fast transition
  works within one domain only, so a station roaming between them logs
  in anew (see [Roaming](wifi-views.md#roaming-11k-and-11v))

- WMM parameters off the standard: an AIFSN below 2, which a client
  may not use, or best effort or background contending as hard as
  voice (AIFSN and CWmin no higher). The values are the clients', for
  their uplink; since all stations on a channel share the medium they
  take airtime from the neighbours too. AIRTIME lists them as *WMM*

### Blue — state of the air

- switched off on a schedule, it seems: of its last four absences (not
  heard 5 min or longer while its channel was in the sweep), two or
  more on different days began and ended at the same time of day,
  within 15 min; a time plan on the AP or a timer on its power. The
  absences themselves are under TIME in the tooltip, in the sensor's
  local time
- position or address given in FTM frames, see
  [Fine Timing Measurement](wifi-views.md#fine-timing-measurement)
- a multi-link AP removing a link (Reconfiguration Multi-Link element),
  with the beacons left and about how long that is; the bell notes the
  announcement, not the countdown
- part of the channel left out (preamble puncturing): the 20 MHz
  subchannels a Wi-Fi 7 BSS does not use, after radar on a DFS
  channel, interference there, or dynamically while other BSSs load
  that subchannel; `punctured` in the filter
- a wireless camera kit (an AltoBeam chip, a Xiongmai recorder; its
  element under the unregistered OUI 30:FF:83): a camera's link to
  its recorder, "signal 63", or the recorder's model and whether it
  takes new cameras; DEVICE has it as *Camera kit*, the
  filter finds them with `camera`
- Channel Switch Announcement, with target channel and beacons
  remaining, the width after it (Wide Bandwidth Channel Switch, alone or
  in the Channel Switch Wrapper), a new country and, from the Max
  Channel Switch Time, how long the AP is off the air at most
  (*97 TU (99 ms)* from a Ruckus AP moving from 1 to 6). Mode 1, the stations
  stop sending until the switch, points to radar; the same width and
  centre as now only move the primary channel, the AP's own choice. An
  AP sends it only in the last few beacons before it moves, so it is
  easy to miss
- DFS channel under ETSI rules
- a multi-link AP that switches links off by an advertised
  TID-to-link mapping (ext 109), in effect with the time left or
  announced with the time to the switch and its duration: its clients
  get no traffic there. Meant for saving power, maintenance or taking
  load off a link; the 6 GHz list marks such a link *off (TTLM)*
- HT protection on (HT Operation): non-HT mixed, a client without HT
  (11a/b/g) is associated, or non-member, legacy devices on the
  channel outside the BSS. Frames go behind RTS/CTS or CTS-to-self,
  which costs airtime; CAPABILITIES has the mode as *HT protection*
- BSS colour 0 (no colour), see [BSS colour](wifi-views.md#bss-colour)
- BSS colour switched more than once: another BSS on the channel keeps picking the same colour
- AP restarted in the last hour (beacon timestamp went back)
- not an access point, see [Radio](wifi-views.md#radio)
- a Country element other than the one more than half of the networks
  in range announce (at least five with a Country element): an AP set
  up for another regulatory domain, bought abroad or left at a
  default; its clients take that domain's channels and power limits
- the same SSID with other security on another BSSID of the same
  device (FRITZ!Boxes: WPA2 in 2.4 GHz, WPA2/WPA3 in 5 GHz): a client
  changing band changes between PSK and SAE and logs in anew; not
  where the multi-link split note already says so
- several Country elements from one device (DE on its 2.4 GHz radio, US
  on 5 GHz): implausible, one radio has its region set wrong. Another
  country on other devices of the same SSID is the amber note below
- a WPA element without an AKM (00-50-F2-00) beside an SAE RSN
  element: no station can log in over it, so it does not turn the
  network into WPA2/WPA3 either; the filter finds *wpa element without
  akm*

### Pink — not understood by this sensor

- an element the firmware does not know (the
  [catalog](wifi-views.md#ie-catalog) keeps them across reboots),
  named by Wireshark's element
  table, with the frame types it came in — an AP may send one only in
  its probe responses and not in its beacons:
  `Unknown element 68 BSS AC Access Delay (probe response)`

The firmware keeps a list of the elements it decodes and of those it
deliberately passes over (power capability, MU EDCA, the CF Parameter
Set of old Linksys APs, the empty Neighbor Report some FRITZ!Boxes put
into probe responses and the like); anything else is recorded, up to six
per BSS. The note follows the catalog's rules for broken frames: nothing
from a frame with an element of a length the standard does not allow or
a second SSID. A beacon or probe response like that is broken past the
FCS check (the frame's checksum) and not read at all, so it leaves no
note the catalog has no row for, nor a change of configuration. A
station's frames are still read, some devices put content of their own
under standard numbers. Vendor specific elements are proprietary by
definition and not counted. A pink mark is not a fault of the AP — it
means the sensor has met something it cannot show yet, and the frame is
worth a look in Wireshark and worth reporting. Stations get the same
pink lines in their tooltip, read from their probe and association
requests.

## Configuration changes and the bell

What a beacon says about the following is the AP's configuration; it
should stay as it is while the BSS runs:

- the SSID, also hidden or not
- channel, width, standard, spatial streams, the basic rates, beacon
  interval, country
- security (label, AKM, ciphers, PMF, pre-authentication), the RSNE
  Override (and Override 2) with its AKM, cipher, PMF and SAE H2E
- 802.11k/v/r with the mobility domain and FT over the DS
- WPS (on or off, state, AP Setup Locked, methods)
- the BSS colour, the DTIM period
- Wi-Fi 7: the subchannels it punctures, the links it announces to
  remove, its broadcast TWT schedule, whether it requires TWT, the MLD
  address and links
- power (Power Constraint, Transmit Power Envelope)
- MBO's *association disallowed*, OWE transition and its partner,
  Hotspot 2.0, Interworking with its network type
- WMM admission control, 40 MHz Intolerant
- the 6 GHz links of the MLD in the RNR: a new BSS Parameters Change
  Count (*6 GHz link 2 parameters, change count 3 → 4*), which the AP raises
  on every critical update of that link, and links marked disabled.
  The sensor does not hear 6 GHz; what changed, a new Discovery tells
- the advertised TID-to-link mapping in effect: the links the AP MLD
  keeps its traffic on (*TID-to-link mapping - → links 0, 1*); one
  announced for later counts once it is in effect
- a mesh point's gate, peering and authentication settings

Load, stations, signal, buffered traffic and the clock are not: they
change all the time and are left out.

When the configuration changes, the notes column gets a `Δ` after the
other markers, without a colour: a change is neither good nor bad, a
channel can move after radar on a DFS channel, a colour after a
collision, punctured subchannels with the load. The tooltip's CHANGES
section lists them with the old value struck through, e.g. *channel
~~36~~ → 52*, and the AP's restarts seen in its beacon timestamp with
the uptime they ended. Only beacons are compared, probe responses carry
more, and a new state counts once two beacons agree on it. `changed`
in the filter finds them all.

**Flapping.** A BSS that goes back to its previous state within ten
minutes is *flapping*: one entry names the fields and counts the
switches, updated while it goes on, instead of every field twice per
switch; names that do not fit end in …. Switching an AP's configuration
over (`wifi reload` on OpenWrt) often gives one: for a moment its
beacons lack HT and VHT or show another security. Some APs do that on
purpose, sending two kinds of beacon, and an AP that punctures
dynamically does it all day; *mute* keeps them out of the bell.

![CHANGES in the tooltip](images/25-changes-tooltip.png)

The **bell** next to the snapshot button collects the changes of all
BSSs:

- **What it holds:** the last 64 changes since the sensor started, also
  of networks that have left the table since, newest first (a flapping
  entry moves up when it counts on); the time itself on hovering over
  "… ago", e.g. *9:43:27 18.10.2026*.
- **Unread count:** its number counts the entries not looked at yet in
  this browser and follows on its own while the page is open; opening
  the list, which scrolls, marks them read.
- **Merged entries:** what one BSS changed at once, a new security
  setting with its AKM, PMF and ciphers for instance, is one entry and
  counts once, and so is the same change of several BSSIDs of one
  device at once, a radio sending three SSIDs that switches its BSS
  colour for instance: their SSIDs in the title, the first BSSID and
  how many more, *mute* for all of them.
- **Click to filter:** a click on an entry filters the network table to
  its BSSID.
- **Mute:** *mute* next to an entry, or the checkbox *notify about
  changes* in the title line of the BSS's CHANGES section (click the
  row to keep the tooltip open), keeps a BSS that changes by design out
  of the bell. Its changes are still recorded and shown in the tooltip,
  its `Δ` turns dim, and the list ends with the BSSs not notified, each
  with *unmute*. The choice is kept on the sensor, for every viewer and
  across restarts, up to 16 BSSs.
- **New firmware:** when a newer release for this sensor is out (see
  [New firmware from GitHub](install.md#updates)), an entry *New
  firmware vX* is pinned above the changes as long as the sensor runs
  an older one. It counts once until the list is opened; a click on it
  opens Settings, *Sensor*, where the update button is green.

![The bell's list](images/24-bell.png)

A **snapshot** keeps the bell's list with the networks. Looking at it
later the bell shows the list as it was, times counted back from the
moment it was taken, without a count of unread ones, without *mute*,
and marking nothing read.
