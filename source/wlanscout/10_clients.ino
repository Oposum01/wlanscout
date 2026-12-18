// SPDX-License-Identifier: GPL-2.0-only WITH AdditionRef-wlanscout-linking-exception
// SPDX-FileCopyrightText: 2026 Dr.-Ing. Simon Wunderlich Systementwicklung & Beratung

// ============================================================
// Client table
// ============================================================

int findOrCreateClient(const uint8_t *mac)
{
    int      freeSlot    = -1;
    uint32_t oldest      = UINT32_MAX;
    int      oldestIndex = 0;

    // Evict randomised, unassociated entries first
    uint32_t oldestTemp      = UINT32_MAX;
    int      oldestTempIndex = -1;

    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        if (clients[i].valid)
        {
            if (memcmp(clients[i].mac, mac, 6) == 0)
                return i;

            if (clients[i].lastSeen < oldest)
            {
                oldest      = clients[i].lastSeen;
                oldestIndex = i;
            }

            if (!clients[i].associated && (clients[i].mac[0] & 0x02) &&
                clients[i].lastSeen < oldestTemp)
            {
                oldestTemp      = clients[i].lastSeen;
                oldestTempIndex = i;
            }
        }
        else if (freeSlot < 0)
        {
            freeSlot = i;
        }
    }

    int idx;

    if (freeSlot >= 0)
        idx = freeSlot;
    else if (oldestTempIndex >= 0)
        idx = oldestTempIndex;
    else
        idx = oldestIndex;

    memset(&clients[idx], 0, sizeof(ClientEntry));

    clients[idx].valid     = true;
    clients[idx].firstSeen = millis();
    clients[idx].wfdInfo   = -1;

    memcpy(clients[idx].mac, mac, 6);

    return idx;
}

/*
 * A hidden AP does not put its SSID in the beacon, but a
 * station that wants to join has to name it: both a directed
 * probe request and an association request carry the SSID in
 * clear. Once seen, keep it.
 */
void learnBssName(const uint8_t *bssid, const char *ssid,
                  bool fromAssoc)
{
    if (bssNames == nullptr || ssid == nullptr || ssid[0] == 0)
        return;

    int      freeSlot = -1;
    uint32_t oldest   = UINT32_MAX;
    int      oldestIx = 0;

    for (int i = 0; i < MAX_BSS_NAMES; i++)
    {
        if (!bssNames[i].valid)
        {
            if (freeSlot < 0)
                freeSlot = i;

            continue;
        }

        if (memcmp(bssNames[i].bssid, bssid, 6) == 0)
        {
            // An association request outranks a probe request
            if (fromAssoc || !bssNames[i].fromAssoc)
            {
                memset(bssNames[i].ssid, 0, sizeof(bssNames[i].ssid));
                strncpy(bssNames[i].ssid, ssid, 32);

                bssNames[i].fromAssoc = fromAssoc;
            }

            bssNames[i].lastSeen = millis();

            return;
        }

        if (bssNames[i].lastSeen < oldest)
        {
            oldest   = bssNames[i].lastSeen;
            oldestIx = i;
        }
    }

    int idx = (freeSlot >= 0) ? freeSlot : oldestIx;

    memset(&bssNames[idx], 0, sizeof(BssName));

    bssNames[idx].valid     = true;
    bssNames[idx].fromAssoc = fromAssoc;
    bssNames[idx].lastSeen  = millis();

    memcpy(bssNames[idx].bssid, bssid, 6);
    strncpy(bssNames[idx].ssid, ssid, 32);
}

const char *lookupBssName(const uint8_t *bssid)
{
    if (bssNames == nullptr || macIsZero(bssid))
        return "";

    for (int i = 0; i < MAX_BSS_NAMES; i++)
    {
        if (!bssNames[i].valid)
            continue;

        if (memcmp(bssNames[i].bssid, bssid, 6) == 0)
            return bssNames[i].ssid;
    }

    return "";
}

/*
 * Short SSID is the CRC-32 of the SSID, so a name can be
 * recovered by hashing the SSIDs we already know and looking
 * for the same value.
 */
uint32_t crc32ssid(const char *data, size_t length)
{
    uint32_t crc = 0xFFFFFFFF;

    for (size_t i = 0; i < length; i++)
    {
        crc ^= (uint8_t)data[i];

        for (int b = 0; b < 8; b++)
        {
            crc = (crc & 1) ? ((crc >> 1) ^ 0xEDB88320)
                            : (crc >> 1);
        }
    }

    return ~crc;
}

bool isSixGhzOpClass(uint8_t opClass)
{
    // 131 to 137 are the 6 GHz global operating classes
    return (opClass >= 131 && opClass <= 137);
}

uint16_t sixGhzWidth(uint8_t opClass)
{
    switch (opClass)
    {
        case 131: return 20;
        case 132: return 40;
        case 133: return 80;
        case 134: return 160;
        case 135: return 80;      // 80+80
        case 136: return 20;
        case 137: return 320;
    }

    return 0;
}

uint16_t sixGhzFreq(uint8_t channel)
{
    // Channel 2 sits below the regular grid
    if (channel == 2)
        return 5935;

    return 5950 + 5 * (uint16_t)channel;
}

