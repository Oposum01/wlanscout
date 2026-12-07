// SPDX-License-Identifier: GPL-2.0-only WITH AdditionRef-wlanscout-linking-exception
// SPDX-FileCopyrightText: 2026 Dr.-Ing. Simon Wunderlich Systementwicklung & Beratung

// ============================================================
// Multi-Link discovery: the one thing the sensor sends
//
// An AP MLD describes its other links in full, 6 GHz included,
// only to an MLO client: in the probe response to a Multi-Link
// probe request, or in the association response. On request from
// the page (/api/mlprobe?bssid=, the 2.4 or 5 GHz AP of the MLD)
// the scanner goes to that AP's channel, sends it one directed
// probe request with a Multi-Link element of type Probe Request
// and no per-STA profile (which asks for every link in full), from a random locally administered address, and stays a
// moment for the answer. The answer goes the way of every probe
// response: parsed (sixFromMultiLink) and kept in the capture,
// where the request itself is added too.
//
// Not passive any more: the AP sees a client that probes it.
// ============================================================

#define ML_PROBE_HOLD_MS 400        // time on the channel for the answer

struct MlProbeJob
{
    bool     pending;               // asked for, not sent yet
    bool     holding;               // sent, waiting on the channel
    uint8_t  bssid[6];
    uint8_t  channel;
    char     ssid[33];
    uint8_t  mac[6];                // the random source address
    uint32_t holdUntil;
    uint16_t seq;
    char     who[16];               // the client that asked, for the log
    bool     wild;                  // test: wildcard SSID
    bool     bcast;                 // test: to the broadcast address
    bool     noMl;                  // test: without the Multi-Link element
    bool     ms8;                   // test: with Microsoft's type 8 element
    bool     mldId;                 // AP MLD ID present, see mlProbeFrame()
    uint8_t  mldIdValue;            //   its value, from the RNR
    int8_t   link;                  // test: per-STA profile for this link, -1 none
};

MlProbeJob mlProbe;

void mlProbeAnswered(const uint8_t *ra, const uint8_t *bssid)
{
    if (mlProbeLast.sentAt && !mlProbeLast.answered &&
        memcmp(ra, mlProbeLast.mac, 6) == 0 &&
        millis() - mlProbeLast.sentAt < 2000)
        mlProbeLast.answered = true;
}

uint32_t mlProbesSent = 0;

/*
 * The frame: management header, SSID (wildcard for a hidden one),
 * the rates of the band, then what a Wi-Fi 7 client announces: HT,
 * Extended Capabilities, VHT (5 GHz), HE, the Multi-Link element of
 * type Probe Request with the AP MLD ID 0, EHT. A
 * request with rates and Multi-Link alone looks like an 11a device,
 * which some APs do not answer at all (LANCOM LX7300, LCOS LX: it
 * acknowledged it and stayed silent); the capabilities are modest
 * ones, one or two streams, 20 MHz on 2.4 GHz, up to 80 MHz on 5.
 */
