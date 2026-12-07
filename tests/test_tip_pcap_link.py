"""The pcap link in the CAPTURE section of a tooltip."""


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