void noteSixGhz(const uint8_t *bssid, uint8_t opClass,
                uint8_t channel, uint32_t shortSsid,
                bool haveShortSsid, uint8_t bssParams,
                bool haveParams, int8_t psd,
                const uint8_t *reporter, const char *reporterSsid,
                uint8_t reporterChannel, const uint8_t *mld)
{
    if (sixGhz == nullptr)
        return;

    int      slot   = -1;
    int      freeIx = -1;
    uint32_t oldest = UINT32_MAX;
    int      oldIx  = 0;

    for (int i = 0; i < MAX_SIXG_BSS; i++)
    {
        if (!sixGhz[i].valid)
        {
            if (freeIx < 0 && !sixGhz[i].kept)
                freeIx = i;

            continue;
        }

        bool same =
            (bssid != nullptr)
                ? (memcmp(sixGhz[i].bssid, bssid, 6) == 0)
                : (haveShortSsid &&
                   sixGhz[i].shortSsid == shortSsid &&
                   sixGhz[i].channel == channel);

        if (same)
        {
            slot = i;
            break;
        }

        if (sixGhz[i].lastSeen < oldest)
        {
            oldest = sixGhz[i].lastSeen;
            oldIx  = i;
        }
    }

    // Absent and announced again: the entry carries on; else for a
    // new one a free slot, the one absent longest, the oldest one
    int keptIx = -1;

    for (int i = 0; slot < 0 && i < MAX_SIXG_BSS; i++)
    {
        if (!sixGhz[i].kept)
            continue;

        bool same = (bssid != nullptr)
            ? (memcmp(sixGhz[i].bssid, bssid, 6) == 0)
            : (haveShortSsid && sixGhz[i].shortSsid == shortSsid &&
               sixGhz[i].channel == channel);

        if (same)
        {
            slot = i;
            sixGhz[i].kept = false;
        }
        else if (keptIx < 0 ||
                 sixGhz[i].lastSeen < sixGhz[keptIx].lastSeen)
            keptIx = i;
    }

    if (slot < 0)
    {
        slot = (freeIx >= 0) ? freeIx : (keptIx >= 0) ? keptIx : oldIx;

        memset(&sixGhz[slot], 0, sizeof(SixGhzBss));

        sixGhz[slot].psd = 127;
        sixGhz[slot].firstSeen = millis();
    }

    SixGhzBss &e = sixGhz[slot];

    // Moved to another channel since a multi-link response described
    // it, absent in between or not: that description is out of date
    // as well (a new entry has none)
    if (e.profSeen && e.channel != channel)
        e.profStale = true;

    e.valid    = true;
    e.opClass  = opClass;
    e.channel  = channel;
    e.lastSeen = millis();
    e.reports++;

    if (bssid != nullptr)
        memcpy(e.bssid, bssid, 6);

    if (haveShortSsid)
    {
        e.shortSsid     = shortSsid;
        e.haveShortSsid = true;
    }

    if (haveParams)
    {
        // Bit 1 same SSID, bit 5 unsolicited probe responses,
        // bit 6 co-located AP
        e.sameSsid    = (bssParams & 0x02) != 0;
        e.unsolicited = (bssParams & 0x20) != 0;
        e.coLocated   = (bssParams & 0x40) != 0;
    }

    if (psd != 127)
        e.psd = psd;

    // The reporter's own slot, else a free one, else the one
    // silent longest
    int r = -1;

    for (int k = 0; k < SIXG_REPORTERS && r < 0; k++)
        if (e.reps[k].valid &&
            memcmp(e.reps[k].bssid, reporter, 6) == 0)
            r = k;

    for (int k = 0; k < SIXG_REPORTERS && r < 0; k++)
        if (!e.reps[k].valid)
            r = k;

    if (r < 0)
    {
        r = 0;

        for (int k = 1; k < SIXG_REPORTERS; k++)
            if (e.reps[k].lastSeen < e.reps[r].lastSeen)
                r = k;
    }

    SixReporter &rep = e.reps[r];

    rep.valid    = true;
    rep.channel  = reporterChannel;
    rep.opClass  = opClass;
    rep.lastSeen = e.lastSeen;
    memcpy(rep.bssid, reporter, 6);

    /*
     * MLD Parameters: MLD ID, link ID (4 bits), BSS Parameters
     * Change Count (8), All Updates Included, Disabled Link. The
     * count is the reported AP's, the same from every reporter.
     */
    /*
     * MLD ID 255 with link ID 15 says "in no MLD of mine": hostapd
     * with Multiple BSSID lists a nontransmitted BSSID's 6 GHz link
     * that way and again with its real MLD ID. The placeholder never
     * replaces a real entry of the same reporter.
     */
    bool placeholder = mld != nullptr && mld[0] == 255 &&
                       (mld[1] & 0x0F) == 0x0F;

    if (placeholder && rep.haveMld)
        mld = nullptr;
    else
        rep.haveMld = mld != nullptr;

    if (mld != nullptr)
    {
        rep.mldId    = mld[0];
        rep.linkId   = mld[1] & 0x0F;
        rep.bpcc     = (mld[1] >> 4) | ((mld[2] & 0x0F) << 4);
        rep.disabled = (mld[2] & 0x20) != 0;

        // A placeholder's count (255) is none
        if (!placeholder)
        {
            if (e.haveBpcc && e.bpcc != rep.bpcc && e.profSeen)
                e.profStale = true;

            e.bpcc     = rep.bpcc;
            e.haveBpcc = true;
        }
    }

    if (reporterSsid != nullptr)
    {
        strncpy(rep.ssid, reporterSsid, sizeof(rep.ssid) - 1);
        rep.ssid[sizeof(rep.ssid) - 1] = 0;
    }

    e.latest = r;

    /*
     * Name it if we can, on every report, so a renamed network
     * does not keep its old name: the same-SSID bit says it
     * carries the reporting AP's name, otherwise the short SSID
     * may match one we already know. A name the short SSID no
     * longer matches goes.
     */
    if (e.sameSsid && reporterSsid != nullptr &&
        reporterSsid[0] != 0 &&
        strcmp(reporterSsid, "<hidden>") != 0)
    {
        strncpy(e.ssid, reporterSsid, 32);
        e.ssid[32] = 0;
    }
    else if (e.haveShortSsid)
    {
        if (e.ssid[0] != 0 &&
            crc32ssid(e.ssid, strlen(e.ssid)) != e.shortSsid)
            e.ssid[0] = 0;

        for (int i = 0; e.ssid[0] == 0 && networks != nullptr &&
                        i < MAX_NETWORKS; i++)
        {
            if (!networks[i].valid || networks[i].ssid[0] == 0)
                continue;

            if (crc32ssid(networks[i].ssid,
                          strlen(networks[i].ssid)) == e.shortSsid)
            {
                strncpy(e.ssid, networks[i].ssid, 32);
                e.ssid[32] = 0;
            }
        }
    }
}

/*
 * Reduced Neighbor Report, element 201.
 *
 * A sequence of neighbour AP information fields, each with a
 * header, an operating class, a channel and one or more TBTT
 * information entries whose layout is given by the length in
 * the header.
 */
void parseRNR(const uint8_t *rnr, int len,
              const uint8_t *reporter, const char *reporterSsid,
              uint8_t reporterChannel)
{
    int pos = 0;

    while (pos + 4 <= len)
    {
        uint16_t hdr = rnr[pos] | (rnr[pos + 1] << 8);

        uint8_t count   = ((hdr >> 4) & 0x0F) + 1;
        uint8_t infoLen = (hdr >> 8) & 0xFF;

        uint8_t opClass = rnr[pos + 2];
        uint8_t channel = rnr[pos + 3];

        pos += 4;

        if (infoLen == 0)
            return;

        for (uint8_t i = 0; i < count; i++)
        {
            if (pos + infoLen > len)
                return;

            const uint8_t *f = &rnr[pos];

            pos += infoLen;

            if (!isSixGhzOpClass(opClass))
                continue;

            const uint8_t *bssid = nullptr;

            uint32_t shortSsid     = 0;
            bool     haveShortSsid = false;

            uint8_t bssParams  = 0;
            bool    haveParams = false;

            int8_t psd = 127;

            // f[0] is the TBTT offset, the rest depends on the
            // declared length
            if (infoLen >= 7)
                bssid = &f[1];

            if (infoLen == 5 || infoLen == 6)
            {
                shortSsid = (uint32_t)f[1] | ((uint32_t)f[2] << 8) |
                            ((uint32_t)f[3] << 16) |
                            ((uint32_t)f[4] << 24);

                haveShortSsid = true;
            }
            else if (infoLen >= 11)
            {
                shortSsid = (uint32_t)f[7] | ((uint32_t)f[8] << 8) |
                            ((uint32_t)f[9] << 16) |
                            ((uint32_t)f[10] << 24);

                haveShortSsid = true;
            }

            if (infoLen == 2)
            {
                bssParams  = f[1];
                haveParams = true;
            }
            else if (infoLen == 6)
            {
                bssParams  = f[5];
                haveParams = true;
            }
            else if (infoLen == 8)
            {
                bssParams  = f[7];
                haveParams = true;
            }
            else if (infoLen >= 12)
            {
                bssParams  = f[11];
                haveParams = true;
            }

            if (infoLen >= 13)
                psd = (int8_t)f[12];

            noteSixGhz(bssid, opClass, channel, shortSsid,
                       haveShortSsid, bssParams, haveParams, psd,
                       reporter, reporterSsid, reporterChannel,
                       infoLen >= 16 ? &f[13] : nullptr);
        }
    }
}

