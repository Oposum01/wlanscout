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
    # The network table stays as it is
    assert app.js("shownGraphBand()") == ""

    app.js("() => setGraphBand('')")
    assert app.js("sixHits.length") == 0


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
