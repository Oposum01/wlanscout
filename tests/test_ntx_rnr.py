"""
ntxRnrCheck(): an AP MLD's RNR names the link of a nontransmitted
BSSID's MLD by another address than its Multiple BSSID index gives
(the PAX9500 with OpenWrt: 52:..:62 instead of 56:..:62).
"""

import pathlib
import shutil
import subprocess
import sys

import pytest

sys.path.insert(0, str(pathlib.Path(__file__).resolve().parent.parent
                       / "tools"))
import check_against_tshark as tshark  # noqa: E402
from sketch import sketch_text  # noqa: E402

HEAD = r"""
#include <cstdint>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#define MAX_NETWORKS 4
struct WiFiNetwork { bool valid; uint8_t bssid[6]; uint8_t channel;
                     uint8_t ntxOf[6]; uint8_t ntxIndex;
                     uint8_t ntxRnr[6]; uint8_t ntxRnrBy[6]; };
WiFiNetwork networks[MAX_NETWORKS];
"""

MAIN = r"""
static void mac(const char *s, uint8_t *m)
{
    for (int i = 0; i < 6; i++) m[i] = strtoul(s + 3 * i, nullptr, 16);
}
int main(int argc, char **argv)
{
    // argv[1] RNR hex, argv[2] row BSSID, argv[3] its tx BSSID
    const char *h = argv[1];
    uint8_t rnr[256]; int len = strlen(h) / 2;
    for (int i = 0; i < len; i++) { char b[3] = {h[2*i], h[2*i+1], 0};
                                    rnr[i] = strtoul(b, nullptr, 16); }
    WiFiNetwork &n = networks[1];
    n.valid = true; n.channel = 1; n.ntxIndex = 1;
    mac(argv[2], n.bssid); mac(argv[3], n.ntxOf);
    memset(n.ntxRnr, 0xAA, 6);
    uint8_t rep[6] = {0x56,0x9c,0x27,0x1f,0xd9,0x72};
    ntxRnrCheck(rnr, len, rep);
    for (int i = 0; i < 6; i++) printf("%02x", n.ntxRnr[i]);
    printf(" ");
    for (int i = 0; i < 6; i++) printf("%02x", n.ntxRnrBy[i]);
    printf("\n");
}
"""


def tbtt(bssid, mld_id, link):
    b = bytes.fromhex(bssid.replace(":", ""))
    return b"\xff" + b + b"\0\0\0\0" + b"\x0e" + b"\0" + \
        bytes([mld_id, link, 0])


def rnr(opclass, channel, entries):
    hdr = ((len(entries) - 1) << 4) | (16 << 8)
    return bytes([hdr & 0xFF, hdr >> 8, opclass, channel]) + b"".join(entries)


PAX = (rnr(81, 1, [tbtt("56:9c:27:1f:d9:63", 0, 0),
                   tbtt("52:9c:27:1f:d9:62", 1, 0)]) +
       rnr(137, 65, [tbtt("56:9c:27:1f:d9:42", 0, 2),
                     tbtt("56:9c:27:1f:d9:43", 1, 2)])).hex()


@pytest.fixture(scope="module")
def binary(tmp_path_factory):
    if not shutil.which("g++"):
        pytest.skip("no g++")
    text = HEAD + tshark.cut(sketch_text(), "void ntxRnrCheck(") + MAIN
    d = tmp_path_factory.mktemp("ntxrnr")
    (d / "t.cpp").write_text(text)
    subprocess.run(["g++", "-O1", "-w", "-o", str(d / "t"),
                    str(d / "t.cpp")], check=True)
    return d / "t"


def run(binary, *args):
    return subprocess.run([str(binary), *args], capture_output=True,
                          text=True, check=True).stdout.split()


def test_pax9500_other_address_kept(binary):
    got = run(binary, PAX, "56:9c:27:1f:d9:62", "56:9c:27:1f:d9:63")
    assert got == ["529c271fd962", "569c271fd972"]


def test_same_address_clears(binary):
    good = PAX.replace("529c271fd962", "569c271fd962")
    got = run(binary, good, "56:9c:27:1f:d9:62", "56:9c:27:1f:d9:63")
    assert got == ["000000000000", "000000000000"]


def test_other_set_left_alone(binary):
    got = run(binary, PAX, "56:9c:27:1f:d9:62", "56:9c:27:1f:d9:99")
    assert got[0] == "aaaaaaaaaaaa"
