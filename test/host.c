// A mock Calcite host for Calcentials's smoke test: it records each call the plugin makes as a note
// and answers with fixed values. Adapted from the mock host in Calcite's src/test/plugin_sdk.calx
// (MIT, Copyright (c) 2026 Aaen Studios).

#include "calcite_v1.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

static CalciteHostV1 table;
static char notes[1 << 16];
static size_t notes_len;
static uint8_t input[1 << 14];
static size_t input_len;
static uint8_t output[1 << 14];
static size_t output_len;
static uint8_t config[1 << 14];
static size_t config_len;
static uint8_t kept[1 << 16];
static size_t kept_len;
static char specs[1 << 16];
static size_t specs_len;
static uint64_t next_handle = 0x1000000000000001ull;
static int allow_persistence = 1;

#define RECORDS 32
static char rec_name[RECORDS][64];
static uint64_t rec_key[RECORDS];
static uint32_t rec_life[RECORDS];
static uint8_t rec_data[RECORDS][4096];
static size_t rec_len[RECORDS];
static int rec_used[RECORDS];

static void note(const char* fmt, ...) {
    va_list ap;
    va_start(ap, fmt);
    int n = vsnprintf(notes + notes_len, sizeof(notes) - notes_len, fmt, ap);
    va_end(ap);
    if (n > 0 && notes_len + (size_t)n + 1 < sizeof(notes)) {
        notes_len += (size_t)n;
        notes[notes_len++] = '\n';
    }
}

static int32_t give(const uint8_t* data, size_t len, uint8_t* out, size_t cap) {
    if (len > cap) {
        memcpy(kept, data, len);
        kept_len = len;
        return (int32_t)len;
    }
    memcpy(out, data, len);
    return (int32_t)len;
}

static int find(uint64_t key, uint32_t life, const uint8_t* name, size_t name_len) {
    for (int i = 0; i < RECORDS; i++) {
        if (rec_used[i] && rec_key[i] == key && rec_life[i] == life && strlen(rec_name[i]) == name_len && memcmp(rec_name[i], name, name_len) == 0) {
            return i;
        }
    }
    return -1;
}

