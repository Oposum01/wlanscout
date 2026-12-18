"""channelHeardOn() of the firmware: a 5 GHz beacon naming another
channel than the one it is heard on. Compiled on the PC from the
sketch; the note in the tooltip from the page."""

import shutil
import subprocess

import pytest
from sketch import sketch_text

HARNESS = r"""
#include <cstdio>
#include <cstdint>

struct WiFiNetwork
{
    uint8_t channel, announcedChannel, offChannel, offRuns;
};

%s

// Lines of "<announced> <heard on>": the channel used and the one kept
int main()
{
    WiFiNetwork n = {};
    unsigned a, h;

    while (scanf("%%u %%u", &a, &h) == 2)
    {
        n.channel = channelHeardOn(n, a, h);
        printf("%%u %%u\n", n.channel, n.announcedChannel);
    }
}
"""


@pytest.fixture(scope="module")
def heard(tmp_path_factory):
    if not shutil.which("g++"):
        pytest.skip("no g++")

    src = sketch_text()
    a = src.index("#define OFF_CHANNEL_RUNS")
    helper = src[a:src.index("void beaconGap(", a)]

    d = tmp_path_factory.mktemp("offchannel")
    (d / "t.cpp").write_text(HARNESS % helper)
    subprocess.run(["g++", "-o", str(d / "t"), str(d / "t.cpp")],
                   check=True)

    def run(frames):
        text = "".join("%d %d\n" % f for f in frames)
        out = subprocess.run([str(d / "t")], input=text, check=True,
                             capture_output=True, text=True).stdout
        return [tuple(map(int, line.split())) for line in out.splitlines()]

    return run


def test_lasting_mismatch_moves_it(heard):
    out = heard([(26, 40)] * 10)

    # Announced channel until eight beacons agree, then where it is heard
    assert out[:7] == [(26, 0)] * 7
    assert out[7:] == [(40, 26)] * 3


def test_one_beacon_on_its_channel_ends_it(heard):
    out = heard([(26, 40)] * 8 + [(26, 26)])

    assert out[-1] == (26, 0)


def test_late_frames_after_a_sweep_step_change_nothing(heard):
    # On 36, now and then a frame handed over after the step to 40
    frames = ([(36, 36)] * 3 + [(36, 40)] * 2) * 6

    assert all(o == (36, 0) for o in heard(frames))


def test_a_stray_frame_keeps_the_found_channel(heard):
    out = heard([(26, 40)] * 8 + [(26, 44)])

    assert out[-1] == (40, 26)


def test_2_4_ghz_untouched(heard):
    assert heard([(6, 40)] * 10)[-1] == (6, 0)


def test_note_names_both(opened):
    from test_device_type import notes

    got = notes(opened, {"channel": 40, "annch": 26})

    assert ("Beacons announce channel 26 (5130 MHz) but are heard on "
            "channel 40 (5200 MHz)") in " ".join(got)
    assert not [t for t in notes(opened, {}) if "announce channel" in t]
