"""The BSS tooltip in two levels: an overview in plain words, the
notes, then the details by topic, folded until opened once."""


def tooltip(app, fold=None):
    app.open()
    return app.js("""fold => {
        if (fold !== null) tipMoreOpen = fold;
        const n = networks.find(x => x.ssid === 'Office');
        n.wmm = [0x80, 0x03, 0xA4, 0, 0, 0x27, 0xA4, 0, 0,
                 0x42, 0x43, 94, 0, 0x62, 0x32, 47, 0];
        n.htprot = 3;
        const d = document.createElement('div');
        d.innerHTML = networkTooltip(n);
        document.body.append(d);
        const out = { text: d.innerText, html: d.innerHTML };
        d.remove();
        return out; }""", fold)


def test_details_folded_by_default(app):
    t = tooltip(app)
    # The figures are folded away, the note about them is not
    assert "AIFSN" not in t["text"]
    assert "HT protection on: a client without HT" in t["text"]
    assert "<details class=\"tipMore\"" in t["html"]
    assert " open" not in t["html"].split("<details")[1].split(">")[0]


def test_bar_counts_and_names_the_topics(app):
    t = tooltip(app)
    bar = t["text"].split("NOTES")[1]
    assert " more \u00b7 Capabilities \u00b7 Airtime" in bar
    assert "Capture" in bar


def test_notes_above_the_details(app):
    html = tooltip(app, True)["html"]
    assert html.index("NOTES") < html.index("tipMore")
    assert html.index("tipMore") < html.index("AIRTIME")


def test_details_open_when_unfolded(app):
    t = tooltip(app, True)
    assert "VO AIFSN 2" in t["text"]
    assert "non-HT mixed" in t["text"]


def show(app, how):
    app.js("""how => {
        lastPointerType = 'mouse';
        const n = networks.find(x => x.ssid === 'Office');
        if (how === 'pin') pinTip(networkTooltip(n), 10, 10);
        else showTip(networkTooltip(n), 10, 10, true);
    }""", how)
    return app.js("document.querySelector('#tip .tipMore').open")


def test_folded_hovering_and_pinned(app):
    app.open()
    assert show(app, "hover") is False
    # A click pins it, still folded: the bar unfolds it
    assert show(app, "pin") is False

    app.js("""() => { const m = document.querySelector('#tip .tipMore');
                      m.open = true; tipMoreToggled(true); }""")
    # A refresh keeps it unfolded
    app.js("""() => showTip(networkTooltip(networks.find(
                  x => x.ssid === 'Office')), 10, 10)""")
    assert app.js("document.querySelector('#tip .tipMore').open") is True

    # Closed, the next one starts folded again
    app.js("() => { tipPinned = false; hideTip(); }")
    assert show(app, "pin") is False


def test_unfolded_tooltip_moved_onto_the_screen(app):
    app.open()
    app.page.set_viewport_size({"width": 1000, "height": 700})
    app.js("""() => { lastPointerType = 'mouse';
        const n = networks.find(x => x.ssid === 'Office');
        n.wmm = [0x80, 0x03, 0xA4, 0, 0, 0x27, 0xA4, 0, 0,
                 0x42, 0x43, 94, 0, 0x62, 0x32, 47, 0];
        pinTip(networkTooltip(n), 300, 500); }""")
    app.js("""() => { const m = document.querySelector('#tip .tipMore');
                      m.open = true; tipMoreToggled(true); }""")
    bottom = app.js("document.getElementById('tip')"
                    ".getBoundingClientRect().bottom")
    assert bottom <= 700