/*
 * A station's SAE commit: authentication with algorithm 3 (SAE),
 * sequence 1, status 0, 126 (hash-to-element) or 127 (SAE-PK), then
 * the finite cyclic group. The AP answers with its own commit from
 * the BSSID, which is left alone.
 */
void parseSaeCommit(const uint8_t *frame, uint16_t length,
                    int8_t rssi, uint8_t channel)
{
    if (length < 32 || clients == nullptr)
        return;

    const uint8_t *ta    = &frame[10];
    const uint8_t *bssid = &frame[16];

    if (frame[24] != 3 || frame[25] != 0 || frame[26] != 1 ||
        frame[27] != 0 || (ta[0] & 0x01) || memcmp(ta, bssid, 6) == 0)
        return;

    uint16_t status = frame[28] | (frame[29] << 8);

    if (status != 0 && status != 126 && status != 127)
        return;

    ClientEntry &c = clients[findOrCreateClient(ta)];

    c.saeGroup  = frame[30] | (frame[31] << 8);
    c.saeStatus = status;

    c.rssi     = rssi;
    c.channel  = channel;
    c.lastSeen = millis();
}

/*
 * A complete per-STA profile of a 6 GHz link, from the Multi-Link
 * element of a probe or association response on 2.4 or 5 GHz.
 *
 * A station of a multi-link device that asks with a Multi-Link probe
 * request (type 1), or associates for several links, gets the whole
 * description of the AP MLD's other links: for a 6 GHz one its
 * channel and width, BSS Load, Tx power envelope and country, which
 * otherwise only its own beacons carry. The sensor cannot hear 6 GHz,
 * so this is the one way to learn them. Only links already announced
 * by a Reduced Neighbor Report are filled in, matched by BSSID.
 *
 * Layout from the STA Control: STA Info with its own length octet
 * (counting itself), whose first field is the link's address when
 * bit 5 is set and the beacon interval next when bit 6 is; then the
 * Capability Information, in an association response the Status
 * Code as well, then the elements.
 */
/*
 * Keep the newest beacon of an AP MLD (see MlBeacon): the slot of
 * the same BSSID, else a free one, else the oldest.
 */
void cacheMlBeacon(const uint8_t *bssid, const uint8_t *tsf,
                   const uint8_t *ies, int ieLength)
{
    if (mlBeacons == nullptr || ieLength <= 0 ||
        ieLength > (int)sizeof(mlBeacons[0].ies))
        return;

    int slot = -1, freeIx = -1, oldIx = 0;
    uint32_t oldest = UINT32_MAX;

    for (int i = 0; i < ML_BEACON_CACHE; i++)
    {
        if (!mlBeacons[i].valid)
        {
            if (freeIx < 0)
                freeIx = i;

            continue;
        }

        if (memcmp(mlBeacons[i].bssid, bssid, 6) == 0)
        {
            slot = i;
            break;
        }

        if (mlBeacons[i].at < oldest)
        {
            oldest = mlBeacons[i].at;
            oldIx  = i;
        }
    }

    if (slot < 0)
        slot = freeIx >= 0 ? freeIx : oldIx;

    MlBeacon &b = mlBeacons[slot];

    b.valid = true;
    b.at    = millis();
    b.len   = ieLength;

    memcpy(b.bssid, bssid, 6);
    memcpy(b.tsf, tsf, 8);
    memcpy(b.ies, ies, ieLength);
}

const struct MlBeacon *mlBeaconOf(const uint8_t *bssid)
{
    if (mlBeacons == nullptr || bssid == nullptr)
        return nullptr;

    for (int i = 0; i < ML_BEACON_CACHE; i++)
        if (mlBeacons[i].valid &&
            memcmp(mlBeacons[i].bssid, bssid, 6) == 0)
            return &mlBeacons[i];

    return nullptr;
}

// In 11_beacon.ino; declared here for sixParsePending()
void parseBeacon(const uint8_t *frame, uint16_t length,
                 int8_t rssi, uint8_t channelHint,
                 struct WiFiNetwork *into = nullptr);

static const uint8_t *sixProfVia  = nullptr;
static uint8_t        sixProfFrom = 0;

/*
 * A 6 GHz profile waits here until parseMultiLink() is done: parsing
 * it as a beacon calls parseMultiLink() again, whose buffer the
 * profile still lies in.
 */
struct SixPending
{
    int      slot;
    uint8_t  link;
    uint16_t staControl;
    int      len;
    uint8_t  prof[600];
};

static SixPending sixPending;
static bool       sixPendingSet = false;

