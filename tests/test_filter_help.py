"""The "?" beside both filters: the list of terms opens and closes, and
every term in it finds a BSS or station that has what it says, and
not the same one without it."""

import pytest

# What each term stands for, added to a BSS or station that has none of it
NETWORK = {
    "ch:36": {"channel": 36},
    "80mhz": {"bandwidth": 80},
    "2.4ghz": {"channel": 6},
    "wifi6": {"std": 6},
    "wpa3": {"sec": "WPA3"},
    "sae": {"akm": "SAE"},
    "ccmp": {"pair": "CCMP-128"},
    "pmf:required": {"mfpr": 1},
    "wps": {"wps": 1},
    "de": {"cc": "DE"},
    "2ss": {"nss": 2},
    "mesh": {"mesh": 1},
    "ibss": {"ibss": 1},
    "mlo": {"mld": "02:00:00:00:00:01"},
    "drone": {"rid": {"ua": 2, "sid": "ABC"}},
    "changed": {"cfgn": 1},
    "fastbeacons": {"bi": 100, "bgap": [40, 18, 2300]},
    "probetsf0": {"ptsf": [12, 0], "tsfup": 100},
    "dtim:3": {"dtim": [3, 0, 0]},
    "mdid:4a2b": {"r": 1, "mdid": [0x4A2B, 0]},
    "ranging": {"ftm": [1, 0, []]},
    "ftm responder": {"v": 1, "wnm": 1 << 8},
    "colour change": {"bcc": [12, 3, 1]},
    "broken suite": {"suitebad": [1, 0x000FAC04]},
    "basic:1": {"basicrates": [2, 4]},
    "headunit": {"voui": [["04DF69", 10, "Car Connectivity Con"]]},
    "camera": {"camkit": "Signal:063"},
    "punctured": {"eht": [160, 50, 0b1100000]},
    "twt": {"twt": 2},
    "wave2": {"std": 5, "vhtcap": 49},
    "collision": {"color": [77, 0], "channel": 6, "bssid": "0A:77:00:00:00:01"},
    "broadcom chip": {"voui": [["001018", 2, "Broadcom"]]},
    "ma-m": {"bssid": "F8:2B:E6:20:4A:2A", "vblk": 28},
    "mbssid": {"ntx": ["02:00:00:00:00:02", 1]},
}

STATION = {
    "ch:36": {"ch": 36},
    "associated": {"assoc": 1},
    "wifi6": {"std": 6},
    "sae": {"akm": "SAE"},
    "pmf": {"pmf": 1},
    "wmm": {"wmm": 1},
    "11k": {"k": 1},
    "ft roam": {"roamsft": 1},
    "ranging": {"ftm": [1, 0, []]},
    "twt": {"twt": 1},
    "mumimo": {"vhtcap": 34},
    "mlo": {"mld": "02:00:00:00:00:01"},
    "awdl": {"awdlonly": {"cls": 1}},
    "broadcom chip": {"voui": [["001018", 2, "Broadcom"]]},
    "ma-m": {"mac": "F8:2B:E6:20:4A:2B", "vblk": 28, "vendor": "Flextronics"},
}


def test_lists_name_exactly_the_tested_terms(opened):
    assert [t for t, _ in opened.js("FILTER_HELP")] == list(NETWORK)
    assert [t for t, _ in opened.js("STATION_FILTER_HELP")] == list(STATION)


# The fixture's Plain BSS, moved off what the terms find in it anyway
BASE = {"cc": "FR", "channel": 149, "pair": "TKIP", "group": "TKIP"}


@pytest.mark.parametrize("term", list(NETWORK))
def test_network_term_finds(opened, term):
    # A colour collision needs a second device's BSS to collide with;
    # added in the same step, so no answer of the API replaces it between
    assert opened.js("""([term, base, extra]) => {
        if (term === 'collision')
            networks.push(Object.assign({}, networks[0],
                {bssid: '0A:99:00:00:00:01', channel: 6, color: [77, 0]}));
        const plain = Object.assign({},
            networks.find(x => x.ssid === 'Plain'), base);
        filterText = term;
        const hit = [matchesFilter(plain),
                     matchesFilter(Object.assign({}, plain, extra))];
        filterText = '';
        return hit; }""", [term, BASE, NETWORK[term]]) == [False, True]


@pytest.mark.parametrize("term", list(STATION))
def test_station_term_finds(opened, term):
    opened.page.evaluate("updateClients()")
    opened.page.wait_for_function("() => stations.length > 0")

    # The fixture's second station, without vendor elements
    assert opened.js("""([term, extra]) => {
        const plain = stations.find(c => c.mac === '02:00:00:00:01:02');
        stationFilterText = term;
        const hit = [stationMatches(plain),
                     stationMatches(Object.assign({}, plain, extra))];
        stationFilterText = '';
        return hit; }""", [term, STATION[term]]) == [False, True]


