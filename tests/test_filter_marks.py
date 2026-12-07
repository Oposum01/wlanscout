"""The filter's terms marked in a network's tooltip, so the hit can
be found in it."""


def tip_marks(app, ssid):
    """Shows the tooltip of the BSS named ssid, returns its marks."""
    app.js("""s => showTip(networkTooltip(networks.find(n => n.ssid === s)),
                           10, 10, true)""", ssid)

    return app.js("""[...document.querySelectorAll('#tip mark.filterHit')]
                     .map(m => m.textContent)""")


def set_filter(app, text):
    app.page.fill("#filter", text)
    app.page.wait_for_function("t => filterText === t", arg=text)


def test_terms_are_marked_in_the_tooltip(opened):
    set_filter(opened, "office wpa2")

    marks = tip_marks(opened, "Office")

    # Case as written in the tooltip, not as typed
    assert "Office" in marks
    assert "WPA2" in marks


def test_mac_piece_is_marked(opened):
    set_filter(opened, "00:02")

    assert "00:02" in tip_marks(opened, "Office")


def test_key_value_terms_mark_nothing(opened):
    set_filter(opened, "ch:1")

    assert tip_marks(opened, "Office") == []


def test_no_filter_no_marks(opened):
    set_filter(opened, "")

    assert tip_marks(opened, "Office") == []


def test_marks_leave_the_text_as_it_was(opened):
    before = opened.js("""(() => {
        showTip(networkTooltip(networks.find(n => n.ssid === 'Office')),
                10, 10, true);
        return document.querySelector('#tip .tipDetails').textContent;
    })()""")

    set_filter(opened, "a")
    tip_marks(opened, "Office")

    after = opened.js(
        "document.querySelector('#tip .tipDetails').textContent")

    assert after == before
    assert opened.errors == []


def sta_tip_marks(app, text):
    app.page.fill("#stationFilter", text)
    app.page.wait_for_function("t => stationFilterText === t", arg=text)
    app.js("""showTip(clientTooltip(stations.find(
                  c => c.mac === '02:00:00:00:01:01')), 10, 10, true)""")

    return app.js("""[...document.querySelectorAll('#tip mark.filterHit')]
                     .map(m => m.textContent)""")


def test_station_filter_marked_in_station_tooltip(opened):
    opened.page.evaluate("updateClients()")
    opened.page.wait_for_function("() => stations.length > 0")
    opened.tab("Stations")

    assert "01:01" in sta_tip_marks(opened, "01:01")
    assert sta_tip_marks(opened, "ch:1") == []


def test_network_filter_not_marked_in_station_tooltip(opened):
    set_filter(opened, "00:01")
    opened.page.evaluate("updateClients()")
    opened.page.wait_for_function("() => stations.length > 0")
    opened.tab("Stations")

    assert sta_tip_marks(opened, "") == []


def test_filter_words_mark_what_they_stand_for(opened):
    fields = {"mld": "02:00:00:00:00:02", "mlolink": 1, "mlof": 3,
              "std": 7, "channel": 36, "bandwidth": 80, "center": 42,
              "nss": 2}

    def marks(word):
        set_filter(opened, word)
        opened.js("""f => showTip(networkTooltip(Object.assign({},
            networks.find(n => n.ssid === 'Office'), f)), 10, 10, true)""",
                  fields)
        return [m.lower() for m in opened.js(
            """[...document.querySelectorAll('#tip mark.filterHit')]
               .map(m => m.textContent)""")]

    assert "multi-link" in marks("mlo")
    assert "wi-fi 7" in marks("wifi7")
    assert "80 mhz" in marks("80mhz")
    assert "2 spatial stream" in marks("2ss")


def test_hit_in_folded_details_shows_dot_and_topic(opened):
    # The vendor sits in the folded DEVICE / RADIO details at most
    opened.js("() => { tipMoreOpen = false; }")
    set_filter(opened, "basic")
    tip_marks(opened, "Office")
    res = opened.js("""() => ({
        dot: !!document.querySelector('#tip .tipMoreHit.on'),
        topics: [...document.querySelectorAll('#tip .tipTopic.hit')]
                    .map(t => t.textContent) })""")
    assert res["dot"]
    assert res["topics"]


def test_no_dot_without_hit_in_details(opened):
    set_filter(opened, "office")
    tip_marks(opened, "Office")
    assert not opened.js(
        "() => !!document.querySelector('#tip .tipMoreHit.on')")


def test_mbssid_marks_multiple_bssid(opened):
    opened.js("""() => { const n = networks.find(x => x.ssid === 'Office');
                         n.ntx = ['02:00:00:00:00:09', 1]; }""")
    opened.js("() => { tipMoreOpen = false; }")
    set_filter(opened, "mbssid")
    marks = tip_marks(opened, "Office")
    assert "Multiple BSSID" in marks
    assert opened.js("() => [...document.querySelectorAll("
                     "'#tip .tipTopic.hit')].map(t => t.textContent)") \
        == ["Device"]
