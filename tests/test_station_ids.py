"""What a station says about itself: parseDeviceIds() reads the same
elements for stations as for APs (WPS, Wi-Fi Direct, the Apple Device
IE, names and firmware), /api/clients carries the same keys, and the
station tooltip and filter show them as for an AP."""

import shutil
import struct
import subprocess

import pytest
from sketch import sketch_text

HARNESS = r"""
#include <cstdio>
#include <cstdint>
#include <cstring>

%s

int main()
{
    static uint8_t ies[2048];
    int len = 0;
    unsigned b;

    while (len < (int)sizeof(ies) && scanf("%%2x", &b) == 1)
        ies[len++] = (uint8_t)b;

    DeviceIds d;
    memset(&d, 0, sizeof(d));
    d.wfdInfo = -1;

    parseDeviceIds(ies, len, d);

    printf("wpsname=%%s\n", d.wpsName);
    printf("wpsdev=%%s|%%s|%%s\n", d.wpsMaker, d.wpsModel, d.wpsModelNo);
    printf("pdt=%%u/%%u\n", d.pdtCat, d.pdtSub);
    printf("p2p=%%d %%u %%u %%s\n", d.p2pSeen, d.p2pDevCap, d.p2pGroupCap,
           d.p2pName);
    printf("acc=%%d %%s|%%s|%%s\n", d.acc, d.accName, d.accMaker,
           d.accModel);
    printf("wfd=%%d\n", (int)d.wfdInfo);
}
"""


def cut(src, start, end="\n}\n"):
    a = src.index(start)
    return src[a:src.index(end, a) + len(end)]


@pytest.fixture(scope="module")
def parse(tmp_path_factory):
    if not shutil.which("g++"):
        pytest.skip("no g++")

    src = sketch_text()
    code = "\n".join([
        cut(src, "struct DeviceIds\n{", "\n};\n"),
        cut(src, "const uint8_t *findIE("),
        cut(src, "const uint8_t *findVendorIE("),
        cut(src, "void appleDeviceText("),
        cut(src, "void parseAppleDevice("),
        cut(src, "void fixedName("),
        cut(src, "static void primaryDeviceType("),
        cut(src, "void parseDeviceIds("),
    ])

    d = tmp_path_factory.mktemp("stationids")
    (d / "t.cpp").write_text(HARNESS % code)
    subprocess.run(["g++", "-std=c++17", "-o", str(d / "t"),
                    str(d / "t.cpp")], check=True)

    def run(ies):
        out = subprocess.run([str(d / "t")], input=ies.hex(), text=True,
                             capture_output=True, check=True).stdout
        return dict(line.split("=", 1) for line in out.splitlines())

    return run


def vendor(oui_type, body):
    return bytes([221, len(oui_type) + len(body)]) + oui_type + body


def wps_attr(attr, value):
    return struct.pack(">HH", attr, len(value)) + value


# Primary device type: category 10 (telephone), WFA OUI, sub 5
SMARTPHONE = bytes.fromhex("000a0050f2040005")

WPS = vendor(bytes.fromhex("0050f204"),
             wps_attr(0x104A, b"\x10") +
             wps_attr(0x1011, b"Galaxy S24") +
             wps_attr(0x1021, b"samsung") +
             wps_attr(0x1023, b"SM-S921B") +
             wps_attr(0x1024, b"S24") +
             wps_attr(0x1042, b"R5CX1234") +      # serial, never read
             wps_attr(0x1054, SMARTPHONE))


def p2p_attr(aid, value):
    return struct.pack("<BH", aid, len(value)) + value


P2P = vendor(bytes.fromhex("506f9a09"),
             p2p_attr(2, b"\x25\x00") +
             p2p_attr(13, bytes(6) + b"\x01\x88" + SMARTPHONE + b"\x00" +
                      wps_attr(0x1011, b"Pixel 8")))

APPLE = vendor(bytes.fromhex("00a04000"),
               b"\x01\x06My Car" + b"\x02\x04SEAT" + b"\x03\x06SE3821")

