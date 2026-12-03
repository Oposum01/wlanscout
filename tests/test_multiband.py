"""Multi-band (158): an AP announces a BSS of its own on another
band, 60 GHz (802.11ad) above all, for Fast Session Transfer."""

import shutil
import subprocess

import pytest
from sketch import sketch_text

HARNESS = r"""
#include <cstdio>
#include <cstdint>
#include <cstring>

struct WiFiNetwork
{
    bool     mbSeen;
    uint8_t  mbBand, mbClass, mbChannel, mbBssid[6];
    uint16_t mbInterval;
};

%s

int main()
{
    static uint8_t ies[1024];
    int len = 0;
    unsigned b;

    while (len < (int)sizeof(ies) && scanf("%%2x", &b) == 1)
        ies[len++] = (uint8_t)b;

    WiFiNetwork n;
    memset(&n, 0, sizeof(n));
    parseMultiBand(ies, len, n);

    printf("%%d %%u %%u %%u %%02x:%%02x:%%02x:%%02x:%%02x:%%02x %%u\n",
           n.mbSeen, n.mbBand, n.mbClass, n.mbChannel,
           n.mbBssid[0], n.mbBssid[1], n.mbBssid[2], n.mbBssid[3],
           n.mbBssid[4], n.mbBssid[5], n.mbInterval);
}
"""


@pytest.fixture(scope="module")
def parse(tmp_path_factory):
    if not shutil.which("g++"):
        pytest.skip("no g++")

    src = sketch_text()
    a = src.index("void parseMultiBand(")
    code = src[a:src.index("\n}\n", a) + 3]

    d = tmp_path_factory.mktemp("multiband")
    (d / "t.cpp").write_text(HARNESS % code)
    subprocess.run(["g++", "-Wall", "-Werror", "-o", str(d / "t"),
                    str(d / "t.cpp")], check=True)

    return lambda ies: subprocess.run(
        [str(d / "t")], input=ies, text=True, capture_output=True,
        check=True).stdout.strip()


def multiband(band, opclass, channel, bssid, interval=100):
    body = ("00%02x%02x%02x" % (band, opclass, channel) + bssid +
            interval.to_bytes(2, "little").hex() + "00" * 8 + "80" + "00")
    return "9e%02x" % (len(body) // 2) + body


SSID = "00034c6162"
AD = multiband(5, 180, 2, "a0040060b001")
SIX = multiband(7, 131, 5, "a0040060b002")


def test_60_ghz_bss(parse):
    assert parse(SSID + AD) == "1 5 180 2 a0:04:00:60:b0:01 100"


def test_60_ghz_wins_over_another_band(parse):
    assert parse(SSID + AD + SIX).startswith("1 5 ")
    assert parse(SSID + SIX + AD).startswith("1 5 ")


def test_another_band_alone(parse):
    assert parse(SSID + SIX) == "1 7 131 5 a0:04:00:60:b0:02 100"


def test_too_short_is_left_out(parse):
    assert parse(SSID + "9e0400050202").startswith("0 ")


def test_kept_in_the_catalog():
    src = sketch_text()
    assert "partialIes[] = { 158 }" in src
    assert "parseMultiBand(ies, ieLength, n);" in src


def tooltip(opened, mband):
    return opened.js("""m => { const n = Object.assign({}, networks[0],
            {mband: m});
        const d = document.createElement('div');
        d.innerHTML = networkTooltip(n);
        filterText = '60ghz'; const hit = matchesFilter(n);
        filterText = '';
        return [d.innerText, hit, multiBandText(n)]; }""", mband)


def test_tooltip_and_filter(opened):
    text, hit, line = tooltip(opened, [5, 180, 2, "A0:04:00:60:B0:01", 100])

    assert line == ("60 GHz (802.11ad): channel 2 (60.48 GHz), BSSID "
                    "A0:04:00:60:B0:01, beacon 100 TU")
    assert "Multi-band" in text and "60.48 GHz" in text
    assert hit


def test_no_row_without_it(opened):
    assert opened.js("""() => { const d = document.createElement('div');
        d.innerHTML = networkTooltip(networks[0]);
        return d.innerText.includes('Multi-band'); }""") is False
