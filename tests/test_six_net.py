"""A 6 GHz BSS described in full by a Multi-Link probe response
(sixghz[].net): shown like a BSS on 2.4 or 5 GHz, in its own table
with the BSSID table's columns, and with 6 GHz frequencies."""

import copy
import re
import zlib

PROF = {"age": 4, "from": 5, "via": "02:00:00:00:00:02", "link": 3,
        "bi": 100, "sta": 0, "util": 0, "primary": 93, "width": 320,
        "centre": 63, "punct": 0, "cc": "DE", "tpe": [], "ctrl": 7,
        "minrate": 1}


def with_six_net(app, entry=None, prof=None):
    nets = app.api["networks"]["networks"]
    office = next(n for n in nets if n["ssid"] == "Office")
    net = copy.deepcopy(office)
    net.update({"bssid": "02:00:00:00:00:C0", "channel": 93,
                "bandwidth": 160, "center": 79, "eht": [320, 63, 0],
                "std": 7, "h2eonly": 1, "rssi": -40, "pcapb": 0,
                "pcapf": 0})
    app.api["networks"]["sixghz"] = [{
        "bssid": "02:00:00:00:00:C0", "ssid": "Office", "ch": 93,
        "freq": 6415, "width": 160, "opclass": 134, "same": 1,
        "colocated": 1, "unsolicited": 0, "psd": 127, "shortssid": 0,
        "reporter": "02:00:00:00:00:02", "repssid": "Office",
        "repch": 36, "reps": [["02:00:00:00:00:02", "Office", 36, 134, 1]],
        "reports": 3, "age": 1, "prof": dict(PROF, **(prof or {})),
        "net": net}]
    app.api["networks"]["sixghz"][0].update(entry or {})
    app.open()
    app.page.wait_for_function("() => sixGhzList.length")


def six_text(app):
    # With the details unfolded, as after opening them once
    return app.js("""() => {
        tipMoreOpen = true;
        const d = document.createElement('div');
        d.innerHTML = networkTooltip(sixGhzList[0].net);
        document.body.append(d);
        const t = d.innerText;
        d.remove();
        return t;
    }""")


def test_tooltip_like_a_heard_bss(app):
    with_six_net(app)
    text = six_text(app)

    assert "Not heard: 6 GHz, described in the multi-link probe " \
        "response of Office (02:00:00:00:00:02), link 3, 4 s ago" in text
    assert "93 · 320 MHz for Wi-Fi 7, 160 MHz for older stations · " \
        "6105–6425 MHz (centre channel 63, 6265 MHz)" in text
    assert "indoor AP (LPI) · beacons duplicated in every 20 MHz · " \
        "minimum rate 1 Mbit/s" in text
    assert "SAE hash-to-element only" in text
    assert "DFS channel" not in text
    assert "RSSI" not in text.split("RADIO")[0]


def test_one_table_with_bssid_columns(app):
    with_six_net(app)
    app.page.wait_for_function(
        "() => document.querySelectorAll('#sixTable tr').length === 1")

    heads = app.js("""[...document.querySelector('#sixTable').closest('table')
                      .querySelectorAll('thead th')].map(t => t.textContent)""")

    assert heads == ["SSID", "BSSID", "Vendor", "Band", "Channel", "Width",
                     "NSS", "Security", "Standard", "Capabilities",
                     "Stations", "Announced by", "Known", "Age", "\u26a0"]
    assert "RSSI" not in heads
    assert "PSD" not in heads

    cells = app.js("""[...document.querySelectorAll('#sixTable td')]
                      .map(t => t.textContent)""")

    assert cells[3] == "6 GHz"
    assert cells[5] == "320 MHz"
    assert cells[7].startswith("WPA")
    assert app.js("networks.some(n => n.bssid === '02:00:00:00:00:C0')") \
        is False


def test_announced_only_row_has_what_the_rnr_says(app):
    with_six_net(app)
    e = app.js("sixGhzList[0]")
    del e["net"]
    del e["prof"]
    e["vendor"] = "LANCOM Systems"
    cells = app.js("""e => { const tr = document.createElement('tr');
        tr.innerHTML = sixRowHtml(e);
        return [...tr.cells].map(c => c.textContent); }""", e)

    assert cells[:6] == ["Office (same SSID)", "02:00:00:00:00:C0",
                         "LANCOM Systems", "6 GHz", "93", "160 MHz"]
    assert cells[6:11] == ["-"] * 5      # NSS to Stations; no RSSI column


