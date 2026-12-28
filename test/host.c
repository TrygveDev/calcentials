// A mock Calcite host for Calcentials's smoke test: it records each call the plugin makes as a note
// and answers with fixed values. Adapted from the mock host in Calcite's src/test/plugin_sdk.calx
// (MIT, Copyright (c) 2026 Aaen Studios).

#include "calcite_v1.h"
#include <stdarg.h>
#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

static CalciteHostV1 table;
/* The longest result the mock gives in two calls: a record as big as Calcite stores. */
#define MAX_KEPT 1048576
static char notes[1 << 16];
static size_t notes_len;
static uint8_t input[1 << 14];
static size_t input_len;
static uint8_t output[1 << 14];
static size_t output_len;
static uint8_t config[1 << 14];
static size_t config_len;
static uint8_t kept[MAX_KEPT];
static size_t kept_len;
static char specs[1 << 16];
static size_t specs_len;
static uint64_t next_handle = 0x1000000000000001ull;
static int allow_persistence = 1;

/* Stored records, in a hash table that grows, so a benchmark can hold a big server's data without
   the mock's own lookups showing up in the times. A removed record keeps its slot. */
struct record { char* name; size_t name_len; uint64_t key; uint32_t life; uint8_t* data; size_t len, cap; int used; };
static struct record* recs;
static size_t recs_cap, recs_count;
/* The most bytes Calcite stores in one record, `MAX_RECORD` in its src/plugin/storage.calx. */
#define MAX_RECORD 1048576

/* Benchmark the plugin without formatting the mock's trace. Count completed operations so
   a refused command cannot look like a faster teleport. */
static int bench_players, teleports, sent, config_reads, reads, writes, failed;
static size_t read_bytes, write_bytes;
void test_bench_start(int32_t players) {
    bench_players = players;
    teleports = sent = config_reads = reads = writes = failed = 0;
    read_bytes = write_bytes = 0;
}
int64_t test_bench_time(void) {
    struct timespec t;
    timespec_get(&t, TIME_UTC);
    return (int64_t)t.tv_sec * 1000000000 + t.tv_nsec;
}
int32_t test_bench_configs(void) { return config_reads; }
int32_t test_bench_reads(void) { return reads; }
int32_t test_bench_writes(void) { return writes; }
int64_t test_bench_bytes(void) { return (int64_t)(read_bytes + write_bytes); }
int32_t test_bench_failed(void) { return failed; }
/* Stores a global saved record as an older Calcentials left it. */
void test_host_seed(const uint8_t* name, size_t name_len, const uint8_t* data, size_t len);
void test_host_wipe(void);
int32_t test_bench_result(int32_t n, int32_t moves, int32_t messages) {
    return !failed && teleports == n * moves && sent == n * messages;
}

