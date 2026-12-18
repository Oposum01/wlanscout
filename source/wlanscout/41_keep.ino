// SPDX-License-Identifier: GPL-2.0-only WITH AdditionRef-wlanscout-linking-exception
// SPDX-FileCopyrightText: 2026 Dr.-Ing. Simon Wunderlich Systementwicklung & Beratung

// ============================================================
// Keeping the data across a planned restart
// ============================================================

/*
 * Settings -> System, Reboot or a firmware update: before the
 * restart the tables go to /keep.bin in LittleFS, deflated, and the
 * next start loads them back. Networks with the absent ones,
 * stations, 6 GHz, the timeline, the graphs and watched BSSs, the
 * beacon slots, BLE and 802.15.4; with "pcap" also the frame logs
 * and the beacon versions.
 *
 * The tables are written as they are in memory. That is only right
 * for a firmware that lays them out the same way: each section holds
 * KEEP_LAYOUT_<SECTION>, a hash of the definitions of its structures
 * and of the constants that size them (tools/make_keep_layout.py
 * writes keep_layout.h, a test checks it is current), and its length.
 * A section that differs in either is skipped and that table starts
 * empty; tables that point into each other go together, see
 * keepGroups. A change to how this file writes or reads a section
 * raises KEEP_FORMAT, which discards the whole file.
 *
 * Times need no conversion: millis() and esp_timer go on from the
 * saved moment, see keepTimeOffsetUs. How long the restart took
 * the RTC timer says, which runs on through a software reset; the
 * moment of saving and the RTC time then sit in RTC memory, which
 * only a planned restart leaves behind valid (keepRtc). Without it
 * a file is stale and deleted.
 *
 * Only loop() writes the tables, and the save runs in loop(): it
 * sees them consistent. The receive queues fill and overflow
 * meanwhile, nothing of that is kept.
 */

#include "keep_layout.h"

#define KEEP_FILE      "/keep.bin"
#define KEEP_TMP       "/keep.tmp"
#define KEEP_BACKUP_TMP  "/backup.tmp"
#define KEEP_RESTORE_TMP "/restore.tmp"
#define KEEP_FORMAT    2
#define KEEP_MAGIC     0x504B4C57u            // "WLKP"
#define KEEP_RTC_MAGIC 0x4B454550u            // "KEEP"
#define KEEP_MAX_GAP_US (10LL * 60 * 1000000)  // older is stale
#define KEEP_FS_MARGIN (48 * 1024)            // LittleFS metadata

/*
 * keep=0 restarts without saving (the default is to save), pcap=1
 * saves the frame logs as well: for /api/reboot and /api/ota
 */
uint8_t keepAskedOf()
{
    if (reqHasArg("keep") && reqArg("keep") == "0")
        return 0;

    return reqHasArg("pcap") && reqArg("pcap") == "1" ? 2 : 1;
}

struct KeepRtc
{
    uint32_t magic;
    uint32_t check;
    int64_t  timerUs;      // esp_timer (with offset) when saved
    uint64_t rtcUs;        // RTC timer when saved
    uint32_t restored;     // a backup put back: its clock, 0 a restart
};

RTC_NOINIT_ATTR KeepRtc keepRtc;

// Set by keepClockSetup(): this start follows a save, of a backup put
// back when keepRestored (its clock, or 1 without one)
bool     keepPlanned  = false;
uint32_t keepRestored = 0;

// What the start did with the file, logged after "device started"
char keepResult[88] = "";

// The tables skipped, a line of its own: an event holds 88 characters
char keepSkipped[88] = "";

// The channel selection of the saved run, applied once the scanner
// has set up its defaults
bool keepChannels[TOTAL_CHANNELS];
bool keepHaveChannels = false;

static uint32_t keepRtcCheck(const struct KeepRtc &r)
{
    return r.magic ^ (uint32_t)r.timerUs ^ (uint32_t)(r.timerUs >> 32) ^
           (uint32_t)r.rtcUs ^ r.restored ^ 0xA5C3F00Du;
}

struct KeepHeader
{
    uint32_t magic;
    uint16_t format;
    uint16_t headerSize;
    uint32_t layout;       // format 1: KEEP_LAYOUT, 0 since
    uint32_t sizes;        // format 1: the sizes, 0 since
    uint32_t flags;        // bit 0: frame logs included
    uint32_t rawBytes;     // the stream before deflate
    uint32_t rawCrc;
    uint32_t packedBytes;
    int64_t  savedUs;
    uint32_t saveMs;       // how long saving took
    char     fw[16];

    // Since format 2; format 1 ends with fw (64 bytes, padded)
    uint32_t epoch;        // the sensor's clock when saved, 0 not set
    char     sensorId[18]; // sensorMacText()
};

/*
 * Format 1, 3.3.28 to 3.3.30: one hash for all, sections without
 * their own. Its sections are laid out as those of this firmware
 * when it carries the hash of 3.3.30, see keepRestore().
 */
#define KEEP_FORMAT1_LAYOUT 0x35d5cd55u
#define KEEP_FORMAT1_HEAD   64
#define KEEP_FORMAT1_SECT   8

struct KeepSection
{
    uint16_t id;
    uint16_t flags;
    uint32_t len;
    uint32_t layout;       // KEEP_LAYOUT_<SECTION>
};

enum KeepId : uint16_t
{
    KS_SCALARS = 1,
    KS_NETWORKS,
    KS_NET_TIMELINE,
    KS_CHAN_TIMELINE,
    KS_CLIENTS,
    KS_ASSOC_HISTORY,
    KS_BSS_NAMES,
    KS_IBSS,
    KS_AWDL,
    KS_SIXGHZ,
    KS_SIXNETS,
    KS_MLBEACONS,
    KS_MLPROBE,
    KS_CFG_EVENTS,
    KS_BEACON_SLOTS,
    KS_MEASUREMENT,
    KS_BLE_DEVICES,
    KS_BLE_HIT_HEARD,
    KS_ZB_NODES,
    KS_ZB_CHANNELS,
    KS_ED_HISTORY,
    KS_CHANNELS,
    KS_HISTORY_FINE,
    KS_HISTORY_COARSE,
    KS_WATCH,
    KS_BEACON_TRACKS,
    KS_LOG_HEAD,
    KS_LOG_CHUNK,
    KS_END = 0xFFFF
};

// Single values, applied once the whole file has checked out
struct KeepScalars
{
    int64_t  clockOffsetUs;
    uint8_t  pcapClockSource;
    bool     clockFilled;
    uint8_t  wifiClockBssid[6];
    uint8_t  wifiClockApCount;
    uint32_t wifiClockWaitMs;
    uint32_t wifiClockLastSet;
    uint32_t ntpLastSync;
    int32_t  ntpLastAdjust;
    uint32_t ntpSyncCount;

