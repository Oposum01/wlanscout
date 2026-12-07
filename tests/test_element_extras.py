"""Fields of known elements the page used to leave out: HT protection,
the WMM parameters with U-APSD, OCV and Extended Key ID from the RSN
capabilities, an NSTR mobile AP MLD."""

NOTES = "n => networkNotes(n).map(x => x[0] + ' ' + x[1]).join(' | ')"
BLUE, AMBER = "#7aaed0", "#c8a050"

# QoS Info with U-APSD, then BE, BK, VI, VO as hostapd sends them:
# AIFSN 3/7/2/2, CW 15-1023, 15-1023, 7-15, 3-7, TXOP 0, 0, 94, 47
DEFAULT = [0x80, 0x03, 0xA4, 0, 0, 0x27, 0xA4, 0, 0,
           0x42, 0x43, 94, 0, 0x62, 0x32, 47, 0]


def test_wmm_text_voice_first(opened):
    assert opened.js("n => wmmText(n)", {"wmm": DEFAULT}) == (
        "VO AIFSN 2, CW 3–7, TXOP 1.504 ms · "
        "VI AIFSN 2, CW 7–15, TXOP 3.008 ms · "
        "BE AIFSN 3, CW 15–1023 · "
        "BK AIFSN 7, CW 15–1023 · U-APSD")


def test_wmm_defaults_are_no_note(opened):
    assert "WMM" not in opened.js(NOTES, {"wmm": DEFAULT})


def test_wmm_best_effort_like_voice(opened):
    w = list(DEFAULT)
    w[1], w[2] = 0x02, 0x32            # BE: AIFSN 2, CW 3-7
    note = opened.js(NOTES, {"wmm": w})
    assert AMBER + " WMM parameters off the standard: BE contend as " \
        "hard as voice" in note


def test_wmm_aifsn_below_two(opened):
    w = list(DEFAULT)
    w[13] = 0x61                       # VO: AIFSN 1
    assert "AIFSN below 2 for VO" in opened.js(NOTES, {"wmm": w})


def test_ht_protection(opened):
    text = "n => htProtText(n)"
    assert opened.js(text, {}) == ""
    assert opened.js(text, {"htprot": 0}) == "none"
    assert opened.js(text, {"htprot": 0x13}).startswith(
        "non-HT mixed: a client without HT (11a/b/g) associated; "
        "OBSS non-HT stations present")

    assert "HT protection" not in opened.js(NOTES, {"htprot": 2})
    assert BLUE + " HT protection on: a client without HT" in \
        opened.js(NOTES, {"htprot": 3})
    assert BLUE + " HT protection on for non-HT devices on the channel" in \
        opened.js(NOTES, {"htprot": 1})


def test_ocv_and_extended_key_id_when_announced(app):
    nets = app.api["networks"]["networks"]
    office = next(n for n in nets if n["ssid"] == "Office")
    office.update({"ocvc": 1, "extkey": 1})
    app.open()
    text = app.js("""() => {
        const n = networks.find(x => x.ssid === 'Office');
        const d = document.createElement('div');
        d.innerHTML = networkTooltip(n);
        return d.textContent; }""")
    assert "operating channel validation (OCV)" in text
    assert "extended key ID" in text


def test_nstr_mobile_ap_mld(opened):
    ap = {"mlof": 2, "mldcap": 1 << 7}
    assert "NSTR mobile AP MLD" in opened.js("x => mldCapText(x, true)", ap)
    # For a station bits 7-11 are its STR frequency separation
    assert "NSTR" not in opened.js("x => mldCapText(x, false)", ap)
    assert "NSTR" not in opened.js("x => mldCapText(x, true)",
                                   {"mlof": 2, "mldcap": 2 << 7})


# ---- TID-to-link mapping and spatial reuse ---------------------

import shutil  # noqa: E402
import subprocess  # noqa: E402
import sys  # noqa: E402
import pathlib  # noqa: E402

import pytest  # noqa: E402

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "tools"))
import check_against_tshark as tshark  # noqa: E402
from sketch import sketch_text  # noqa: E402

TTLM_MAIN = r"""
static int hexval(char c)
{
    return c <= '9' ? c - '0' : (c | 0x20) - 'a' + 10;
}

// argv[1] the elements in hex, argv[2] the frame's TSF
int main(int argc, char **argv)
{
    static uint8_t ies[600];
    int n = 0;

    for (int i = 0; argv[1][i] && argv[1][i + 1]; i += 2)
        ies[n++] = hexval(argv[1][i]) << 4 | hexval(argv[1][i + 1]);

    TtlmInfo t[2];
    uint8_t k = ttlmOf(ies, n, strtoull(argv[2], nullptr, 0), t, 2);

    for (int i = 0; i < k; i++)
        printf("%d %d %d %d %d\n", t[i].ctrl, t[i].links, t[i].split,
               t[i].switchMs, t[i].durationMs);
}
"""


