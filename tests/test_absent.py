"""Absent networks: out of the table, their data kept by the sensor
(/api/networks?absent=1), shown below the table on request; Known and
Seen; absences and a time plan read from them."""

import copy


def absent_setup(app, abs_=None):
    nets = app.api["networks"]["networks"]
    gone = copy.deepcopy(nets[0])
    gone.update({"bssid": "02:00:00:00:0A:B5", "ssid": "Gone", "age": 7200,
                 "seen": 90000, "since": 80000})
    if abs_:
        gone["abs"] = abs_
    app.api["networks"]["absent"] = 1
    app.api["networks?absent=1"] = {"networks": [gone]}
    app.open()
    return gone


def rows(app):
    return app.js("""[...document.querySelectorAll('#networkTable tr')]
        .map(r => [r.dataset.bssid, r.classList.contains('absentRow')])""")


def test_absent_view_shows_only_them(app):
    absent_setup(app)
    assert app.js("absentBtn.innerText") == "Absent (1)"
    assert "1 absent" in app.js("filterInfo.innerText")

    app.js("toggleAbsent()")
    app.page.wait_for_function("() => absentNetworks.length === 1")
    assert rows(app) == [["02:00:00:00:0A:B5", True]]
    assert app.js("absentBtn.innerText") == "Back to live"
    assert app.js("filterInfo.innerText").startswith("1 absent networks")

    # The graph too, dashed, as last heard
    dashes = app.js("""() => { const P = CanvasRenderingContext2D.prototype;
        const d = P.setLineDash, got = [];
        P.setLineDash = function (a) { if (this.canvas.id === 'networkGraph')
            got.push(a.length); return d.call(this, a); };
        try { drawNetworkGraph(); } finally { P.setLineDash = d; }
        return [graphHits.map(h => h.n.bssid), got.some(x => x > 0)]; }""")
    assert dashes == [["02:00:00:00:0A:B5"], True]

    # The filter goes for them as well
    app.js("""() => { filterText = 'nothing-like-it'; updateNetworkTable(); }""")
    assert rows(app) == []
    app.js("""() => { filterText = ''; updateNetworkTable(); }""")

    # Back to live
    app.js("toggleAbsent()")
    r = rows(app)
    assert len(r) > 1 and not any(b for _, b in r)
    app.js("drawNetworkGraph()")
    assert not app.js("graphHits.some(h => h.n.bssid === '02:00:00:00:0A:B5')")


def six_entry(bssid, ssid, age):
    return {"bssid": bssid, "ssid": ssid, "ch": 37, "freq": 6135,
            "width": 80, "opclass": 133, "same": 0, "colocated": 1,
            "unsolicited": 0, "psd": 127, "shortssid": 0,
            "reporter": "02:00:00:00:00:02", "repssid": "Office",
            "repch": 36, "reps": [["02:00:00:00:00:02", "Office", 36, 133, 0]],
            "reports": 2, "age": age}


def test_six_absent_only_in_the_absent_view(app):
    app.api["networks"]["sixghz"] = [
        six_entry("02:00:00:00:06:01", "Live6", 1)]
    app.api["networks"]["absentsix"] = 1
    absent_setup(app)
    app.api["networks?absent=1"]["sixghz"] = [
        six_entry("02:00:00:00:06:02", "Gone6", 900)]
    six = """() => [...document.querySelectorAll('#sixTable tr')]
        .map(r => r.innerText)"""

    app.page.wait_for_function("() => sixGhzList.length === 1")
    assert "Live6" in " ".join(app.js(six))

    app.js("toggleAbsent()")
    app.page.wait_for_function("() => absentSix.length === 1")
    t = " ".join(app.js(six))
    assert "Gone6" in t and "Live6" not in t
    assert "absent" in t

    # Both views at once: the 6 GHz graph of the absent ones
    app.js("setGraphBand('6')")
    assert app.js("showAbsent") is True
    assert app.js("sixShown().map(e => e.ssid)") == ["Gone6"]

    tip = app.js("""() => { const d = document.createElement('div');
        d.innerHTML = sixTooltip(absentSix[0]); return d.innerText; }""")
    assert "Absent: not announced for 15 min" in tip

    app.js("toggleAbsent()")
    assert app.js("sixShown().map(e => e.ssid)") == ["Live6"]


