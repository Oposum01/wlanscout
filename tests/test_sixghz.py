"""The 6 GHz list: which AP announced a BSS, also after it aged out."""


def first_network(app):
    return app.js("({bssid: networks[0].bssid, ssid: networks[0].ssid, "
                  "channel: networks[0].channel})")


def text(app, html):
    return app.js("""h => { const d = document.createElement('div');
        d.innerHTML = h; return d.textContent; }""", html)


def test_reporter_from_the_network_table(opened):
    n = first_network(opened)
    entry = {"reporter": n["bssid"], "repssid": "Old name", "repch": 99}

    cell = text(opened, opened.js("e => sixReporterCell(e)", entry))

    # The table wins while the AP is in it
    assert cell.startswith(opened.js("b => apNameFor(b)", n["bssid"]))
    assert "ch %d" % n["channel"] in cell
    assert "(gone)" not in cell


def test_reporter_kept_after_it_left_the_table(opened):
    entry = {"reporter": "02:00:00:00:66:01", "repssid": "Adventureland",
             "repch": 36, "ssid": "Six", "bssid": "02:00:00:00:66:02",
             "ch": 37, "freq": 6135, "opclass": 131, "psd": 127}

    cell = text(opened, opened.js("e => sixReporterCell(e)", entry))
    tip = text(opened, opened.js("e => sixTooltip(e)", entry))

    assert cell == "Adventureland · 5 GHz ch 36 (gone)"
    assert "Announced by Adventureland (02:00:00:00:66:01), 5 GHz ch 36" \
        in tip
    assert "no longer in the network table" in tip


def test_older_firmware_leaves_the_address(opened):
    entry = {"reporter": "02:00:00:00:66:01", "ssid": "Six",
             "bssid": "02:00:00:00:66:02", "ch": 37, "freq": 6135,
             "opclass": 131, "psd": 127}

    cell = text(opened, opened.js("e => sixReporterCell(e)", entry))

    assert cell == "02:00:00:00:66:01 (gone)"


# As .233 heard the LX7300: its 6 GHz BSS announced from 2.4 and 5 GHz
LX = {"bssid": "02:00:00:00:66:C0", "ssid": "Six", "ch": 85, "freq": 6375,
      "width": 160, "opclass": 134, "psd": 20,
      "reporter": "02:00:00:00:66:A0", "repssid": "Six", "repch": 11,
      "reps": [["02:00:00:00:66:B0", "Six", 100, 134, 0],
               ["02:00:00:00:66:A0", "Six", 11, 134, 1]]}


def test_every_announcing_ap_one_line(opened):
    html = opened.js("e => sixReporterCell(e)", LX)
    lines = [text(opened, x) for x in html.split("<br>")]

    # One line for the one name, 2.4 GHz first
    assert lines == ["Six · 2.4 GHz ch 11 (gone), 5 GHz ch 100 (gone)"]

    # Another name, another line
    other = dict(LX, reps=LX["reps"] + [["02:00:00:00:77:01", "Lab", 36,
                                         134, 0]])
    html = opened.js("e => sixReporterCell(e)", other)
    assert [text(opened, x) for x in html.split("<br>")] == [
        "Six · 2.4 GHz ch 11 (gone), 5 GHz ch 100 (gone)",
        "Lab · 5 GHz ch 36 (gone)"]
    assert opened.js("e => sixWidths(e)", LX) == []

    tip = text(opened, opened.js("e => sixTooltip(e)", LX))
    assert "Announced by:Six (02:00:00:00:66:A0), 2.4 GHz ch 11 (gone)" \
        "Six (02:00:00:00:66:B0), 5 GHz ch 100 (gone)" in tip
    assert "| 160 MHz wide" in tip
    assert "An AP marked gone is no longer" in tip


def test_widths_that_disagree(opened):
    e = dict(LX, reps=[["02:00:00:00:66:B0", "Six", 100, 133, 0],
                       ["02:00:00:00:66:A0", "Six", 11, 134, 1]])

    assert opened.js("e => sixWidths(e)", e) == [80, 160]

    tip = text(opened, opened.js("e => sixTooltip(e)", e))
    assert "| 80 or 160 MHz wide" in tip
    assert "2.4 GHz ch 11, 160 MHz" in tip
    assert "5 GHz ch 100, 80 MHz" in tip
    assert "give different widths" in tip
