"""Wi-Fi 7 wider than VHT/HE Operation say: a LANCOM LX7300 on
channel 64 gives 80 MHz there and 160 MHz around channel 50 in EHT
Operation, channel 40 punctured."""

from test_tooltip import tooltip

LX = {"channel": 64, "bandwidth": 80, "center": 58,
      "eht": [160, 50, 2], "std": 7}


def ap(app, fields):
    return app.js("""f => Object.assign({},
        networks.find(x => x.ssid === 'Plain'), f)""", fields)


def test_width_is_the_eht_one(opened):
    n = ap(opened, LX)

    assert opened.js("n => networkWidthMHz(n)", n) == 160
    assert opened.js("n => networkCenterFreq(n)", n) == 5250
    assert opened.js("n => widthText(n)", n) == "160 MHz"


def test_tooltip_names_both_widths(opened):
    text = tooltip(opened, LX)

    assert "64 · 160 MHz for Wi-Fi 7, 80 MHz for older stations · " \
        "5170–5330 MHz (centre channel 50, 5250 MHz)" in text
    # The punctured channel now lies in the width given
    assert "40 left out (5190–5210 MHz), bitmap 0x0002" in text


def test_narrower_eht_changes_nothing(opened):
    n = ap(opened, {"channel": 64, "bandwidth": 80, "center": 58,
                    "eht": [80, 58, 0]})

    assert opened.js("n => networkWidthMHz(n)", n) == 80
    assert opened.js("n => widthText(n)", n) == "80 MHz"
    assert "older stations" not in tooltip(opened, {"eht": [80, 58, 0],
                                                    "bandwidth": 80,
                                                    "center": 58,
                                                    "channel": 64})


def test_filter_finds_either_width(app):
    for n in app.api["networks"]["networks"]:
        if n["ssid"] == "Plain":
            n.update(LX)

    app.open()

    for word in ["160mhz", "80mhz"]:
        app.page.fill("#filter", word)
        app.page.wait_for_function("t => filterText === t", arg=word)

        assert "Plain" in app.js(
            "networks.filter(matchesFilter).map(n => n.ssid)"), word