    uint32_t sweepCount;
    uint32_t beaconTotal;
    uint32_t assocHistoryDropped;
    uint32_t mlProbesSent;
    uint32_t cfgSeq;
    uint32_t cfgVersion;
    uint32_t timelineMinute;

    int32_t  coarseSum[TOTAL_CHANNELS];
    uint16_t coarseCount[TOTAL_CHANNELS];
    uint32_t coarseSince;

    uint32_t edWrite;
    uint32_t edCount;
    uint32_t edCapacity;
    uint32_t edSweeps;
    int8_t   edCurrent[ZB_NUM_CHANNELS];

    uint32_t zbFrames, zbDrops, zbRxErrors, zbEdFailures;
    uint32_t bleFrames, bleDrops;
    uint32_t mgmtDrops, dataDrops, fcsErrors;
};

// A frame log's own counts; its chunks follow as KS_LOG_CHUNK
struct KeepLogHead
{
    uint8_t  which;
    uint8_t  pad[3];
    uint32_t framesStored;
    uint32_t framesDropped;
};

struct KeepChunkHead
{
    uint8_t  which;
    uint8_t  pad[3];
    uint32_t usedBytes;
    uint32_t frameCount;
    uint32_t frameBytes;
};

// The fixed tables, the same list for saving and loading
struct KeepTable
{
    uint16_t id;
    void    *data;
    uint32_t bytes;
    bool     pcapOnly;
};

static uint8_t keepTables(struct KeepTable *t)
{
    uint8_t n = 0;

    t[n++] = { KS_NETWORKS, networks,
               (uint32_t)(sizeof(WiFiNetwork) * MAX_NETWORKS), false };
    t[n++] = { KS_NET_TIMELINE, netTimeline,
               (uint32_t)(TIMELINE_BYTES * MAX_NETWORKS), false };
    t[n++] = { KS_CHAN_TIMELINE, chanTimeline,
               (uint32_t)sizeof(chanTimeline), false };
    t[n++] = { KS_CLIENTS, clients,
               (uint32_t)(sizeof(ClientEntry) * MAX_CLIENTS), false };
    t[n++] = { KS_ASSOC_HISTORY, assocHistory,
               (uint32_t)(sizeof(AssocHistory) * MAX_ASSOC_HISTORY), false };
    t[n++] = { KS_BSS_NAMES, bssNames,
               (uint32_t)(sizeof(BssName) * MAX_BSS_NAMES), false };
    t[n++] = { KS_IBSS, ibssMembers, (uint32_t)sizeof(ibssMembers), false };
    t[n++] = { KS_AWDL, awdlDevices, (uint32_t)sizeof(awdlDevices), false };
    t[n++] = { KS_SIXGHZ, sixGhz,
               (uint32_t)(sizeof(SixGhzBss) * MAX_SIXG_BSS), false };
    t[n++] = { KS_SIXNETS, sixNets,
               (uint32_t)(sizeof(WiFiNetwork) * MAX_SIXG_BSS), false };
    t[n++] = { KS_MLBEACONS, mlBeacons,
               (uint32_t)(sizeof(MlBeacon) * ML_BEACON_CACHE), false };
    t[n++] = { KS_MLPROBE, &mlProbeLast, (uint32_t)sizeof(mlProbeLast),
               false };
    t[n++] = { KS_CFG_EVENTS, cfgEvents,
               (uint32_t)(sizeof(CfgEvent) * CFG_EVENTS), false };
    t[n++] = { KS_BEACON_SLOTS, beaconSlots,
               (uint32_t)(sizeof(BeaconSlot) * MAX_BEACON_SLOTS), false };
    t[n++] = { KS_MEASUREMENT, currentMeasurement,
               (uint32_t)sizeof(currentMeasurement), false };
    t[n++] = { KS_BLE_DEVICES, bleDevices,
               (uint32_t)(sizeof(BleDevice) * MAX_BLE_DEVICES), false };
    t[n++] = { KS_BLE_HIT_HEARD, bleHitHeard,
               (uint32_t)(sizeof(uint32_t) * BLE_HITS_MAX), false };
    t[n++] = { KS_ZB_NODES, zbNodes,
               (uint32_t)(sizeof(ZbNode) * ZB_MAX_NODES), false };
    t[n++] = { KS_ZB_CHANNELS, zbChannels, (uint32_t)sizeof(zbChannels),
               false };
    t[n++] = { KS_ED_HISTORY, edHistory,
               (uint32_t)(sizeof(EdEntry) * ED_HISTORY_SIZE), false };

    // The versions point into versionLog by time stamp
    t[n++] = { KS_BEACON_TRACKS, beaconTracks,
               (uint32_t)(sizeof(BeaconTrack) * MAX_BEACON_SLOTS), true };

    return n;
}

#define KEEP_TABLES_MAX 24

// What a section is written with and expected to have
static uint32_t keepLayoutOf(uint16_t id)
{
    switch (id)
    {
        case KS_NETWORKS:         return KEEP_LAYOUT_NETWORKS;
        case KS_NET_TIMELINE:     return KEEP_LAYOUT_NET_TIMELINE;
        case KS_CHAN_TIMELINE:    return KEEP_LAYOUT_CHAN_TIMELINE;
        case KS_CLIENTS:          return KEEP_LAYOUT_CLIENTS;
        case KS_ASSOC_HISTORY:    return KEEP_LAYOUT_ASSOC_HISTORY;
        case KS_BSS_NAMES:        return KEEP_LAYOUT_BSS_NAMES;
        case KS_IBSS:             return KEEP_LAYOUT_IBSS;
        case KS_AWDL:             return KEEP_LAYOUT_AWDL;
        case KS_SIXGHZ:           return KEEP_LAYOUT_SIXGHZ;
        case KS_SIXNETS:          return KEEP_LAYOUT_SIXNETS;
        case KS_MLBEACONS:        return KEEP_LAYOUT_MLBEACONS;
        case KS_MLPROBE:          return KEEP_LAYOUT_MLPROBE;
        case KS_CFG_EVENTS:       return KEEP_LAYOUT_CFG_EVENTS;
        case KS_BEACON_SLOTS:     return KEEP_LAYOUT_BEACON_SLOTS;
        case KS_MEASUREMENT:      return KEEP_LAYOUT_MEASUREMENT;
        case KS_BLE_DEVICES:      return KEEP_LAYOUT_BLE_DEVICES;
        case KS_BLE_HIT_HEARD:    return KEEP_LAYOUT_BLE_HIT_HEARD;
        case KS_ZB_NODES:         return KEEP_LAYOUT_ZB_NODES;
        case KS_ZB_CHANNELS:      return KEEP_LAYOUT_ZB_CHANNELS;
        case KS_ED_HISTORY:       return KEEP_LAYOUT_ED_HISTORY;
        case KS_BEACON_TRACKS:    return KEEP_LAYOUT_BEACON_TRACKS;
        case KS_SCALARS:        return KEEP_LAYOUT_SCALARS;
        case KS_CHANNELS:       return KEEP_LAYOUT_CHANNELS;
        case KS_HISTORY_FINE:
        case KS_HISTORY_COARSE: return KEEP_LAYOUT_HISTORY;
        case KS_WATCH:          return KEEP_LAYOUT_WATCH;
        case KS_LOG_HEAD:
        case KS_LOG_CHUNK:      return KEEP_LAYOUT_LOG;
        default:                return 0;
    }
}