def test_question_mark_opens_and_closes(opened):
    box = opened.page.locator("#filterHelp")

    assert not box.is_visible()

    opened.page.locator("button.helpBtn").first.click()
    assert box.is_visible()
    assert "ranging" in box.inner_text()
    assert "Every word has to match" in box.inner_text()

    opened.page.locator("button.helpBtn").first.click()
    assert not box.is_visible()


def test_headunit_only_where_it_says(opened):
    # One word of its own: "car" alone was in "carry" of a note
    assert opened.js("""() => { filterText = 'headunit';
        const hits = networks.filter(n => !n.acc && !(n.voui || [])
            .some(v => v[0] === '04DF69')).filter(matchesFilter).length;
        filterText = ''; return hits; }""") == 0
    assert opened.js("""() => { filterText = 'headunit';
        const hit = matchesFilter(Object.assign({}, networks[0],
            {acc: 1, accname: 'MBUX'}));
        filterText = ''; return hit; }""")


def test_pmf_required_not_the_notes_about_pmf_off(opened):
    assert not opened.js("""() => { filterText = 'pmf:required';
        const hit = matchesFilter(Object.assign({}, networks[0],
            {mfpr: 0, mfpc: 0}));
        filterText = ''; return hit; }""")


def matches(app, term, extra):
    return app.js("""([term, extra]) => {
        filterText = term;
        const hit = matchesFilter(Object.assign({}, networks[0], extra));
        filterText = ''; return hit; }""", [term, extra])


def test_key_value_terms_are_exact(opened):
    assert matches(opened, "ch:1", {"channel": 1})
    assert not matches(opened, "ch:1", {"channel": 11})
    assert not matches(opened, "ch:1", {"channel": 100})
    assert matches(opened, "dtim:1", {"dtim": [1, 0, 0]})
    assert not matches(opened, "dtim:1", {"dtim": [10, 0, 0]})
    assert matches(opened, "pmf:capable", {"mfpr": 0, "mfpc": 1})
    assert matches(opened, "pmf:off", {"mfpr": 0, "mfpc": 0})
    assert not matches(opened, "pmf:off", {"mfpr": 1, "mfpc": 1})
    assert matches(opened, "mdid:0x4A2B", {"r": 1, "mdid": [0x4A2B, 0]})
    # With another word, and a piece of a MAC address stays text
    assert matches(opened, "ch:36 80mhz", {"channel": 36, "bandwidth": 80})
    assert matches(opened, "c4:xx", {"bssid": "00:83:C4:XX:00:01"})


def test_station_channel_exact(opened):
    opened.page.evaluate("updateClients()")
    opened.page.wait_for_function("() => stations.length > 0")

    assert not opened.js("""() => { stationFilterText = 'ch:1';
        const hit = stationMatches(Object.assign({}, stations[0], {ch: 11}));
        stationFilterText = ''; return hit; }""")


def test_filter_finds_what_the_tooltip_says(opened):
    # The BSS load line is not among the fields searched first
    got = opened.js("""() => {
        const n = Object.assign({}, networks[0], {sta: -1});
        const tip = tooltipSearchText(n);
        filterText = 'no bss load';
        const a = matchesFilter(n);
        filterText = 'no bss loadxyz';
        const b = matchesFilter(n);
        filterText = '';
        return [tip.includes('no bss load element'), a, b];
    }""")
    assert got == [True, True, False]


def test_station_filter_finds_what_its_tooltip_says(opened):
    got = opened.js("""() => {
        const c = stations[0];
        const words = tooltipSearchText(c, clientTooltip).split(' ')
            .filter(w => /^[a-z]{6,}$/.test(w));
        // Every word the tooltip says finds it
        const w = words.every(w => {
            stationFilterText = w;
            return stationMatches(c);
        });
        stationFilterText = 'zzzqqq';
        const none = stationMatches(c);
        stationFilterText = '';
        return [words.length > 0, !!w, none];
    }""")
    assert got == [True, True, False]


def test_words_in_quotes_only_together(opened):
    got = opened.js("""() => [
        filterTerms('"No  BSS load element" 5ghz'),
        filterTerms('wpa3 "no bss lo'),
        filterTerms('""  x')]""")
    assert got == [["no bss load element", "5ghz"], ["wpa3", "no bss lo"],
                   ["x"]]

    got = opened.js("""() => {
        const n = Object.assign({}, networks[0], {sta: -1});
        const t = s => { filterText = s; return matchesFilter(n); };
        const r = [t('"no bss load element"'), t('"element load bss no"'),
                   t('element load bss no')];
        filterText = '';
        return r;
    }""")
    # Together it matches; reversed only as single words
    assert got == [True, False, True]


def test_words_in_quotes_marked_together(opened):
    got = opened.js("""() => {
        const d = document.createElement('div');
        d.innerHTML = 'no BSS  load element; no load';
        markFilterHits(d, '"no bss load element"', FILTER_KEYS);
        return [...d.querySelectorAll('mark')].map(m => m.textContent);
    }""")
    assert got == ["no BSS  load element"]