def test_described_tooltip_keeps_announcer_and_psd(app):
    with_six_net(app)
    app.js("sixGhzList[0].psd = 20")

    assert "transmit PSD 10 dBm/MHz (RNR)" in six_text(app)
    assert "announced by Office (02:00:00:00:00:02)" in six_text(app)


def test_wifi6_does_not_find_6ghz_by_band(opened):
    # The band's filter word is 6ghz; wifi6 is the standard
    assert opened.js("""() => {
        const h = [];
        filterText = 'wifi6';
        const n = Object.assign({}, networks[0], {std: 7, six: {}});
        const r = matchesFilter(n);
        filterText = '';
        return r;
    }""") is False


def test_six_list_tooltip_is_the_full_one(app):
    with_six_net(app)

    assert "Not heard: 6 GHz" in app.js("""() => {
        const d = document.createElement('div');
        d.innerHTML = sixTooltip(sixGhzList[0]);
        return d.textContent;
    }""")




def test_described_link_is_this_one_and_has_no_graphs(app):
    with_six_net(app)
    app.js("""() => { const n = sixGhzList[0].net;
        n.mld = '02:00:00:00:00:02'; n.mlolink = 3; n.mlof = 3;
        networks.find(o => o.ssid === 'Office').mld = '02:00:00:00:00:02'; }""")
    text = six_text(app)

    assert "6 GHz ch 93 (link 3) this one" in text
    assert "(announced only)" not in text
    assert re.search(r"\d+ multi-link responses? describing it", text)
    assert "no beacon held" not in text

    app.js("showTip(networkTooltip(sixGhzList[0].net), 10, 10, true)")
    assert app.js("document.querySelector('#tip .tipTabs')") is None
    assert "Graphs works" not in app.js(
        "document.getElementById('tip').textContent")


def test_described_by_an_association_response(app):
    with_six_net(app)
    app.js("sixGhzList[0].net.six.from = 1")

    assert "described in the multi-link association response of Office" \
        in six_text(app)


def rnr_notes(app):
    return app.js("""() => networkNotes(sixGhzList[0].net)
        .filter(n => n[1].startsWith('Not as announced'))
        .map(n => n[0] + ' ' + n[1])""")


def rnr_137_notes(app):
    return app.js("""() => networkNotes(sixGhzList[0].net)
        .filter(n => n[1].includes('operating class 137'))
        .map(n => n[0] + ' ' + n[1])""")


def test_rnr_137_for_320_a_blue_note(app):
    # 137 = 320 MHz, as EHT says: allowed, 802.11be-2024 11.49 NOTE 2
    # recommends 131-134
    with_six_net(app, {"shortssid": zlib.crc32(b"Office"), "opclass": 137,
                       "reps": [["02:00:00:00:00:02", "Office", 36, 137, 1]]})
    assert rnr_notes(app) == []
    notes = rnr_137_notes(app)
    assert len(notes) == 1
    assert notes[0].startswith("#7aaed0 RNR of Office (5 GHz ch 36) gives "
                               "operating "
                               "class 137 (320 MHz): allowed, but "
                               "802.11be recommends one of 131\u2013134")


def test_rnr_he_class_for_320_is_fine(app):
    # 134 = 160 MHz for a 320 MHz EHT BSS, as the LX7300 announces its
    # 6 GHz link: what 802.11be recommends, no note
    with_six_net(app)
    assert rnr_notes(app) == []
    assert rnr_137_notes(app) == []


def test_rnr_narrower_class_is_fine(app):
    # 131 = 20 MHz: narrower than the BSS is allowed
    with_six_net(app, {"opclass": 131,
                       "reps": [["02:00:00:00:00:02", "Office", 36, 131, 1]]})
    assert rnr_notes(app) == []