/*
 * Tables that point into each other: the timeline of a network sits
 * in the slot of its entry, a 6 GHz BSS's beacon in the slot of its
 * entry, the beacon versions in the version log. One of a group
 * skipped, the others are cleared too.
 */
static const uint16_t keepGroups[][2] = {
    { KS_NETWORKS, KS_NET_TIMELINE },
    { KS_SIXGHZ,   KS_SIXNETS },
    { KS_BEACON_TRACKS, KS_LOG_HEAD },
};

// For the event log
static const char *keepNameOf(uint16_t id)
{
    switch (id)
    {
        case KS_SCALARS:        return "counters";
        case KS_NETWORKS:
        case KS_NET_TIMELINE:   return "networks";
        case KS_CHAN_TIMELINE:  return "channel timeline";
        case KS_CLIENTS:
        case KS_ASSOC_HISTORY:  return "stations";
        case KS_SIXGHZ:
        case KS_SIXNETS:        return "6 GHz";
        case KS_CFG_EVENTS:     return "changes";
        case KS_BLE_DEVICES:
        case KS_BLE_HIT_HEARD:  return "BLE";
        case KS_ZB_NODES:
        case KS_ZB_CHANNELS:
        case KS_ED_HISTORY:     return "802.15.4";
        case KS_HISTORY_FINE:
        case KS_HISTORY_COARSE: return "graphs";
        case KS_WATCH:          return "watched BSSs";
        case KS_BEACON_TRACKS:
        case KS_LOG_HEAD:
        case KS_LOG_CHUNK:      return "frame logs";
        case KS_CHANNELS:       return "channel selection";
        case KS_BSS_NAMES:      return "BSS names";
        case KS_IBSS:           return "IBSS";
        case KS_AWDL:           return "AWDL";
        case KS_MLBEACONS:
        case KS_MLPROBE:        return "multi-link";
        case KS_BEACON_SLOTS:   return "beacon slots";
        case KS_MEASUREMENT:    return "channel measurements";
        default:                return "other tables";
    }
}

static FrameLog *keepLogOf(uint8_t which)
{
    switch (which)
    {
        case 0: return &versionLog;
        case 1: return &assocLog;
        case 2: return &bleLog;
        case 3: return &ringLog;
    }

    return nullptr;
}

// ------------------------------------------------------------
// Writing: everything through one deflate stream into the file
// ------------------------------------------------------------

struct KeepWriter
{
    File              file;
    tdefl_compressor *comp;
    uint8_t          *bounce;     // 4 kB internal RAM
    uint32_t          packed;
    uint32_t          raw;
    uint32_t          crc;
    uint32_t          calls;
    bool              failed;
};

// From tdefl: deflated bytes, through internal RAM into the file
static mz_bool keepPutBuf(const void *buf, int len, void *user)
{
    KeepWriter *w = (KeepWriter *)user;

    const uint8_t *p = (const uint8_t *)buf;

    while (len > 0 && !w->failed)
    {
        int n = len > 4096 ? 4096 : len;

        memcpy(w->bounce, p, n);

        if (w->file.write(w->bounce, n) != (size_t)n)
            w->failed = true;

        w->packed += n;
        p         += n;
        len       -= n;
    }

    if ((++w->calls & 15) == 0)
        vTaskDelay(1);

    return !w->failed;
}

static void keepPut(struct KeepWriter &w, const void *data, uint32_t len)
{
    const uint8_t *p = (const uint8_t *)data;

    w.crc  = esp_rom_crc32_le(w.crc, p, len);
    w.raw += len;

    while (len > 0 && !w.failed)
    {
        uint32_t n = len > 65536 ? 65536 : len;

        if (tdefl_compress_buffer(w.comp, p, n, TDEFL_NO_FLUSH) !=
            TDEFL_STATUS_OKAY)
            w.failed = true;

        p   += n;
        len -= n;
    }
}

static void keepPutSection(struct KeepWriter &w, uint16_t id, uint32_t len)
{
    KeepSection s = { id, 0, len, keepLayoutOf(id) };

    keepPut(w, &s, sizeof(s));
}

static void keepPutHistory(struct KeepWriter &w, uint16_t id,
                           const struct HistoryRing &h)
{
    if (h.rows == nullptr || h.capacity == 0)
        return;

    uint32_t count = h.count;

    keepPutSection(w, id, 4 + count * sizeof(WaterfallEntry));
    keepPut(w, &count, 4);

    // Oldest first
    for (uint32_t i = 0; i < count; i++)
    {
        uint32_t at = (h.write + h.capacity - count + i) % h.capacity;

        keepPut(w, &h.rows[at], sizeof(WaterfallEntry));
    }
}

static void keepPutLog(struct KeepWriter &w, uint8_t which,
                       uint32_t budget)
{
    FrameLog &log = *keepLogOf(which);

    KeepLogHead head = { which, {}, log.framesStored, log.framesDropped };

    keepPutSection(w, KS_LOG_HEAD, sizeof(head));
    keepPut(w, &head, sizeof(head));

    if (log.chunkCount == 0)
        return;

    // Oldest chunk first: the one after writeChunk
    uint8_t order[FRAME_CHUNKS_MAX];
    uint8_t n = 0;

    for (uint8_t k = 1; k <= log.chunkCount; k++)
    {
        uint8_t i = (log.writeChunk + k) % log.chunkCount;

        if (log.chunks[i].usedBytes)
            order[n++] = i;
    }

    // Leave out the oldest while the rest would not fit, reckoning
    // with a quarter of the size after deflate (a fifth measured)
    uint32_t total = 0;

    for (uint8_t k = 0; k < n; k++)
        total += log.chunks[order[k]].usedBytes;

    uint8_t first = 0;

    while (first < n && w.packed + total / 4 > budget)
        total -= log.chunks[order[first++]].usedBytes;

    for (uint8_t k = first; k < n && !w.failed; k++)
    {
        const FrameChunk &c = log.chunks[order[k]];

        // Should the estimate have been wrong: stop before the file
        // system is full rather than lose the whole file
        if (w.packed + c.usedBytes / 3 > budget)
            break;

        KeepChunkHead ch = { which, {}, c.usedBytes, c.frameCount,
                             c.frameBytes };

        keepPutSection(w, KS_LOG_CHUNK, sizeof(ch) + c.usedBytes);
        keepPut(w, &ch, sizeof(ch));
        keepPut(w, c.memory, c.usedBytes);
    }
}