# A probe request's other elements: SSID, rates, HT capabilities
PROBE = bytes([0, 0, 1, 4, 2, 4, 11, 22, 45, 2, 0, 0])


def test_wps_of_a_probe_request(parse):
    ids = parse(PROBE + WPS)

    assert ids["wpsname"] == "Galaxy S24"
    assert ids["wpsdev"] == "samsung|SM-S921B|S24"
    assert ids["pdt"] == "10/5"


def test_wps_serial_number_is_left_alone(parse):
    assert "R5CX1234" not in "".join(parse(PROBE + WPS).values())


def test_wifi_direct_of_a_station(parse):
    ids = parse(PROBE + P2P)

    assert ids["p2p"] == "1 37 0 Pixel 8"
    assert ids["pdt"] == "10/5"


def test_apple_device_of_a_station(parse):
    assert parse(PROBE + APPLE)["acc"] == "1 My Car|SEAT|SE3821"


def test_nothing_sent_nothing_set(parse):
    ids = parse(PROBE)

    assert ids["wpsname"] == "" and ids["pdt"] == "0/0"
    assert ids["p2p"].startswith("0 ") and ids["acc"].startswith("0 ")
    assert ids["wfd"] == "-1"


def test_both_paths_call_it():
    src = sketch_text()

    station = cut(src, "void parseStationCapabilities(")
    assert "parseDeviceIds(ies, ieLength, c);" in station

    assert "parseDeviceIds(ies, ieLength, n);" in src

    clients = cut(src, "void outClientObject(")
    assert "outDeviceIds(c);" in clients


STATION = {"apname": "LANCOM-1781", "uuid": "0102-test", "vfw": "10.80",
           "wpsname": "Galaxy S24", "wpsdev": ["samsung", "SM-S921B", "S24"],
           "pdt": [10, 5], "p2p": [37, 0, "Pixel 8"],
           "acc": ["My Car", "SEAT", "SE3821"], "hp": ["HP LaserJet", "M15w"]}


@pytest.fixture
def stations(opened):
    opened.page.evaluate("updateClients()")
    opened.page.wait_for_function("() => stations.length > 0")

    return opened


def test_station_tooltip_shows_what_it_says(stations):
    text = stations.js("""o => { const d = document.createElement('div');
        d.innerHTML = clientTooltip(Object.assign({}, stations[0], o));
        return d.innerText; }""", STATION)

    assert "Name: LANCOM-1781" in text
    assert "UUID: 0102-test" in text
    assert "Firmware: 10.80" in text
    assert "device “Galaxy S24”" in text
    assert "“samsung SM-S921B S24”" in text
    assert "“Pixel 8”" in text
    assert "SEAT · SE3821 · My Car" in text
    assert "HP LaserJet (M15w)" in text


def test_station_filter_finds_it(stations):
    found = stations.js("""o => {
        const c = Object.assign({}, stations[0], o);
        const hits = ['wps device galaxy', 'sm-s921b', 'pixel', 'printer',
                      'carplay', 'uuid', 'firmware']
            .map(t => { stationFilterText = t; return stationMatches(c); });
        stationFilterText = '';
        return hits; }""", STATION)

    assert all(found)


def test_station_device_type_in_the_guess(stations):
    # Without the Apple Device IE and HP's element, which make it a
    # car or a printer
    phone = {k: v for k, v in STATION.items() if k not in ("acc", "hp")}

    found = stations.js("""o => {
        const c = Object.assign({}, stations[0], o);
        stationFilterText = 'smartphone';
        const hit = stationMatches(c);
        stationFilterText = '';
        const d = document.createElement('div');
        d.innerHTML = clientTooltip(c);
        return [hit, d.innerText]; }""", phone)

    assert found[0]
    assert "Device: Smartphone" in found[1]


def test_station_without_them_shows_no_rows(stations):
    text = stations.js("""() => { const d = document.createElement('div');
        d.innerHTML = clientTooltip(stations[0]);
        return d.innerText; }""")

    for label in ("Name:", "UUID:", "Firmware:", "Wi-Fi Direct",
                  "Apple accessory", "Printer", "WPS"):
        assert label not in text
