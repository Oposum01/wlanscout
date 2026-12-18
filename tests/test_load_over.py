"""How long the BSS Load's channel utilisation has been at 40 % or
more: one time through amber and red, short dips do not end it."""

import shutil
import subprocess

import pytest
from sketch import sketch_text

HARNESS = r"""
#include <cstdio>
#include <cstdint>

struct WiFiNetwork
{
    uint32_t loadOverSince, loadUnderSince;
};

%s

int main()
{
    WiFiNetwork n = {0, 0};
    int util;
    unsigned now;

    // Lines of "util ms": prints the time over since, or -
    while (scanf("%%d %%u", &util, &now) == 2)
    {
        loadOverUpdate(n, (int16_t)util, now);
        if (n.loadOverSince)
            printf("%%u\n", (now - n.loadOverSince) / 1000);
        else
            printf("-\n");
    }
}
"""


@pytest.fixture(scope="module")
def run(tmp_path_factory):
    if not shutil.which("g++"):
        pytest.skip("no g++")

    src = sketch_text()
    a = src.index("#define LOAD_OVER_PCT")
    b = src.index("void loadOverUpdate(")
    code = src[a:src.index("\n}\n", b) + 3]

    d = tmp_path_factory.mktemp("loadover")
    (d / "t.cpp").write_text(HARNESS % code)
    subprocess.run(["g++", "-Wall", "-Werror", "-o", str(d / "t"),
                    str(d / "t.cpp")], check=True)

    return lambda steps: subprocess.run(
        [str(d / "t")], input="".join("%d %d\n" % s for s in steps),
        text=True, capture_output=True, check=True).stdout.split()


def test_amber_into_red_counts_on(run):
    # 50 % from 10 s, red from 40 s: still since 10 s
    out = run([(20, 1000), (50, 10000), (60, 20000), (85, 40000),
               (90, 70000)])
    assert out == ["-", "0", "10", "30", "60"]


def test_a_short_dip_does_not_end_it(run):
    out = run([(50, 10000), (30, 20000), (35, 45000), (55, 50000)])
    assert out == ["0", "10", "35", "40"]


def test_a_long_dip_ends_it(run):
    out = run([(50, 10000), (30, 20000), (30, 50000), (55, 60000)])
    assert out == ["0", "10", "-", "0"]


def test_no_bss_load_element_ends_it(run):
    out = run([(50, 10000), (-1, 12000), (50, 15000)])
    assert out == ["0", "-", "0"]


def test_in_the_tooltip(opened):
    t = lambda n: opened.js("n => loadOverText(n)", n)

    assert t({"util": 30}) == ""
    assert "for 42 s" in t({"util": 45, "uover": 42})
    assert "≥ 40 % for 3 min 20 s" in t({"util": 80, "uover": 200})
    assert "#d08080" in t({"util": 80, "uover": 200})
    assert "#c8a050" in t({"util": 45, "uover": 42})
    assert "for 2 min)" in t({"util": 45, "uover": 120})

    net = opened.js("networks.find(n => n.util >= 0)")
    if net:
        net = dict(net, util=75, uover=95)
        html = opened.js("n => networkTooltip(n)", net)
        assert "75 % channel utilisation" in html
        assert "for 1 min 35 s" in html


def test_no_note_for_a_busy_channel(opened):
    # The load shows in RADIO and as the hatch, no note in its column
    net = opened.js("networks.find(n => n.util >= 0)")
    notes = opened.js("n => networkNotes(n)", dict(net, util=95))

    assert not any("tilisation" in str(x) for x in notes)


AVG_HARNESS = r"""
#include <cstdio>
#include <cstdint>
#include <cmath>

struct WiFiNetwork
{
    float    loadAvg[3];
    uint32_t loadAvgAt;
};

%s

int main()
{
    WiFiNetwork n = {{0, 0, 0}, 0};
    int util;
    unsigned now;

    while (scanf("%%d %%u", &util, &now) == 2)
    {
        loadAvgUpdate(n, (int16_t)util, now);
        printf("%%ld,%%ld,%%ld\n", lroundf(n.loadAvg[0]),
               lroundf(n.loadAvg[1]), lroundf(n.loadAvg[2]));
    }
}
"""


@pytest.fixture(scope="module")
def avg(tmp_path_factory):
    if not shutil.which("g++"):
        pytest.skip("no g++")

    src = sketch_text()
    a = src.index("void loadAvgUpdate(")
    code = src[a:src.index("\n}\n", a) + 3]

    d = tmp_path_factory.mktemp("loadavg")
    (d / "t.cpp").write_text(AVG_HARNESS % code)
    subprocess.run(["g++", "-Wall", "-Werror", "-o", str(d / "t"),
                    str(d / "t.cpp")], check=True)

    return lambda steps: [tuple(map(int, line.split(","))) for line in
                          subprocess.run(
        [str(d / "t")], input="".join("%d %d\n" % s for s in steps),
        text=True, capture_output=True, check=True).stdout.split()]


def test_load_average_starts_with_the_first_value(avg):
    assert avg([(30, 5000)]) == [(30, 30, 30)]