static int32_t h_log(void* h, uint64_t ctx, uint32_t level, const uint8_t* m, size_t n) { note("log %u %.*s", level, (int)n, m); return 0; }
static int32_t h_plugin_id(void* h, uint64_t ctx, uint8_t* out, size_t cap) { return give((const uint8_t*)"calcentials", 11, out, cap); }
static int32_t h_input(void* h, uint64_t ctx, uint8_t* out, size_t cap) { return give(input, input_len, out, cap); }
static uint8_t targets[4096];
static size_t targets_len;
static int32_t h_output(void* h, uint64_t ctx, const uint8_t* d, size_t n) {
    if (ctx >> 60 == 1) {
        if (n > sizeof(targets)) return -1;
        memcpy(targets, d, n); targets_len = n; return 0;
    }
    memcpy(output, d, n); output_len = n; note("output %zu", n); return 0;
}
static int32_t h_scratch(void* h, uint64_t ctx, uint64_t buffer, uint64_t off, uint32_t len, uint8_t* out, size_t cap) {
    if (buffer != 0x0800000100000000ull || off || len < targets_len) return -1;
    return give(targets, targets_len, out, cap);
}
static int32_t h_fire(void* h, uint64_t ctx, uint32_t ev, const uint8_t* data, size_t n) { note("fire %u", ev); return 0; }
static int32_t h_text_parse(void* h, uint64_t ctx, const uint8_t* m, size_t n, uint8_t* out, size_t cap) { note("text %.*s", (int)n, m); return give(m, n, out, cap); }
static int32_t h_player_send(void* h, uint64_t ctx, uint64_t p, const uint8_t* t, size_t n, uint32_t overlay) { note("send %llu %.*s", (unsigned long long)(p & 0xffffffffull), (int)n, t); return 0; }
static int32_t h_subscribe(void* h, uint64_t ctx, uint32_t ev, uint32_t prio, uint64_t* out) { note("subscribe %u %u", ev, prio); *out = next_handle++; return 0; }
static int32_t h_define(void* h, uint64_t ctx, const uint8_t* n, size_t nl, const uint8_t* s, size_t sl, uint32_t* out) { note("define %.*s", (int)nl, n); *out = 65536; return 0; }
static int32_t h_command_register(void* h, uint64_t ctx, const uint8_t* spec, size_t len, uint64_t* out) {
    note("command %zu", len);
    for (size_t i = 0; i < len && specs_len + 3 < sizeof(specs); i++) {
        specs_len += (size_t)snprintf(specs + specs_len, sizeof(specs) - specs_len, "%02x", spec[i]);
    }
    specs[specs_len++] = '\n';
    *out = next_handle++;
    return 0;
}
static int32_t h_reply(void* h, uint64_t ctx, const uint8_t* t, size_t n, uint32_t failure) { note("reply %u %.*s", failure, (int)n, t); return 0; }
static int32_t h_permission_register(void* h, uint64_t ctx, const uint8_t* n, size_t len, uint32_t to) { note("permission %.*s %u", (int)len, n, to); return 0; }
static int32_t h_data_read(void* h, uint64_t ctx, uint32_t owner, uint64_t key, uint32_t life, const uint8_t* name, size_t name_len, uint8_t* out, size_t cap) {
    if (!allow_persistence) { return CALCITE_V1_STATUS_MISSING_CAPABILITY; }
    uint32_t scope = (uint32_t)((ctx >> 56) & 15u);
    if (scope != 1u && scope != 2u) { return CALCITE_V1_STATUS_WRONG_SCOPE; }
    int i = find(key, life, name, name_len);
    if (i < 0) { return 0; }
    return give(rec_data[i], rec_len[i], out, cap);
}
static int32_t h_data_write(void* h, uint64_t ctx, uint32_t owner, uint64_t key, uint32_t life, const uint8_t* name, size_t name_len, const uint8_t* data, size_t len) {
    if (!allow_persistence) { return CALCITE_V1_STATUS_MISSING_CAPABILITY; }
    uint32_t scope = (uint32_t)((ctx >> 56) & 15u);
    if (scope != 1u && scope != 2u) { return CALCITE_V1_STATUS_WRONG_SCOPE; }
    if (len == 0 || data[0] != 10) { return CALCITE_V1_STATUS_BAD_LAYOUT; }
    int i = find(key, life, name, name_len);
    for (int j = 0; i < 0 && j < RECORDS; j++) {
        if (!rec_used[j]) { i = j; }
    }
    if (i < 0 || len > sizeof(rec_data[0]) || name_len >= sizeof(rec_name[0])) { return -1; }
    rec_used[i] = 1; rec_key[i] = key; rec_life[i] = life; rec_len[i] = len;
    memcpy(rec_name[i], name, name_len); rec_name[i][name_len] = 0;
    memcpy(rec_data[i], data, len);
    note("write %u %llu %u %.*s %zu", owner, (unsigned long long)(key & 0xffffffffull), life, (int)name_len, name, len);
    return 0;
}
static int32_t h_config_read(void* h, uint64_t ctx, uint8_t* out, size_t cap) { return give(config, config_len, out, cap); }
static int32_t h_config_default(void* h, uint64_t ctx, const uint8_t* t, size_t n) { memcpy(config, t, n); config_len = n; note("config %zu", n); return 0; }
static int32_t h_task(void* h, uint64_t ctx, uint32_t owner, uint64_t key, uint32_t delay, uint32_t period, uint32_t cb, const uint8_t* c, size_t cl, uint64_t* out) { note("task %u %u %u %u", owner, delay, period, cb); *out = next_handle++; return 0; }
static int32_t h_message(void* h, uint64_t ctx, uint32_t target, uint64_t key, uint32_t channel, const uint8_t* p, size_t n, uint32_t flags) { note("message %u %u %zu %u", target, channel, n, flags); return 0; }
static int32_t h_service(void* h, uint64_t ctx, const uint8_t* n, size_t nl, const uint8_t* v, size_t vl, uint64_t* out) { note("service %.*s %.*s", (int)nl, n, (int)vl, v); *out = nl == 12 ? 99 : 100; return 0; }
static int32_t h_registry(void* h, uint64_t ctx, uint32_t r, const uint8_t* n, size_t nl, const uint8_t* d, size_t dl, uint64_t* out) { note("registry %u %.*s", r, (int)nl, n); *out = next_handle++; return 0; }
static int32_t h_provider(void* h, uint64_t ctx, uint32_t p, const uint8_t* t, size_t tl, uint32_t mode, int32_t prio, uint64_t* out) { note("provider %u %.*s %u", p, (int)tl, t, mode); *out = tl == 16 ? 0x0f00000100000007ull : 0x0f00000100000008ull; return 0; }
static int32_t h_take(void* h, uint64_t ctx, uint8_t* out, size_t cap) {
    if (kept_len > cap) { return (int32_t)kept_len; }
    memcpy(out, kept, kept_len);
    int32_t n = (int32_t)kept_len;
    kept_len = 0;
    return n;
}