uint16_t mlProbeFrame(uint8_t *buf, const struct MlProbeJob &job)
{
    uint16_t at = 0;

    buf[at++] = 0x40;               // probe request
    buf[at++] = 0x00;
    buf[at++] = 0x00;               // duration
    buf[at++] = 0x00;
    static const uint8_t all[6] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };

    // addr1: directed, as required; broadcast only as a test
    memcpy(&buf[at], job.bcast ? all : job.bssid, 6);
    at += 6;
    memcpy(&buf[at], job.mac, 6);
    at += 6;
    memcpy(&buf[at], job.bcast ? all : job.bssid, 6);
    at += 6;
    buf[at++] = (job.seq << 4) & 0xF0;
    buf[at++] = (job.seq >> 4) & 0xFF;

    size_t ssidLen = strlen(job.ssid);

    if (strcmp(job.ssid, "<hidden>") == 0 || job.wild)
        ssidLen = 0;

    buf[at++] = 0;
    buf[at++] = ssidLen;
    memcpy(&buf[at], job.ssid, ssidLen);
    at += ssidLen;

    static const uint8_t rates24[] = { 0x82, 0x84, 0x8b, 0x96,
                                       0x0c, 0x12, 0x18, 0x24 };
    static const uint8_t rates5[]  = { 0x8c, 0x12, 0x98, 0x24,
                                       0xb0, 0x48, 0x60, 0x6c };

    buf[at++] = 1;
    buf[at++] = 8;
    memcpy(&buf[at], job.channel <= 14 ? rates24 : rates5, 8);
    at += 8;

    if (job.channel <= 14)
    {
        static const uint8_t ext24[] = { 0x30, 0x48, 0x60, 0x6c };

        buf[at++] = 50;
        buf[at++] = 4;
        memcpy(&buf[at], ext24, 4);
        at += 4;
    }

    bool two = job.channel <= 14;

    auto put = [&](const uint8_t *e, size_t n)
    {
        memcpy(&buf[at], e, n);
        at += n;
    };

    // HT Capabilities: LDPC, SM power save off, short GI, 40 MHz on
    // 5 GHz; A-MPDU; MCS 0-15; nothing else
    static const uint8_t ht[] = {
        45, 26, 0xEF, 0x01, 0x03, 0xFF, 0xFF, 0, 0, 0, 0, 0, 0, 0, 0,
        0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0 };

    put(ht, sizeof(ht));

    if (two)
        buf[at - 26] = 0xED;              // no 40 MHz on 2.4 GHz

    // Extended Capabilities: BSS transition (19), operating mode
    // notification (62)
    static const uint8_t extCap[] = { 127, 8, 0, 0, 0x08, 0, 0, 0, 0, 0x40 };

    put(extCap, sizeof(extCap));

    // VHT Capabilities on 5 GHz: two streams of MCS 0-9
    static const uint8_t vht[] = { 191, 12, 0xB2, 0x59, 0x82, 0x0F,
                                   0xFA, 0xFF, 0, 0, 0xFA, 0xFF, 0, 0 };

    if (!two)
        put(vht, sizeof(vht));

    // HE Capabilities: MAC none, PHY channel width set (40/80 MHz on
    // 5 GHz, 20 on 2.4), MCS 0-11 on two streams up to 80 MHz
    static const uint8_t he[] = { 255, 22, 35, 0, 0, 0, 0, 0, 0,
                                  0x04, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
                                  0xFA, 0xFF, 0xFA, 0xFF };

    put(he, sizeof(he));

    if (two)
        buf[at - 15] = 0x00;

    /*
     * Multi-Link of type Probe Request (control bits 0-2 = 1). Bit 4
     * AP MLD ID present, then the common info is its length and the
     * ID: 0, the MLD of the AP addressed, 1 to 254 that of one of its
     * nontransmitted BSSIDs, as its RNR gives it for the link (the
     * answer then in that BSSID's profile of the Multiple BSSID
     * element, see sixFromNonTransmitted()). Without the ID the element
     * is as valid and hostapd answers it, but a LANCOM LX7300 (LCOS
     * LX) dropped every such request, while with the ID it sent the
     * complete profile of its 6 GHz link. No Per-STA Profile: all
     * links in full. The other forms stay for tests (mldid=0,
     * link=N, noml=1).
     */
    if (!job.noMl)
    {
        uint8_t e[16];
        uint8_t n = 0;

        e[n++] = 255;
        e[n++] = 0;                       // length, below
        e[n++] = 107;
        e[n++] = 0x01 | (job.mldId ? 0x10 : 0);
        e[n++] = 0x00;
        e[n++] = job.mldId ? 2 : 1;

        if (job.mldId)
            e[n++] = job.mldIdValue;

        if (job.link >= 0)
        {
            e[n++] = 0;                   // Per-STA Profile
            e[n++] = 2;
            e[n++] = (job.link & 0x0F) | 0x10;
            e[n++] = 0x00;
        }

        e[1] = n - 2;
        put(e, n);
    }

    // EHT Capabilities: MAC and PHY none, MCS/NSS two streams; up to
    // 80 MHz three octets, a 20 MHz-only station four
    static const uint8_t eht80[] = { 255, 15, 108, 0, 0, 0, 0, 0, 0, 0,
                                     0, 0, 0, 0, 0x22, 0x22, 0x22 };
    static const uint8_t eht20[] = { 255, 16, 108, 0, 0, 0, 0, 0, 0, 0,
                                     0, 0, 0, 0, 0x22, 0x22, 0x22, 0x22 };

    if (two)
        put(eht20, sizeof(eht20));
    else
        put(eht80, sizeof(eht80));

    // Vendor 00:50:F2 type 8, which phones send in their probes
    static const uint8_t ms8[] = { 221, 7, 0x00, 0x50, 0xF2, 0x08,
                                   0x00, 0x13, 0x00 };

    if (job.ms8)
        put(ms8, sizeof(ms8));

    return at;
}

