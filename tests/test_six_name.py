"""noteSixGhz() of the firmware names a 6 GHz BSS on every report, so a
renamed network does not keep its old name. Compiled on the PC."""

import pathlib
import shutil
import subprocess
import sys
import zlib

import pytest

ROOT = pathlib.Path(__file__).resolve().parent.parent
SKETCH = ROOT / "source" / "wlanscout" / "wlanscout.ino"

sys.path.insert(0, str(ROOT / "tools"))
import check_against_tshark as tshark  # noqa: E402
from sketch import sketch_text

STUBS = r"""
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <string>

#define MAX_SIXG_BSS 40
#define MAX_NETWORKS 4
#define SIXG_REPORTERS 4

struct WiFiNetwork { bool valid; char ssid[33]; };
WiFiNetwork networks_[MAX_NETWORKS];
WiFiNetwork *networks = networks_;

uint32_t millis() { static uint32_t t; return ++t; }
uint16_t sixGhzFreq(uint8_t ch) { return 5950 + 5 * ch; }
std::string macToString(const uint8_t *) { return ""; }
struct { int printf(const char *, ...) { return 0; } } Serial;
"""

MAIN = r"""
static SixGhzBss list[MAX_SIXG_BSS];

static const uint8_t BSS[6] = { 2, 0, 0, 0, 0, 0x22 };
static const uint8_t REP[6] = { 2, 0, 0, 0, 0, 0x02 };

// One command per line: report SAME REPORTER_SSID SHORT (hex, 0 none),
// known I SSID, forget I, dump
int main()
{
    char cmd[16];

    sixGhz = list;

    while (scanf("%15s", cmd) == 1)
    {
        if (!strcmp(cmd, "report"))
        {
            int same;
            char rep[40];
            unsigned shortSsid;

            scanf("%d %39s %x", &same, rep, &shortSsid);
            noteSixGhz(BSS, 131, 1, shortSsid, shortSsid != 0,
                       same ? 0x02 : 0, true, 127, REP, rep, 1, nullptr);
        }
        else if (!strcmp(cmd, "known"))
        {
            int i;
            char ssid[40];

            scanf("%d %39s", &i, ssid);
            networks[i].valid = true;
            strcpy(networks[i].ssid, ssid);
        }
        else if (!strcmp(cmd, "forget"))
        {
            int i;

            scanf("%d", &i);
            networks[i].valid = false;
        }
        else if (!strcmp(cmd, "rep"))
        {
            // rep LAST_OCTET CHANNEL OPCLASS: another AP announces it
            int last, ch, oc;
            uint8_t mac[6] = { 2, 0, 0, 0, 0, 0 };

            scanf("%d %d %d", &last, &ch, &oc);
            mac[5] = last;
            noteSixGhz(BSS, oc, 1, 0, false, 0, false, 127, mac, "AP", ch,
                       nullptr);
        }
        else if (!strcmp(cmd, "mld"))
        {
            // mld MLD_ID LINK COUNT DISABLED: REP announces it with
            // MLD Parameters
            int id, link, count, dis;

            scanf("%d %d %d %d", &id, &link, &count, &dis);

            uint8_t m[3] = { (uint8_t)id,
                             (uint8_t)(link | ((count & 0x0F) << 4)),
                             (uint8_t)((count >> 4) | (dis ? 0x20 : 0)) };

            noteSixGhz(BSS, 137, 1, 0, false, 0, false, 127, REP, "AP", 36,
                       m);
        }
        else if (!strcmp(cmd, "described"))
        {
            list[0].profSeen  = 1;
            list[0].profStale = false;
        }
        else if (!strcmp(cmd, "state"))
        {
            const SixReporter &r = list[0].reps[list[0].latest];

            printf("mld %d link %d count %d dis %d stale %d\n", r.mldId,
                   r.linkId, r.bpcc, r.disabled, list[0].profStale);
        }
        else if (!strcmp(cmd, "reps"))
        {
            for (int k = 0; k < SIXG_REPORTERS; k++)
                if (list[0].reps[k].valid)
                    printf("%d/%d/%d ", list[0].reps[k].bssid[5],
                           list[0].reps[k].channel,
                           list[0].reps[k].opClass);
            printf("latest %d\n", list[0].reps[list[0].latest].bssid[5]);
        }
        else if (!strcmp(cmd, "dump"))
            printf("'%s'\n", list[0].ssid);
    }
}
"""