void sixFromProfile(uint8_t link, uint16_t staControl,
                    const uint8_t *prof, int profLen)
{
    // Bit 4 complete profile, bit 5 address present
    if (sixGhz == nullptr || (staControl & 0x0030) != 0x0030 ||
        profLen < 3)
        return;

    int infoLen = prof[2];

    if (infoLen < 7 || 2 + infoLen > profLen)
        return;

    const uint8_t *mac = &prof[3];

    int start = 2 + infoLen + 2 + (sixProfFrom == 1 ? 2 : 0);

    if (start >= profLen)
        return;

    const uint8_t *ies = &prof[start];
    int            len = profLen - start;

    if (profileBandOf(ies, len) != 6)
        return;

    SixGhzBss *e = nullptr;
    int        slot = -1;

    for (int i = 0; i < MAX_SIXG_BSS && e == nullptr; i++)
        if (sixGhz[i].valid && memcmp(sixGhz[i].bssid, mac, 6) == 0)
        {
            e    = &sixGhz[i];
            slot = i;
        }

    if (e == nullptr)
        return;

    if (!sixPendingSet && profLen <= (int)sizeof(sixPending.prof))
    {
        sixPending.slot       = slot;
        sixPending.link       = link;
        sixPending.staControl = staControl;
        sixPending.len        = profLen;

        memcpy(sixPending.prof, prof, profLen);

        sixPendingSet = true;
    }

    bool first = e->profSeen == 0;

    e->profSeen  = millis();
    e->profStale = false;
    e->profFrom = sixProfFrom;
    e->profLink = link;

    if (sixProfVia != nullptr)
        memcpy(e->profVia, sixProfVia, 6);

    e->profBi = (staControl & 0x0040) && infoLen >= 9
                    ? prof[9] | (prof[10] << 8) : 0;

    int l = 0;

    /*
     * An association response's profile describes the operation
     * only: BSS Load, country and power envelope, when it lacks
     * them, stay as an earlier probe response gave them.
     */
    bool keep = sixProfFrom == 1;

    const uint8_t *load = findIE(ies, len, 11, l);

    if (load != nullptr && l >= 5)
    {
        e->profSta  = load[0] | (load[1] << 8);
        e->profUtil = (load[2] * 100) / 255;
    }
    else if (!keep || first)
    {
        e->profSta  = -1;
        e->profUtil = -1;
    }

    const uint8_t *cc = findIE(ies, len, 7, l);

    if (cc != nullptr && l >= 2 && isalpha(cc[0]) && isalpha(cc[1]))
    {
        e->profCc[0] = cc[0];
        e->profCc[1] = cc[1];
        e->profCc[2] = 0;
    }
    else if (!keep)
        memset(e->profCc, 0, sizeof(e->profCc));

    if (findIE(ies, len, 195, l) != nullptr || !keep)
        tpeOf(ies, len, e->profTpe, e->profTpeLen);

    /*
     * HE Operation (ext 36): three octets of parameters, BSS colour,
     * basic HE-MCS (2); then VHT information (3) with bit 14, the
     * co-hosted BSSID indicator (1) with bit 15, and with bit 17 the
     * 6 GHz Operation Information: primary channel, control (width
     * in bits 0-1: 20, 40, 80, 160 MHz; bit 2 duplicate beacon; bits
     * 3-5 the regulatory AP type), CCFS0, CCFS1, minimum rate.
     */
    e->profPrimary = 0;
    e->profWidth   = 0;
    e->profCentre  = 0;
    e->profPunct   = 0;
    e->profHeWidth = 0;
    e->profHeCentre = 0;
    e->profCtrl    = 0;
    e->profMinRate = 0;

    const uint8_t *he = findExtendedIE(ies, len, 36, l);

    if (he != nullptr && l >= 6)
    {
        uint32_t params = he[0] | (he[1] << 8) | ((uint32_t)he[2] << 16);

        int at = 6 + (params & 0x4000 ? 3 : 0) + (params & 0x8000 ? 1 : 0);

        if ((params & 0x20000) && at + 5 <= l)
        {
            static const uint16_t widths[] = { 20, 40, 80, 160 };

            uint8_t w = he[at + 1] & 0x03;

            e->profPrimary  = he[at];
            e->profWidth    = widths[w];
            e->profCentre   = w == 3 && he[at + 3] ? he[at + 3] : he[at + 2];
            e->profHeWidth  = e->profWidth;
            e->profHeCentre = e->profCentre;
            e->profCtrl     = he[at + 1];
            e->profMinRate  = he[at + 4];
        }
    }

    // EHT Operation, 320 MHz for instance, where it says more
    uint16_t w = 0;
    uint8_t  c = 0;
    uint16_t p = 0;

    if (ehtOperationOf(ies, len, w, c, p) && w >= e->profWidth)
    {
        e->profWidth  = w;
        e->profCentre = c;
        e->profPunct  = p;
    }
}

/*
 * Elements of the reporting frame a per-STA profile does not
 * inherit whatever it says: they describe the reporting AP's own
 * channel, load and neighbours (DS, TIM, BSS Load, CSA, HT/VHT,
 * Power Constraint, TPE, Multiple BSSID, RNR, Quiet), or the MLD
 * (Multi-Link, Non-Inheritance) and HE/EHT Operation, MU EDCA.
 */
static bool sixNeverInherited(uint8_t id, uint8_t ext)
{
    static const uint8_t ids[] =
        { 3, 5, 11, 32, 37, 40, 45, 60, 61, 71, 191, 192, 195, 201 };
    static const uint8_t exts[] = { 36, 38, 56, 106, 107, 110 };

    if (id == 255)
    {
        for (uint8_t x : exts)
            if (x == ext)
                return true;

        return false;
    }

    for (uint8_t x : ids)
        if (x == id)
            return true;

    return false;
}

/*
 * The pending 6 GHz profile as a probe response of that BSS, parsed
 * into sixNets[] with parseBeacon(): header with the link's address,
 * timestamp (the reporter's plus the profile's TSF offset), beacon
 * interval and capability from the profile, then the profile's own
 * elements and those of the reporting frame it inherits (all but
 * the ones it has itself, lists in Non-Inheritance, or that never
 * carry over).
 */