/*
 * From scannerLoop(): true while the scanner is to stay where it
 * is. Sends a pending request on the AP's channel, which then
 * counts as the current one of the sweep.
 */
bool mlProbeStep(uint32_t now)
{
    if (mlProbe.holding)
    {
        if ((int32_t)(now - mlProbe.holdUntil) < 0)
            return true;

        mlProbe.holding = false;
        lastChannelSwitch = now;
        return false;
    }

    if (!mlProbe.pending)
        return false;

    mlProbe.pending = false;

    int idx = -1;

    for (uint16_t i = 0; i < TOTAL_CHANNELS; i++)
        if (getChannelNumber(i) == mlProbe.channel)
            idx = i;

    if (idx < 0)
        return false;

    finishChannelMeasurement();

    currentChannelIndex = idx;
    switchChannel(idx);
    channelVisited[idx] = true;

    uint32_t r = esp_random();

    mlProbe.mac[0] = ((r >> 24) & 0xFC) | 0x02;    // local, unicast
    mlProbe.mac[1] = r >> 16;
    mlProbe.mac[2] = r >> 8;
    mlProbe.mac[3] = r;
    r = esp_random();
    mlProbe.mac[4] = r >> 8;
    mlProbe.mac[5] = r;
    mlProbe.seq    = esp_random() & 0x0FFF;

    uint8_t  buf[200];
    uint16_t len = mlProbeFrame(buf, mlProbe);

    /*
     * The random address as the station interface's own, so that the
     * radio acknowledges the answer: otherwise the AP repeats it a
     * dozen times. The interface never associates, the sensor's
     * identity comes from the eFuse address; if the driver refuses,
     * the request goes anyway, the answer then repeated.
     */
    esp_err_t macErr = esp_wifi_set_mac(WIFI_IF_STA, mlProbe.mac);

    // Its time before it goes out: the answer comes within a
    // millisecond, before the log line below is written
    uint64_t sentUs = esp_timer_get_time();

    esp_err_t err = esp_wifi_80211_tx(WIFI_IF_STA, buf, len, false);

    char ap[18];

    snprintf(ap, sizeof(ap), "%02X:%02X:%02X:%02X:%02X:%02X",
             mlProbe.bssid[0], mlProbe.bssid[1], mlProbe.bssid[2],
             mlProbe.bssid[3], mlProbe.bssid[4], mlProbe.bssid[5]);

    if (err != ESP_OK)
    {
        logEventFrom(mlProbe.who, "multi-link probe to %s ch %u "
                     "failed: 0x%X", ap, mlProbe.channel, err);
        lastChannelSwitch = now;
        return false;
    }

    mlProbesSent++;

    memcpy(mlProbeLast.bssid, mlProbe.bssid, 6);
    memcpy(mlProbeLast.mac, mlProbe.mac, 6);
    mlProbeLast.sentAt   = millis();
    mlProbeLast.answered = false;

    // Into the capture as well, beside the answer: what was asked
    if (pcapEnabled)
        frameLogAppendBytes(ringLog, sentUs, buf, len, 0,
                            mlProbe.channel, 0, 0);

    // Sent from loop(), not in the request: logged under the client
    // that asked for it
    logEventFrom(mlProbe.who, "multi-link probe to %s ch %u from "
               "%02X:%02X:%02X:%02X:%02X:%02X%s%s%s%s%s%s", ap, mlProbe.channel,
               mlProbe.mac[0], mlProbe.mac[1], mlProbe.mac[2],
               mlProbe.mac[3], mlProbe.mac[4], mlProbe.mac[5],
               macErr == ESP_OK ? "" : " (not acked)",
               mlProbe.wild ? " wild" : "", mlProbe.bcast ? " bcast" : "",
               mlProbe.noMl ? " noml" : "",
               !mlProbe.mldId ? " no mldid" : mlProbe.mldIdValue ? " mld>0" : "",
               mlProbe.link >= 0 ? " link" : "");

    mlProbe.holding   = true;
    mlProbe.holdUntil = now + ML_PROBE_HOLD_MS;

    return true;
}

