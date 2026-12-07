"""
A nontransmitted BSSID of a Multiple BSSID set sends no beacons of
its own: its capture and frame count take in the beacons and probe
responses of the transmitted BSSID, which carry its profile.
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

MAIN = r"""
#include <cstdio>
int main(int argc, char **argv)
{
    uint8_t tx[6] = {0x56,0x9c,0x27,0x1f,0xd9,0x72};
    uint8_t f[24] = {0};
    unsigned fc = strtoul(argv[1], nullptr, 16);
    f[0] = fc;
    memcpy(&f[10], tx, 6);
    if (argc > 2) f[15] ^= 1;          // another sender
    printf("%d\n", txBeaconFrom(f, 24, tx) ? 1 : 0);
}
"""


@pytest.fixture(scope="module")
def binary(tmp_path_factory):
    if not shutil.which("g++"):
        pytest.skip("no g++")
    src = sketch_text()
    text = "\n".join(["#include <cstdint>", "#include <cstring>",
                      "#include <cstdlib>",
                      tshark.cut(src, "bool txBeaconFrom("), MAIN])
    d = tmp_path_factory.mktemp("ntxcap")
    (d / "t.cpp").write_text(text)
    subprocess.run(["g++", "-O1", "-w", "-o", str(d / "t"),
                    str(d / "t.cpp")], check=True)
    return d / "t"


def run(binary, *args):
    return subprocess.run([str(binary), *args], capture_output=True,
                          text=True, check=True).stdout.strip()


def test_beacon_and_probe_response_of_the_tx_bssid(binary):
    assert run(binary, "80") == "1"
    assert run(binary, "50") == "1"


def test_other_frames_and_senders_not(binary):
    assert run(binary, "40") == "0"       # probe request
    assert run(binary, "d0") == "0"       # action
    assert run(binary, "80", "other") == "0"


def test_used_by_export_count_and_beacon_slot():
    src = sketch_text()
    fetch = tshark.cut(src, "bool pcapMergeFetch(")
    assert "txBeaconFrom(v.data, v.length, m.tx)" in fetch
    counts = tshark.cut(src, "void refreshPcapCounts(")
    assert "txBeaconFrom(data, v.length, n.ntxOf)" in counts
    assert "networks[ntx[k]].pcapBeacon = true" in counts
    start = tshark.cut(src, "void pcapMergeStart(")
    assert "memcmp(beaconSlots[i].bssid, m.tx, 6) == 0" in start