def crc(name):
    return "%x" % zlib.crc32(name.encode())


@pytest.fixture(scope="module")
def six(tmp_path_factory):
    if not shutil.which("g++"):
        pytest.skip("no g++")

    src = sketch_text()
    text = "\n".join([
        STUBS,
        tshark.cut(src, "struct SixReporter"),
        tshark.cut(src, "struct SixGhzBss"),
        "SixGhzBss *sixGhz = nullptr;",
        tshark.cut(src, "uint32_t crc32ssid("),
        tshark.cut(src, "void noteSixGhz("),
    ]) + MAIN

    d = tmp_path_factory.mktemp("sixname")
    (d / "t.cpp").write_text(text)
    subprocess.run(["g++", "-w", "-o", str(d / "t"), str(d / "t.cpp")],
                   check=True)

    return lambda script: subprocess.run(
        [str(d / "t")], input=script, capture_output=True, text=True,
        check=True).stdout.splitlines()


def test_same_ssid_follows_a_rename(six):
    # As .219: renamed from OpenWrt-PAX9500 to OpenWrt-PAX9500-Test
    old, new = "OpenWrt-PAX9500", "OpenWrt-PAX9500-Test"

    assert six("report 1 %s %s dump report 1 %s %s dump" %
               (old, crc(old), new, crc(new))) == ["'%s'" % old, "'%s'" % new]


def test_short_ssid_name_dropped_when_it_no_longer_matches(six):
    out = six("known 0 Lab report 0 Office %s dump "
              "forget 0 known 1 Lab2 report 0 Office %s dump "
              "report 0 Office %s dump" % (crc("Lab"), crc("Lab2"),
                                           crc("Gone")))

    # Lab, then the short SSID changed to Lab2's, then to one nobody has
    assert out == ["'Lab'", "'Lab2'", "''"]


def test_hidden_reporter_keeps_the_short_ssid_name(six):
    assert six("known 0 Lab report 1 <hidden> %s dump" % crc("Lab")) == \
        ["'Lab'"]


def test_every_announcing_ap_kept(six):
    # The 2.4 and the 5 GHz BSS of one device, the 5 GHz one twice
    assert six("rep 160 11 134 rep 176 100 133 rep 176 100 133 reps") == \
        ["160/11/134 176/100/133 latest 176"]


def test_the_ap_silent_longest_makes_room(six):
    # Five reporters for four slots: the first goes, the others stay
    assert six("rep 1 1 131 rep 2 6 131 rep 3 11 131 rep 4 36 131 "
               "rep 1 1 131 rep 5 40 131 reps") == \
        ["1/1/131 5/40/131 3/11/131 4/36/131 latest 5"]


def test_mld_parameters_kept_per_reporter(six):
    # MLD ID 0, link 2, change count 0xA5 (both nibbles), disabled
    assert six("mld 0 2 165 1 state") == \
        ["mld 0 link 2 count 165 dis 1 stale 0"]


def test_description_stale_once_the_count_moves(six):
    # Described at count 3; the same count again keeps it, 4 does not
    assert six("mld 0 1 3 0 described mld 0 1 3 0 state "
               "mld 0 1 4 0 state described state") == [
        "mld 0 link 1 count 3 dis 0 stale 0",
        "mld 0 link 1 count 4 dis 0 stale 1",
        "mld 0 link 1 count 4 dis 0 stale 0"]


def test_no_stale_without_a_description(six):
    assert six("mld 0 1 3 0 mld 0 1 9 0 state") == \
        ["mld 0 link 1 count 9 dis 0 stale 0"]


def test_placeholder_does_not_replace_the_real_entry(six):
    # hostapd with Multiple BSSID: MLD ID 1 link 2, then 255 link 15
    assert six("mld 1 2 0 0 mld 255 15 255 0 state") == \
        ["mld 1 link 2 count 0 dis 0 stale 0"]


def test_placeholder_first_then_the_real_entry(six):
    assert six("described mld 255 15 255 0 mld 1 2 0 0 state") == \
        ["mld 1 link 2 count 0 dis 0 stale 0"]