def test_rnr_class_wider_than_the_bss(app):
    # 137 = 320 MHz for a BSS that runs 160 MHz (EHT): a note
    with_six_net(app, {"opclass": 137,
                       "reps": [["02:00:00:00:00:02", "Office", 36, 137, 1]]})
    app.js("sixGhzList[0].net.eht[0] = 160")
    notes = rnr_notes(app)
    assert len(notes) == 1
    assert notes[0].startswith("#c8a050 Not as announced: RNR of Office "
                               "(5 GHz ch 36) gives operating class 137, "
                               "320 MHz, but its multi-link profile says "
                               "160 MHz (EHT): the class may not be wider "
                               "than the BSS")
    # and the row's warning column shows it in amber
    assert "#c8a050" in app.js("() => sixRowHtml(sixGhzList[0])")


def test_rnr_channel_against_profile(app):
    with_six_net(app, None, {"primary": 89})
    assert any("RNR puts it on channel 93, its multi-link profile on "
               "primary channel 89" in n for n in rnr_notes(app))


def test_rnr_short_ssid(app):
    with_six_net(app, {"shortssid": 0x12345678})
    notes = rnr_notes(app)
    assert any("short SSID 0x12345678, but \u201cOffice\u201d has 0x%08x"
               % zlib.crc32(b"Office") in n for n in notes)


def test_rnr_same_ssid_flag(app):
    with_six_net(app, {"same": 0})
    assert any("does not mark it as the same SSID" in n
               for n in rnr_notes(app))


def test_rnr_same_ssid_flag_but_other_ssid(app):
    with_six_net(app, {"repssid": "Lobby",
                       "reps": [["02:00:00:00:00:02", "Lobby", 36, 134, 1]]})
    assert any("marks it as the same SSID as the announcing AP "
               "(\u201cLobby\u201d), but it is \u201cOffice\u201d" in n
               for n in rnr_notes(app))


def discovery_setup(app, prof=True, mld=True):
    nets = app.api["networks"]["networks"]
    office = next(n for n in nets if n["ssid"] == "Office")
    office["bssid"] = "02:00:00:00:00:02"
    if mld:
        office["mld"] = "02:00:00:00:00:F0"
    else:
        office.pop("mld", None)
    with_six_net(app, None if prof else {"prof": None, "net": None})


def discovery_html(app):
    return app.js("() => sixRowHtml(sixGhzList[0])")


def test_discovery_button_greyed_with_profile(app):
    discovery_setup(app)
    html = discovery_html(app)
    assert "sixDiscover" in html and " disabled" in html
    assert "Already described by a multi-link probe response" in html
    assert "onclick" not in html


def test_discovery_button_without_profile_and_mld(app):
    discovery_setup(app, prof=False)
    html = discovery_html(app)
    assert ">Discovery</button>" in html
    assert " disabled" not in html
    assert "Warning: not passive" in html
    assert "sixDiscover('02:00:00:00:00:C0', '02:00:00:00:00:02')" in html


def test_discovery_button_greyed_without_mld(app):
    discovery_setup(app, prof=False, mld=False)
    html = discovery_html(app)
    assert " disabled" in html and "no AP MLD to ask" in html
    assert "onclick" not in html


def test_discovery_click_asks_the_sensor(app):
    discovery_setup(app, prof=False)
    asked = []
    app.page.on("request", lambda r: asked.append(r.url)
                if "/api/mlprobe" in r.url else None)
    app.js("() => sixDiscover('02:00:00:00:00:C0', '02:00:00:00:00:02')")
    app.page.wait_for_timeout(300)
    assert any("bssid=02:00:00:00:00:02" in u for u in asked)
    assert "waiting" in discovery_html(app)
    # The answer arrives within the 6 s: described at once, no waiting
    app.js("""() => { sixGhzList[0].prof = {from: 5, age: 0}; }""")
    html = discovery_html(app)
    assert "waiting" not in html and "Already described" in html