/*
 * /api/mlprobe?bssid=AA:BB:CC:DD:EE:FF, an AP on 2.4 or 5 GHz in
 * the network table that sends a Multi-Link element. Queued for
 * the scanner; the answer shows on the next refresh.
 */
void handleMlProbe()
{
    uint8_t bssid[6];

    if (!reqHasArg("bssid") || !parseMacArg(reqArg("bssid"), bssid))
    {
        reqSend(400, "text/plain", "bssid missing");
        return;
    }

    if (scanMode != MODE_WIFI)
    {
        reqSend(409, "text/plain", "not scanning Wi-Fi");
        return;
    }

    if (mlProbe.pending || mlProbe.holding)
    {
        reqSend(409, "text/plain", "a probe is under way");
        return;
    }

    for (int i = 0; networks != nullptr && i < MAX_NETWORKS; i++)
    {
        WiFiNetwork &n = networks[i];

        if (!n.valid || memcmp(n.bssid, bssid, 6) != 0)
            continue;

        if (!n.mlo.present)
        {
            reqSend(409, "text/plain", "no multi-link element");
            return;
        }

        memcpy(mlProbe.bssid, bssid, 6);
        mlProbe.channel = n.channel;
        strlcpy(mlProbe.ssid, n.ssid, sizeof(mlProbe.ssid));
        strlcpy(mlProbe.who, reqClientText().c_str(), sizeof(mlProbe.who));

        // Tests of what an AP answers: wild=1 wildcard SSID, bcast=1
        // to the broadcast address instead of the AP's
        mlProbe.wild  = reqHasArg("wild") && reqArg("wild") == "1";
        mlProbe.bcast = reqHasArg("bcast") && reqArg("bcast") == "1";
        mlProbe.noMl  = reqHasArg("noml") && reqArg("noml") == "1";
        mlProbe.ms8   = reqHasArg("ms8") && reqArg("ms8") == "1";
        // mldid=N the AP MLD ID (0 if not given), -1 leaves it out
        int id = reqHasArg("mldid") ? reqArg("mldid").toInt() : 0;

        mlProbe.mldId      = id >= 0 && id <= 254;
        mlProbe.mldIdValue = mlProbe.mldId ? id : 0;
        mlProbe.link  = reqHasArg("link") ? reqArg("link").toInt() : -1;

        // to=MAC another address on its channel: the one an AP's RNR
        // names a nontransmitted BSSID by (ntxRnrCheck())
        uint8_t to[6];

        if (reqHasArg("to") && parseMacArg(reqArg("to"), to))
            memcpy(mlProbe.bssid, to, 6);

        mlProbe.pending = true;

        reqSend(200, "application/json", "{\"ok\":1,\"queued\":1}");
        return;
    }

    reqSend(404, "text/plain", "not in the network table");
}