// Before a planned restart, from loop()
/*
 * The tables deflated into path, see the top of this file: for a
 * planned restart and for a backup. False and why when not written.
 */
static bool keepWrite(const char *path, bool withPcap, uint32_t &packed,
                      uint32_t &ms, const char *&why)
{
    uint32_t t0 = bootMillis();

    if (!catalogFsOk)
    {
        why = "no file system";
        return false;
    }

    LittleFS.remove(path);

    uint32_t fsFree = LittleFS.totalBytes() - LittleFS.usedBytes();
    uint32_t budget = fsFree > KEEP_FS_MARGIN ? fsFree - KEEP_FS_MARGIN : 0;

    KeepWriter w = {};

    w.file   = LittleFS.open(path, "w");
    w.comp   = (tdefl_compressor *)heap_caps_malloc(sizeof(tdefl_compressor),
                                                    MALLOC_CAP_SPIRAM);
    w.bounce = (uint8_t *)heap_caps_malloc(4096, MALLOC_CAP_INTERNAL |
                                                 MALLOC_CAP_8BIT);

    if (!w.file || w.comp == nullptr || w.bounce == nullptr)
    {
        if (w.file)
            w.file.close();

        LittleFS.remove(path);

        heap_caps_free(w.comp);
        heap_caps_free(w.bounce);

        why = "no memory or file";
        return false;
    }

    KeepHeader head = {};

    head.magic      = KEEP_MAGIC;
    head.format     = KEEP_FORMAT;
    head.headerSize = sizeof(head);
    head.flags      = withPcap ? 1 : 0;

    strlcpy(head.fw, FW_VERSION, sizeof(head.fw));
    strlcpy(head.sensorId, sensorMacText().c_str(), sizeof(head.sensorId));

    head.epoch = clockOffsetUs != 0 ? deviceEpoch() : 0;

    w.file.write((const uint8_t *)&head, sizeof(head));

    // The fastest level: a tenth larger than the default, half the time
    tdefl_init(w.comp, keepPutBuf, &w, 1 | TDEFL_GREEDY_PARSING_FLAG);

    KeepScalars s = {};

    s.clockOffsetUs    = clockOffsetUs;
    s.pcapClockSource  = pcapClockSource;
    s.clockFilled      = clockFilled;
    memcpy(s.wifiClockBssid, wifiClockBssid, 6);
    s.wifiClockApCount = wifiClockApCount;
    s.wifiClockWaitMs  = wifiClockWaitMs;
    s.wifiClockLastSet = wifiClockLastSet;
    s.ntpLastSync      = ntpLastSync;
    s.ntpLastAdjust    = ntpLastAdjust;
    s.ntpSyncCount     = ntpSyncCount;

    s.sweepCount          = sweepCount;
    s.beaconTotal         = beaconTotal;
    s.assocHistoryDropped = assocHistoryDropped;
    s.mlProbesSent        = mlProbesSent;
    s.cfgSeq              = cfgSeq;
    s.cfgVersion          = cfgVersion;
    s.timelineMinute      = timelineMinute;

    memcpy(s.coarseSum, coarseSum, sizeof(s.coarseSum));
    memcpy(s.coarseCount, coarseCount, sizeof(s.coarseCount));
    s.coarseSince = coarseSince;

    s.edWrite    = edWrite;
    s.edCount    = edCount;
    s.edCapacity = edCapacity;
    s.edSweeps   = edSweeps;
    memcpy(s.edCurrent, edCurrent, sizeof(s.edCurrent));

    s.zbFrames     = zbFrames;
    s.zbDrops      = zbDrops;
    s.zbRxErrors   = zbRxErrors;
    s.zbEdFailures = zbEdFailures;
    s.bleFrames    = bleFrames;
    s.bleDrops     = bleDrops;
    s.mgmtDrops    = mgmtDrops;
    s.dataDrops    = dataDrops;
    s.fcsErrors    = fcsErrors;

    keepPutSection(w, KS_SCALARS, sizeof(s));
    keepPut(w, &s, sizeof(s));

    keepPutSection(w, KS_CHANNELS, sizeof(channelSelected));
    keepPut(w, channelSelected, sizeof(channelSelected));

    KeepTable t[KEEP_TABLES_MAX];
    uint8_t   n = keepTables(t);

    for (uint8_t i = 0; i < n && !w.failed; i++)
    {
        if (t[i].data == nullptr || (t[i].pcapOnly && !withPcap))
            continue;

        keepPutSection(w, t[i].id, t[i].bytes);
        keepPut(w, t[i].data, t[i].bytes);
    }

    keepPutHistory(w, KS_HISTORY_FINE, historyFine);
    keepPutHistory(w, KS_HISTORY_COARSE, historyCoarse);

    for (int i = 0; i < WATCH_MAX && !w.failed; i++)
    {
        if (!watches[i].used || watches[i].ring == nullptr)
            continue;

        uint32_t ringBytes = sizeof(WatchSample) * WATCH_SAMPLES;

        keepPutSection(w, KS_WATCH, sizeof(BssWatch) + ringBytes);
        keepPut(w, &watches[i], sizeof(BssWatch));
        keepPut(w, watches[i].ring, ringBytes);
    }

    // The capture ring last: it is the one cut when space is short
    for (uint8_t which = 0; withPcap && which < 4 && !w.failed; which++)
        keepPutLog(w, which, budget);

    keepPutSection(w, KS_END, 0);

    if (!w.failed &&
        tdefl_compress_buffer(w.comp, nullptr, 0, TDEFL_FINISH) !=
            TDEFL_STATUS_DONE)
        w.failed = true;

    w.file.close();

    heap_caps_free(w.comp);
    heap_caps_free(w.bounce);

    if (w.failed || w.packed > budget)
    {
        LittleFS.remove(path);

        why = "the file system is full";
        return false;
    }

    head.rawBytes    = w.raw;
    head.rawCrc      = w.crc;
    head.packedBytes = w.packed;
    head.savedUs     = esp_timer_get_time();
    head.saveMs      = bootMillis() - t0;

    File f = LittleFS.open(path, "r+");

    if (!f || f.write((const uint8_t *)&head, sizeof(head)) != sizeof(head))
    {
        if (f)
            f.close();

        LittleFS.remove(path);

        why = "header not written";
        return false;
    }

    f.close();

    packed = w.packed;
    ms     = head.saveMs;

    return true;
}

/*
 * keepWrite() in a task of its own: deflate in ROM takes several kB of
 * stack, which loopTask's 8 kB do not have left inside a request
 * handler (a backup overflowed it by 32 bytes). Internal RAM, as
 * LittleFS writes shut out PSRAM. loop() waits meanwhile, so the
 * tables stay as they are.
 */
