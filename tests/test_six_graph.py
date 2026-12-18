"""The 6 GHz view of the BSSID graph: a button at the right end of the
heading, greyed out without 6 GHz networks; all at one height, since
the sensor has no RSSI for them."""


def entry(bssid, ch, width, opclass, prof=None):
    e = {"bssid": bssid, "ssid": "Office", "ch": ch,
         "freq": 5950 + 5 * ch, "width": width, "opclass": opclass,
         "same": 1, "colocated": 1, "unsolicited": 0, "psd": 127,
         "shortssid": 0, "reporter": "02:00:00:00:00:02",
         "repssid": "Office", "repch": 36,
         "reps": [["02:00:00:00:00:02", "Office", 36, opclass, 1]],
         "reports": 3, "age": 1}
    if prof:
        e["prof"] = prof
    return e


def buttons(app):
    return app.js("() => { drawNetworkGraph(); "
                  "return graphBandButtons.map(b => b.band); }")


def test_button_greyed_without_six(app):
    app.open()
    assert "6off" in buttons(app)
    # A click on it does nothing
    app.js("() => setGraphBand(graphBand)")
    assert app.js("graphBand") != "6"


def open_six(app, *entries):
    app.api["networks"]["sixghz"] = list(entries)
    app.open()
    app.page.wait_for_function("() => sixGhzList.length")


def test_button_switches_to_six_and_back(app):
    open_six(app, entry("02:00:00:00:00:C0", 37, 160, 134))
    assert "6" in buttons(app)

    app.js("() => setGraphBand('6')")
    assert app.js("sixHits.length") == 1
    # Only the 6 GHz button, lit, to go back
    assert buttons(app) == ["6"]
    assert app.js("shownGraphBand()") == ""
    # Only the 6 GHz list below the graph
    hidden = "() => ['networkTableBox', 'networkTableHelp'].map(i => " \
             "document.getElementById(i).style.display)"
    assert app.js(hidden) == ["none", "none"]
    assert app.page.locator("#sixTable").is_visible()

    app.js("() => setGraphBand('')")
    assert app.js("sixHits.length") == 0
    assert app.js(hidden) == ["", ""]


def test_the_six_button_says_back(app):
    open_six(app, entry("02:00:00:00:00:C0", 37, 160, 134))
    P = """() => { const P = CanvasRenderingContext2D.prototype;
        const t = P.fillText, got = [];
        P.fillText = function (s, x, y) { got.push(s);
                                          return t.call(this, s, x, y); };
        try { drawNetworkGraph(); } finally { P.fillText = t; }
        return got; }"""
    assert "6 GHz" in app.js(P)
    app.js("() => setGraphBand('6')")
    texts = app.js(P)
    assert "Back to 2.4/5 GHz" in texts and "6 GHz" not in texts

    # Clicked there, back to 2.4 and 5 GHz
    b = app.js("() => { drawNetworkGraph(); return graphBandButtons[0]; }")
    app.page.locator("#networkGraph").click(
        position={"x": (b["x0"] + b["x1"]) / 2, "y": 12})
    assert app.js("graphBand") == ""

def test_one_height_and_hit(app):
    open_six(app, entry("02:00:00:00:00:C0", 37, 160, 134),
             entry("02:00:00:00:00:D0", 5, 20, 131))
    app.js("() => setGraphBand('6')")
    hits = app.js("() => sixHits.map(h => [h.e.bssid, h.y, "
                  "(h.xl + h.xr) / 2, h.bottom])")
    assert len({h[1] for h in hits}) == 1

    narrow = next(h for h in hits if h[0] == "02:00:00:00:00:D0")
    assert app.js("([x, y]) => sixAt(x, y).bssid",
                  [narrow[2], (narrow[1] + narrow[3]) / 2]) == \
        "02:00:00:00:00:D0"


def test_span_from_class_or_description(opened):
    span = "e => sixGraphSpan(e)"
    # 160 MHz around primary 37: the block of centre channel 47
    assert opened.js(span, {"ch": 37, "width": 160}) == \
        {"width": 160, "centre": 6185}
    # Described: its own centre, 320 MHz on channel 63
    assert opened.js(span, {"ch": 93, "width": 160,
                            "prof": {"width": 320, "centre": 63}}) == \
        {"width": 320, "centre": 6265}
    assert opened.js(span, {"ch": 5, "width": 20}) == \
        {"width": 20, "centre": 5975}


def test_whole_band_once_one_is_beyond_europe(app):
    open_six(app, entry("02:00:00:00:00:C0", 101, 20, 131))
    app.js("() => setGraphBand('6')")
    # Channel 101 (6455 MHz) lies inside, not at the right edge
    right = app.js("() => sixHits[0].xr")
    width = app.js("document.getElementById('networkGraph').clientWidth")
    assert right < width * 0.6


def test_not_restored_at_start(app):
    open_six(app, entry("02:00:00:00:00:C0", 37, 160, 134))
    app.js("() => setGraphBand('6')")
    app.page.reload()
    app.page.wait_for_function("() => sixGhzList.length")
    assert app.js("graphBand") == ""


def test_same_radio_gives_the_centre(app):
    # Two BSSIDs of one radio on 65, class 137: the described one at
    # 320-2 (centre 63), the nontransmitted one follows it
    described = entry("02:00:00:00:00:C2", 65, 320, 137,
                      {"width": 320, "centre": 63, "primary": 65,
                       "age": 5, "from": 5, "via": "02:00:00:00:00:02",
                       "link": 2})
    other = entry("02:00:00:00:00:C3", 65, 320, 137)
    open_six(app, described, other)

    span = app.js("() => sixGraphSpan(sixGhzList[1])")
    assert span["centre"] == 5950 + 5 * 63 and "unsure" not in span
    assert "like 02:00:00:00:00:C2" in app.js("() => sixSpanText(sixGhzList[1])")