static int32_t h_player_name(void* h, uint64_t ctx, uint64_t p, uint8_t* out, size_t cap) {
    if ((p & 0xffull) == 2) { return give((const uint8_t*)"Alex", 4, out, cap); }
    return give((const uint8_t*)"Steve", 5, out, cap);
}
/* Steve is handle ...01 with UUID 1-1, Alex ...02 with UUID 2-2. Both stand in the overworld. */
static int32_t h_player_uuid(void* h, uint64_t ctx, uint64_t p, uint8_t* out, size_t cap) {
    uint8_t b[16];
    uint64_t id = p & 0xffull;
    memcpy(b, &id, 8);
    memcpy(b + 8, &id, 8);
    return give(b, 16, out, cap);
}
static int32_t h_player_location(void* h, uint64_t ctx, uint64_t p, uint8_t* out, size_t cap) {
    CalciteV1Location l = { 0x0300000100000001ull, 10.5, 64.0, -20.5, 135.0f, 0.0f };
    return give((const uint8_t*)&l, sizeof l, out, cap);
}
static int32_t h_world_name(void* h, uint64_t ctx, uint64_t w, uint8_t* out, size_t cap) { return give((const uint8_t*)"minecraft:overworld", 19, out, cap); }
static int32_t h_server_players(void* h, uint64_t ctx, uint8_t* out, size_t cap) {
    CalciteV1PlayerInfo ps[2];
    memset(ps, 0, sizeof ps);
    ps[0].player = 0x0100000100000001ull; ps[0].world = 0x0300000100000001ull; ps[0].uuid_most = 1; ps[0].uuid_least = 1;
    ps[0].x = 10.5; ps[0].y = 64.0; ps[0].z = -20.5; ps[0].ping_ms = 42; ps[0].name_len = 5; memcpy(ps[0].name, "Steve", 5);
    ps[1].player = 0x0100000100000002ull; ps[1].world = 0x0300000100000001ull; ps[1].uuid_most = 2; ps[1].uuid_least = 2;
    ps[1].x = 30.5; ps[1].y = 64.0; ps[1].z = -20.5; ps[1].ping_ms = 7; ps[1].name_len = 4; memcpy(ps[1].name, "Alex", 4);
    return give((const uint8_t*)ps, sizeof ps, out, cap);
}
static int32_t h_permission_check(void* h, uint64_t ctx, uint64_t p, const uint8_t* n, size_t len) { note("check %.*s", (int)len, n); return 1; }
static int32_t h_now(void* h, uint64_t ctx, int64_t* out) { *out = 1000000; return 0; }
static int32_t h_broadcast(void* h, uint64_t ctx, const uint8_t* t, size_t n, const uint8_t* perm, size_t pl) { note("broadcast %.*s", (int)n, t); return 0; }
static int32_t h_by_name(void* h, uint64_t ctx, const uint8_t* n, size_t len, uint64_t* out) {
    note("by_name %.*s", (int)len, n);
    if (len == 4 && memcmp(n, "Alex", 4) == 0) { *out = 0x0100000100000002ull; return 0; }
    if (len == 5 && memcmp(n, "Steve", 5) == 0) { *out = 0x0100000100000001ull; return 0; }
    return -9;
}
static int32_t h_online(void* h, uint64_t ctx, uint64_t p) { return 1; }
static int32_t h_event_cancelled(void* h, uint64_t ctx) { return 0; }
static int32_t h_event_cancel(void* h, uint64_t ctx, uint32_t cancelled) { note("cancel %u", cancelled); return 0; }
static int32_t h_console(void* h, uint64_t ctx, const uint8_t* l, size_t n) { note("console %.*s", (int)n, l); return 0; }

void test_host_bind(void) {
    table.abi_major = CALCITE_V1_ABI_MAJOR;
    table.abi_minor = CALCITE_V1_ABI_MINOR;
    table.struct_size = (uint32_t)sizeof(table);
    table.fn_count = CALCITE_V1_FN_COUNT;
    table.log = h_log;
    table.plugin_id = h_plugin_id;
    table.invocation_input = h_input;
    table.invocation_output = h_output;
    table.scratch_read = h_scratch;
    table.event_fire = h_fire;
    table.text_parse = h_text_parse;
    table.player_send = h_player_send;
    table.event_subscribe = h_subscribe;
    table.event_define = h_define;
    table.command_register = h_command_register;
    table.command_reply = h_reply;
    table.permission_register = h_permission_register;
    table.data_read = h_data_read;
    table.data_write = h_data_write;
    table.config_read = h_config_read;
    table.config_write_default = h_config_default;
    table.task_schedule = h_task;
    table.message_send = h_message;
    table.service_export = h_service;
    table.registry_register = h_registry;
    table.provider_claim = h_provider;
    table.take_result = h_take;
    table.player_name = h_player_name;
    table.permission_check = h_permission_check;
    table.server_now_millis = h_now;
    table.server_broadcast = h_broadcast;
    table.command_run_console = h_console;
    table.player_by_name = h_by_name;
    table.event_cancelled = h_event_cancelled;
    table.event_cancel = h_event_cancel;
    table.player_online = h_online;
    table.player_uuid = h_player_uuid;
    table.player_location = h_player_location;
    table.world_name = h_world_name;
    table.server_players = h_server_players;
    calcite_v1_bind(&table);
}

void test_host_persistence(int allow) { allow_persistence = allow; }
void test_host_input(const uint8_t* p, size_t n) { memcpy(input, p, n); input_len = n; }
size_t test_host_notes(uint8_t* out, size_t cap) { size_t n = notes_len < cap ? notes_len : cap; memcpy(out, notes, n); notes_len = 0; return n; }
size_t test_host_specs(uint8_t* out, size_t cap) { size_t n = specs_len < cap ? specs_len : cap; memcpy(out, specs, n); return n; }
size_t test_host_output(uint8_t* out, size_t cap) { size_t n = output_len < cap ? output_len : cap; memcpy(out, output, n); return n; }