#define KEEP_TASK_STACK (12 * 1024)

struct KeepJob
{
    const char  *path;
    bool         withPcap;
    uint32_t     packed;
    uint32_t     ms;
    const char  *why;
    bool         ok;
    TaskHandle_t caller;
};

static void keepWriteTask(void *arg)
{
    KeepJob *j = (KeepJob *)arg;

    j->ok = keepWrite(j->path, j->withPcap, j->packed, j->ms, j->why);

    Serial.printf("keep: %u bytes of the task's stack left\n",
                  (unsigned)uxTaskGetStackHighWaterMark(NULL));

    xTaskNotifyGive(j->caller);
    vTaskDelete(NULL);
}

static bool keepWriteApart(const char *path, bool withPcap, uint32_t &packed,
                           uint32_t &ms, const char *&why)
{
    KeepJob j = { path, withPcap, 0, 0, "", false,
                  xTaskGetCurrentTaskHandle() };

    if (xTaskCreate(keepWriteTask, "keep", KEEP_TASK_STACK, &j,
                    uxTaskPriorityGet(NULL), NULL) != pdPASS)
    {
        why = "no memory for the task";
        return false;
    }

    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

    packed = j.packed;
    ms     = j.ms;
    why    = j.why;

    return j.ok;
}

// The clock goes on from timerUs once the restart is through
static void keepMark(int64_t timerUs, uint32_t restored)
{
    keepRtc.timerUs  = timerUs;
    keepRtc.rtcUs    = esp_rtc_get_time_us();
    keepRtc.restored = restored;
    keepRtc.magic    = KEEP_RTC_MAGIC;
    keepRtc.check    = keepRtcCheck(keepRtc);
}

void keepSave(bool withPcap)
{
    uint32_t    packed = 0, ms = 0;
    const char *why    = "";

    LittleFS.remove(KEEP_FILE);

    if (!keepWriteApart(KEEP_TMP, withPcap, packed, ms, why))
    {
        logEventFrom("system", "data not kept for the restart: %s", why);
        return;
    }

    if (!LittleFS.rename(KEEP_TMP, KEEP_FILE))
    {
        logEventFrom("system", "data not kept for the restart: file not "
                     "renamed, error %d", errno);
        LittleFS.remove(KEEP_TMP);
        return;
    }

    logEventFrom("system", "data kept for the restart: %u kB in %u.%u s%s",
                 (unsigned)(packed / 1024), (unsigned)(ms / 1000),
                 (unsigned)(ms % 1000 / 100),
                 withPcap ? ", with the frame logs" : "");

    // Last, so the clock goes on from the moment the restart begins
    keepMark(esp_timer_get_time(), 0);
}

// ------------------------------------------------------------
// Reading
// ------------------------------------------------------------

struct KeepReader
{
    File                file;
    tinfl_decompressor *inf;
    uint8_t            *in;         // 4 kB
    size_t              inPos, inLen;
    bool                inEnd;
    uint8_t            *dict;       // TINFL_LZ_DICT_SIZE, circular
    size_t              dictOfs;
    size_t              availAt, availLen;
    bool                done;
    bool                failed;
    uint32_t            crc;
    uint32_t            raw;
};

// Inflates the next piece into the dictionary
static bool keepFill(struct KeepReader &r)
{
    while (!r.failed)
    {
        if (r.inPos == r.inLen && !r.inEnd)
        {
            r.inLen = r.file.read(r.in, 4096);
            r.inPos = 0;
            r.inEnd = r.inLen == 0;
        }

        size_t inBytes  = r.inLen - r.inPos;
        size_t outBytes = TINFL_LZ_DICT_SIZE - r.dictOfs;

        tinfl_status st = tinfl_decompress(
            r.inf, r.in + r.inPos, &inBytes, r.dict, r.dict + r.dictOfs,
            &outBytes, r.inEnd ? 0 : TINFL_FLAG_HAS_MORE_INPUT);

        r.inPos += inBytes;

        if (outBytes)
        {
            r.availAt  = r.dictOfs;
            r.availLen = outBytes;
            r.dictOfs  = (r.dictOfs + outBytes) & (TINFL_LZ_DICT_SIZE - 1);

            return true;
        }

        if (st == TINFL_STATUS_DONE || st < 0 ||
            (st == TINFL_STATUS_NEEDS_MORE_INPUT && r.inEnd))
        {
            r.failed = true;
            return false;
        }
    }

    return false;
}

// The next len bytes of the stream, into dst or (nullptr) skipped
static bool keepGet(struct KeepReader &r, void *dst, uint32_t len)
{
    uint8_t *d = (uint8_t *)dst;

    while (len > 0)
    {
        if (r.availLen == 0 && !keepFill(r))
            return false;

        uint32_t n = r.availLen < len ? r.availLen : len;

        const uint8_t *src = r.dict + r.availAt;

        r.crc  = esp_rom_crc32_le(r.crc, src, n);
        r.raw += n;

        if (d != nullptr)
        {
            memcpy(d, src, n);
            d += n;
        }

        r.availAt  += n;
        r.availLen -= n;
        len        -= n;
    }

    return true;
}

static bool keepGetHistory(struct KeepReader &r, struct HistoryRing &h,
                           uint32_t len)
{
    uint32_t count;

    if (len < 4 || !keepGet(r, &count, 4) ||
        len != 4 + count * sizeof(WaterfallEntry))
        return false;

    if (h.rows == nullptr || h.capacity == 0)
        return keepGet(r, nullptr, len - 4);

    // The capacity follows the free PSRAM and may be smaller now
    uint32_t skip = count > h.capacity ? count - h.capacity : 0;

    if (!keepGet(r, nullptr, skip * sizeof(WaterfallEntry)))
        return false;

    uint32_t n = count - skip;

    if (!keepGet(r, h.rows, n * sizeof(WaterfallEntry)))
        return false;

    h.count = n;
    h.write = n % h.capacity;

    return true;
}

static bool keepGetWatch(struct KeepReader &r, uint32_t len)
{
    uint32_t ringBytes = sizeof(WatchSample) * WATCH_SAMPLES;

    if (len != sizeof(BssWatch) + ringBytes)
        return false;

    BssWatch saved;

    if (!keepGet(r, &saved, sizeof(saved)))
        return false;

    // The kept ones watchKeepLoad() has started already
    int i = watchIndex(saved.bssid);

    if (i < 0)
        i = watchStart(saved.bssid);

    if (i < 0)
        return keepGet(r, nullptr, ringBytes);

    WatchSample *ring = watches[i].ring;

    watches[i]      = saved;
    watches[i].ring = ring;

    return keepGet(r, ring, ringBytes);
}

