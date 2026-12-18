"""From a LANCOM LX7300 capture with an Intel MLO station: the 6 GHz
link described in a Multi-Link probe response, and a station that
probes under its MLD address and associates under random ones."""

SIX = {
    "bssid": "2C:D7:FF:00:BE:C0", "ssid": "LX7300", "ch": 93,
    "freq": 6415, "width": 160, "opclass": 134, "same": 1,
    "colocated": 1, "unsolicited": 0, "psd": 20, "shortssid": 0,
    "reporter": "2C:D7:FF:00:BE:B0", "repssid": "LX7300", "repch": 64,
    "reps": [["2C:D7:FF:00:BE:B0", "LX7300", 64, 134, 1]],
    "reports": 12, "age": 1,
    "prof": {"age": 4, "from": 5, "via": "2C:D7:FF:00:BE:B0", "link": 3,
             "bi": 100, "sta": 1, "util": 3, "primary": 93,
             "width": 160, "centre": 79, "punct": 0, "cc": "DE",
             "tpe": [[3, 46, 46, 46, 46]]},
}


def test_link_profile_in_six_tooltip(opened):
    text = opened.js("""e => {
        const d = document.createElement('div');
        d.innerHTML = sixTooltip(e);
        return d.innerText;
    }""", SIX)

    assert "LINK PROFILE" in text
    assert "160 MHz (centre 79)" in text
    assert "BSS Load 1 station, 3 % channel utilisation" in text
    assert "country DE" in text
    assert "beacon 100 TU" in text
    assert "from the multi-link probe response of 2C:D7:FF:00:BE:B0, " \
        "link 3, 4 s ago" in text


def test_announced_line_says_what_the_profile_said(opened):
    text = opened.js("""e => {
        sixGhzList = [e];
        const d = document.createElement('div');
        d.innerHTML = sixAnnouncedText({bssid: '2C:D7:FF:00:BE:B0'});
        return d.innerText;
    }""", SIX)

    assert "announced only" not in text
    assert "3 % channel utilisation" in text


def test_without_profile_announced_only(opened):
    e = dict(SIX)
    del e["prof"]

    assert opened.js("e => sixProfileText(e)", e) == ""
    assert "announced only" in opened.js("""e => {
        sixGhzList = [e];
        return sixAnnouncedText({bssid: '2C:D7:FF:00:BE:B0'});
    }""", e)


LINK = "52:E5:40:68:F0:C2"
MLD = "80:84:89:08:2D:9D"


def mld_stations(app):
    base = app.api["clients"]["clients"][0]
    link = dict(base, mac=LINK, mld=MLD, vendor="Intel Corporate",
                assoc=1, bssid="02:00:00:00:00:02")
    probe = dict(base, mac=MLD, vendor="Intel Corporate", assoc=0)
    probe.pop("mld", None)
    app.api["clients"]["clients"] = [link, probe] + \
        app.api["clients"]["clients"][1:]
    app.open()
    app.page.evaluate("updateClients()")
    app.page.wait_for_function(
        "m => stations.some(c => c.mac === m)", arg=MLD)


def sta_text(app, mac):
    return app.js("""m => {
        const d = document.createElement('div');
        d.innerHTML = clientTooltip(stations.find(c => c.mac === m));
        return d.innerText;
    }""", mac)


def test_random_link_with_real_mld_is_noted(app):
    mld_stations(app)
    text = sta_text(app, LINK)

    assert "Random link address, but the MLD address " + MLD + \
        " (Intel Corporate) is the device's real one" in text
    assert "it also probes under it" in text


def test_probing_entry_named_as_mld_address(app):
    mld_stations(app)
    text = sta_text(app, MLD)

    assert "MLD address of " + LINK in text
    assert "probes under this address and associates under a random " \
        "link address" in text


def test_station_filter_finds_the_pair(app):
    mld_stations(app)
    app.tab("Stations")
    app.page.fill("#stationFilter", "f0:c2")
    app.page.wait_for_function("() => stationFilterText === 'f0:c2'")

    macs = app.js("filteredStations().map(c => c.mac)")

    assert LINK in macs and MLD in macs


def test_global_link_address_no_note(app):
    mld_stations(app)

    assert app.js("""() => mldGivesAway({mac: '80:84:89:00:00:01',
                                        mld: '80:84:89:00:00:02'})""") \
        is False


LINKS = ["5E:55:BD:B2:10:56", "9A:41:FF:7D:B8:77", "46:13:E4:2F:21:61"]


def three_associations(app):
    base = app.api["clients"]["clients"][0]
    entries = [dict(base, mac=m, mld=MLD, vendor="Intel Corporate",
                    vendormld=1, assoc=1, bssid="02:00:00:00:00:02",
                    seen=300 - 20 * i, mlof=3, mldcap=0x2020, eml=0x33,
                    sae=[19, 126], h2e=1, pwr=[0, 22], regconn=7)
               for i, m in enumerate(LINKS)]
    probe = dict(base, mac=MLD, vendor="Intel Corporate", assoc=0)
    probe.pop("mld", None)
    app.api["clients"]["clients"] = entries + [probe]
    app.open()
    app.page.evaluate("updateClients()")
    app.page.wait_for_function(
        "m => stations.some(c => c.mac === m)", arg=MLD)


def test_mld_address_lists_every_association(app):
    three_associations(app)
    text = sta_text(app, MLD)

    assert "MLD address of 3 associations, newest first: " + \
        ", ".join(LINKS[::-1][i] + " with Office" for i in range(3)) in text
    assert "new random link addresses each time" in text


def test_link_entry_names_its_other_associations(app):
    three_associations(app)
    text = sta_text(app, LINKS[0])

    assert "Same devicealso associated as " + LINKS[2] + ", " + \
        LINKS[1] in text
    assert "Intel Corporate (by its MLD address)" in text
    assert "(Intel Corporate) is the device's real one" in text
    assert app.js("c => clientCellText(c, 'vendor')",
                  app.js("m => stations.find(c => c.mac === m)",
                         LINKS[0])) == "Intel Corporate (MLD)"


def test_sae_power_and_regulatory_connectivity(app):
    three_associations(app)
    text = sta_text(app, LINKS[0])

    assert "SAEgroup 19 (P-256), hash-to-element (from its commit)" in text
    assert "Tx power0 to 22 dBm (Power Capability, from assoc request)" \
        in text
    assert "6 GHz APconnected to an indoor AP, not connected to a " \
        "standard power AP (Regulatory Connectivity)" in text
    # Linux stations send 0 even when using every link: a detail only
    assert "one link at a time" not in text
    assert "max simultaneous links 1 (field 0" in text


def test_sae_from_rsnxe_alone(opened):
    assert opened.js("saeText({h2e: 1})") == "hash-to-element (RSNXE)"
    assert opened.js("saeText({sae: [19, 0]})") == \
        "group 19 (P-256), hunting and pecking (looping) (from its commit)"