def test_320_raster_left_open_is_dashed(app):
    open_six(app, entry("02:00:00:00:00:C3", 65, 320, 137))
    assert app.js("() => sixGraphSpan(sixGhzList[0]).unsure") is True
    assert "320-1 or 320-2" in app.js("() => sixTooltip(sixGhzList[0])")
    # Channels 1 to 29 lie in 320-1 only
    assert "unsure" not in app.js("e => sixGraphSpan(e)",
                                  {"ch": 5, "width": 320})


def test_description_before_a_channel_change_is_dropped(app):
    # Described on 93, the RNR now gives channel 1
    moved = entry("02:00:00:00:00:C0", 1, 160, 134,
                  {"width": 320, "centre": 63, "primary": 93, "age": 224,
                   "stale": 1, "from": 5, "via": "02:00:00:00:00:02",
                   "link": 3})
    open_six(app, moved)

    e = app.js("() => sixGhzList[0]")
    assert "prof" not in e and e["moved"]["ch"] == 93
    assert app.js("() => sixGraphSpan(sixGhzList[0])") == \
        {"width": 160, "centre": 6025}
    assert "Described on ch 93 (320 MHz) 224 s ago, before a channel " \
           "change" in app.js("() => sixTooltip(sixGhzList[0])")
    # Without the sensor seeing the move a mismatch stays a description
    moved["prof"].pop("stale")
    open_six(app, moved)
    assert app.js("() => sixGhzList[0].prof.primary") == 93


def test_320_in_europe_stays_in_range(app):
    # Primary 65, class 137: 320-1 (centre 95) ends at 6585 MHz, beyond
    # Europe; with a German AP announcing it, 320-2 (centre 63)
    e = entry("02:00:00:00:00:C3", 65, 320, 137)
    open_six(app, e)
    app.js("""() => { const ap = networks.find(o => o.bssid ===
                          '02:00:00:00:00:02') || networks[0];
                      ap.bssid = '02:00:00:00:00:02'; ap.cc = 'DE '; }""")
    span = app.js("() => sixGraphSpan(sixGhzList[0])")
    assert span["centre"] == 5950 + 5 * 63 and span["unsure"] is True

    # Elsewhere 320-1, but as a guess it does not widen the axis
    app.js("() => { networks.forEach(o => o.cc = 'US'); }")
    assert app.js("() => sixGraphSpan(sixGhzList[0]).centre") == 5950 + 5 * 95
    app.js("() => setGraphBand('6')")
    # The axis stays at 6425 MHz: the guess runs past its right edge
    right = app.js("() => sixHits[0].xr")
    width = app.js("document.getElementById('networkGraph').clientWidth")
    assert right > width


def test_bell_entry_of_a_heard_bss_leaves_the_six_view(app):
    open_six(app, entry("02:00:00:00:00:C0", 37, 160, 134))
    heard = app.js("networks.find(n => !n.six).bssid")

    app.js("() => setGraphBand('6')")
    app.js("(b) => filterChange(b)", heard)
    assert app.js("graphBand") == ""
    assert app.js("document.getElementById('filter').value") == heard
    assert app.js("document.getElementById('networkTableBox')"
                  ".style.display") == ""

    # One known only on 6 GHz keeps the 6 GHz view
    app.js("() => setGraphBand('6')")
    app.js("() => filterChange('02:00:00:00:00:C0')")
    assert app.js("graphBand") == "6"


def test_punctured_described_link_is_hatched(app):
    # 320 MHz centre 63 (6105-6425), 6 and 7 of 16 left out: ch 33, 37
    open_six(app, entry("02:00:00:00:00:C0", 65, 320, 137,
                        prof={"age": 5, "from": 5,
                              "via": "02:00:00:00:00:02", "link": 3,
                              "primary": 65, "width": 320, "centre": 63,
                              "punct": 0b11000000}))
    app.js("() => setGraphBand('6')")
    got = app.js("""() => {
        drawNetworkGraph();
        const h = sixHits[0];
        const sub = (h.xr - h.xl) / 16;
        return h.punct.map(([a, b]) =>
            [Math.round((a - h.xl) / sub), Math.round((b - h.xl) / sub)]);
    }""")
    assert got == [[6, 8]]

    # Without a description nothing is hatched
    open_six(app, entry("02:00:00:00:00:C0", 65, 320, 137))
    app.js("() => setGraphBand('6')")
    assert app.js("() => { drawNetworkGraph(); "
                  "return sixHits[0].punct; }") == []


def test_band_button_taller_for_a_finger(app):
    open_six(app, entry("02:00:00:00:00:C0", 37, 160, 134))
    got = app.js("""() => {
        drawNetworkGraph();
        const b = graphBandButtons.find(b => b.band === '6');
        const x = (b.x0 + b.x1) / 2, y = b.y1 + 8;
        lastPointerType = 'mouse';
        const mouse = bandButtonAt(x, y);
        lastPointerType = 'touch';
        const touch = bandButtonAt(x, y);
        const above = bandButtonAt(x, b.y0 - 3);
        lastPointerType = 'mouse';
        return [mouse, touch, above];
    }""")
    assert got == [None, "6", None]