def test_discovery_5ghz_first_then_24(app):
    nets = app.api["networks"]["networks"]
    office = next(n for n in nets if n["ssid"] == "Office")
    office.update({"bssid": "02:00:00:00:00:02", "mld": "02:00:00:00:00:F0",
                   "channel": 36, "rssi": -70})
    import copy as _c
    low = _c.deepcopy(office)
    low.update({"bssid": "02:00:00:00:00:01", "channel": 1, "rssi": -40})
    nets.append(low)
    with_six_net(app, {"prof": None, "net": None, "reps": [
        ["02:00:00:00:00:01", "Office", 1, 134, 1],
        ["02:00:00:00:00:02", "Office", 36, 134, 1]]})

    order = app.js("() => sixProbeCandidates(sixGhzList[0]).map(o => o.bssid)")
    assert order == ["02:00:00:00:00:02", "02:00:00:00:00:01"]

    html = discovery_html(app)
    assert "sixDiscover('02:00:00:00:00:C0', '02:00:00:00:00:02')" in html
    assert "1. 5 GHz ch 36 02:00:00:00:00:02, 2. 2.4 GHz ch 1 " \
        "02:00:00:00:00:01" in html

    # No answer to the first: the next click takes 2.4 GHz
    app.js("""() => { sixProbes['02:00:00:00:00:C0'] =
                      {at: Date.now() - 7000, next: 1}; }""")
    html = discovery_html(app)
    assert "no answer, try 2.4 GHz ch 1" in html
    assert "sixDiscover('02:00:00:00:00:C0', '02:00:00:00:00:01')" in html


def test_no_bss_tooltip_over_discovery(app):
    discovery_setup(app)
    app.page.wait_for_function(
        "() => document.querySelector('#sixTable .sixDiscoverWrap')")
    tip_shown = """() => { const t = document.getElementById('tip');
        return getComputedStyle(t).display !== 'none' &&
               getComputedStyle(t).visibility !== 'hidden' &&
               t.textContent.includes('Office'); }"""

    app.js("""() => { const td = document.querySelector('#sixTable td');
        const r = td.getBoundingClientRect();
        td.dispatchEvent(new MouseEvent('mousemove', {bubbles: true,
            clientX: r.x + 2, clientY: r.y + 2})); }""")
    assert app.js(tip_shown)

    app.js("""() => { const b = document.querySelector('#sixTable .sixDiscoverWrap');
        const r = b.getBoundingClientRect();
        b.dispatchEvent(new MouseEvent('mousemove', {bubbles: true,
            clientX: r.x + 2, clientY: r.y + 2})); }""")
    assert not app.js(tip_shown)


def test_discovery_label_without_multi_link(app):
    discovery_setup(app, prof=False, mld=False)
    assert ">no multi-link</button>" in discovery_html(app)


def test_discovery_again_once_stale(app):
    discovery_setup(app, prof=True)
    app.js("() => { sixGhzList[0].prof.stale = 1; }")
    html = discovery_html(app)
    assert ">Discovery</button>" in html
    assert " disabled" not in html
    assert "Changed since its description" in html


def test_discovery_not_for_another_mld(app):
    discovery_setup(app, prof=False)
    app.js("""() => { sixGhzList[0].reps =
        [['02:00:00:00:00:02', 'Office', 36, 134, 1, 255, 2, 7, 0]]; }""")
    html = discovery_html(app)
    assert ">other MLD</button>" in html and " disabled" in html


def test_mld_parameters_in_tooltip_and_row(app):
    discovery_setup(app, prof=False)
    app.js("""() => { sixGhzList[0].reps =
        [['02:00:00:00:00:02', 'Office', 36, 134, 1, 0, 3, 7, 1]]; }""")
    assert "class='sixDisabled'" in discovery_html(app)
    tip = app.js("() => sixTooltip(sixGhzList[0])")
    assert "link 3 of its MLD, disabled" in tip
    assert "Link disabled: its AP MLD announces it" in tip
    # Discovery still asks its own MLD
    assert ">Discovery</button>" in discovery_html(app)


def test_discovery_names_a_nontransmitted_mld(app):
    discovery_setup(app, prof=False)
    app.js("""() => { sixGhzList[0].reps =
        [['02:00:00:00:00:02', 'Office', 36, 134, 1, 3, 2, 7, 0]]; }""")
    html = discovery_html(app)
    assert ">Discovery</button>" in html
    assert "(MLD ID 3)" in html

    asked = []
    app.page.on("request", lambda r: asked.append(r.url)
                if "/api/mlprobe" in r.url else None)
    app.js("() => sixDiscover('02:00:00:00:00:C0', '02:00:00:00:00:02')")
    app.page.wait_for_timeout(300)
    assert any("bssid=02:00:00:00:00:02&mldid=3" in u for u in asked)


