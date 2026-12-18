// SPDX-License-Identifier: GPL-2.0-only WITH AdditionRef-wlanscout-linking-exception
// SPDX-FileCopyrightText: 2026 Dr.-Ing. Simon Wunderlich Systementwicklung & Beratung

// ============================================================
// Timeline: per network, which minutes it was heard in
// ============================================================

/*
 * One bit per minute over the last TIMELINE_MINUTES, per network
 * slot (heard in that minute) and per channel of the plan (the sweep
 * listened there in that minute). The page reads the two together:
 * heard is green, listened to but not heard red, neither grey. So a
 * sweep narrowed to another channel, BLE mode or the time before the
 * BSS was first heard do not show as absence.
 *
 * A ring by minute since power-on: minute m is bit m % 1440. Each new
 * minute clears its bit in every row before it is used again. A slot
 * given to a new network starts empty. 180 bytes a slot, 45 kB for
 * 250 networks, in PSRAM; fetched on its own (/api/timeline), not
 * with every poll.
 */
#define TIMELINE_MINUTES 1440
#define TIMELINE_BYTES   (TIMELINE_MINUTES / 8)

uint8_t  (*netTimeline)[TIMELINE_BYTES] = nullptr;
uint8_t  chanTimeline[TOTAL_CHANNELS][TIMELINE_BYTES];
uint32_t timelineMinute = 0;    // the minute the rows are cleared up to

static uint32_t minuteNow()
{
    return (uint32_t)(esp_timer_get_time() / 60000000ULL);
}

static inline void timelineSet(uint8_t *row, uint32_t minute)
{
    uint32_t bit = minute % TIMELINE_MINUTES;

    row[bit >> 3] |= 1 << (bit & 7);
}

static inline bool timelineGet(const uint8_t *row, uint32_t minute)
{
    uint32_t bit = minute % TIMELINE_MINUTES;

    return row[bit >> 3] & (1 << (bit & 7));
}

void allocateTimeline()
{
    netTimeline = (uint8_t (*)[TIMELINE_BYTES])
        allocateTable("timeline", (size_t)TIMELINE_BYTES * MAX_NETWORKS);

    memset(chanTimeline, 0, sizeof(chanTimeline));
    timelineMinute = minuteNow();
}

// From loop(): the minutes begun since, cleared in every row
void timelineTick()
{
    uint32_t now = minuteNow();

    if (now == timelineMinute)
        return;

    // After a long stall at most one full turn
    uint32_t from = now - timelineMinute > TIMELINE_MINUTES
                        ? now - TIMELINE_MINUTES : timelineMinute;

    for (uint32_t m = from + 1; m <= now; m++)
    {
        uint32_t bit  = m % TIMELINE_MINUTES;
        uint8_t  mask = ~(1 << (bit & 7));

        for (int i = 0; netTimeline != nullptr && i < MAX_NETWORKS; i++)
            netTimeline[i][bit >> 3] &= mask;

        for (int c = 0; c < TOTAL_CHANNELS; c++)
            chanTimeline[c][bit >> 3] &= mask;
    }

    timelineMinute = now;
}

// A frame of the network in slot idx, as Age counts it
void timelineHeard(int idx)
{
    if (netTimeline != nullptr && idx >= 0 && idx < MAX_NETWORKS)
    {
        timelineTick();
        timelineSet(netTimeline[idx], minuteNow());
    }
}

// A new network in slot idx: nothing of the one before
void timelineClear(int idx)
{
    if (netTimeline != nullptr && idx >= 0 && idx < MAX_NETWORKS)
        memset(netTimeline[idx], 0, TIMELINE_BYTES);
}

// The sweep is on this channel (index into the plan) now
void timelineListened(uint16_t index)
{
    if (index < TOTAL_CHANNELS)
    {
        timelineTick();
        timelineSet(chanTimeline[index], minuteNow());
    }
}

// A row oldest minute first, the current one last, in base64
static void outTimelineRow(const uint8_t *row, uint32_t now)
{
    static uint8_t ordered[TIMELINE_BYTES];

    memset(ordered, 0, sizeof(ordered));

    for (uint32_t k = 0; k < TIMELINE_MINUTES; k++)
    {
        uint32_t m = now + 1 + k - TIMELINE_MINUTES;

        if (now + 1 >= TIMELINE_MINUTES - k && timelineGet(row, m))
            ordered[k >> 3] |= 1 << (k & 7);
    }

    outStr("\"");
    outBase64(ordered, sizeof(ordered));
    outStr("\"");
}

/*
 * /api/timeline: the rows of the networks in the table and the absent
 * ones, b=BSSID for one. Bit k of a row (LSB first) is minute
 * now - 1439 + k, the last bit the minute under way. "ch" has a row
 * per channel of the plan the sweep listened to at all.
 */
void sendTimelineJSON()
{
    timelineTick();

    uint8_t only[6];
    bool    one = reqHasArg("b") && parseMacArg(reqArg("b"), only);

    uint32_t now   = timelineMinute;
    uint32_t ms    = millis();
    uint64_t nowMs = (uint64_t)(esp_timer_get_time() / 1000ULL);

    // For one network only the channels it is heard on: its own, on
    // 2.4 GHz those within two as well
    int oneCh = -1;

    for (int i = 0; one && i < MAX_NETWORKS; i++)
        if ((networks[i].valid || networks[i].kept) &&
            memcmp(networks[i].bssid, only, 6) == 0)
            oneCh = networks[i].channel;

    outBegin();

    outStr("{\"minutes\":");
    outNum(TIMELINE_MINUTES);
    outStr(",\"uptime\":");
    outNum(now);
    outStr(",\"ch\":{");

    bool first = true;

    for (int c = 0; c < TOTAL_CHANNELS; c++)
    {
        bool any = false;

        for (int k = 0; k < TIMELINE_BYTES && !any; k++)
            any = chanTimeline[c][k] != 0;

        uint8_t ch = getChannelNumber(c);

        if (!any || (one && !(ch == oneCh ||
                              (ch <= 14 && oneCh <= 14 && oneCh > 0 &&
                               abs((int)ch - oneCh) <= 2))))
            continue;

        outStr(first ? "\"" : ",\"");
        outNum(ch);
        outStr("\":");
        outTimelineRow(chanTimeline[c], now);
        first = false;
    }

    outStr("},\"nets\":[");

    first = true;

    for (int i = 0; netTimeline != nullptr && i < MAX_NETWORKS; i++)
    {
        WiFiNetwork &n = networks[i];

        if (!(n.valid || n.kept))
            continue;

        if (one && memcmp(n.bssid, only, 6) != 0)
            continue;

        outStr(first ? "{\"b\":" : ",{\"b\":");
        outMac(n.bssid);
        outStr(",\"ch\":");
        outNum(n.channel);
        // Minutes since it was first heard, counted on the same
        // minute boundaries as the bits: before that, no data
        uint64_t firstMs = nowMs - (uint64_t)(ms - n.firstSeen);

        outStr(",\"known\":");
        outNum(now - (uint32_t)(firstMs / 60000ULL));
        outStr(",\"t\":");
        outTimelineRow(netTimeline[i], now);
        outStr("}");
        first = false;
    }

    outStr("]}");
    outEnd();
}