@pytest.fixture(scope="module")
def ttlm_of(tmp_path_factory):
    if not shutil.which("g++"):
        pytest.skip("no g++")

    src = sketch_text()
    text = "\n".join(["#include <cstdint>", "#include <cstring>",
                      "#include <cstdio>", "#include <cstdlib>",
                      tshark.cut(src, "struct TtlmInfo"),
                      tshark.cut(src, "uint8_t ttlmOf(")]) + TTLM_MAIN
    d = tmp_path_factory.mktemp("ttlm")
    (d / "t.cpp").write_text(text)
    subprocess.run(["g++", "-w", "-o", str(d / "t"), str(d / "t.cpp")],
                   check=True)

    return lambda hexes, tsf: subprocess.run(
        [str(d / "t"), hexes, str(tsf)], capture_output=True, text=True,
        check=True).stdout.splitlines()


def ttlm_ie(ctrl, presence, switch=None, duration=None, maps=(), size=2):
    body = bytes([109, ctrl, presence])
    if switch is not None:
        body += switch.to_bytes(2, "little")
    if duration is not None:
        body += duration.to_bytes(3, "little")
    for m in maps:
        body += m.to_bytes(size, "little")
    return (bytes([255, len(body)]) + body).hex()


def test_ttlm_switch_ahead_of_the_clock(ttlm_of):
    # Switch at TSF bits 10-25 = 1000, frame at 990 << 10: 10 units of
    # 1024 us ahead; duration 1000 TU; all TIDs on links 0 and 1
    tsf = 990 << 10
    out = ttlm_of(ttlm_ie(0x1A, 0xFF, 1000, 1000, [3] * 8), tsf)
    assert out == ["26 3 0 10 1024"]


def test_ttlm_in_effect_one_octet_maps_split(ttlm_of):
    # Link mapping size 1, TID 0 on link 0, TID 1 on links 0 and 1
    out = ttlm_of(ttlm_ie(0x22, 0x03, None, None, [1, 3], size=1), 0)
    assert out == ["34 3 1 -1 -1"]


def test_ttlm_default_mapping_has_no_presence(ttlm_of):
    body = bytes([109, 0x0E]) + (5).to_bytes(2, "little")
    out = ttlm_of((bytes([255, len(body)]) + body).hex(), 0)
    assert out == ["14 0 0 5 -1"]


def mld_net(app, ttlm):
    nets = app.api["networks"]["networks"]
    office = next(n for n in nets if n["ssid"] == "Office")
    office.update({"bssid": "02:00:00:00:00:02", "channel": 36,
                   "mld": "02:00:00:00:00:F0", "mlolink": 1, "mlof": 3,
                   "ttlm": ttlm})
    app.api["networks"]["sixghz"] = [{
        "bssid": "02:00:00:00:00:C0", "ssid": "Office", "ch": 93,
        "freq": 6415, "width": 160, "opclass": 134, "same": 1,
        "colocated": 1, "unsolicited": 0, "psd": 127, "shortssid": 0,
        "reporter": "02:00:00:00:00:02", "repssid": "Office", "repch": 36,
        "reps": [["02:00:00:00:00:02", "Office", 36, 134, 1, 0, 2, 4, 0]],
        "reports": 3, "age": 1}]
    app.open()
    app.page.wait_for_function("() => sixGhzList.length")
    return "() => networks.find(x => x.bssid === '02:00:00:00:00:02')"


def test_ttlm_in_effect_text_note_and_six_row(app):
    n = mld_net(app, [[2, 0b10, 0, -1, 580000]])
    assert app.js("() => ttlmText((" + n + ")())") == \
        "TIDs on link 1 (link 2 (6 GHz) off), 9 min 40 s left"
    notes = app.js("() => networkNotes((" + n + ")()).map(x => x[1])")
    assert "Multi-link AP has link 2 (6 GHz) switched off, 9 min 40 s " \
        "left (TID-to-link mapping): its clients get no traffic there" \
        in notes
    assert "off (TTLM)" in app.js("() => sixRowHtml(sixGhzList[0])")


def test_ttlm_to_come(app):
    n = mld_net(app, [[2, 0b10, 0, 3200, 600000]])
    assert app.js("() => ttlmText((" + n + ")())") == \
        "TIDs on link 1 (link 2 (6 GHz) off), from in 3.2 s for 10 min"
    # Not in effect yet: the 6 GHz row is not marked
    assert "off (TTLM)" not in app.js("() => sixRowHtml(sixGhzList[0])")


def test_spatial_reuse(opened):
    # Non-SRG offset 10, SRG -82..-70 dBm, colours 5 and 12, one
    # partial BSSID, PSR disallowed
    colours = [0] * 8
    colours[0] = 1 << 5
    colours[1] = 1 << 4
    partial = [1] + [0] * 7
    sr = [0x0D, 10, 0, 12] + colours + partial
    assert opened.js("n => srText(n)", {"sr": sr, "bssid": "x"}) == (
        "OBSS PD up to -72 dBm for other BSSs · SRG -82 to -70 dBm, "
        "colours 5, 12, 1 partial BSSID · PSR disallowed")
    assert opened.js("n => srText(n)", {"sr": [0x02], "bssid": "x"}) == \
        "OBSS PD off for other BSSs · PSR allowed"
    assert opened.js("n => srText(n)", {"sr": [0x00], "bssid": "x"}) == \
        "OBSS PD up to -62 dBm for other BSSs · PSR allowed"