def test_discovery_own_mld_sends_no_id(app):
    discovery_setup(app, prof=False)
    app.js("""() => { sixGhzList[0].reps =
        [['02:00:00:00:00:02', 'Office', 36, 134, 1, 0, 2, 7, 0]]; }""")
    asked = []
    app.page.on("request", lambda r: asked.append(r.url)
                if "/api/mlprobe" in r.url else None)
    app.js("() => sixDiscover('02:00:00:00:00:C0', '02:00:00:00:00:02')")
    app.page.wait_for_timeout(300)
    assert asked and all("mldid" not in u for u in asked)


def ntx_setup(app):
    nets = app.api["networks"]["networks"]
    office = next(n for n in nets if n["ssid"] == "Office")
    office.update({"bssid": "02:00:00:00:00:02", "mld": "02:00:00:00:00:F0",
                   "channel": 36})
    import copy as _c
    guest = _c.deepcopy(office)
    guest.update({"bssid": "02:00:00:00:00:03", "ssid": "Guest",
                  "mld": "02:00:00:00:00:F1",
                  "ntx": ["02:00:00:00:00:02", 1]})
    nets.append(guest)
    with_six_net(app, {"prof": None, "net": None, "reps": [
        ["02:00:00:00:00:02", "Office", 36, 134, 1, 1, 2, 0, 0]]})


def test_nontransmitted_bssid_asked_first(app):
    ntx_setup(app)
    order = app.js("() => sixProbeCandidates(sixGhzList[0]).map(o => o.bssid)")
    assert order == ["02:00:00:00:00:03", "02:00:00:00:00:02"]
    html = discovery_html(app)
    assert "02:00:00:00:00:03 (nontransmitted BSSID)" in html
    assert "02:00:00:00:00:02 (MLD ID 1)" in html


def test_answered_without_the_link(app):
    ntx_setup(app)
    app.js("""() => { sixProbes['02:00:00:00:00:C0'] =
                        {at: Date.now() - 7000, next: 1};
                      mlProbeLast = {bssid: '02:00:00:00:00:03', ago: 7,
                                     answered: 1}; }""")
    html = discovery_html(app)
    assert "answered without it, try 5 GHz ch 36" in html
    assert "answered, but without this link" in html

    app.js("() => { mlProbeLast.answered = 0; }")
    assert "no answer, try 5 GHz ch 36" in discovery_html(app)


def test_nontransmitted_in_the_tooltip(app):
    ntx_setup(app)
    tip = app.js("() => networkTooltip(networks.find("
                 "x => x.ssid === 'Guest'))")
    assert "Nontransmitted BSSID (index 1) of the Multiple BSSID set" in tip


def test_mbssid_members_in_the_details(app):
    ntx_setup(app)
    app.js("() => { networks.find(x => x.ssid === 'Office').mbssid = 1; }")
    tx = app.js("() => mbssidText(networks.find(x => x.ssid === 'Office'))")
    assert tx == "transmitted BSSID; in its beacons also Guest " \
                 "(02:00:00:00:00:03, index 1)"
    nt = app.js("() => mbssidText(networks.find(x => x.ssid === 'Guest'))")
    assert nt.startswith("nontransmitted, index 1 of ")
    # No amber note about it any more
    notes = app.js("() => networkNotes(networks.find("
                   "x => x.ssid === 'Office')).map(x => x[1]).join('|')")
    assert "Multiple BSSID element" not in notes


def ntx_rnr_setup(app):
    ntx_setup(app)
    guest = next(n for n in app.api["networks"]["networks"]
                 if n["ssid"] == "Guest")
    guest["ntxrnr"] = ["06:00:00:00:00:03", "02:00:00:00:00:99"]
    with_six_net(app, {"prof": None, "net": None, "reps": [
        ["02:00:00:00:00:02", "Office", 36, 134, 1, 1, 2, 0, 0]]})


def test_rnr_address_asked_before_the_index_one(app):
    ntx_rnr_setup(app)
    order = app.js("() => sixProbeCandidates(sixGhzList[0])"
                   ".map(o => sixCandKey(o))")
    assert order == ["02:00:00:00:00:03>06:00:00:00:00:03",
                     "02:00:00:00:00:03", "02:00:00:00:00:02"]
    html = discovery_html(app)
    assert "06:00:00:00:00:03 (nontransmitted BSSID, as its AP&#39;s RNR " \
           "names it)" in html
    assert "02:00:00:00:00:03 (nontransmitted BSSID, as its index gives " \
           "it)" in html

    asked = []
    app.page.on("request", lambda r: asked.append(r.url)
                if "/api/mlprobe" in r.url else None)
    app.js("() => sixDiscover('02:00:00:00:00:C0', "
           "'02:00:00:00:00:03>06:00:00:00:00:03')")
    app.page.wait_for_timeout(300)
    assert any("bssid=02:00:00:00:00:03&to=06:00:00:00:00:03" in u
               for u in asked)