void sixParsePending(const uint8_t *ies, int ieLength,
                     const uint8_t *tsf, int8_t rssi)
{
    if (!sixPendingSet || sixNets == nullptr)
        return;

    sixPendingSet = false;

    /*
     * An association response has neither SSID nor RSN to inherit,
     * nor a timestamp: both come from the newest beacon of the AP
     * that sent it, which reports the same MLD.
     */
    if (sixProfFrom == 1)
    {
        const MlBeacon *b = mlBeaconOf(sixProfVia);

        if (b == nullptr)
            return;

        ies      = b->ies;
        ieLength = b->len;
        tsf      = b->tsf;
    }

    const SixPending &q = sixPending;
    SixGhzBss       &e = sixGhz[q.slot];

    int infoLen = q.prof[2];
    int capAt   = 2 + infoLen;
    int start   = capAt + 2 + (sixProfFrom == 1 ? 2 : 0);

    const uint8_t *pies = &q.prof[start];
    int            plen = q.len - start;

    static uint8_t frame[1600];

    memset(frame, 0, 36);

    frame[0] = 0x50;                         // probe response
    memset(&frame[4], 0xFF, 6);
    memcpy(&frame[10], e.bssid, 6);
    memcpy(&frame[16], e.bssid, 6);

    // TSF Offset (STA Control bit 7, after address and interval), in
    // 2 µs, as the difference of this link's clock to the reporter's
    uint64_t t = 0;

    if (tsf != nullptr)
    {
        for (int i = 7; i >= 0; i--)
            t = (t << 8) | tsf[i];

        int at = 9 + ((q.staControl & 0x0040) ? 2 : 0);

        if ((q.staControl & 0x0080) && at + 8 <= 2 + infoLen)
        {
            int64_t off = 0;

            for (int i = 7; i >= 0; i--)
                off = (off << 8) | q.prof[at + i];

            t += off * 2;
        }
    }

    for (int i = 0; i < 8; i++)
        frame[24 + i] = (t >> (8 * i)) & 0xFF;

    uint16_t bi = e.profBi ? e.profBi : 100;

    frame[32] = bi & 0xFF;
    frame[33] = bi >> 8;
    frame[34] = q.prof[capAt];
    frame[35] = q.prof[capAt + 1];

    int n = 36;

    if (plen > 0 && n + plen <= (int)sizeof(frame))
    {
        memcpy(&frame[n], pies, plen);
        n += plen;
    }

    // Non-Inheritance (ext 56): a list of element IDs, then one of
    // extension IDs, each with its length first
    int nl = 0;

    const uint8_t *ni = findExtendedIE(pies, plen, 56, nl);

    auto listed = [&](uint8_t id, uint8_t ext) -> bool
    {
        if (ni == nullptr || nl < 1)
            return false;

        int cnt = ni[0];

        if (id != 255)
        {
            for (int i = 0; i < cnt && 1 + i < nl; i++)
                if (ni[1 + i] == id)
                    return true;

            return false;
        }

        int at = 1 + cnt;

        if (at >= nl)
            return false;

        for (int i = 0; i < ni[at] && at + 1 + i < nl; i++)
            if (ni[at + 1 + i] == ext)
                return true;

        return false;
    };

    for (int pos = 0; pos + 2 <= ieLength; )
    {
        uint8_t id  = ies[pos];
        uint8_t l   = ies[pos + 1];
        uint8_t ext = id == 255 && l >= 1 ? ies[pos + 2] : 0;

        if (pos + 2 + l > ieLength)
            break;

        int dummy = 0;

        /*
         * The profile has its own: by element ID, extension ID, and
         * for a vendor element by OUI and type, so that its WMM
         * element does not drop the RSNE Overrides of the reporter
         */
        bool own = id == 255
            ? findExtendedIE(pies, plen, ext, dummy) != nullptr
            : id == 221 && l >= 4
            ? findVendorIE(pies, plen, ies[pos + 2], ies[pos + 3],
                           ies[pos + 4], ies[pos + 5], dummy) != nullptr
            : findIE(pies, plen, id, dummy) != nullptr;

        if (!own && !listed(id, ext) && !sixNeverInherited(id, ext) &&
            id != 242 && n + 2 + l <= (int)sizeof(frame))
        {
            memcpy(&frame[n], &ies[pos], 2 + l);
            n += 2 + l;
        }

        pos += 2 + l;
    }

    WiFiNetwork &net = sixNets[q.slot];

    if (net.valid && memcmp(net.bssid, e.bssid, 6) != 0)
        net.valid = false;

    parseBeacon(frame, n, rssi, e.profPrimary ? e.profPrimary : e.channel,
                &net);

    // The width older stations use, from HE Operation; EHT stays in
    // its own fields. The MLD is the reporter's, with this link's ID.
    if (e.profHeWidth)
    {
        net.bandwidth     = e.profHeWidth;
        net.centerChannel = e.profHeCentre;
    }

    net.channel = e.profPrimary ? e.profPrimary : e.channel;

    // DTIM Info (STA Control bit 8): count, period; after the address,
    // the beacon interval (bit 6) and the TSF offset (bit 7)
    if (q.staControl & 0x0100)
    {
        int at = 9 + ((q.staControl & 0x0040) ? 2 : 0) +
                     ((q.staControl & 0x0080) ? 8 : 0);

        if (at + 2 <= 2 + infoLen)
            net.dtimPeriod = q.prof[at + 1];
    }

    for (int i = 0; i < MAX_NETWORKS; i++)
        if (networks[i].valid && sixProfVia != nullptr &&
            memcmp(networks[i].bssid, sixProfVia, 6) == 0 &&
            networks[i].mlo.present)
        {
            net.mlo        = networks[i].mlo;
            net.mlo.linkId = q.link;
            break;
        }
}

/*
 * Multiple BSSID (element 71): only the transmitted BSSID sends
 * beacons, each nontransmitted one is a Nontransmitted BSSID Profile
 * (subelement 0) in them, with its own SSID, Multiple BSSID-Index
 * (85), Nontransmitted BSSID Capability (83) and whatever else
 * differs; the rest it inherits. Each profile becomes a frame of that
 * BSS and goes through parseBeacon() like one heard: the header with
 * its address (the low MaxBSSID-indicator bits of the transmitted
 * BSSID plus the index, modulo 2^n, as 802.11 has it), its
 * capability, its elements, then those of the transmitted BSSID it
 * neither has nor lists in its Non-Inheritance (ext 56). Not
 * inherited: the Multiple BSSID element itself and the RNR, whose
 * MLD IDs count from the transmitted BSSID. A probe response so
 * becomes one of the nontransmitted BSSID, whose Multi-Link element
 * describes the links of its MLD, see sixFromMultiLink().
 */
