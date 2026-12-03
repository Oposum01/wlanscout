"""The receive path's setup: the driver's receive buffers, the
promiscuous filter, the channel hop. And what is left of the debug
output on the console once the heap and W5500 hunts were over."""

import pathlib
import sys

from sketch import sketch_text

ROOT = pathlib.Path(__file__).resolve().parent.parent
SRC = ROOT / "source" / "wlanscout"

sys.path.insert(0, str(ROOT / "tools"))
import check_against_tshark as tshark  # noqa: E402


def test_receive_buffers_capped():
    """The driver is started before WiFi.mode() does it, with 16
    dynamic receive buffers instead of Arduino's 32, which caps the
    heap dips under bursts of traffic."""
    src = sketch_text()
    assert "#define WIFI_RX_BUFFERS 16" in src

    setup = tshark.cut(src, "void setupWiFiScanner(")
    init = setup.index("cfg.dynamic_rx_buf_num = WIFI_RX_BUFFERS;")
    assert "#if WIFI_RX_BUFFERS" not in setup
    assert init < setup.index("esp_wifi_init(&cfg);") < setup.index(
        "WiFi.mode(WIFI_STA);")


def test_one_channel_not_retuned():
    """With one channel selected the scanner does not set the same
    channel again after every dwell."""
    src = sketch_text()
    hop = src[src.index("bool sweepFinished = (next == firstSelected);"):]
    hop = hop[:hop.index("lastChannelSwitch = now;")]
    assert "if (!sameChannel)\n        switchChannel(currentChannelIndex);" in hop


def test_all_data_frames_reach_callback():
    """The filter lets every data frame through, aggregated or not: the
    stations and their access points are found from them."""
    src = sketch_text()
    assert "WIFI_AMPDU_RX" not in src
    assert "WIFI_DATA_MPDU_ONLY" not in src

    flt = tshark.cut(src, "void applyPromiscuousFilter(")
    assert ("WIFI_PROMIS_FILTER_MASK_MGMT | WIFI_PROMIS_FILTER_MASK_DATA;"
            in flt)


def test_heap_probe_gone():
    """The heap watchdog is out (3.1.12), with the counters and the
    callback timing only it read: the driver calls the frame handler
    itself, not through a timing wrapper."""
    assert not (SRC / "01_heap_probe.ino").exists()
    src = sketch_text()
    for name in ("HEAP_PROBE", "heapSnap", "PROBE_MARK", "PROBED(",
                 "FLASH_TIMED", "startHeapProbe", "cbMaxUs",
                 "cbStaleFrames", "cbChannel", "wifiPromiscuousFrame"):
        assert name not in src, name
    assert "void IRAM_ATTR wifiPromiscuousCallback(" in src


def test_dhcp_restart_quiet_unless_it_failed():
    """Every link up restarts the DHCP client; the line with the three
    error codes is only printed when one of them is an error."""
    fn = tshark.cut(sketch_text(), "bool restartDhcpClient(")
    line = fn.index('"ETH: DHCP restart (%s)')
    cond = fn.rindex("if (!ok || !stopOk || clearErr != ESP_OK)", 0, line)
    assert fn[cond:line].count(";") == 0
    assert "ESP_ERR_ESP_NETIF_DHCP_ALREADY_STOPPED" in fn


def test_no_802154_channel_trace():
    """The trace of the first 802.15.4 channel switches is out; a
    failed energy detect is still told, once."""
    fn = tshark.cut(sketch_text(), "void zbSelectChannel(")
    assert "traceCount" not in fn
    assert "802.15.4: channel %u" not in fn
    assert fn.count("Serial.print") == 1
    assert "energy_detect failed" in fn