def test_rnr_address_note(app):
    ntx_rnr_setup(app)
    notes = app.js("() => networkNotes(networks.find("
                   "x => x.ssid === 'Guest')).map(x => x[1]).join('|')")
    assert "names this link 06:00:00:00:00:03, but index 1 of the " \
           "Multiple BSSID set of 02:00:00:00:00:02 gives " \
           "02:00:00:00:00:03" in notes


def test_filter_reaches_the_6ghz_table(app):
    with_six_net(app, {"net": None, "prof": None, "ssid": "Hidden6"})
    app.page.fill("#filter", "hidden6")
    app.page.wait_for_function("() => filterText === 'hidden6'")
    assert app.js("() => document.querySelectorAll('#sixTable tr')"
                  ".length") == 1
    app.page.fill("#filter", "nothingmatches")
    app.page.wait_for_function("() => filterText === 'nothingmatches'")
    assert app.js("() => document.querySelectorAll('#sixTable tr')"
                  ".length") == 0
    assert "0 of 1 BSS" in app.js(
        "() => document.getElementById('sixInfo').innerText")


def test_filter_marks_in_the_6ghz_tooltip(app):
    with_six_net(app, {"net": None, "prof": None, "ssid": "Hidden6"})
    app.page.fill("#filter", "hidden6")
    app.page.wait_for_function("() => filterText === 'hidden6'")
    app.js("() => showTip(sixTooltip(sixGhzList[0]), 10, 10, true)")
    assert app.js("""() => [...document.querySelectorAll(
        '#tip mark.filterHit')].map(m => m.textContent)""") == ["Hidden6"]


def test_capture_links_the_describing_responses(app):
    with_six_net(app)
    html = app.js("() => { tipMoreOpen = true; "
                  "return networkTooltip(sixGhzList[0].net); }")
    assert "/api/pcap?ta=02:00:00:00:00:02&amp;st=5" in html or \
        "/api/pcap?ta=02:00:00:00:00:02&st=5" in html

    # From an association response: those, subtype 1
    with_six_net(app, prof={"from": 1})
    html = app.js("() => { tipMoreOpen = true; "
                  "return networkTooltip(sixGhzList[0].net); }")
    assert "ta=02:00:00:00:00:02&st=1" in html.replace("&amp;", "&")


def test_known_hidden_at_first_then_counts(app):
    with_six_net(app, entry={"seen": 4000, "age": 2})
    app.page.wait_for_function(
        "() => document.querySelectorAll('#sixTable tr').length === 1")
    cells = app.js("""[...document.querySelectorAll('#sixTable td')]
                      .map(t => [t.textContent,
                                 getComputedStyle(t).display])""")
    known, age = cells[-3], cells[-2]
    assert known == ["1 h", "none"]
    assert age[0] == "2 s" and age[1] != "none"

    # Picked under Columns, it shows; Default hides it again
    box = app.page.locator(".colChooser[data-table=six]")
    box.locator(".colBtn").click()
    box.locator("label", has_text="Known").locator("input").check()
    shown = "() => getComputedStyle(document.querySelectorAll(" \
            "'#sixTable td')[12]).display"
    assert app.js(shown) != "none"
    box.locator(".colDefault").click()
    assert app.js(shown) == "none"


def test_address_differs_note_links_both_beacons(app):
    ntx_rnr_setup(app)
    note = app.js("() => networkNotes(networks.find(x => x.ssid === "
                  "'Guest')).map(x => x[1]).find(x => "
                  "x.startsWith('Address differs'))").replace("&amp;", "&")
    assert "(RNR <a" in note
    assert "/api/pcap?ta=02:00:00:00:00:99&st=8" in note
    assert "/api/pcap?ta=" + app.js("networks.find(x => x.ssid === "
                                    "'Guest').ntx[0]") + "&st=8" in note