void nonTxUnfold(const uint8_t *frame, uint16_t length, int8_t rssi,
                 uint8_t channelHint)
{
    if (length < 38 || networks == nullptr)
        return;

    static uint8_t out[1600];

    const uint8_t *ies      = frame + 36;
    int            ieLength = length - 36;
    const uint8_t *tx       = &frame[16];

    for (int pos = 0; pos + 2 <= ieLength; )
    {
        uint8_t id = ies[pos];
        uint8_t l  = ies[pos + 1];

        if (pos + 2 + l > ieLength)
            break;

        const uint8_t *mb = &ies[pos + 2];

        pos += 2 + l;

        if (id != 71 || l < 1)
            continue;

        uint8_t maxInd = mb[0];

        for (int q = 1; q + 2 <= l; )
        {
            uint8_t sid = mb[q];
            uint8_t sl  = mb[q + 1];

            if (q + 2 + sl > l)
                break;

            const uint8_t *prof = &mb[q + 2];

            q += 2 + sl;

            int il = 0, cl = 0, nl = 0, dummy = 0;

            const uint8_t *idx = findIE(prof, sl, 85, il);
            const uint8_t *cap = findIE(prof, sl, 83, cl);
            const uint8_t *ni  = findExtendedIE(prof, sl, 56, nl);

            if (sid != 0 || idx == nullptr || il < 1 || idx[0] == 0 ||
                maxInd == 0 || maxInd > 8)
                continue;

            uint8_t bssid[6];
            uint64_t a = 0;

            for (int i = 0; i < 6; i++)
                a = (a << 8) | tx[i];

            uint64_t mask = (1ULL << maxInd) - 1;

            a = (a & ~mask) | (((a & mask) + idx[0]) & mask);

            for (int i = 5; i >= 0; i--)
            {
                bssid[i] = a & 0xFF;
                a >>= 8;
            }

            memcpy(out, frame, 36);
            memcpy(&out[10], bssid, 6);
            memcpy(&out[16], bssid, 6);

            if (cap != nullptr && cl >= 2)
            {
                out[34] = cap[0];
                out[35] = cap[1];
            }

            int n = 36;

            // Its own elements, but index and capability
            for (int p = 0; p + 2 <= sl; )
            {
                uint8_t eid = prof[p];
                uint8_t el  = prof[p + 1];

                if (p + 2 + el > sl)
                    break;

                if (eid != 85 && eid != 83 && n + 2 + el <= (int)sizeof(out))
                {
                    memcpy(&out[n], &prof[p], 2 + el);
                    n += 2 + el;
                }

                p += 2 + el;
            }

            // Non-Inheritance: element IDs, then extension IDs, each
            // list with its length first
            auto listed = [&](uint8_t eid, uint8_t ext) -> bool
            {
                if (ni == nullptr || nl < 1)
                    return false;

                int cnt = ni[0];

                if (eid != 255)
                {
                    for (int i = 0; i < cnt && 1 + i < nl; i++)
                        if (ni[1 + i] == eid)
                            return true;

                    return false;
                }

                int at = 1 + cnt;

                for (int i = 0; at < nl && i < ni[at] && at + 1 + i < nl; i++)
                    if (ni[at + 1 + i] == ext)
                        return true;

                return false;
            };

            for (int p = 0; p + 2 <= ieLength; )
            {
                uint8_t eid = ies[p];
                uint8_t el  = ies[p + 1];

                if (p + 2 + el > ieLength)
                    break;

                uint8_t ext = eid == 255 && el >= 1 ? ies[p + 2] : 0;

                bool own = eid == 255
                    ? findExtendedIE(prof, sl, ext, dummy) != nullptr
                    : eid == 221 && el >= 4
                    ? findVendorIE(prof, sl, ies[p + 2], ies[p + 3],
                                   ies[p + 4], ies[p + 5], dummy) != nullptr
                    : findIE(prof, sl, eid, dummy) != nullptr;

                if (!own && eid != 71 && eid != 201 && !listed(eid, ext) &&
                    n + 2 + el <= (int)sizeof(out))
                {
                    memcpy(&out[n], &ies[p], 2 + el);
                    n += 2 + el;
                }

                p += 2 + el;
            }

            parseBeacon(out, n, rssi, channelHint);

            // Marked as what it is, for the page
            for (int i = 0; i < MAX_NETWORKS; i++)
                if (networks[i].valid &&
                    memcmp(networks[i].bssid, bssid, 6) == 0)
                {
                    memcpy(networks[i].ntxOf, tx, 6);
                    networks[i].ntxIndex = idx[0];
                    break;
                }
        }
    }
}

/*
 * The 6 GHz links described in the Multi-Link element of a probe
 * response (subtype 5) or association response (1) from via; tsf
 * the reporting frame's timestamp (nullptr for an association
 * response, which has none). For a nontransmitted BSSID's MLD the
 * profile is unfolded into a frame of its own first, see nonTxUnfold().
 */
void sixFromMultiLink(const uint8_t *ies, int ieLength,
                      const uint8_t *via, uint8_t from,
                      const uint8_t *tsf, int8_t rssi)
{
    if (sixGhz == nullptr)
        return;

    int len = 0;

    if (findExtendedIE(ies, ieLength, 107, len) == nullptr)
        return;

    MloInfo m;

    sixProfVia    = via;
    sixProfFrom   = from;
    sixPendingSet = false;

    parseMultiLink(ies, ieLength, m, sixFromProfile);

    sixParsePending(ies, ieLength, tsf, rssi);

    sixProfVia = nullptr;
}

void resolveHiddenSSID(const uint8_t *bssid, const char *ssid,
                       bool fromAssoc)
{
    if (ssid == nullptr || ssid[0] == 0)
        return;

    if (bssid == nullptr || (bssid[0] & 0x01) || macIsZero(bssid))
        return;

    // Remember it regardless of whether the AP was ever heard
    learnBssName(bssid, ssid, fromAssoc);

    for (int i = 0; i < MAX_NETWORKS; i++)
    {
        if (!networks[i].valid)
            continue;

        if (memcmp(networks[i].bssid, bssid, 6) != 0)
            continue;

        bool hidden =
            (networks[i].ssid[0] == 0 ||
             strcmp(networks[i].ssid, "<hidden>") == 0);

        if (hidden)
        {
            memset(networks[i].ssid, 0, sizeof(networks[i].ssid));
            strncpy(networks[i].ssid, ssid, 32);

            networks[i].ssidResolved = true;
        }

        return;
    }
}

/*
 * Name a hidden BSS from its OWE Transition partner.
 *
 * In Enhanced Open the open BSS carries the BSSID and the
 * SSID of the OWE one, which does not broadcast its name. The
 * pair belongs to the same AP, so this is not inference from
 * station traffic but a statement by the operator, and it
 * outranks anything learned from a probe request.
 */
void resolveOweSSID(const uint8_t *bssid, const char *ssid)
{
    if (ssid == nullptr || ssid[0] == 0)
        return;

    if (bssid == nullptr || macIsZero(bssid))
        return;

    learnBssName(bssid, ssid, true);

    for (int i = 0; i < MAX_NETWORKS; i++)
    {
        if (!networks[i].valid)
            continue;

        if (memcmp(networks[i].bssid, bssid, 6) != 0)
            continue;

        bool hidden =
            (networks[i].ssid[0] == 0 ||
             strcmp(networks[i].ssid, "<hidden>") == 0);

        if (hidden)
        {
            memset(networks[i].ssid, 0, sizeof(networks[i].ssid));
            strncpy(networks[i].ssid, ssid, 32);

            networks[i].ssidResolved = true;
            networks[i].ssidFromOwe  = true;
        }

        return;
    }
}


/*
 * Track BSSID changes so roaming stays visible.
 *
 * Debounced on purpose: a station that appears to jump
 * between two BSSIDs which differ in a single bit is almost
 * always a corrupted frame, not a roaming client. An
 * association request is authoritative and skips the
 * debounce.
 */
#define BSSID_CHANGE_CONFIRMATIONS 3