static bool keepGetChunk(struct KeepReader &r, uint32_t len)
{
    KeepChunkHead ch;

    if (len < sizeof(ch) || !keepGet(r, &ch, sizeof(ch)) ||
        len != sizeof(ch) + ch.usedBytes || ch.usedBytes > FRAME_CHUNK_BYTES)
        return false;

    FrameLog *log = keepLogOf(ch.which);

    if (log == nullptr)
        return false;

    // Into the chunk at writeChunk while it is empty, else a new one
    // right after it, oldest to newest as they were
    if (log->chunkCount == 0 || log->chunks[log->writeChunk].usedBytes)
        if (!frameLogGrow(*log))
            return keepGet(r, nullptr, ch.usedBytes);

    FrameChunk &c = log->chunks[log->writeChunk];

    if (!keepGet(r, c.memory, ch.usedBytes))
        return false;

    c.usedBytes  = ch.usedBytes;
    c.frameCount = ch.frameCount;
    c.frameBytes = ch.frameBytes;

    log->frameCount += ch.frameCount;
    log->frameBytes += ch.frameBytes;

    return true;
}

/*
 * The header of either format: its own size says how much of it there
 * is, the rest stays 0. The file is left right behind it.
 */
static bool keepReadHeader(File &f, struct KeepHeader &head)
{
    memset(&head, 0, sizeof(head));

    if (f.read((uint8_t *)&head, 8) != 8 || head.magic != KEEP_MAGIC ||
        head.headerSize < KEEP_FORMAT1_HEAD || head.headerSize > 1024)
        return false;

    uint32_t want = head.headerSize < sizeof(head) ? head.headerSize
                                                   : sizeof(head);

    if (f.read((uint8_t *)&head + 8, want - 8) != want - 8)
        return false;

    return f.seek(head.headerSize);
}

// The counters and clocks of the last run
static void keepApplyScalars(const struct KeepScalars &s, bool edLoaded)
{
    clockOffsetUs    = s.clockOffsetUs;
    pcapClockSource  = s.pcapClockSource;
    clockFilled      = s.clockFilled;
    memcpy(wifiClockBssid, s.wifiClockBssid, 6);
    wifiClockApCount = s.wifiClockApCount;
    wifiClockWaitMs  = s.wifiClockWaitMs;
    wifiClockLastSet = s.wifiClockLastSet;
    ntpLastSync      = s.ntpLastSync;
    ntpLastAdjust    = s.ntpLastAdjust;
    ntpSyncCount     = s.ntpSyncCount;

    sweepCount          = s.sweepCount;
    beaconTotal         = s.beaconTotal;
    assocHistoryDropped = s.assocHistoryDropped;
    mlProbesSent        = s.mlProbesSent;
    cfgSeq              = s.cfgSeq;
    cfgVersion          = s.cfgVersion;
    timelineMinute      = s.timelineMinute;

    memcpy(coarseSum, s.coarseSum, sizeof(coarseSum));
    memcpy(coarseCount, s.coarseCount, sizeof(coarseCount));
    coarseSince = s.coarseSince;

    if (edHistory != nullptr && s.edCapacity == edCapacity && edLoaded)
    {
        edWrite = s.edWrite;
        edCount = s.edCount;
    }

    edSweeps = s.edSweeps;
    memcpy(edCurrent, s.edCurrent, sizeof(edCurrent));

    zbFrames     = s.zbFrames;
    zbDrops      = s.zbDrops;
    zbRxErrors   = s.zbRxErrors;
    zbEdFailures = s.zbEdFailures;
    bleFrames    = s.bleFrames;
    bleDrops     = s.bleDrops;
    mgmtDrops    = s.mgmtDrops;
    dataDrops    = s.dataDrops;
    fcsErrors    = s.fcsErrors;
}

/*
 * First thing in setup(): a start after a save goes on with the
 * saved clock, see keepTimeOffsetUs. The RTC timer gives the time
 * the restart took; should it have been reset, this start's own
 * time is all that is known.
 */
void keepClockSetup()
{
    keepPlanned = esp_reset_reason() == ESP_RST_SW &&
                  keepRtc.magic == KEEP_RTC_MAGIC &&
                  keepRtc.check == keepRtcCheck(keepRtc);

    keepRtc.magic = 0;

    if (!keepPlanned)
        return;

    keepRestored = keepRtc.restored;

    int64_t raw = bootTimerUs();
    int64_t gap = (int64_t)(esp_rtc_get_time_us() - keepRtc.rtcUs);

    if (gap < raw || gap > KEEP_MAX_GAP_US)
        gap = raw;

    keepTimeOffsetUs = keepRtc.timerUs + gap - raw;
}

/*
 * Working files a restart cut short left behind: each takes up to a
 * megabyte that the next save and the snapshots then lack.
 */
static void keepCleanUp()
{
    const char *paths[] = { KEEP_TMP, KEEP_BACKUP_TMP, KEEP_RESTORE_TMP };

    for (const char *path : paths)
    {
        if (!LittleFS.exists(path))
            continue;

        File   f    = LittleFS.open(path, "r");
        size_t size = f ? f.size() : 0;

        if (f)
            f.close();

        bool gone = LittleFS.remove(path);

        logEventFrom("system", "left over file %s, %u kB, %s", path,
                     (unsigned)(size / 1024),
                     gone ? "removed" : "cannot be removed");
    }
}

