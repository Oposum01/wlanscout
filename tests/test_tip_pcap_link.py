"""The pcap link in the CAPTURE section of a tooltip."""



def first_station(app):
    # The station list comes with a later poll than the page
    app.page.wait_for_function("() => stations.length")
    return app.js("stations[0]")

def test_network_tooltip_links_its_capture(opened):
    html = opened.js("""() => {
        const n = Object.assign({}, networks[0], {pcapb: 1, pcapf: 3});
        return networkTooltip(n); }""")
    bssid = opened.js("() => networks[0].bssid")

    assert "latest beacon held, 3 further frames <a class='dl' " \
        "target='_blank' onclick='return apiLink(event, this)' " \
        "href='/api/pcap?ta=" + bssid + "'>[pcap]</a>" in html


def test_network_tooltip_without_capture_no_link(opened):
    html = opened.js("""() => networkTooltip(Object.assign({}, networks[0],
        {pcapb: 0, pcapf: 0}))""")

    assert "no beacon held" in html
    assert "/api/pcap?ta=" not in html


def test_station_tooltip_links_its_capture(opened):
    html = opened.js("""() => {
        const c = Object.assign({}, stations[0] ||
                                    window.clients[0], {pcapf: 2});
        return clientTooltip(c); }""")

    assert "2 frames in the buffer <a class='dl'" in html
    assert "[pcap]</a>" in html


def test_station_tooltip_without_frames_no_link(opened):
    html = opened.js("""() => clientTooltip(Object.assign({},
        stations[0] || window.clients[0], {pcapf: 0}))""")

    assert "nothing in the buffer" in html
    assert "/api/pcap?ta=" not in html


def note_with(app, fn, obj, start):
    return app.js("""([fn, o, start]) => (window[fn] || eval(fn))(o)
        .map(x => x[1]).find(x => x.startsWith(start)) || ''""",
                  [fn, obj, start]).replace("&amp;", "&")


def test_notes_link_the_frames_they_go_by(opened):
    n = opened.js("networks[0]")
    # Timestamp 0 in probe responses: those of this BSS
    t = note_with(opened, "networkNotes", dict(n, ptsf=[5, 0], tsfup=100),
                  "Timestamp 0")
    assert "/api/pcap?ta=" + n["bssid"] + "&st=5" in t

    c = first_station(opened)
    # A rejected association: that AP's (re)association responses
    t = note_with(opened, "stationNotes",
                  dict(c, status=17, statusbss="02:00:00:00:00:77"),
                  "Last association rejected")
    assert "/api/pcap?ta=02:00:00:00:00:77&st=1,3" in t

    # In a snapshot none: the live buffers hold other frames
    assert "/api/pcap" not in opened.js(
        """(c) => { snapshotView = true;
            const t = stationNotes(c).map(x => x[1]).join(' ');
            snapshotView = false; return t; }""",
        dict(c, status=17, statusbss="02:00:00:00:00:77"))


def test_filter_does_not_search_link_markup(opened):
    c = first_station(opened)
    got = opened.js("""(c) => { stationFilterText = 'st=1,3';
        const r = stationMatches(c); stationFilterText = ''; return r; }""",
                    dict(c, status=17, statusbss="02:00:00:00:00:77"))
    assert got is False