void noteBssidChange(struct ClientEntry &c, const uint8_t *bssid,
                     bool authoritative, bool ft = false)
{
    // Never accept the station's own address as its BSSID
    if (memcmp(c.mac, bssid, 6) == 0)
        return;

    if (macIsZero(c.bssid))
    {
        memcpy(c.bssid, bssid, 6);

        c.bssidCandidateCount = 0;

        return;
    }

    if (memcmp(c.bssid, bssid, 6) == 0)
    {
        c.bssidCandidateCount = 0;
        return;
    }

    if (!authoritative)
    {
        if (memcmp(c.bssidCandidate, bssid, 6) != 0)
        {
            memcpy(c.bssidCandidate, bssid, 6);

            c.bssidCandidateCount = 1;

            return;
        }

        c.bssidCandidateCount++;

        if (c.bssidCandidateCount < BSSID_CHANGE_CONFIRMATIONS)
            return;
    }

    memcpy(c.prevBssid, c.bssid, 6);
    memcpy(c.bssid, bssid, 6);

    c.bssidCandidateCount = 0;

    c.roams++;

    if (authoritative)
        c.roamsConfirmed++;

    if (ft)
        c.roamsFt++;

    // Keep the recent history so a ping-pong between two APs
    // can be told apart from a burst of bad frames
    c.roamLog[c.roamLogWrite].at = millis();
    c.roamLog[c.roamLogWrite].confirmed = authoritative;
    c.roamLog[c.roamLogWrite].ft        = ft;

    memcpy(c.roamLog[c.roamLogWrite].bssid, bssid, 6);

    c.roamLogWrite = (c.roamLogWrite + 1) % MAX_ROAM_EVENTS;

    if (c.roamLogCount < MAX_ROAM_EVENTS)
        c.roamLogCount++;
}

void registerDataFrame(const uint8_t *mac, const uint8_t *bssid,
                       const uint8_t *peer, int8_t rssi,
                       uint8_t channel, bool uplink, uint16_t length)
{
    ClientEntry &c = clients[findOrCreateClient(mac)];

    c.associated = true;

    noteBssidChange(c, bssid, false);

    memcpy(c.peer, peer, 6);

    c.rssi     = rssi;
    c.channel  = channel;
    c.lastSeen = millis();

    if (uplink)
    {
        c.toAp++;
        c.toApBytes += length;
    }
    else
    {
        c.fromAp++;
        c.fromApBytes += length;
    }
}

void registerProbeRequest(const uint8_t *mac, const char *ssid,
                          const uint8_t *bssid, int8_t rssi,
                          uint8_t channel,
                          const uint8_t *ies, int ieLength)
{
    ClientEntry &c = clients[findOrCreateClient(mac)];

    c.rssi     = rssi;
    c.channel  = channel;
    c.lastSeen = millis();
    c.probes++;

    // Directed probe requests carry the BSSID
    if (bssid != nullptr && !(bssid[0] & 0x01) && !macIsZero(bssid))
    {
        if (!c.associated)
            memcpy(c.bssid, bssid, 6);

        // A directed probe names the network it is looking for
        resolveHiddenSSID(bssid, ssid, false);
    }

    parseStationCapabilities(ies, ieLength, c, SEEN_PROBE_REQ);

    // Short SSID List: the SSIDs it looks for as CRC-32, resolved
    // against the table when sent (see /api/clients)
    int ssl = 0;
    const uint8_t *sl = findExtendedIE(ies, ieLength, 58, ssl);

    if (sl != nullptr && ssl >= 4)
    {
        c.shortSsidCount = 0;

        for (int k = 0; k + 4 <= ssl && c.shortSsidCount < 4; k += 4)
            c.shortSsids[c.shortSsidCount++] =
                (uint32_t)sl[k] | ((uint32_t)sl[k + 1] << 8) |
                ((uint32_t)sl[k + 2] << 16) | ((uint32_t)sl[k + 3] << 24);
    }

    if (ssid == nullptr || ssid[0] == 0)
        return;

    for (int i = 0; i < MAX_PROBE_SSIDS; i++)
    {
        if (strcmp(c.probeSSID[i], ssid) == 0)
            return;
    }

    // Push out the oldest entry
    for (int i = MAX_PROBE_SSIDS - 1; i > 0; i--)
    {
        memcpy(c.probeSSID[i], c.probeSSID[i - 1],
               sizeof(c.probeSSID[i]));
    }

    memset(c.probeSSID[0], 0, sizeof(c.probeSSID[0]));
    strncpy(c.probeSSID[0], ssid, 32);
}

/*
 * Record one association request.
 *
 * Takes a snapshot of the station as it stands after the
 * frame has been parsed, which is the most complete view of
 * it that will ever exist: an association request carries the
 * full capability set, a probe request only a subset.
 */
void noteAssocHistory(const ClientEntry &c)
{
    if (assocHistory == nullptr)
        return;

    int slot   = -1;
    int oldest = 0;

    for (int i = 0; i < MAX_ASSOC_HISTORY; i++)
    {
        if (!assocHistory[i].valid)
        {
            if (slot < 0)
                slot = i;

            continue;
        }

        if (memcmp(assocHistory[i].sta.mac, c.mac, 6) == 0)
        {
            slot = i;
            break;
        }

        if (assocHistory[i].sta.lastSeen <
            assocHistory[oldest].sta.lastSeen)
            oldest = i;
    }

    if (slot < 0)
    {
        slot = oldest;
        assocHistoryDropped++;
        assocHistory[slot].valid = false;
    }

    AssocHistory &h = assocHistory[slot];

    if (!h.valid)
    {
        h.valid      = true;
        h.firstEpoch = deviceEpoch();
    }

    h.sta       = c;
    h.lastEpoch = deviceEpoch();
}

// ============================================================
// (Re)Association Request
//
// Subtype 0: capability 2, listen interval 2 -> IEs at 28
// Subtype 2: plus current AP address 6 -> IEs at 34
//
// Addr1 = AP, Addr2 = station, Addr3 = BSSID
// ============================================================