// After the tables, the history and the kept watches are allocated,
// before the scanner starts
void keepRestore()
{
    if (!catalogFsOk)
    {
        if (keepPlanned)
            snprintf(keepResult, sizeof(keepResult),
                     "data of the last run not loaded: no file system");
        return;
    }

    keepCleanUp();

    if (!keepPlanned)
    {
        // Left from a save whose restart never came, or a crash
        if (LittleFS.exists(KEEP_FILE))
        {
            LittleFS.remove(KEEP_FILE);

            snprintf(keepResult, sizeof(keepResult),
                     "data of the last run discarded: no mark of a planned "
                     "restart");
        }

        return;
    }

    File f = LittleFS.open(KEEP_FILE, "r");

    if (!f)
    {
        snprintf(keepResult, sizeof(keepResult),
                 "data of the last run not loaded: no file, error %d", errno);
        return;
    }

    uint32_t   t0 = bootMillis();
    KeepHeader head;

    if (!keepReadHeader(f, head))
    {
        f.close();
        LittleFS.remove(KEEP_FILE);

        snprintf(keepResult, sizeof(keepResult),
                 "data of the last run discarded: not a data file");
        return;
    }

    bool format1 = head.format == 1 && head.layout == KEEP_FORMAT1_LAYOUT;

    if (head.format != KEEP_FORMAT && !format1)
    {
        f.close();
        LittleFS.remove(KEEP_FILE);

        snprintf(keepResult, sizeof(keepResult),
                 "data of v%.15s discarded: this firmware keeps it in "
                 "another format", head.fw);
        return;
    }

    KeepReader r = {};

    r.file = f;
    r.inf  = (tinfl_decompressor *)heap_caps_malloc(
        sizeof(tinfl_decompressor), MALLOC_CAP_SPIRAM);
    r.in   = (uint8_t *)heap_caps_malloc(4096, MALLOC_CAP_INTERNAL |
                                               MALLOC_CAP_8BIT);
    r.dict = (uint8_t *)heap_caps_malloc(TINFL_LZ_DICT_SIZE,
                                         MALLOC_CAP_SPIRAM);

    if (r.inf == nullptr || r.in == nullptr || r.dict == nullptr)
    {
        heap_caps_free(r.inf);
        heap_caps_free(r.in);
        heap_caps_free(r.dict);

        f.close();
        LittleFS.remove(KEEP_FILE);

        snprintf(keepResult, sizeof(keepResult),
                 "data of the last run discarded: no memory to load it");
        return;
    }

    tinfl_init(r.inf);

    KeepTable t[KEEP_TABLES_MAX];
    uint8_t   n = keepTables(t);

    KeepScalars s = {};

    bool     haveScalars = false;
    bool     ok          = true;
    uint32_t skipped     = 0;          // bit per section id

    auto bit = [](uint16_t id) { return id < 32 ? 1u << id : 0u; };

    while (ok)
    {
        KeepSection sec = {};

        if (!keepGet(r, &sec, format1 ? KEEP_FORMAT1_SECT : sizeof(sec)))
        {
            ok = false;
            break;
        }

        if (format1)
            sec.layout = keepLayoutOf(sec.id);

        if (sec.id == KS_END)
            break;

        // Laid out differently by the firmware that wrote it, or
        // unknown to this one: that table starts empty
        if (keepLayoutOf(sec.id) == 0 || sec.layout != keepLayoutOf(sec.id))
        {
            skipped |= bit(sec.id);
            ok = keepGet(r, nullptr, sec.len);
            continue;
        }

        switch (sec.id)
        {
            case KS_SCALARS:
                ok = sec.len == sizeof(s) && keepGet(r, &s, sizeof(s));
                haveScalars = ok;
                break;

            case KS_CHANNELS:
                ok = sec.len == sizeof(keepChannels) &&
                     keepGet(r, keepChannels, sizeof(keepChannels));
                keepHaveChannels = ok;
                break;

            case KS_HISTORY_FINE:
                ok = keepGetHistory(r, historyFine, sec.len);
                break;

            case KS_HISTORY_COARSE:
                ok = keepGetHistory(r, historyCoarse, sec.len);
                break;

            case KS_WATCH:
                ok = keepGetWatch(r, sec.len);
                break;

            case KS_LOG_HEAD:
            {
                KeepLogHead lh;

                ok = sec.len == sizeof(lh) && keepGet(r, &lh, sizeof(lh));

                FrameLog *log = ok ? keepLogOf(lh.which) : nullptr;

                if (log != nullptr)
                {
                    frameLogClear(*log);

                    log->framesStored  = lh.framesStored;
                    log->framesDropped = lh.framesDropped;
                }
                else
                {
                    ok = false;
                }

                break;
            }

            case KS_LOG_CHUNK:
                ok = keepGetChunk(r, sec.len);
                break;

            default:
            {
                int i = 0;

                while (i < n && t[i].id != sec.id)
                    i++;

                // Same declarations, other sizes: another compiler
                if (i == n || sec.len != t[i].bytes)
                {
                    skipped |= bit(sec.id);
                    ok = keepGet(r, nullptr, sec.len);
                    break;
                }

                // A table this start could not allocate: skipped
                ok = keepGet(r, t[i].data, sec.len);
                break;
            }
        }
    }

    uint32_t raw = r.raw;
    uint32_t crc = r.crc;

    heap_caps_free(r.inf);
    heap_caps_free(r.in);
    heap_caps_free(r.dict);

    f.close();
    LittleFS.remove(KEEP_FILE);

    if (!ok || raw != head.rawBytes || crc != head.rawCrc)
    {
        /*
         * Half loaded tables are worse than none. Nothing has run on
         * them yet: a restart without the file starts clean, the
         * clock offset gone with it.
         */
        logEventFrom("system", "data of the last run damaged, "
                     "restarting without it");

        delay(200);

        ESP.restart();
    }

    // A table skipped, those that point into it go too
    for (const auto &g : keepGroups)
    {
        if (!(skipped & (bit(g[0]) | bit(g[1]))))
            continue;

        for (uint16_t id : g)
        {
            skipped |= bit(id);

            if (id == KS_LOG_HEAD)
                frameLogClear(versionLog);

            for (int i = 0; i < n; i++)
                if (t[i].id == id && t[i].data != nullptr)
                    memset(t[i].data, 0, t[i].bytes);
        }
    }

    if (haveScalars)
        keepApplyScalars(s, !(skipped & bit(KS_ED_HISTORY)));

    uint32_t nets = 0, stations = 0;

    for (int i = 0; networks != nullptr && i < MAX_NETWORKS; i++)
        if (networks[i].valid || networks[i].kept)
            nets++;

    for (int i = 0; clients != nullptr && i < MAX_CLIENTS; i++)
        if (clients[i].valid)
            stations++;

    uint32_t ms = bootMillis() - t0;

    // A backup: how old it is now
    char what[48];

    if (keepRestored)
        snprintf(what, sizeof(what), "backup of v%.15s from %u min ago",
                 head.fw, (unsigned)((esp_timer_get_time() - head.savedUs) /
                                     60000000LL));
    else
        snprintf(what, sizeof(what), "data of v%.15s", head.fw);

    snprintf(keepResult, sizeof(keepResult),
                       "%s loaded: %u networks, %u stations%s, "
                       "%u.%u s", what, (unsigned)nets, (unsigned)stations,
                       (head.flags & 1) ? ", frames" : "",
                       (unsigned)(ms / 1000), (unsigned)(ms % 1000 / 100));

    // What this firmware lays out differently, each name once
    const char *named[32];
    int         count = 0;
    int         len   = 0;

    for (uint16_t id = 0; id < 32; id++)
    {
        if (!(skipped & bit(id)))
            continue;

        const char *name = keepNameOf(id);
        bool        seen = false;

        for (int k = 0; k < count; k++)
            seen = seen || strcmp(named[k], name) == 0;

        if (seen)
            continue;

        named[count++] = name;

        if (len >= 0 && len < (int)sizeof(keepSkipped))
            len += snprintf(keepSkipped + len, sizeof(keepSkipped) - len,
                            "%s%s", count == 1 ? "not kept, laid out "
                            "differently now: " : ", ", name);
    }
}

