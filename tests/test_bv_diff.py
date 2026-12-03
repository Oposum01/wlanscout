"""The Beacons tab: every line of a version's difference opens to the
element's octets, added and dropped elements as well as changed ones."""


def diff(opened, older, newer):
    return opened.js("""([a, b]) => {
        const f = h => Uint8Array.from(h.match(/../g), x => parseInt(x, 16));
        const d = document.createElement('div');
        d.innerHTML = bvDiff(f(a), f(b), []);
        return [...d.querySelectorAll('details')].map(x =>
            [x.querySelector('summary').textContent,
             x.querySelector('code').innerHTML.replace(/<br>/g, ' ')]); }""", [older, newer])


HEAD = "8000" + "0000" + "ff" * 6 + "02aabbccdd01" * 2 + "0000" + "00" * 8 + \
       "6400" + "1104"
SSID = "00034c6162"
OBSS = "4a0e" + "1400" * 7
HT_OP = "3d16" + "06" + "00" * 21
HT_OP_2 = "3d16" + "06" + "04" + "00" * 20


def test_added_and_dropped_elements_open_too(opened):
    added = diff(opened, HEAD + SSID, HEAD + SSID + OBSS)
    dropped = diff(opened, HEAD + SSID + OBSS, HEAD + SSID)

    assert len(added) == 1 and added[0][0].startswith("+ 74")
    assert added[0][1] == "1400" * 7

    assert len(dropped) == 1 and dropped[0][0].startswith("− 74")
    assert dropped[0][1] == "1400" * 7


def test_a_changed_element_shows_both(opened):
    changed = diff(opened, HEAD + SSID + HT_OP, HEAD + SSID + HT_OP_2)

    assert len(changed) == 1 and changed[0][0].startswith("~ 61")
    assert changed[0][1].split() == ["06" + "00" * 21, "0604" + "00" * 20]