void parseAssocRequest(const uint8_t *frame, uint16_t length,
                       int8_t rssi, uint8_t channel, bool reassoc)
{
    uint16_t fixed = reassoc ? 10 : 4;

    if (length < 24 + fixed)
        return;

    const uint8_t *bssid = &frame[4];
    const uint8_t *sta   = &frame[10];

    if (sta[0] & 0x01)
        return;

    const uint8_t *ies = &frame[24 + fixed];

    int ieLength = (int)length - (24 + fixed);

    ClientEntry &c = clients[findOrCreateClient(sta)];

    /*
     * Fast BSS Transition (802.11r): a reassociation request whose
     * FT element (55) carries a MIC, i.e. a MIC Control with an
     * element count. The first association in a mobility domain
     * has the element without one.
     */
    int  fteLength = 0;

    const uint8_t *fte = ieLength > 0
        ? findIE(ies, ieLength, 55, fteLength) : nullptr;

    bool ft = reassoc && fte != nullptr && fteLength >= 2 && fte[1] != 0;

    // An association request states the BSS explicitly
    if (!(bssid[0] & 0x01) && !macIsZero(bssid))
        noteBssidChange(c, bssid, true, ft);

    c.associated = true;
    c.sawAssoc   = true;
    c.assocFrames++;

    c.rssi     = rssi;
    c.channel  = channel;
    c.lastSeen = millis();

    if (ieLength > 0)
    {
        int ssidLength = 0;

        const uint8_t *ssidData =
            findIE(ies, ieLength, 0, ssidLength);

        if (ssidData != nullptr && ssidLength > 0)
        {
            if (ssidLength > 32)
                ssidLength = 32;

            memset(c.assocSSID, 0, sizeof(c.assocSSID));
            memcpy(c.assocSSID, ssidData, ssidLength);

            // The association request names the network even
            // when its beacons hide the SSID
            resolveHiddenSSID(bssid, c.assocSSID, true);
        }

        parseStationCapabilities(ies, ieLength, c, SEEN_ASSOC_REQ);

        int selLength = 0;

        const uint8_t *sel = findVendorIE(ies, ieLength, 0x50, 0x6F,
                                          0x9A, 0x2C, selLength);

        if (sel != nullptr && selLength >= 1)
        {
            c.rsnSelSeen = true;
            c.rsnSel     = sel[0];
        }

        int idleLength = 0;

        const uint8_t *idle = findIE(ies, ieLength, 90, idleLength);

        if (idle != nullptr && idleLength >= 3)
        {
            c.maxIdleAsked    = idle[0] | (idle[1] << 8);
            c.maxIdleAskedOpt = idle[2];
        }
    }

    noteAssocHistory(c);
}

uint16_t countClients(const uint8_t *bssid)
{
    uint16_t count = 0;

    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        if (!clients[i].valid || !clients[i].associated)
            continue;

        if (memcmp(clients[i].bssid, bssid, 6) == 0)
            count++;
    }

    return count;
}

void cleanupClients()
{
    uint32_t now = millis();

    for (int i = 0; i < MAX_CLIENTS; i++)
    {
        if (!clients[i].valid)
            continue;

        uint32_t timeout = CLIENT_TIMEOUT_MS;

        // Randomised MAC without association: short hold time
        if (!clients[i].associated && (clients[i].mac[0] & 0x02))
            timeout = PROBE_ONLY_TIMEOUT_MS;

        if (now - clients[i].lastSeen > timeout)
            clients[i].valid = false;
    }
}

// ============================================================
// Probe Request
//
// 24 byte header followed directly by the IEs.
// Addr1 = DA (usually broadcast), Addr2 = station,
// Addr3 = BSSID (broadcast for a wildcard probe)
// ============================================================

void parseProbeRequest(const uint8_t *frame, uint16_t length,
                       int8_t rssi, uint8_t channel)
{
    if (length < 24)
        return;

    const uint8_t *sta   = &frame[10];
    const uint8_t *bssid = &frame[16];

    if (sta[0] & 0x01)
        return;

    const uint8_t *ies = &frame[24];

    int ieLength = (int)length - 24;

    char ssid[33];
    memset(ssid, 0, sizeof(ssid));

    if (ieLength > 0)
    {
        int ssidLength = 0;

        const uint8_t *ssidData =
            findIE(ies, ieLength, 0, ssidLength);

        if (ssidData != nullptr && ssidLength > 0)
        {
            if (ssidLength > 32)
                ssidLength = 32;

            memcpy(ssid, ssidData, ssidLength);
        }
    }

    registerProbeRequest(sta, ssid, bssid, rssi, channel,
                         ies, ieLength);
}


/*
 * The RNR of an AP MLD's link names the other links on the other
 * radios, with their MLD ID: 0 its own MLD, 1 to 254 the MLD of its
 * nontransmitted BSSID with that index. On a radio with a Multiple
 * BSSID set, the MLD ID 0 entry is the transmitted BSSID there, and
 * the MLD ID k entry the nontransmitted one of index k, whose address
 * the index gives (nonTxUnfold()). Some APs give it another one: the
 * PAX9500 with OpenWrt names its 2.4 GHz link 52:..:62, its index
 * gives 56:..:62, which is the other MLD's address. Kept on that
 * nontransmitted BSSID's row, for the page and for Discovery.
 */
void ntxRnrCheck(const uint8_t *rnr, int len, const uint8_t *reporter)
{
    struct Entry { uint8_t channel; uint8_t mldId; const uint8_t *bssid; };

    Entry   e[16];
    uint8_t count = 0;
    int     pos   = 0;

    while (pos + 4 <= len)
    {
        uint16_t hdr     = rnr[pos] | (rnr[pos + 1] << 8);
        uint8_t  tbtts   = ((hdr >> 4) & 0x0F) + 1;
        uint8_t  infoLen = (hdr >> 8) & 0xFF;
        uint8_t  channel = rnr[pos + 3];

        pos += 4;

        if (infoLen == 0)
            return;

        for (uint8_t i = 0; i < tbtts; i++)
        {
            if (pos + infoLen > len)
                return;

            // BSSID at 1, MLD Parameters at 13: TBTT information of
            // 16 octets or more
            if (infoLen >= 16 && count < 16)
                e[count++] = { channel, rnr[pos + 13], &rnr[pos + 1] };

            pos += infoLen;
        }
    }

    for (uint8_t k = 0; k < count; k++)
    {
        if (e[k].mldId == 0 || e[k].mldId == 255)
            continue;

        // The transmitted BSSID on that channel: the MLD ID 0 entry
        const uint8_t *tx = nullptr;

        for (uint8_t t = 0; t < count; t++)
            if (e[t].mldId == 0 && e[t].channel == e[k].channel)
                tx = e[t].bssid;

        if (tx == nullptr)
            continue;

        for (int i = 0; i < MAX_NETWORKS; i++)
        {
            WiFiNetwork &n = networks[i];

            if (!n.valid || n.ntxIndex != e[k].mldId ||
                n.channel != e[k].channel || memcmp(n.ntxOf, tx, 6) != 0)
                continue;

            if (memcmp(n.bssid, e[k].bssid, 6) == 0)
            {
                memset(n.ntxRnr, 0, 6);
                memset(n.ntxRnrBy, 0, 6);
            }
            else
            {
                memcpy(n.ntxRnr, e[k].bssid, 6);
                memcpy(n.ntxRnrBy, reporter, 6);
            }

            break;
        }
    }
}


/*
 * The SSID of the table whose CRC-32 is this Short SSID, "" if none
 * (and for 0, the wildcard: the CRC-32 of the empty SSID)
 */
const char *shortSsidName(uint32_t shortSsid)
{
    for (int i = 0; shortSsid != 0 && networks != nullptr &&
                    i < MAX_NETWORKS; i++)
        if (networks[i].valid && networks[i].ssid[0] &&
            crc32ssid(networks[i].ssid, strlen(networks[i].ssid)) ==
                shortSsid)
            return networks[i].ssid;

    return "";
}