// After setupWiFiScanner() has applied the stored default plan
void keepRestoreChannels()
{
    if (!keepHaveChannels)
        return;

    memcpy(channelSelected, keepChannels, sizeof(channelSelected));

    keepHaveChannels = false;

    buildScanPlan();
}

// After "device started", so the event log reads in order
void keepLogResult()
{
    if (keepResult[0])
        logEventFrom("system", "%s", keepResult);

    if (keepSkipped[0])
        logEventFrom("system", "%s", keepSkipped);

    keepSkipped[0] = 0;

    keepResult[0] = 0;
}


// ------------------------------------------------------------
// Backup and restore
// ------------------------------------------------------------

/*
 * GET /api/backup[?pcap=1]: the same file as for a restart, as a
 * download, while the sensor goes on; the page names it. POST
 * /api/restore (over USB a PUT with len=N) puts one back: checked,
 * stored as the restart's file and the sensor restarts into it. Its
 * clock goes on from the backup's moment plus the time since, when
 * both the backup and the sensor know the time; tables this firmware
 * lays out differently start empty as after an update.
 */

void handleBackup()
{
    bool        withPcap = reqHasArg("pcap") && reqArg("pcap") == "1";
    uint32_t    packed = 0, ms = 0;
    const char *why    = "";

    // Asked now: a client gone by the end has no address any more
    String who = reqClientText();

    lastRequestServed = millis();

    if (!keepWriteApart(KEEP_BACKUP_TMP, withPcap, packed, ms, why))
    {
        logEventFrom(who.c_str(), "backup failed: %s", why);
        reqSend(500, "text/plain", why);
        return;
    }

    File f = LittleFS.open(KEEP_BACKUP_TMP, "r");

    if (!f)
    {
        LittleFS.remove(KEEP_BACKUP_TMP);
        reqSend(500, "text/plain", "cannot read it back");
        return;
    }

    reqStart(200, "application/octet-stream", f.size(),
             "wlanscout-backup.wlsbak");

    static uint8_t part[1024];

    while (!reqFailedWhy()[0])
    {
        size_t got = f.read(part, sizeof(part));

        if (got == 0)
            break;

        reqContent(part, got);
    }

    reqDone();

    f.close();
    LittleFS.remove(KEEP_BACKUP_TMP);

    if (reqFailedWhy()[0])
        logEventFrom(who.c_str(), "backup not delivered, %s", reqFailedWhy());
    else
        logEventFrom(who.c_str(), "backup taken: %u kB in %u.%u s%s",
                     (unsigned)(packed / 1024), (unsigned)(ms / 1000),
                     (unsigned)(ms % 1000 / 100),
                     withPcap ? ", with the frame logs" : "");

    lastRequestServed = millis();
}

File     restoreFile;
uint32_t restoreLen = 0;
uint32_t restoreGot = 0;
char     restoreError[80] = "";

void restoreFail(const char *text)
{
    if (!restoreError[0])
        snprintf(restoreError, sizeof(restoreError), "%s", text);

    if (restoreFile)
        restoreFile.close();

    LittleFS.remove(KEEP_RESTORE_TMP);
}

// len from the request over USB; over HTTP the upload says when it ends
bool restoreBegin(uint32_t len)
{
    restoreError[0] = 0;
    restoreGot      = 0;
    restoreLen      = len;

    if (!catalogFsOk)
    {
        restoreFail("no flash file system");
        return false;
    }

    if (len > KEEP_RESTORE_MAX)
    {
        restoreFail("larger than a backup can be");
        return false;
    }

    LittleFS.remove(KEEP_RESTORE_TMP);

    restoreFile = LittleFS.open(KEEP_RESTORE_TMP, "w");

    if (!restoreFile)
    {
        restoreFail("cannot write the flash");
        return false;
    }

    return true;
}

void restoreWrite(const uint8_t *data, size_t length)
{
    if (!restoreFile)
        return;

    if (restoreGot + length > KEEP_RESTORE_MAX ||
        restoreFile.write(data, length) != length)
    {
        restoreFail("write failed, the flash may be full");
        return;
    }

    restoreGot += length;
}

// Checked and in place for the restart
bool restoreEnd()
{
    if (!restoreFile)
    {
        restoreFail("nothing received");
        return false;
    }

    restoreFile.close();

    if (restoreLen && restoreGot != restoreLen)
    {
        restoreFail("incomplete");
        return false;
    }

    File       f = LittleFS.open(KEEP_RESTORE_TMP, "r");
    KeepHeader head;

    bool ok = f && keepReadHeader(f, head);

    if (f)
        f.close();

    if (!ok || head.format != KEEP_FORMAT ||
        head.packedBytes + head.headerSize != restoreGot)
    {
        restoreFail("not a wlanscout+ backup of this format");
        return false;
    }

    if (strcmp(head.sensorId, sensorMacText().c_str()) != 0)
    {
        char text[80];

        snprintf(text, sizeof(text), "a backup of another sensor (%.17s)",
                 head.sensorId);
        restoreFail(text);
        return false;
    }

    LittleFS.remove(KEEP_FILE);

    if (!LittleFS.rename(KEEP_RESTORE_TMP, KEEP_FILE))
    {
        restoreFail("cannot write the flash");
        return false;
    }

    // The time since the backup, when both clocks know it
    int64_t gapUs = 0;

    if (head.epoch && clockOffsetUs != 0 && deviceEpoch() > head.epoch)
        gapUs = (int64_t)(deviceEpoch() - head.epoch) * 1000000LL;

    keepMark(head.savedUs + gapUs, head.epoch ? head.epoch : 1);

    return true;
}

void restoreAnswer(bool ok)
{
    if (ok)
    {
        logRequest("backup restored (%u kB), restarting",
                   (unsigned)(restoreGot / 1024));

        reqSend(200, "application/json", "{\"ok\":1}");

        // Not saved again on the way: that would overwrite it
        keepAsked   = 0;
        rebootAsked = REBOOT_ASKED;
        rebootAt    = millis() + 1500;
    }
    else
    {
        logRequest("backup restore refused: %s", restoreError);

        String body = "{\"ok\":0,\"error\":\"";

        body += restoreError;
        body += "\"}";

        reqSend(200, "application/json", body);
    }
}

#if ENABLE_ETHERNET
void handleRestoreUpload()
{
    HTTPUpload &up = server.upload();

    if (up.status == UPLOAD_FILE_START)
        restoreBegin(0);
    else if (up.status == UPLOAD_FILE_WRITE)
        restoreWrite(up.buf, up.currentSize);
    else if (up.status == UPLOAD_FILE_ABORTED)
        restoreFail("upload aborted");
}
#endif

// The upload is through: over HTTP and over USB
void restoreFinish()
{
    restoreAnswer(!restoreError[0] && restoreEnd());
}

void handleRestoreDone()
{
    lastRequestServed = millis();

    restoreFinish();
}
