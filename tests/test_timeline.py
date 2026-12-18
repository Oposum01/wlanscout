"""Timeline: per BSS the minutes it was heard in over the last 24 h
(/api/timeline), green heard, red listened to but not heard, grey no
data; a column (hidden at first) and a row in the tooltip's TIME."""

import base64

N = 1440


def row(minutes_ago):
    """Bits LSB first, bit k = minute N - 1 - k ago"""
    b = bytearray(N // 8)
    for ago in minutes_ago:
        k = N - 1 - ago
        b[k >> 3] |= 1 << (k & 7)
    return base64.b64encode(bytes(b)).decode()


def with_timeline(app, bssid, ch, known, heard, listened):
    app.api["timeline"] = {
        "minutes": N, "uptime": 2000,
        "ch": {str(c): row(m) for c, m in listened.items()},
        "nets": [{"b": bssid, "ch": ch, "known": known, "t": row(heard)}]}


def states(app, bssid, span):
    return app.js("([b, s]) => [...timelineStates(b).slice(-s)]",
                  [bssid, span])


def test_heard_missed_and_no_data(app):
    b = app.api["networks"]["networks"][0]["bssid"]
    # Known for 8 min, heard 7..5 and 1 min ago; the channel listened
    # to throughout but 2 min ago
    with_timeline(app, b, 36, 8, [7, 6, 5, 1],
                  {36: [m for m in range(20) if m != 2]})
    app.open()
    app.js("loadTimeline()")
    app.page.wait_for_function("(b) => timeline.has(b)", arg=b)

    # 10 min ago .. now: before it was known grey, the minute under
    # way not red
    assert states(app, b, 11) == [0, 0, 2, 1, 1, 1, 2, 2, 0, 1, 0]
    assert app.js("(b) => timelineMissed(b, 120)", b) == 3


def test_24_ghz_listened_on_a_neighbour(app):
    b = app.api["networks"]["networks"][0]["bssid"]
    # On channel 3: the sweep on 1 hears it, one on 11 does not
    with_timeline(app, b, 3, 30, [], {1: [4], 11: [5]})
    app.open()
    app.js("loadTimeline()")
    app.page.wait_for_function("(b) => timeline.has(b)", arg=b)

    assert states(app, b, 7) == [0, 0, 2, 0, 0, 0, 0]


def test_column_fetches_and_draws(app):
    b = app.api["networks"]["networks"][0]["bssid"]
    with_timeline(app, b, 36, 100, list(range(0, 100, 2)), {36: range(100)})
    app.open()

    # Hidden at first: nothing asked
    assert "Timeline" not in app.js(
        "[...document.querySelectorAll('#networkHead th')].map(t => t.innerText)")
    assert "/api/timeline" not in app.http_api

    box = app.page.locator(".colChooser[data-table=networks]")
    box.locator(".colBtn").click()
    box.locator("label", has_text="Timeline 2h").locator("input").check()

    app.page.wait_for_function(
        "(b) => document.querySelector(`#networkTable tr[data-bssid='${b}'] img.tlBar`)",
        arg=b)
    assert "/api/timeline" in app.http_api


def test_tooltip_row(app):
    b = app.api["networks"]["networks"][0]["bssid"]
    with_timeline(app, b, 36, 9, [9, 8, 7, 3], {36: range(10)})
    app.open()

    text = lambda: app.js("""(b) => { tipMoreOpen = true;
        const d = document.createElement('div');
        d.innerHTML = networkTooltip(networks.find(n => n.bssid === b));
        return d.innerText; }""", b)

    assert "loading…" in text()
    app.page.wait_for_function("(b) => timeline.has(b)", arg=b)
    assert "last 24 h: heard in 4 min, not heard in 5 min the sweep " \
        "listened" in text()


def test_nothing_from_the_sensor_in_a_snapshot(app):
    app.open()
    app.js("snapshotView = {answers: {}}")
    app.js("loadTimeline()")
    app.page.wait_for_timeout(200)
    assert "/api/timeline" not in app.http_api