def test_load_average_follows_like_linux(avg):
    # 0 % for long, then 100 % for 1 min in 1 s steps: the 1 min
    # average at 1 - 1/e, the 5 and 15 min ones far behind
    steps = [(0, 1000)] + [(100, 1000 + 1000 * i) for i in range(1, 61)]
    one, five, fifteen = avg(steps)[-1]
    assert one == 63
    assert five == 18
    assert fifteen == 6


def test_load_average_with_gaps_goes_by_time(avg):
    # The same minute in two steps 30 s apart instead of 60 of 1 s
    one, five, fifteen = avg([(0, 1000), (100, 31000), (100, 61000)])[-1]
    assert one == 63 and five == 18 and fifteen == 6


def test_load_average_starts_anew_without_the_element(avg):
    assert avg([(80, 1000), (-1, 2000), (20, 3000)])[-1] == (20, 20, 20)


def test_load_average_in_the_tooltip(opened):
    assert opened.js("n => loadAvgText(n)", {"util": 30}) == ""
    assert "load average 45, 38, 30 %" in opened.js(
        "n => loadAvgText(n)", {"util": 50, "uavg": [45, 38, 30]})


def test_in_the_airtime_tooltip(opened):
    nets = [
        {"ssid": "A", "bssid": "02:00:00:00:00:0a", "util": 54,
         "channel": 11, "bandwidth": 20, "uover": 200, "uavg": [50, 40, 30]},
        {"ssid": "B", "bssid": "02:00:00:00:00:0b", "util": 47,
         "channel": 11, "bandwidth": 20, "uover": 90, "uavg": [45, 44, 35]},
        {"ssid": "C", "bssid": "02:00:00:00:00:0c", "util": 20,
         "channel": 11, "bandwidth": 20, "uavg": [20, 20, 20]}]
    html = opened.js("""nets => loadTooltip({util: 54, f0: 2452, f1: 2472,
                                             nets: nets})""", nets)
    text = opened.js("""h => { const d = document.createElement('div');
        d.innerHTML = h; return d.innerText; }""", html)

    assert "At 40 % or more for at least 3 min 20 s" in text
    # The highest of each
    assert "Actual 54 %, Load average 50, 44, 35 % (1, 5, 15 min)" in text
    # The time plain, the loads coloured from 40 % on
    assert "for at least 3 min 20 s<br>" in html
    assert "<span style='color:#c8a050'>54</span>" in html
    assert "Load average <span style='color:#c8a050'>50</span>, " \
           "<span style='color:#c8a050'>44</span>, 35 %" in html
    # Each reporter's own on an unbroken line under it
    lines = opened.js("""h => { const d = document.createElement('div');
        d.innerHTML = h; return [...d.querySelectorAll('div')]
            .map(x => {
                // The reporter's line: back from its <br> to the one before
                let t = '', o = x.previousSibling.previousSibling;
                while (o && o.nodeName !== 'BR' && o.nodeName !== 'DIV') {
                    t = o.textContent + t;
                    o = o.previousSibling;
                }
                return [t, x.textContent, x.style.whiteSpace]; }); }""",
                        html)
    assert lines[0] == ["A 02:00:00:00:00:0a: 54 % (channel 11, 20 MHz)",
                        "\u2265 40 % for 3 min 20 s \u00b7 avg 50, 40, 30",
                        "nowrap"]
    assert lines[2][1] == "avg 20, 20, 20"
    # Its value coloured, the time at 40 % or more not
    assert "02:00:00:00:00:0a: <span style='color:#c8a050'>54</span> %" \
        in html
    assert "color" not in html.split("\u2265 40 % for 3 min")[1] \
        .split("avg")[0]


def test_airtime_values_red_from_70(opened):
    html = opened.js("""() => loadTooltip({util: 86, nets: [{ssid: 'A',
        bssid: '02:00:00:00:00:0a', util: 86, channel: 36, bandwidth: 80,
        uover: 23, uavg: [34, 75, 11]}]})""")

    assert "Actual <span style='color:#d08080'>86</span> %" in html
    assert "Load average 34, <span style='color:#d08080'>75</span>, 11" in html
    # Each reporter's value in the same colours
    assert "02:00:00:00:00:0a: <span style='color:#d08080'>86</span> %" \
        in html


def test_airtime_tooltip_of_older_firmware(opened):
    html = opened.js("""() => loadTooltip({util: 54, nets: [{ssid: 'A',
        bssid: '02:00:00:00:00:0a', util: 54, channel: 11,
        bandwidth: 20}]})""")

    assert "Load average" not in html and "40 % or more" not in html


def test_hatch_denser_all_the_way_up(opened):
    # The stroke alpha hatchRect sets, for a range of loads
    alphas = opened.js("""() => [40, 55, 69, 70, 85, 100].map(u => {
        const c = document.createElement('canvas').getContext('2d');
        let st = null;
        const s = c.stroke.bind(c);
        c.stroke = () => { st = c.strokeStyle; s(); };
        hatchRect(c, 0, 50, 0, 50, u);
        return [st, parseFloat(st.split(',')[3])]; })""")
    styles = [a[0] for a in alphas]
    values = [a[1] for a in alphas]
    assert values == sorted(values) and values[0] < values[-1]
    # 70 % no fainter than 69 %: the step only changes the colour
    assert values[3] >= values[2]
    assert all("200, 160, 80" in s or "200,160,80" in s for s in styles[:3])
    assert all("208, 128, 128" in s or "208,128,128" in s for s in styles[3:])
