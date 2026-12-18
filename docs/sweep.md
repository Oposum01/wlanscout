# Sweep and reception

## The sweep

41 channels are in the plan: 1–13 in 2.4 GHz and 36–177 in 5 GHz, up to
UNII-4 (169–177), which is untested, see below. 33 of
them are selected at startup, each gets 120 ms, which makes a full sweep
just under four seconds.

The selection is grouped by band. For 5 GHz that means the UNII blocks,
because the regulatory rules — and with them how worthwhile a group is
— change exactly at those edges. 2.4 GHz has no such subdivision; it is
one ISM band, and UNII is a 5 GHz naming scheme only.

| Band | Group | Channels | Selected by default |
|------|-------|----------|---------------------|
| 2.4 GHz | ISM | 1–13 | yes |
| 5 GHz | UNII-1 / UNII-2A | 36–64 | yes |
| 5 GHz | UNII-2C | 100–144 | yes |
| 5 GHz | UNII-3 | 149–165 | no |
| 5 GHz | UNII-4 | 169–177 | no |
| 6 GHz | UNII-5 to UNII-8 | — | no, the ESP32-C5 radio cannot tune there, see [6 GHz](#6-ghz) |

UNII-3 and UNII-4 are outside the channel plan an ordinary WLAN device
may transmit on in Europe — which is why a transmitter stops at 144.
That rule is about transmitting, and this device only listens. The
driver tunes all of them with the country set to DE. They stay
unselected because eight extra dwells lengthen every sweep by about a
second, which is a poor trade when most sites have nothing there.

- **UNII-3 works.** An AP was received and decoded on channel 153. In
  Germany 5755–5875 MHz is also open to commercial fixed links (BFWA),
  so a strong directional carrier up there is more likely a provider's
  link than a rogue AP.
- **UNII-4 is untested.** The driver accepts 169, 173 and 177, but
  nothing has been received there yet, and tuning is not the same as
  the RF path working. **If you have something that transmits up
  there, please try it and report back.**

The **Scan channels** panel that holds this selection starts collapsed.
It is set once and then rarely touched, while the graphs below it are
what people look at; click the heading to open it. The state is
remembered, so if you leave it open it comes back open.

**Save as default** stores the ticked channels as the default channel
plan (`defmask` in NVS), **Load default** ticks and applies it again.
Until one is saved, the default is the startup plan, everything below
channel 149. *Scan only channel …* in the tooltip of a BSS in the
graph or of an AP node (click it to keep the tooltip open, on a phone
the tapped tooltip has it too) narrows the sweep to one channel; the
graph's axis keeps the channel numbers of the whole range, the scanned
one brighter. As long as the sweep differs from the default, a *Back to
default channels (now: ch 36)* button above the BSSID graph and the
station graph says so and undoes it in one click.
A restart always comes back with the default plan; the selection in
use is not stored, so a sweep narrowed to one channel does not outlive
it.

![Channel selection](images/03-channel-selection.png)

**Fast sweep** narrows the plan to the channels that carry a BSSID, plus
1, 5, 9 and 13 as coverage for 2.4 GHz — the four non-overlapping 20 MHz
channels in the EU band — plus one rotating idle channel per sweep so
new networks are still found. A beacon states its own channel, so an AP
on channel 3 is discovered while listening on 1 or 5 and its channel
then joins the plan. 5 GHz channels do not overlap at 20 MHz, so nothing
can be saved there beyond skipping empty ones.

The point is not the shorter cycle in itself: the interesting frames —
probe requests, association requests, the moment a station joins — are
rare and easy to miss. A sweep that revisits the occupied channels
three times as often catches proportionally more of them.

```
Standard: 33 channels -> 3.96 s
Fast    : 11 channels -> 1.32 s
```

---

## What it can and cannot see

The radio receives on **20 MHz with one spatial stream**. That is enough
for everything this tool evaluates, because management frames are sent
as legacy OFDM in the primary 20 MHz channel — beacons, probe requests
and association requests are fully readable even from a 160 MHz, 2SS
station.

It is not enough for the data frames of such a station. The frame and
byte counters per station are therefore systematically biased towards
devices using narrow channels and a single stream. They are useful as a
relative measure within one PHY class, not as a traffic measurement.
RSSI and the 802.15.4 energy waterfall are unaffected: power is power.

**The decoder stops at Wi-Fi 7.** Elements up to and including EHT are
understood; a later generation would be reported by whatever it still
carries of the older ones, which means it would look like the newest
thing this build happens to know. That is a limit of the parser, not of
the radio — it costs nothing but reading the amendment and adding the
element, so it is a good first contribution if you have hardware the
tool gets wrong.

### 6 GHz

6 GHz cannot be received at all. Those networks appear only through the
Reduced Neighbor Report element in 2.4 and 5 GHz beacons, which is how
clients discover them without scanning the band. The list under the
network table names the APs that announce each one, with SSID and
channel: a device usually announces its 6 GHz BSS from its 2.4 and its
5 GHz BSS alike, both on one line under its name. When they give different widths, the
width column adds them in brackets and the tooltip names each one's.
An entry stays two minutes after the last announcement, as long as the
network table keeps an AP; then it is kept as absent until a new entry
needs its slot, shown in the Absent view (see [Absent](wifi-views.md)),
and carries on when an AP announces it again. That table drops one sooner when its 250
slots are full in a dense area; the entry keeps the announcing AP's
name and channel for that, and marks it *(gone)*.

![The 6 GHz list: three BSSs only announced, each with its Discovery button](images/35-sixghz-list.png)

In the tooltip, every AP has a **6 GHz** row in RADIO with
each 6 GHz BSS it announces (channel, width, BSSID, co-located, and the
same SSID, the name or the short SSID when no known name hashes to
it), and an AP MLD lists those under the same SSID among its links as
*announced only*.

One more source: a multi-link station that probes or associates for
several links gets the 6 GHz link described in full in the response,
which goes out on 2.4 or 5 GHz. Width, load and power of that link
then show as well, see [Multi-link (Wi-Fi
7)](wifi-views.md#multi-link-wi-fi-7).

A Multi-Link probe response describes the link like a beacon of its
own: the profile's elements, plus those of the response it inherits
(a vendor element by OUI and type, so the RSNE Overrides carry over
beside the profile's own WMM element).
The sensor parses that as it parses a beacon. Many clients, phones
among them, send no Multi-Link probe request and associate for
several links straight away; the association response describes the
other links too, but without SSID, security and the rest, which the
link inherits from the AP's beacon. For that the sensor keeps the
newest beacon of a few AP MLDs, and parses the profile with what it
inherits from there. Load, power envelope and country, which such a
profile leaves out, stay as an earlier probe response gave them. The 6 GHz list has the
columns of the BSSID table; an
entry known only from a Reduced Neighbor Report fills name, BSSID,
vendor, channel and width, a described one every column. There is no
RSSI column: the sensor never hears 6 GHz. *Known* (hidden at first, under
**Columns ▾**) says since when the entry was first announced. Its tooltip has the same
content as that of a BSS on 2.4 or 5 GHz: security, standard and capabilities, load, power, multi-link. It
says which response described it and how long ago (CAPTURE has a
*[pcap]* link to those responses of that AP), and the **6 GHz**
row in RADIO gives the AP type (indoor/LPI, standard power, very low
power), duplicated beacons, the minimum rate, who announces it and
the PSD from the RNR.

> [!WARNING]
> Discovery is not passive. Each click makes the sensor transmit a
> probe request to the AP; the AP sees a client probing it, and its
> log or a WIDS may show it. Everything else the sensor does only
> listens.

**Discovery.** Without an MLO client nearby no response describes the
link. Every entry has a **Discovery** button at the end of its row,
usable while no multi-link response has described it yet and an AP
that announces it sends a Multi-Link element; otherwise it is greyed
out, its label says why (*no multi-link*, *other MLD* when the RNR
places the link in another MLD than the announcing APs') and its title
more. A description goes out of date when the AP MLD announces a new
BSS Parameters Change Count for the link: the button is then usable
again, its title says why (the bell notes the change too). The same
when the RNR moves the link to another channel: the old description
is dropped, the row, the graph and the tooltip go by the RNR again,
and the tooltip says on which channel it was described. It is the one thing the sensor sends, and
its title says so and lists the candidates: the APs of the MLD that
announce the BSS, 5 GHz first, then 2.4 GHz, each by RSSI. A click
sends one directed probe request to the first, from a random locally
administered address, as a Wi-Fi 7 client sends it: SSID, the band's
rates, HT, Extended Capabilities, VHT (5 GHz), HE, a Multi-Link
element of type Probe Request with the AP MLD ID (0, the MLD of the
AP asked, or the one its RNR gives the link) and without a per-STA profile, which asks for every link in
full, and EHT. hostapd answers with or without the AP MLD ID,
other APs may acknowledge a request without it and not answer; the scanner stays 400 ms on that
channel for the answer. Without one the button says *no answer, try
2.4 GHz ch …* after 6 s, and the next click takes the next candidate.
The sensor takes the random address as its own for that moment, so
the radio acknowledges the answer and the AP does not repeat it. The
AP sees a client probing it; nothing else is sent, no association
follows. The answer is parsed like any probe response, so the row
fills in; the request and the answer are in the AP's pcap, and the
event log lists every request under the client that asked, with the
random address it came from.

![After one Discovery click: the first row described in full, its button greyed out](images/37-sixghz-discovered.png)

**MLD parameters.** Where the RNR entry carries them (TBTT information
of 16 octets or more), the tooltip names for each announcing AP the
link ID and whose MLD the link belongs to: its own (MLD ID 0), that of
a nontransmitted BSSID of its Multiple BSSID set (1 to 254, one MLD per
SSID), or another one (255). Discovery asks the announcing APs of
MLD ID 0 to 254 and names that ID in its request; for a nontransmitted
BSSID's MLD the answer describes the link in that BSSID's profile of
the Multiple BSSID element, which the sensor reads too (not yet seen
from a real AP). A nontransmitted BSSID of that MLD in the table is asked first,
directly and as its own MLD, since hostapd ignores the MLD ID and
answers with the links of the transmitted BSSID's MLD; the button
then says *answered without it* rather than *no answer*.
MLD ID 255 cannot be asked through that AP; with link ID 15 it is a
placeholder (hostapd lists a nontransmitted BSSID's link that way
beside its real entry), which never replaces a real one. hostapd so
far answers a request for a nontransmitted BSSID's MLD with the links
of its own MLD only (hostapd before 167aeab4 of October 2025; OpenWrt's
2025.08.26 build still has it). With MLO and Multiple BSSID under
hostapd, a nontransmitted BSSID may also not answer a directed probe
at all, so Discovery may get no answer for its MLD's links. When another link's RNR names a
nontransmitted BSSID by another address than its index gives, that
address is asked first, then the index one;
the row's notes say so. A link its own MLD marks disabled shows *disabled* in the row,
one its TID-to-link mapping leaves without traffic *off (TTLM)*.