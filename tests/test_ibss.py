"""Ad-hoc networks (IBSS): Capabilities column, tooltip and filter."""

from test_tooltip import tooltip


def with_ibss(app, **fields):
    """The Plain network turned into an IBSS before the page loads."""
    for n in app.api["networks"]["networks"]:
        if n["ssid"] == "Plain":
            n.update(ibss=1, **fields)

    return app.open()


def caps_of(app, ssid):
    return app.js("""s => apCapsText(networks.find(n => n.ssid === s))""",
                  ssid)


def test_ad_hoc_in_the_capabilities(app):
    with_ibss(app, atim=0)

    assert caps_of(app, "Plain").startswith("Ad-hoc")
    assert "Ad-hoc" not in caps_of(app, "Office")


def test_tooltip_explains_ibss_and_atim(opened):
    text = tooltip(opened, {"ibss": 1, "atim": 0})

    assert "IBSS, no access point" in text
    assert "ATIM window 0 (no power save)" in text

    assert "ATIM window 10 TU" in tooltip(opened, {"ibss": 1, "atim": 10})

    # Firmware before 1.77.0 sends neither
    assert "IBSS" not in tooltip(opened, {})


def test_filter_finds_ad_hoc(app):
    with_ibss(app, atim=0)

    for word in ["ibss", "adhoc", "ad-hoc"]:
        app.page.fill("#filter", word)
        app.page.wait_for_timeout(100)

        assert app.js("networks.filter(matchesFilter).map(n => n.ssid)") \
            == ["Plain"], word


# ---- members and the one shown (3.1.13) ----

import shutil  # noqa: E402
import subprocess  # noqa: E402

import pytest  # noqa: E402
from sketch import sketch_text  # noqa: E402

SHOWN = r"""
#include <cstdio>
#include <cstdint>
#include <cstring>

#define NETWORK_TIMEOUT_MS 60000

struct WiFiNetwork
{
    uint8_t ibssShown[6];
};

%s

int main()
{
    static const uint8_t bssid[6] = { 0x02, 0xCA, 0xFE, 0xCA, 0xCA, 0x40 };
    WiFiNetwork n = {};
    unsigned last, ch, now;
    int rssi;
    bool first = true;

    // Lines of "member channel rssi ms": prints "taken" per beacon
    while (scanf("%%x %%u %%d %%u", &last, &ch, &rssi, &now) == 4)
    {
        uint8_t ta[6] = { 0xAC, 0x86, 0x74, 0, 0, (uint8_t)last };
        bool took = ibssShows(n, first, bssid, ta, ch, rssi, now);
        first = false;
        printf("%%d:%%02X\n", took, n.ibssShown[5]);
    }

    int kept = 0;
    for (int i = 0; i < IBSS_MEMBERS; i++)
        kept += ibssMembers[i].valid;
    printf("members %%d\n", kept);
}
"""


@pytest.fixture(scope="module")
def shown(tmp_path_factory):
    if not shutil.which("g++"):
        pytest.skip("no g++")

    src = sketch_text()
    a = src.index("#define IBSS_MEMBERS")
    b = src.index("IbssMember ibssMembers[IBSS_MEMBERS];")
    model = src[a:b] + "IbssMember ibssMembers[IBSS_MEMBERS];\n"
    c = src.index("// An ad-hoc network's member, nullptr when not kept")
    d = src.index("bool ibssShows(")
    code = src[c:src.index("\n}\n", d) + 3]

    t = tmp_path_factory.mktemp("ibssshown")
    (t / "t.cpp").write_text(SHOWN % (model + code))
    subprocess.run(["g++", "-Wall", "-Werror", "-o", str(t / "t"),
                    str(t / "t.cpp")], check=True)

    return lambda steps: subprocess.run(
        [str(t / "t")], input="".join("%x %d %d %d\n" % s for s in steps),
        text=True, capture_output=True, check=True).stdout.split()


def test_the_first_member_is_shown(shown):
    assert shown([(0xE6, 11, -60, 1000)]) == ["1:E6", "members", "1"]


def test_others_are_only_noted(shown):
    # A weaker member on channel 1: noted, the row stays with E6
    out = shown([(0xE6, 11, -60, 1000), (0x47, 1, -74, 1500),
                (0xE6, 11, -61, 2000)])
    assert out == ["1:E6", "0:E6", "1:E6", "members", "2"]


def test_a_clearly_stronger_member_takes_over(shown):
    # 5 dB is not enough, 6 dB is
    out = shown([(0xE6, 11, -70, 1000), (0xF5, 44, -65, 1500),
                (0xF5, 44, -64, 2000)])
    assert out[:3] == ["1:E6", "0:E6", "1:F5"]


def test_a_quiet_shown_member_is_replaced(shown):
    out = shown([(0xE6, 11, -55, 1000), (0x47, 1, -80, 20000),
                (0x47, 1, -80, 31001)])
    assert out[:3] == ["1:E6", "0:E6", "1:47"]


def test_tsf_and_changes_not_watched_for_an_ibss():
    src = sketch_text()
    # The definition, not the declaration in 10_clients.ino
    beacon = src[src.index("struct WiFiNetwork *into)\n{"):]
    beacon = beacon[:beacon.index("\n}\n")]

    assert "if (!(capability & 0x0002) && into == nullptr)\n" \
           "            tsfWatch(n, tsf);" in beacon
    assert "!isNanCluster(n.bssid) &&\n        !n.ibss)" in beacon

    # The others return before the row's fields are written
    hook = beacon.index("!ibssShows(n, isNew, bssid, &frame[10]")
    assert hook < beacon.index("n.channel        = channel;")


def test_pcap_by_addr3_for_an_ibss():
    src = sketch_text()
    assert "(isNanCluster(m.ta) || m.taIbss)" in src
    assert "int ibssNetworkIndex(const uint8_t *bssid)" in src


MEMBERS = [["AC:86:74:00:0A:E6", 11, -60, 3, 1],
           ["AC:86:74:8B:2E:C7", 11, -70, 5, 0],
           ["AC:86:74:8B:2F:47", 1, -74, 9, 0],
           ["AC:86:74:00:0A:F5", 44, -56, 2, 0]]


def test_channel_column_adds_the_others(app):
    with_ibss(app, ibssm=MEMBERS)

    plain = app.js("""(() => { const n = networks.find(n => n.ssid === "Plain");
                       n.channel = 11; return cellText(n, "channel"); })()""")
    assert plain == "11 (+1, 44)"

    office = app.js("""cellText(networks.find(n => n.ssid === "Office"),
                       "channel")""")
    assert "+" not in str(office)


def test_members_in_the_tooltip(opened):
    text = tooltip(opened, {"ibss": 1, "atim": 0, "ibssm": MEMBERS})

    assert "AC:86:74:00:0A:E6 · channel 11 · -60 dBm · 3 s ago (shown)" in text
    assert "AC:86:74:8B:2F:47 · channel 1 · -74 dBm · 9 s ago" in text
    # The shown one first
    assert text.index("0A:E6") < text.index("0A:F5")

    # Older firmware sends no members
    assert "Members" not in tooltip(opened, {"ibss": 1, "atim": 0})