def test_absent_age_in_larger_units(app):
    absent_setup(app)
    app.js("toggleAbsent()")
    app.page.wait_for_function("() => absentNetworks.length === 1")
    n = app.js("absentNetworks[0]")

    # 7200 s: in hours, as Known counts
    assert app.js("(n) => cellText(n, 'age')", n) == "2 h"
    assert app.js("[999, 1000, 3599, 90000].map(ageCellText)") == \
        ["999 s", "16 min", "59 min", "1 d"]


def test_absent_tooltip_says_so(app):
    absent_setup(app)
    app.js("toggleAbsent()")
    app.page.wait_for_function("() => absentNetworks.length === 1")
    text = app.js("""() => { const d = document.createElement('div');
        d.innerHTML = networkTooltip(absentNetworks[0]); return d.innerText; }""")
    assert "Absent: not heard for 2 h, shown as it was then" in text
    assert "heard again for 22 h 13 min" in text


def test_bell_opens_absent_or_says_it_is_gone(app):
    absent_setup(app)
    app.js("filterChange('02:00:00:00:0A:B5')")
    app.page.wait_for_function("() => showAbsent && absentNetworks.length")
    assert [b for b, _ in rows(app)] == ["02:00:00:00:0A:B5"]

    # A live one from the bell: back out of the Absent view
    live = app.js("networks[0].bssid")
    app.js("(b) => filterChange(b)", live)
    assert app.js("showAbsent") is False

    app.js("filterChange('02:00:00:00:0F:FF')")
    app.page.wait_for_function("() => absentMissing === '02:00:00:00:0F:FF'")
    assert "02:00:00:00:0F:FF is no longer held" in \
        app.js("filterInfo.innerText")


def test_seen_column_and_text(app):
    absent_setup(app)
    n = {"bssid": "02:00:00:00:00:09", "age": 1, "seen": 90000,
         "since": 3700}
    assert app.js("(n) => [cellText(n, 'seen'), cellText(n, 'since')]",
                  n) == ["1 d", "1 h"]
    h = app.js("columns.map(c => c.label)")
    assert h.index("Known") + 1 == h.index("Seen for")
    assert h.index("Seen for") + 1 == h.index("Age")


def test_schedule_note_from_absences(app):
    app.open()
    # Two nights 23:00-06:00 on the sensor's clock, its zone included
    nights = app.js("""() => {
        const now = Date.now() / 1000;
        const tz = tzOffsetSeconds(now);
        let base = Math.floor((now + tz) / 86400) * 86400 + 23 * 3600 - tz;
        if (base > now) base -= 86400;
        return [2, 1].map(d => { const off = base - d * 86400;
            return [Math.round(now - off), Math.round(now - off - 7 * 3600)]; });
    }""")

    got = app.js("""(abs) => {
        const n = Object.assign({}, networks[0], {abs});
        const t = networkNotes(n).map(x => x[1]).find(x =>
            x.startsWith('Switched off on a schedule'));
        return [t || '', absencesText(n)]; }""", nights)
    assert "not heard from about 23:00 to 06:00, 2 times" in got[0]
    assert "23:00 \u2013" in got[1]

    # Once only, or at different times: no note
    got = app.js("""(abs) => { const n = Object.assign({}, networks[0],
        {abs}); return networkNotes(n).some(x =>
        x[1].startsWith('Switched off on a schedule')); }""",
                 [nights[0], [nights[1][0] - 3 * 3600, nights[1][1]]])
    assert got is False