static void note(const char* fmt, ...) {
    if (bench_players) { return; }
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

static size_t slot_of(uint64_t key, uint32_t life, const uint8_t* name, size_t name_len) {
    uint64_t h = 0xcbf29ce484222325ull ^ key ^ ((uint64_t)life << 32);
    for (size_t i = 0; i < name_len; i++) { h = (h ^ name[i]) * 0x100000001b3ull; }
    size_t at = (size_t)(h ^ (h >> 29)) & (recs_cap - 1);
    while (recs[at].name) {
        struct record* r = &recs[at];
        if (r->key == key && r->life == life && r->name_len == name_len && memcmp(r->name, name, name_len) == 0) { return at; }
        at = (at + 1) & (recs_cap - 1);
    }
    return at;
}
static struct record* find(uint64_t key, uint32_t life, const uint8_t* name, size_t name_len) {
    if (!recs_cap) { return NULL; }
    struct record* r = &recs[slot_of(key, life, name, name_len)];
    return r->name && r->used ? r : NULL;
}
static void store(uint64_t key, uint32_t life, const uint8_t* name, size_t name_len, const uint8_t* data, size_t len) {
    if ((recs_count + 1) * 2 > recs_cap) {
        struct record* old = recs;
        size_t old_cap = recs_cap;
        recs_cap = old_cap ? old_cap * 2 : 1024;
        recs = calloc(recs_cap, sizeof *recs);
        for (size_t i = 0; i < old_cap; i++) {
            if (old[i].name) { recs[slot_of(old[i].key, old[i].life, (const uint8_t*)old[i].name, old[i].name_len)] = old[i]; }
        }
        free(old);
    }
    struct record* r = &recs[slot_of(key, life, name, name_len)];
    if (!r->name) {
        r->name = malloc(name_len + 1);
        memcpy(r->name, name, name_len); r->name[name_len] = 0;
        r->name_len = name_len; r->key = key; r->life = life;
        recs_count++;
    }
    if (len > r->cap) { r->cap = len * 2; r->data = realloc(r->data, r->cap); }
    memcpy(r->data, data, len);
    r->len = len;
    r->used = 1;
}

/* Text components as the plugin builds them, as one line of notes: `<color>` and `<bold>` before the
   text they style, `[text](action value | hover)` for what can be clicked, and "BAD COMPONENT" for
   NBT vanilla wouldn't read as one. Text from `h_text_parse` is markup, and shown as it is. */
static char shown[1 << 16];
static size_t shown_len;
static void show(const char* f, ...) {
    va_list a; va_start(a, f);
    int n = vsnprintf(shown + shown_len, sizeof shown - shown_len, f, a);
    va_end(a);
    if (n > 0) { shown_len += (size_t)n; }
    if (shown_len >= sizeof shown) { shown_len = sizeof shown - 1; }
}
struct nbt { const uint8_t* at; const uint8_t* end; int bad; };
struct span { const uint8_t* p; size_t n; };
static uint32_t nbt_int(struct nbt* r, int size) {
    uint32_t v = 0;
    if (r->end - r->at < size) { r->bad = 1; return 0; }
    for (int i = 0; i < size; i++) { v = v << 8 | *r->at++; }
    return v;
}
static struct span nbt_string(struct nbt* r) {
    struct span s = { r->at, nbt_int(r, 2) };
    s.p = r->at;
    if ((size_t)(r->end - r->at) < s.n) { r->bad = 1; s.n = 0; return s; }
    r->at += s.n;
    return s;
}
static int is(struct span s, const char* name) { return s.n == strlen(name) && memcmp(s.p, name, s.n) == 0; }
static void show_text(struct span s) {
    size_t lines = 0;
    while (lines < s.n && s.p[lines] == '\n') { lines++; }
    if (lines > 3) { show("(%zu line breaks)", lines); s.p += lines; s.n -= lines; }
    show("%.*s", (int)s.n, s.p);
}
/* Set when a link isn't a URL, which Calcite refuses with BAD_ARGUMENT. */
static int bad_link = 0;
static void show_component(struct nbt* r);
/* A click_event or hover_event: its action, and the one field beside it. */
static void show_event(struct nbt* r) {
    struct span action = { NULL, 0 }, value = { NULL, 0 };
    struct nbt hover = { NULL, NULL, 0 };
    for (;;) {
        uint32_t type = nbt_int(r, 1);
        if (r->bad || type == 0) { break; }
        struct span name = nbt_string(r);
        if (type == 8) {
            struct span v = nbt_string(r);
            if (is(name, "action")) { action = v; } else { value = v; }
        } else if (type == 10 && is(name, "value")) {
            size_t before = shown_len;
            hover = *r;
            show_component(r);
            shown_len = before;
        } else { r->bad = 1; return; }
    }
    if (is(action, "show_text") && hover.at) { show_component(&hover); return; }
    if (!action.n || !value.p) { r->bad = 1; return; }
    if (is(action, "open_url") && memchr(value.p, ' ', value.n)) { bad_link = 1; }
    show("%.*s %.*s", (int)action.n, action.p, (int)value.n, value.p);
}
static void show_component(struct nbt* r) {
    struct span text = { NULL, 0 }, color = { NULL, 0 };
    struct nbt click = { NULL, NULL, 0 }, hover = { NULL, NULL, 0 }, extra = { NULL, NULL, 0 };
    char flags[128] = "";
    size_t before = shown_len;
    for (;;) {
        uint32_t type = nbt_int(r, 1);
        if (r->bad || type == 0) { break; }
        struct span name = nbt_string(r);
        if (type == 8 && is(name, "text")) { text = nbt_string(r); }
        else if (type == 8 && is(name, "color")) { color = nbt_string(r); }
        else if (type == 1 && name.n < 20) {
            if (nbt_int(r, 1)) { strcat(flags, "<"); strncat(flags, (const char*)name.p, name.n); strcat(flags, ">"); }
        }
        else if (type == 10 && is(name, "click_event")) { click = *r; show_event(r); }
        else if (type == 10 && is(name, "hover_event")) { hover = *r; show_event(r); }
        else if (type == 9 && is(name, "extra")) {
            extra = *r;
            uint32_t kind = nbt_int(r, 1), n = nbt_int(r, 4);
            if (kind != 10) { r->bad = 1; }
            for (uint32_t i = 0; i < n && !r->bad; i++) { show_component(r); }
        }
        else { r->bad = 1; }
    }
    shown_len = before;
    if (r->bad || !text.p) { r->bad = 1; return; }
    if (color.n) { show("<%.*s>", (int)color.n, color.p); }
    show("%s", flags);
    if (click.at || hover.at) { show("["); }
    show_text(text);
    if (click.at || hover.at) {
        show("](");
        if (click.at) { show_event(&click); }
        if (hover.at) {
            size_t from = shown_len;
            show(" | ");
            show_event(&hover);
            for (size_t i = from; i < shown_len; i++) { if (shown[i] == '\n') { shown[i] = '/'; } }
        }
        show(")");
    }
    if (extra.at) {
        nbt_int(&extra, 1);
        uint32_t n = nbt_int(&extra, 4);
        for (uint32_t i = 0; i < n; i++) { show_component(&extra); }
    }
}
/* What a text the plugin sent says. */
static const char* said(const uint8_t* t, size_t n) {
    shown_len = 0;
    shown[0] = 0;
    bad_link = 0;
    /* A benchmark times the plugin, not this. */
    if (bench_players) { return shown; }
    /* Markup can start with a line break, which is also the first byte of a component. */
    int markup = n > 2 && t[1] == 10 && t[2] == 10;
    if (markup) {
        struct span s = { t, n };
        show_text(s);
    } else if (n && t[0] == 10) {
        struct nbt r = { t + 1, t + n, 0 };
        show_component(&r);
        if (r.bad || r.at != r.end) { shown_len = 0; show("BAD COMPONENT"); }
    } else if (n >= 3 && t[0] == 8) {
        struct nbt r = { t + 1, t + n, 0 };
        show_text(nbt_string(&r));
        if (r.bad || r.at != r.end) { shown_len = 0; show("BAD COMPONENT"); }
    } else {
        show("%.*s", (int)n, t);
    }
    return shown;
}

/* Reads past one NBT value of kind `type`. */
static void nbt_skip(struct nbt* r, uint32_t type) {
    static const int sizes[] = { 0, 1, 2, 4, 8, 4, 8 };
    if (type >= 1 && type <= 6) { nbt_int(r, sizes[type]); return; }
    if (type == 8) { nbt_string(r); return; }
    if (type == 9) {
        uint32_t kind = nbt_int(r, 1), n = nbt_int(r, 4);
        for (uint32_t i = 0; i < n && !r->bad; i++) { nbt_skip(r, kind); }
        return;
    }
    if (type != 10) { r->bad = 1; return; }
    for (;;) {
        uint32_t t = nbt_int(r, 1);
        if (r->bad || t == 0) { return; }
        nbt_string(r);
        nbt_skip(r, t);
    }
}
/* What an item in a menu looks like: its ID, its name, the lines under it, and its other components. */
static const char* said_item(const uint8_t* d, size_t n) {
    struct nbt r = { d + 1, d + n, 0 };
    shown_len = 0;
    shown[0] = 0;
    if (!n || d[0] != 10) { show("BAD ITEM"); return shown; }
    for (;;) {
        uint32_t type = nbt_int(&r, 1);
        if (r.bad || type == 0) { break; }
        struct span name = nbt_string(&r);
        if (type == 8) { show_text(nbt_string(&r)); }
        else if (type == 3) { show(" x%u", nbt_int(&r, 4)); }
        else if (type == 10 && is(name, "components")) {
            for (;;) {
                uint32_t t = nbt_int(&r, 1);
                if (r.bad || t == 0) { break; }
                struct span part = nbt_string(&r);
                if (t == 10 && is(part, "minecraft:custom_name")) { show(" \""); show_component(&r); show("\""); }
                else if (t == 9 && is(part, "minecraft:lore")) {
                    uint32_t kind = nbt_int(&r, 1), lines = nbt_int(&r, 4);
                    if (kind != 10) { r.bad = 1; }
                    for (uint32_t i = 0; i < lines && !r.bad; i++) { show(i ? " / " : " lore "); show_component(&r); }
                }
                else { if (!is(part, "minecraft:tooltip_display")) { show(" +%.*s", (int)part.n, part.p); } nbt_skip(&r, t); }
            }
        }
        else { nbt_skip(&r, type); }
    }
    if (r.bad || r.at != r.end) { show(" BAD ITEM"); }
    return shown;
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
static int32_t h_fire(void* h, uint64_t ctx, uint32_t ev, const uint8_t* data, size_t n, uint8_t* out, size_t cap) { note("fire %u", ev); return 0; }
static int32_t h_text_parse(void* h, uint64_t ctx, const uint8_t* m, size_t n, uint8_t* out, size_t cap) {
    struct span text = { m, n };
    shown_len = 0;
    shown[0] = 0;
    if (!bench_players) { show_text(text); }
    note(memchr(m, 1, n) ? "text WITH AN UNBUILT CLICK %s" : "text %s", shown);
    return give(m, n, out, cap);
}
static int32_t h_player_send(void* h, uint64_t ctx, uint64_t p, const uint8_t* t, size_t n, uint32_t overlay) {
    note(overlay ? "hotbar %llu %s" : "send %llu %s", (unsigned long long)(p & 0xffffffffull), said(t, n));
    return bad_link ? CALCITE_V1_STATUS_BAD_ARGUMENT : 0;
}
static int32_t h_subscribe(void* h, uint64_t ctx, uint32_t ev, uint32_t prio, uint64_t* out) { note("subscribe %u %u", ev, prio); *out = next_handle++; return 0; }
static int32_t h_define(void* h, uint64_t ctx, const uint8_t* n, size_t nl, const uint8_t* s, size_t sl, uint32_t* out) { note("define %.*s", (int)nl, n); *out = 65536; return 0; }
static int32_t h_command_register(void* h, uint64_t ctx, const uint8_t* spec, size_t len, uint64_t* out) {
    note("command %zu", len);
    for (size_t i = 0; i < len && specs_len + 3 < sizeof(specs); i++) {
        specs_len += (size_t)snprintf(specs + specs_len, sizeof(specs) - specs_len, "%02x", spec[i]);
    }
    if (specs_len < sizeof(specs)) { specs[specs_len++] = '\n'; }
    *out = next_handle++;
    return 0;
}
static int32_t h_reply(void* h, uint64_t ctx, const uint8_t* t, size_t n, uint32_t failure) {
    note("reply %u %s", failure, said(t, n));
    if (bad_link) { return CALCITE_V1_STATUS_BAD_ARGUMENT; }
    failed += failure;
    return 0;
}
static int32_t h_permission_register(void* h, uint64_t ctx, const uint8_t* n, size_t len, uint32_t to) { note("permission %.*s %u", (int)len, n, to); return 0; }
static int32_t h_data_read(void* h, uint64_t ctx, uint32_t owner, uint64_t key, uint32_t life, const uint8_t* name, size_t name_len, uint8_t* out, size_t cap) {
    reads++;
    if (!allow_persistence) { return CALCITE_V1_STATUS_MISSING_CAPABILITY; }
    uint32_t scope = (uint32_t)((ctx >> 56) & 15u);
    if (scope != 1u && scope != 2u) { return CALCITE_V1_STATUS_WRONG_SCOPE; }
    struct record* r = find(key, life, name, name_len);
    if (!r) { return 0; }
    read_bytes += r->len;
    return give(r->data, r->len, out, cap);
}
static int32_t h_data_write(void* h, uint64_t ctx, uint32_t owner, uint64_t key, uint32_t life, const uint8_t* name, size_t name_len, const uint8_t* data, size_t len) {
    if (!allow_persistence) { return CALCITE_V1_STATUS_MISSING_CAPABILITY; }
    uint32_t scope = (uint32_t)((ctx >> 56) & 15u);
    if (scope != 1u && scope != 2u) { return CALCITE_V1_STATUS_WRONG_SCOPE; }
    writes++;
    if (len == 0 || data[0] != 10) { return CALCITE_V1_STATUS_BAD_LAYOUT; }
    if (name_len == 0 || name_len > 256 || len > MAX_RECORD) { failed = 1; return CALCITE_V1_STATUS_BAD_ARGUMENT; }
    store(key, life, name, name_len, data, len);
    write_bytes += len;
    note("write %u %llu %u %.*s %zu", owner, (unsigned long long)(key & 0xffffffffull), life, (int)name_len, name, len);
    return 0;
}
static int32_t h_data_remove(void* h, uint64_t ctx, uint32_t owner, uint64_t key, uint32_t life, const uint8_t* name, size_t name_len) {
    struct record* r = find(key, life, name, name_len);
    if (r) { r->used = 0; }
    note("remove %llu %u %.*s", (unsigned long long)(key & 0xffffffffull), life, (int)name_len, name);
    return 0;
}
static int32_t h_config_read(void* h, uint64_t ctx, uint8_t* out, size_t cap) { config_reads++; return give(config, config_len, out, cap); }
static int32_t h_config_default(void* h, uint64_t ctx, const uint8_t* t, size_t n) { memcpy(config, t, n); config_len = n; note("config %zu", n); return 0; }
/* The last task scheduled is kept, so the runner can run it as its time comes. */
static uint8_t task_captures[4096];
static size_t task_len;
static uint32_t task_cb;
static int task_kept;
static uint32_t task_delay;
uint32_t test_host_task_delay(void) { return task_delay; }
static int32_t h_task(void* h, uint64_t ctx, uint32_t owner, uint64_t key, uint32_t delay, uint32_t period, uint32_t cb, const uint8_t* c, size_t cl, uint64_t* out) {
    note("task %u %u %u %u", owner, delay, period, cb);
    if (cl <= sizeof task_captures) {
        memcpy(task_captures, c, cl);
        task_len = cl;
        task_delay = delay;
        task_cb = cb;
        task_kept = 1;
    }
    *out = next_handle++;
    return 0;
}
/* Messages are only noted, unless the test asks the host to keep them for delivery. */
#define MSGS 16
static struct { uint32_t target, channel; uint8_t body[4096]; size_t len; } msgs[MSGS];
static int msgs_count, msgs_keep;
static int32_t h_message(void* h, uint64_t ctx, uint32_t target, uint64_t key, uint32_t channel, const uint8_t* p, size_t n, uint32_t flags) {
    if (bench_players == 101 && key != 0x0100000100000002ull + (uint64_t)(sent % 100)) { failed = 1; }
    sent++;
    note("message %u %u %zu %u", target, channel, n, flags);
    if (msgs_keep && msgs_count < MSGS && n <= sizeof msgs[0].body) {
        msgs[msgs_count].target = target;
        msgs[msgs_count].channel = channel;
        memcpy(msgs[msgs_count].body, p, n);
        msgs[msgs_count].len = n;
        msgs_count++;
    }
    return 0;
}
static int32_t h_service(void* h, uint64_t ctx, const uint8_t* n, size_t nl, const uint8_t* v, size_t vl, uint64_t* out) { note("service %.*s %.*s", (int)nl, n, (int)vl, v); *out = nl == 12 ? 99 : nl == 22 ? 101 : 100; return 0; }
static int32_t h_registry(void* h, uint64_t ctx, uint32_t r, const uint8_t* n, size_t nl, const uint8_t* d, size_t dl, uint64_t* out) { note("registry %u %.*s", r, (int)nl, n); *out = next_handle++; return 0; }
static int32_t h_provider(void* h, uint64_t ctx, uint32_t p, const uint8_t* t, size_t tl, uint32_t mode, int32_t prio, uint64_t* out) { note("provider %u %.*s %u", p, (int)tl, t, mode); *out = tl == 16 ? 0x0f00000100000007ull : 0x0f00000100000008ull; return 0; }
static int32_t h_take(void* h, uint64_t ctx, uint8_t* out, size_t cap) {
    if (kept_len > cap) { return (int32_t)kept_len; }
    memcpy(out, kept, kept_len);
    int32_t n = (int32_t)kept_len;
    kept_len = 0;
    return n;
}

static int languages = 0;
void test_host_languages(int mode) { languages = mode; }
static int32_t h_player_locale(void* h, uint64_t ctx, uint64_t p, uint8_t* out, size_t cap) {
    if ((ctx >> 56) != 1) { return CALCITE_V1_STATUS_WRONG_SCOPE; }
    if (!languages) { return CALCITE_V1_STATUS_UNSUPPORTED; }
    const char* tag = "de_de";
    if ((p & 0xffull) == 1) { tag = languages == 1 ? "es_MX" : "ZH-cn"; }
    if ((p & 0xffull) == 2) { tag = languages == 1 ? "pt-BR" : "ja_jp"; }
    return give((const uint8_t*)tag, strlen(tag), out, cap);
}
static int32_t h_player_name(void* h, uint64_t ctx, uint64_t p, uint8_t* out, size_t cap) {
    if ((p & 0xffull) == 2) { return give((const uint8_t*)"Alex", 4, out, cap); }
    if ((p & 0xffull) == 3) { return give((const uint8_t*)"Newbie", 6, out, cap); }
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
/* With `follow` on, a teleport moves the player, and player_location says where it sent them. */
static int follow = 0;
static CalciteV1Location moved[4];
static int moved_set[4];
static int32_t h_player_location(void* h, uint64_t ctx, uint64_t p, uint8_t* out, size_t cap) {
    /* In the benchmark, start every trip somewhere new so /back has to be saved. */
    if (bench_players && follow && moved_set[p & 3]) {
        CalciteV1Location here = moved[p & 3];
        here.x += (double)(teleports % 100 + 1);
        return give((const uint8_t*)&here, sizeof here, out, cap);
    }
    if (follow && moved_set[p & 3]) { return give((const uint8_t*)&moved[p & 3], sizeof moved[0], out, cap); }
    /* Where the player list has them: Alex stands 20 blocks east of the others. */
    CalciteV1Location l = { 0x0300000100000001ull, (p & 0xffull) == 2 ? 30.5 : 10.5, 64.0, -20.5, 135.0f, 0.0f };
    return give((const uint8_t*)&l, sizeof l, out, cap);
}
static int32_t h_world_name(void* h, uint64_t ctx, uint64_t w, uint8_t* out, size_t cap) { return give((const uint8_t*)"minecraft:overworld", 19, out, cap); }
static int steve_away;
static int32_t h_server_players(void* h, uint64_t ctx, uint8_t* out, size_t cap) {
    CalciteV1PlayerInfo ps[101];
    size_t count = bench_players > 101 ? 101 : bench_players > 2 ? (size_t)bench_players : 2;
    memset(ps, 0, count * sizeof *ps);
    ps[0].player = 0x0100000100000001ull; ps[0].world = 0x0300000100000001ull; ps[0].uuid_most = 1; ps[0].uuid_least = 1;
    ps[0].x = 10.5; ps[0].y = 64.0; ps[0].z = -20.5; ps[0].ping_ms = 42; ps[0].name_len = 5; memcpy(ps[0].name, "Steve", 5);
    ps[1].player = 0x0100000100000002ull; ps[1].world = 0x0300000100000001ull; ps[1].uuid_most = 2; ps[1].uuid_least = 2;
    ps[1].x = 30.5; ps[1].y = 64.0; ps[1].z = -20.5; ps[1].ping_ms = 7; ps[1].name_len = 4; memcpy(ps[1].name, "Alex", 4);
    for (size_t i = 2; i < count; i++) {
        ps[i] = ps[1];
        ps[i].player = ps[0].player + i;
        ps[i].uuid_least = i + 1;
    }
    if (steve_away) { return give((const uint8_t*)(ps + 1), (count - 1) * sizeof *ps, out, cap); }
    return give((const uint8_t*)ps, count * sizeof *ps, out, cap);
}
/* Everyone has every node but calcentials.jail.exempt, calcentials.teleport.bypass and
   calcentials.afk.kickexempt, so the test can jail players, apply teleport cooldowns and kick AFK
   players, and Alex has no `.others` node, so he can only use commands on himself, nor
   calcentials.chat.bypass, so /mutechat and the chat cooldown stop him, nor any that lets him set
   more homes but calcentials.sethome.multiple.vip. */
static int32_t h_permission_check(void* h, uint64_t ctx, uint64_t p, const uint8_t* n, size_t len) {
    note("check %.*s", (int)len, n);
    static const char bypass[] = "calcentials.teleport.bypass";
    if (len == sizeof bypass - 1 && memcmp(n, bypass, len) == 0) { return 0; }
    static const char kickexempt[] = "calcentials.afk.kickexempt";
    if (len == sizeof kickexempt - 1 && memcmp(n, kickexempt, len) == 0) { return 0; }
    if ((p & 0xffull) == 2 && len > 7 && memcmp(n + len - 7, ".others", 7) == 0) { return 0; }
    static const char unlimited[] = "calcentials.sethome.unlimited", staff[] = "calcentials.sethome.multiple.staff";
    if ((p & 0xffull) == 2 && ((len == sizeof unlimited - 1 && memcmp(n, unlimited, len) == 0) || (len == sizeof staff - 1 && memcmp(n, staff, len) == 0))) { return 0; }
    static const char chatbypass[] = "calcentials.chat.bypass";
    if ((p & 0xffull) == 2 && len == sizeof chatbypass - 1 && memcmp(n, chatbypass, len) == 0) { return 0; }
    return !(len == 23 && memcmp(n, "calcentials.jail.exempt", 23) == 0);
}
static int64_t now_ms = 1000000;
static int32_t h_now(void* h, uint64_t ctx, int64_t* out) { *out = now_ms; return 0; }
/* Calcite's live server doesn't broadcast for plugins yet: the runner can turn it off the same way. */
static int no_broadcast = 0;
static int32_t h_broadcast(void* h, uint64_t ctx, const uint8_t* t, size_t n, const uint8_t* perm, size_t pl) {
    if (no_broadcast) { return -4; }
    if (pl) { note("broadcast to %.*s: %s", (int)pl, perm, said(t, n)); } else { note("broadcast %s", said(t, n)); }
    return bad_link ? CALCITE_V1_STATUS_BAD_ARGUMENT : 0;
}
/* Names match in any case, as in Calcite. */
static int same_name(const uint8_t* n, size_t len, const char* name) {
    if (len != strlen(name)) { return 0; }
    for (size_t i = 0; i < len; i++) {
        if (tolower(n[i]) != tolower((unsigned char)name[i])) { return 0; }
    }
    return 1;
}
static int32_t h_by_name(void* h, uint64_t ctx, const uint8_t* n, size_t len, uint64_t* out) {
    note("by_name %.*s", (int)len, n);
    if (same_name(n, len, "Alex")) { *out = 0x0100000100000002ull; return 0; }
    if (same_name(n, len, "Steve")) { *out = 0x0100000100000001ull; return 0; }
    if (same_name(n, len, "Newbie")) { *out = 0x0100000100000003ull; return 0; }
    return -9;
}
static int32_t h_online(void* h, uint64_t ctx, uint64_t p) { return 1; }
/* Everyone plays survival, with vanilla's abilities until the plugin changes them. */
static int32_t h_game_mode(void* h, uint64_t ctx, uint64_t p, uint32_t* out) { *out = 0; return 0; }
static struct { uint32_t flags; float fly, walk; } abilities = { 0, 0.05f, 0.1f };
static int32_t h_abilities(void* h, uint64_t ctx, uint64_t p, uint8_t* out, size_t cap) { return give((const uint8_t*)&abilities, 12, out, cap); }
static int32_t h_set_abilities(void* h, uint64_t ctx, uint64_t p, const uint8_t* a, size_t n) {
    if (n != 12) { return -5; }
    memcpy(&abilities, a, 12);
    note("abilities %u %.3f %.3f", abilities.flags, abilities.fly, abilities.walk);
    return 0;
}
/* Whether another plugin cancelled the event first. */
static int cancelled_before = 0;
static int32_t h_event_cancelled(void* h, uint64_t ctx) { return cancelled_before; }
static int32_t h_event_cancel(void* h, uint64_t ctx, uint32_t cancelled) { note("cancel %u", cancelled); return 0; }
/* Calcite's live server can't run console commands for plugins yet: the runner can turn it off too. */
static int no_console = 0;
static int32_t h_console(void* h, uint64_t ctx, const uint8_t* l, size_t n) {
    if (no_console) { return CALCITE_V1_STATUS_UNSUPPORTED; }
    note("console %.*s", (int)n, l);
    return 0;
}
/* Heals as Calcite does, up to the player's maximum, which the mock doesn't track. */
static int32_t h_player_heal(void* h, uint64_t ctx, uint64_t p, float amount) {
    if (!(amount >= 0.0f)) { return CALCITE_V1_STATUS_BAD_ARGUMENT; }
    note("heal %llu %.1f", (unsigned long long)(p & 0xffffffffull), amount);
    return 0;
}
/* Hunger works unless the runner turns it off, as on a host from before player_set_food. */
static int no_food = 0;
static int32_t h_player_set_food(void* h, uint64_t ctx, uint64_t p, int32_t food, float saturation) {
    if (no_food) { return CALCITE_V1_STATUS_UNSUPPORTED; }
    if (food < 0 || food > 20 || !(saturation >= 0.0f) || saturation > (float)food) { return CALCITE_V1_STATUS_BAD_ARGUMENT; }
    note("food %llu %d %.1f", (unsigned long long)(p & 0xffffffffull), food, saturation);
    return 0;
}
/* The hotbar slot Steve holds, or -1 for a host from before player_selected_slot. */
static int32_t selected = -1;
static int32_t h_player_selected_slot(void* h, uint64_t ctx, uint64_t p, uint32_t* out) {
    if (selected < 0) { return CALCITE_V1_STATUS_UNSUPPORTED; }
    *out = (uint32_t)selected;
    return 0;
}
static int32_t h_teleport(void* h, uint64_t ctx, uint64_t p, const uint8_t* to, size_t n) {
    CalciteV1Location l;
    if (n != sizeof l) { return -4; }
    memcpy(&l, to, sizeof l);
    teleports++;
    note("teleport %llu %.2f %.2f %.2f", (unsigned long long)(p & 0xffffffffull), l.x, l.y, l.z);
    if (follow) { moved[p & 3] = l; moved_set[p & 3] = 1; }
    return 0;
}
/* Prefixes work unless the runner turns them off, as on a host that didn't grant `virtual`. */
static int no_prefix = 0;
static int32_t h_set_prefix(void* h, uint64_t ctx, uint64_t p, const uint8_t* t, size_t n) {
    if (no_prefix) { return CALCITE_V1_STATUS_MISSING_CAPABILITY; }
    note("prefix %llu %.*s", (unsigned long long)(p & 0xffffffffull), (int)n, t);
    return 0;
}
/* Prefix layers work unless the runner turns them off, as on a host from before them. */
static int no_layer = 0;
static int32_t h_set_prefix_layer(void* h, uint64_t ctx, uint64_t p, const uint8_t* t, size_t n) {
    if (no_prefix) { return CALCITE_V1_STATUS_MISSING_CAPABILITY; }
    if (no_layer) { return CALCITE_V1_STATUS_UNSUPPORTED; }
    note("prefix_layer %llu %.*s", (unsigned long long)(p & 0xffffffffull), (int)n, t);
    return 0;
}
/* An older Calcite can't keep a chat message from some players. */
static int no_exclude = 0;
/* Another plugin's prefix for Steve, as Calcite gives it: a red `[Admin]` and a space. */
static int32_t h_player_prefix(void* h, uint64_t ctx, uint64_t p, uint8_t* out, size_t cap) {
    static const uint8_t prefix[] = "\x0a\x08\x00\x04text\x00\x00\x09\x00\x05" "extra\x0a\x00\x00\x00\x02"
        "\x08\x00\x04text\x00\x07[Admin]\x08\x00\x05" "color\x00\x03red\x01\x00\x04" "bold\x01\x00" "\x08\x00\x04text\x00\x01 \x00";
    static const uint8_t none[] = "\x08\x00\x00";
    return (p & 0xff) == 1 ? give(prefix, sizeof prefix, out, cap) : give(none, 3, out, cap);
}
static int32_t h_player_play_sound(void* h, uint64_t ctx, uint64_t p, uint64_t sound, const uint8_t* at, size_t len, float volume, float pitch) {
    note("sound %llu", (unsigned long long)(p & 0xffffffffull));
    return 0;
}
static int32_t h_set_field(void* h, uint64_t ctx, const uint8_t* f, size_t fl, const uint8_t* v, size_t vl) {
    if (no_exclude && fl == 19 && memcmp(f, "excluded_recipients", 19) == 0) { return -1; }
    note("set_field %.*s %zu", (int)fl, f, vl);
    return 0;
}
/* The world is air but for a wall of stone (state 1) at x <= 0, up to y 70, and a floor of stone
   at the bottom, up to y -60. The runner can simulate a column in another region
   (tops 1) or an unloaded chunk in the player's region (tops 4). */
static int tops = 0;
/* The world goes from y -64 to 319. Calcite reads blocks outside it as void air (state 3). */
static uint32_t state_at(int32_t x, int32_t y, int32_t z) {
    if (y < -64 || y > 319) { return 3u; }
    return (x <= 0 && y <= 70) || y <= -60 ? 1u : 0u;
}
static int32_t h_block_get(void* h, uint64_t ctx, uint64_t w, const uint8_t* pos, size_t n, uint32_t* out) {
    CalciteV1BlockPos b;
    if (n != sizeof b) { return -4; }
    memcpy(&b, pos, sizeof b);
    *out = state_at(b.x, b.y, b.z);
    return 0;
}
/* A box of at most 4,096 blocks, in Y, then Z, then X order, as little-endian states. */
static int32_t h_blocks_read(void* h, uint64_t ctx, uint64_t w, const uint8_t* box, size_t n, uint8_t* out, size_t cap) {
    CalciteV1BlockBox b;
    if (n != sizeof b) { return -4; }
    memcpy(&b, box, sizeof b);
    if (b.min_x > b.max_x || b.min_y > b.max_y || b.min_z > b.max_z) { return CALCITE_V1_STATUS_BAD_ARGUMENT; }
    int64_t count = (int64_t)(b.max_x - b.min_x + 1) * (b.max_y - b.min_y + 1) * (b.max_z - b.min_z + 1);
    if (count > 4096) { return CALCITE_V1_STATUS_BAD_ARGUMENT; }
    note("blocks_read %d %d %d to %d %d %d", b.min_x, b.min_y, b.min_z, b.max_x, b.max_y, b.max_z);
    static uint8_t states[4096 * 4];
    size_t at = 0;
    for (int32_t y = b.min_y; y <= b.max_y; y++) {
        for (int32_t z = b.min_z; z <= b.max_z; z++) {
            for (int32_t x = b.min_x; x <= b.max_x; x++) {
                uint32_t s = state_at(x, y, z);
                states[at++] = (uint8_t)s; states[at++] = (uint8_t)(s >> 8); states[at++] = (uint8_t)(s >> 16); states[at++] = (uint8_t)(s >> 24);
            }
        }
    }
    return give(states, at, out, cap);
}
static int32_t h_world_top_y(void* h, uint64_t ctx, uint64_t w, int32_t x, int32_t z, uint32_t heightmap, int32_t* out) {
    note("top %d %d", x, z);
    if (tops == 1) { return CALCITE_V1_STATUS_OUT_OF_REGION; }
    if (tops == 4) { return CALCITE_V1_STATUS_NOT_FOUND; }
    *out = x <= 0 ? 71 : -59;
    return 0;
}
static int32_t h_block_state_name(void* h, uint64_t ctx, uint32_t state, uint8_t* out, size_t cap) {
    if (state == 1) { return give((const uint8_t*)"minecraft:stone", 15, out, cap); }
    if (state == 2) { return give((const uint8_t*)"minecraft:water", 15, out, cap); }
    if (state == 3) { return give((const uint8_t*)"minecraft:void_air", 18, out, cap); }
    if (state == 4) { return give((const uint8_t*)"minecraft:fire", 14, out, cap); }
    if (state == 5) { return give((const uint8_t*)"minecraft:powder_snow", 21, out, cap); }
    return give((const uint8_t*)"minecraft:air", 13, out, cap);
}
/* Calcite's terrain reads, which see a full chunk in any region and never load one. Off unless the
   runner turns them on (`terrain` 1), as on a host from before them, or on with as many chunks
   loading as Calcite allows (`terrain` 2). Until the runner says the chunks are full
   (`terrain_full` 1), they're `pending`. Mode 2 puts water on top, 3 puts fire at the feet, 4 blocks the
   head, 5 puts powder snow on top and 6 makes only the requested column full of water.
   Mode 7 simulates a chunk that becomes unavailable between height and block reads. */
static int terrain = 0;
static int terrain_full = 0;
static int32_t requested_x, requested_z;
static int32_t h_terrain_top_y(void* h, uint64_t ctx, uint64_t w, int32_t x, int32_t z, uint32_t heightmap, int32_t* out) {
    if (!terrain) { return CALCITE_V1_STATUS_UNSUPPORTED; }
    note("terrain_top %d %d", x, z);
    if (!terrain_full || (terrain_full == 6 && (x != requested_x || z != requested_z))) { return CALCITE_V1_STATUS_PENDING; }
    *out = x <= 0 ? 71 : -59;
    return 0;
}
static int32_t h_terrain_block_get(void* h, uint64_t ctx, uint64_t w, const uint8_t* pos, size_t n, uint32_t* out) {
    CalciteV1BlockPos b;
    if (!terrain) { return CALCITE_V1_STATUS_UNSUPPORTED; }
    if (n != sizeof b) { return -4; }
    memcpy(&b, pos, sizeof b);
    if (!terrain_full || terrain_full == 7) { return CALCITE_V1_STATUS_PENDING; }
    if (b.y < -64 || b.y > 319) { return CALCITE_V1_STATUS_BAD_ARGUMENT; }
    int32_t ground = b.x <= 0 ? 70 : -60;
    *out = state_at(b.x, b.y, b.z);
    if ((terrain_full == 2 || terrain_full == 6) && b.y == ground) { *out = 2u; }
    if (terrain_full == 3 && b.y == ground + 1) { *out = 4u; }
    if (terrain_full == 4 && b.y == ground + 2) { *out = 1u; }
    if (terrain_full == 5 && b.y == ground) { *out = 5u; }
    note("terrain_block %d %d %d state %u", b.x, b.y, b.z, *out);
    return 0;
}
static int32_t h_terrain_request(void* h, uint64_t ctx, uint64_t w, int32_t x, int32_t z) {
    if (!terrain) { return CALCITE_V1_STATUS_UNSUPPORTED; }
    if (terrain == 2) { return CALCITE_V1_STATUS_BUDGET_EXCEEDED; }
    requested_x = x;
    requested_z = z;
    note("terrain_request %d %d", x, z);
    return 0;
}
/* Calcite's ban list, which holds one ban here. Off unless the runner turns it on, as on a host from
   before plugin bans or one that didn't grant `moderation`. */
static int bans = 0;
static int ban_set = 0;
static uint8_t ban_uuid[16];
static int64_t ban_expires;
static char ban_name[32];
static char ban_reason[256];
static int32_t h_ban_create(void* h, uint64_t ctx, const uint8_t* uuid, size_t ul, const uint8_t* name, size_t nl, int64_t expires, const uint8_t* reason, size_t rl) {
    if (!bans) { return CALCITE_V1_STATUS_UNSUPPORTED; }
    if (ul != 16 || nl == 0 || nl >= sizeof ban_name || rl >= sizeof ban_reason || expires < 0) { return CALCITE_V1_STATUS_BAD_ARGUMENT; }
    if (ban_set && memcmp(ban_uuid, uuid, 16) == 0) { return CALCITE_V1_STATUS_CONFLICT; }
    memcpy(ban_uuid, uuid, 16);
    memcpy(ban_name, name, nl); ban_name[nl] = 0;
    memcpy(ban_reason, reason, rl); ban_reason[rl] = 0;
    ban_expires = expires;
    ban_set = 1;
    note("ban %u %s %lld %s", (unsigned)uuid[0], ban_name, (long long)expires, ban_reason);
    return 0;
}
static void put_be64(uint8_t* buf, size_t* at, int64_t v) { for (int i = 7; i >= 0; i--) { buf[(*at)++] = (uint8_t)((uint64_t)v >> (8 * i)); } }
static void put_str(uint8_t* buf, size_t* at, const char* s);
static int32_t h_ban_read(void* h, uint64_t ctx, const uint8_t* uuid, size_t ul, uint8_t* out, size_t cap) {
    if (!bans) { return CALCITE_V1_STATUS_UNSUPPORTED; }
    if (ul != 16) { return CALCITE_V1_STATUS_BAD_ARGUMENT; }
    if (!ban_set || memcmp(ban_uuid, uuid, 16) != 0) { return CALCITE_V1_STATUS_NOT_FOUND; }
    static uint8_t nbt[512];
    size_t at = 0;
    nbt[at++] = 10;
    nbt[at++] = 8; put_str(nbt, &at, "entry"); put_str(nbt, &at, "1:ban:0");
    nbt[at++] = 8; put_str(nbt, &at, "name"); put_str(nbt, &at, ban_name);
    nbt[at++] = 8; put_str(nbt, &at, "source"); put_str(nbt, &at, "calcentials");
    nbt[at++] = 4; put_str(nbt, &at, "created"); put_be64(nbt, &at, 1000000);
    if (ban_expires != 0) { nbt[at++] = 4; put_str(nbt, &at, "expires"); put_be64(nbt, &at, ban_expires); }
    if (ban_reason[0]) { nbt[at++] = 8; put_str(nbt, &at, "reason"); put_str(nbt, &at, ban_reason); }
    nbt[at++] = 0;
    return give(nbt, at, out, cap);
}
/* The plugin's random stream: splitmix64 from a fixed seed, so each run draws the same values. */
static uint64_t random_state = 0;
static int32_t h_random(void* h, uint64_t ctx, uint64_t* out) {
    uint64_t z = (random_state += 0x9e3779b97f4a7c15ull);
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ull;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebull;
    *out = z ^ (z >> 31);
    return 0;
}
/* Any item resolves but minecraft:nope. */
static int32_t h_id_resolve(void* h, uint64_t ctx, uint32_t r, const uint8_t* n, size_t len, uint64_t* out) {
    if (len == 14 && memcmp(n, "minecraft:nope", 14) == 0) { return -9; }
    *out = 0x0700000100000001ull;
    return 0;
}
/* Steve's inventory: 41 slots of item stacks as NBT, which the runner fills. */
#define SLOTS 41
static uint8_t slot_data[SLOTS][2048];
static size_t slot_len[SLOTS];
/* The screen a plugin opened for Steve, whose slots are only noted, unless the runner turns menus
   off, as on a host without `virtual`. Its handle differs from the inventory's. */
#define SCREEN 0x0500000100000002ull
static int no_screens = 0;
static int64_t next_view = 1;
int64_t test_host_view(void) { return next_view - 1; }
static int32_t h_inventory_open_virtual(void* h, uint64_t ctx, uint64_t p, uint64_t menu, const uint8_t* title, size_t n, uint64_t* out) {
    if (no_screens) { return CALCITE_V1_STATUS_UNSUPPORTED; }
    note("screen %s", said(title, n));
    *out = SCREEN;
    return 0;
}
static int32_t h_inventory_track_virtual(void* h, uint64_t ctx, uint64_t inv, int64_t key, int64_t* out) {
    if (inv != SCREEN) { return CALCITE_V1_STATUS_DENIED; }
    note("track %lld as view %lld", (long long)key, (long long)next_view);
    *out = next_view++;
    return 0;
}
static int32_t h_inventory_set_virtual_interactive(void* h, uint64_t ctx, uint64_t inv, uint64_t put, uint64_t take) {
    note("interactive %llx %llx", (unsigned long long)put, (unsigned long long)take);
    return 0;
}
static int32_t h_inventory_close_virtual(void* h, uint64_t ctx, uint64_t p, int64_t view) { note("close view %lld", (long long)view); return 0; }
/* Every item stacks to 16, so the runner can see that /more asks. */
static int32_t h_item_component(void* h, uint64_t ctx, const uint8_t* stack, size_t n, uint64_t component, uint8_t* out, size_t cap) {
    static const uint8_t sixteen[5] = {3, 0, 0, 0, 16};
    return give(sixteen, sizeof sixteen, out, cap);
}
static int32_t h_player_set_time(void* h, uint64_t ctx, uint64_t p, int32_t mode, int32_t ticks) { note("time %d %d", mode, ticks); return 0; }
static int32_t h_player_set_weather(void* h, uint64_t ctx, uint64_t p, int32_t weather) { note("weather %d", weather); return 0; }
static int32_t h_player_inventory(void* h, uint64_t ctx, uint64_t p, uint64_t* out) { *out = 0x0500000100000001ull; return 0; }
static int32_t h_inventory_size(void* h, uint64_t ctx, uint64_t inv) { return SLOTS; }
static int32_t h_inventory_get(void* h, uint64_t ctx, uint64_t inv, uint32_t slot, uint8_t* out, size_t cap) {
    if (slot >= SLOTS) { return -4; }
    return give(slot_data[slot], slot_len[slot], out, cap);
}
static int32_t h_inventory_set(void* h, uint64_t ctx, uint64_t inv, uint32_t slot, const uint8_t* d, size_t n) {
    if (inv == SCREEN) {
        const char* item = said_item(d, n);
        if (strstr(item, "minecraft:nope") || strstr(item, "BAD")) { note("shows %u NOT %s", slot, item); return CALCITE_V1_STATUS_BAD_ARGUMENT; }
        /* The frame is only decoration. */
        if (!strstr(item, "glass_pane")) { note("shows %u %s", slot, item); }
        return 0;
    }
    if (slot >= SLOTS || n > sizeof(slot_data[0])) { return -4; }
    memcpy(slot_data[slot], d, n);
    slot_len[slot] = n;
    note("inventory_set %u %zu", slot, n);
    return 0;
}

// --- EssentialsX import fixtures ---------------------------------------------------------------
// Canned files for /calcentials import essentials. Steve's file is in today's format (the world's
// UUID in `world`, its name in `world-name`, and his balance as text), with a `home` he has already set here, one home in the
// older format (the name in `world`) and one in a world this server lacks. The second file's player
// never comes online. Alex and Newbie have no file: they never played on the old server. Worlds
// minecraft:overworld, minecraft:the_nether and minecraft:the_end are loaded.

static const char ess_user_list[] =
    "00000000-0000-0001-0000-000000000001.yml\n"
    "11111111-2222-3333-4444-555555555555.yml\n"
    "notes.txt\n";
static const char ess_user_steve[] =
    "money: '1250.5'\n"
    "homes:\n"
    "  home:\n"
    "    world: 4b4ef3f2-6a3c-4a8c-9d0e-6f1c2a1b0c9d\n"
    "    world-name: world\n"
    "    x: 0.5\n"
    "    y: 70.0\n"
    "    z: 0.5\n"
    "  farm:\n"
    "    world: 4b4ef3f2-6a3c-4a8c-9d0e-6f1c2a1b0c9d\n"
    "    world-name: world\n"
    "    x: 10.5\n"
    "    y: 64.0\n"
    "    z: -20.25\n"
    "    yaw: 90.0\n"
    "    pitch: 15.0\n"
    "  mine:\n"
    "    world: world_nether\n"
    "    x: 1\n"
    "    y: 2\n"
    "    z: 3\n"
    "  lost:\n"
    "    world: 0e2b6c1d-1111-2222-3333-444455556666\n"
    "    world-name: custom_world\n"
    "    x: 0.0\n"
    "    y: 64.0\n"
    "    z: 0.0\n";
static const char ess_user_other[] =
    "homes:\n"
    "  base:\n"
    "    world: world\n"
    "    x: 5.0\n"
    "    y: 65.0\n"
    "    z: 5.0\n";
static const char ess_warp_list[] = "spawn_hub.yml\nbroken.yml\n";
static const char ess_warp_spawn[] =
    "world: 7d1c2b3a-0000-4000-8000-000000000001\n"
    "world-name: world_the_end\n"
    "x: 100.0\n"
    "y: 65.5\n"
    "z: -100.0\n"
    "yaw: 0.0\n"
    "pitch: 0.0\n"
    "name: Spawn Hub\n";
static const char ess_warp_broken[] = "name: broken\nworld: world\n";

#define OPS 24
static struct {
    uint64_t handle;
    uint32_t callback;
    int ok;
    uint8_t body[4096];
    size_t body_len;
    char error[96];
} ops[OPS];
static int ops_count;
static int ops_done;
static uint64_t next_op_handle = 0x5000000000000001ull;

static void op_give_body(int i, const char* text) {
    size_t n = strlen(text);
    if (n > sizeof(ops[i].body)) n = sizeof(ops[i].body);
    memcpy(ops[i].body, text, n);
    ops[i].body_len = n;
    ops[i].ok = 1;
}

static int32_t h_player_by_uuid(void* h, uint64_t ctx, const uint8_t* uuid, size_t n, uint64_t* out) {
    note("by_uuid");
    if (n != 16) return CALCITE_V1_STATUS_NOT_FOUND;
    uint64_t most = 0, least = 0;
    for (int i = 0; i < 8; i++) {
        most |= (uint64_t)uuid[i] << (8 * i);
        least |= (uint64_t)uuid[8 + i] << (8 * i);
    }
    /* Steve, Alex and a new player, handles ...01 to ...03, are online. */
    if (most == least && most >= 1 && most <= 3) { *out = 0x0100000100000000ull | most; return 0; }
    return CALCITE_V1_STATUS_NOT_FOUND;
}

static int32_t h_world_by_name(void* h, uint64_t ctx, const uint8_t* n, size_t len, uint64_t* out) {
    if ((len == 19 && memcmp(n, "minecraft:overworld", 19) == 0) ||
        (len == 20 && memcmp(n, "minecraft:the_nether", 20) == 0) ||
        (len == 17 && memcmp(n, "minecraft:the_end", 17) == 0)) {
        *out = 0x0300000100000001ull;
        return 0;
    }
    return CALCITE_V1_STATUS_NOT_FOUND;
}

static int32_t h_async_file(void* h, uint64_t ctx, uint32_t op, const uint8_t* path, size_t path_len, const uint8_t* data, size_t data_len, uint32_t callback, uint64_t* out) {
    note("async_file %u %.*s", op, (int)path_len, path);
    if (ops_count >= OPS) return -1;
    int i = ops_count++;
    char pbuf[160];
    size_t pn = path_len < sizeof(pbuf) - 1 ? path_len : sizeof(pbuf) - 1;
    memcpy(pbuf, path, pn);
    pbuf[pn] = 0;
    ops[i].handle = next_op_handle++;
    ops[i].callback = callback;
    ops[i].ok = 0;
    ops[i].body_len = 0;
    ops[i].error[0] = 0;
    if (op == CALCITE_V1_FILE_OP_LIST && strcmp(pbuf, "essentials/userdata") == 0) {
        op_give_body(i, ess_user_list);
    } else if (op == CALCITE_V1_FILE_OP_LIST && strcmp(pbuf, "essentials/warps") == 0) {
        op_give_body(i, ess_warp_list);
    } else if (op == CALCITE_V1_FILE_OP_READ && strcmp(pbuf, "essentials/userdata/00000000-0000-0001-0000-000000000001.yml") == 0) {
        op_give_body(i, ess_user_steve);
    } else if (op == CALCITE_V1_FILE_OP_READ && strcmp(pbuf, "essentials/userdata/11111111-2222-3333-4444-555555555555.yml") == 0) {
        op_give_body(i, ess_user_other);
    } else if (op == CALCITE_V1_FILE_OP_READ && strcmp(pbuf, "essentials/warps/spawn_hub.yml") == 0) {
        op_give_body(i, ess_warp_spawn);
    } else if (op == CALCITE_V1_FILE_OP_READ && strcmp(pbuf, "essentials/warps/broken.yml") == 0) {
        op_give_body(i, ess_warp_broken);
    } else {
        snprintf(ops[i].error, sizeof(ops[i].error), "not found: %s", pbuf);
    }
    *out = ops[i].handle;
    return 0;
}

static void put_be16(uint8_t* buf, size_t* at, size_t v) { buf[(*at)++] = (uint8_t)(v >> 8); buf[(*at)++] = (uint8_t)v; }
static void put_be32(uint8_t* buf, size_t* at, uint32_t v) { buf[(*at)++] = (uint8_t)(v >> 24); buf[(*at)++] = (uint8_t)(v >> 16); buf[(*at)++] = (uint8_t)(v >> 8); buf[(*at)++] = (uint8_t)v; }
static void put_str(uint8_t* buf, size_t* at, const char* s) { size_t n = strlen(s); put_be16(buf, at, n); memcpy(buf + *at, s, n); *at += n; }

static int32_t h_async_result(void* h, uint64_t ctx, uint64_t op_handle, uint8_t* out, size_t cap) {
    int i = -1;
    for (int j = 0; j < ops_count; j++) {
        if (ops[j].handle == op_handle) { i = j; }
    }
    if (i < 0) return CALCITE_V1_STATUS_NOT_FOUND;
    note("async_result %llu", (unsigned long long)(op_handle & 0xffffffffull));
    static uint8_t res[8192];
    size_t at = 0;
    res[at++] = 10;
    res[at++] = 1; put_str(res, &at, "ok"); res[at++] = ops[i].ok ? 1 : 0;
    res[at++] = 8; put_str(res, &at, "error"); put_str(res, &at, ops[i].error);
    res[at++] = 7; put_str(res, &at, "data"); put_be32(res, &at, (uint32_t)ops[i].body_len);
    memcpy(res + at, ops[i].body, ops[i].body_len);
    at += ops[i].body_len;
    res[at++] = 0;
    return give(res, at, out, cap);
}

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
    table.data_remove = h_data_remove;
    table.config_read = h_config_read;
    table.config_write_default = h_config_default;
    table.task_schedule = h_task;
    table.message_send = h_message;
    table.service_export = h_service;
    table.registry_register = h_registry;
    table.provider_claim = h_provider;
    table.take_result = h_take;
    table.player_name = h_player_name;
    table.player_locale = h_player_locale;
    table.permission_check = h_permission_check;
    table.server_now_millis = h_now;
    table.server_broadcast = h_broadcast;
    table.command_run_console = h_console;
    table.player_by_name = h_by_name;
    table.event_cancelled = h_event_cancelled;
    table.event_cancel = h_event_cancel;
    table.player_online = h_online;
    table.player_by_uuid = h_player_by_uuid;
    table.async_file = h_async_file;
    table.async_result = h_async_result;
    table.player_uuid = h_player_uuid;
    table.player_location = h_player_location;
    table.world_name = h_world_name;
    table.server_players = h_server_players;
    table.player_teleport = h_teleport;
    table.player_heal = h_player_heal;
    table.world_by_name = h_world_by_name;
    table.event_set_field = h_set_field;
    table.player_set_prefix = h_set_prefix;
    table.player_set_prefix_layer = h_set_prefix_layer;
    table.player_set_food = h_player_set_food;
    table.player_selected_slot = h_player_selected_slot;
    table.block_get = h_block_get;
    table.blocks_read = h_blocks_read;
    table.world_top_y = h_world_top_y;
    table.terrain_top_y = h_terrain_top_y;
    table.terrain_block_get = h_terrain_block_get;
    table.terrain_request = h_terrain_request;
    table.player_ban_create = h_ban_create;
    table.player_ban_read = h_ban_read;
    table.random_u64 = h_random;
    table.block_state_name = h_block_state_name;
    table.id_resolve = h_id_resolve;
    table.player_prefix = h_player_prefix;
    table.player_play_sound = h_player_play_sound;
    table.player_inventory = h_player_inventory;
    table.player_game_mode = h_game_mode;
    table.player_abilities = h_abilities;
    table.player_set_abilities = h_set_abilities;
    table.inventory_size = h_inventory_size;
    table.inventory_get = h_inventory_get;
    table.inventory_set = h_inventory_set;
    table.inventory_open_virtual = h_inventory_open_virtual;
    table.inventory_track_virtual = h_inventory_track_virtual;
    table.inventory_set_virtual_interactive = h_inventory_set_virtual_interactive;
    table.inventory_close_virtual = h_inventory_close_virtual;
    table.item_component = h_item_component;
    table.player_set_time = h_player_set_time;
    table.player_set_weather = h_player_set_weather;
    calcite_v1_bind(&table);
}

void test_host_persistence(int allow) { allow_persistence = allow; }
void test_host_input(const uint8_t* p, size_t n) { memcpy(input, p, n); input_len = n; }
void test_host_config(const uint8_t* p, size_t n) { memcpy(config, p, n); config_len = n; }
void test_host_slot(uint32_t slot, const uint8_t* p, size_t n) { memcpy(slot_data[slot], p, n); slot_len[slot] = n; }
void test_host_advance(int64_t ms) { now_ms += ms; }
void test_host_no_broadcast(int32_t off) { no_broadcast = off; }
void test_host_no_exclude(int32_t off) { no_exclude = off; }
void test_host_cancelled(int32_t on) { cancelled_before = on; }
void test_host_tops(int32_t mode) { tops = mode; }
void test_host_no_prefix(int32_t off) { no_prefix = off; }
void test_host_no_console(int32_t off) { no_console = off; }
void test_host_no_food(int32_t off) { no_food = off; }
void test_host_no_layer(int32_t off) { no_layer = off; }
void test_host_no_screens(int32_t off) { no_screens = off; }
void test_host_select(int32_t slot) { selected = slot; }
void test_host_terrain(int32_t mode, int32_t full) { terrain = mode; terrain_full = full; }
void test_host_bans(int32_t on) { bans = on; ban_set = 0; }
/* Drops player `key`'s session records (lifetime 1), as Calcite does when they leave. */
void test_host_forget_sessions(uint64_t key) {
    for (size_t i = 0; i < recs_cap; i++) {
        if (recs[i].name && recs[i].life == 1u && (recs[i].key & 0xffffffffull) == key) { recs[i].used = 0; }
    }
}
void test_host_follow(int32_t on) { follow = on; memset(moved_set, 0, sizeof moved_set); }
/* Puts the last task's captures in the input and returns their length << 32 and its callback; all
   ones when there is none. */
/* Whether Steve is out of the player list, as after he left. */
void test_host_steve_away(int on) { steve_away = on; }
uint64_t test_host_take_task(void) {
    if (!task_kept) return ~0ull;
    memcpy(input, task_captures, task_len);
    input_len = task_len;
    task_kept = 0;
    return ((uint64_t)task_len << 32) | task_cb;
}
size_t test_host_notes(uint8_t* out, size_t cap) { size_t n = notes_len < cap ? notes_len : cap; memcpy(out, notes, n); notes_len = 0; return n; }
size_t test_host_specs(uint8_t* out, size_t cap) { size_t n = specs_len < cap ? specs_len : cap; memcpy(out, specs, n); return n; }
size_t test_host_output(uint8_t* out, size_t cap) { size_t n = output_len < cap ? output_len : cap; memcpy(out, output, n); return n; }
size_t test_host_pending_ops(void) { return (size_t)(ops_count - ops_done); }
uint64_t test_host_next_op(void) { if (ops_done >= ops_count) return 0; return ops[ops_done++].handle; }
/* The callback the plugin started operation `handle` with. */
void test_host_keep_messages(int keep) { msgs_keep = keep; msgs_count = 0; }
/* Takes the oldest kept message, puts its payload in the input, and returns its target << 48, its
   length << 32 and its channel; all ones when there is none. */
uint64_t test_host_take_message(void) {
    if (msgs_count == 0) return ~0ull;
    memcpy(input, msgs[0].body, msgs[0].len);
    input_len = msgs[0].len;
    uint64_t r = ((uint64_t)msgs[0].target << 48) | ((uint64_t)msgs[0].len << 32) | msgs[0].channel;
    memmove(&msgs[0], &msgs[1], sizeof msgs[0] * (size_t)(msgs_count - 1));
    msgs_count--;
    return r;
}
uint32_t test_host_op_callback(uint64_t handle) { for (int i = 0; i < ops_count; i++) { if (ops[i].handle == handle) return ops[i].callback; } return 0; }
void test_host_seed(const uint8_t* name, size_t name_len, const uint8_t* data, size_t len) { store(0, 0u, name, name_len, data, len); }
/* Forgets every record, as on a new server. */
void test_host_wipe(void) {
    for (size_t i = 0; i < recs_cap; i++) { free(recs[i].name); free(recs[i].data); }
    free(recs);
    recs = NULL;
    recs_cap = recs_count = 0;
}
