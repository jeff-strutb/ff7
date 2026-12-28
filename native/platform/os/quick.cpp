/* quick.cpp: the quick save (include/quick.h): one file, quick.sav, in the save folder.
 *
 * The game's main loop (RunWindowsProgram) goes round once for each step, and at the top of a round
 * nothing of the game is on the stack: all it knows is in its data and its heap. Those two are kept as
 * they are, with what the platform holds for the game: textures, open files, the film, the sound
 * driver and the sound chip. Loading puts them back, and the next round goes on from there.
 *
 * The game's pointers are distances from the program's start (include/ref.h), so the memory of one run
 * fits another run of the same build. Another build has its functions and data elsewhere; the file's
 * print of them says so, and it is not loaded. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "game.h"
#include "check.h"
#include "data.h"
#include "host.h"
#include "os.h"
#include "os_int.h"
#include "quick.h"
#include "quick_io.h"
#include "ahead.h"
#include "swirl_feed.h"

extern "C" int  pause_in_round(void);            /* the pause menu runs at the top of a round */
extern "C" void quick_loaded(void);              /* input.cpp: the player's keys, timer and settings again */

#include "language.h"
extern u8 touch_texts[4][4096];                  /* messages with the controls' names: platform/touch/field.cpp */

enum { VERSION = 3, BLOCK = 1 << 20 };

struct Head {
    char mark[8];
    uint32_t version, print;
    quick_info info;
    uint64_t size;                               /* of what follows, unpacked */
    uint32_t sum;
};
static const char MARK[8] = { 'F', 'F', '7', 'Q', 'U', 'I', 'C', 'K' };

/* ---- what the parts call ------------------------------------------------------------------------ */
void quick_bytes(quick_io *q, void *p, size_t n)
{
    if (q->bad)
        return;
    if (q->saving) {
        if (q->n + n > q->cap) {
            size_t cap = (q->n + n) * 3 / 2 + BLOCK;
            uint8_t *d = (uint8_t *)realloc(q->data, cap);
            if (!d) {
                q->bad = 1;
                return;
            }
            q->data = d;
            q->cap = cap;
        }
        memcpy(q->data + q->n, p, n);
        q->n += n;
    } else if (n > q->n - q->at) {
        q->bad = 1;
        memset(p, 0, n);
    } else {
        memcpy(p, q->data + q->at, n);
        q->at += n;
    }
}

int quick_int(quick_io *q, int v)
{
    quick_bytes(q, &v, sizeof v);
    return v;
}

void quick_ptr(quick_io *q, void *pointer_to_pointer)
{
    char **p = (char **)pointer_to_pointer;
    uintptr_t far = *p ? (uintptr_t)*p - ref_start() : 0;
    uint32_t n = far < 0x80000000u ? (uint32_t)far : 0;
    quick_bytes(q, &n, sizeof n);
    if (!q->saving)
        *p = n ? (char *)(ref_start() + n) : 0;
}

/* ---- packing ---------------------------------------------------------------------------------------
 * Runs of bytes that came before are named by how far back they lie and how long they are. A piece is:
 * a byte with two lengths, new bytes in its upper half and repeated ones less 4 in its lower (15: more
 * follow, 255 at a time), the new bytes, and the distance in two bytes. The last piece has no repeat. */
static uint8_t *length(uint8_t *o, size_t n)
{
    for (; n >= 255; n -= 255)
        *o++ = 255;
    *o++ = (uint8_t)n;
    return o;
}

static uint8_t *piece(uint8_t *o, const uint8_t *from, size_t fresh, size_t same, size_t back)
{
    size_t m = same ? same - 4 : 0;
    *o++ = (uint8_t)((fresh < 15 ? fresh : 15) << 4 | (m < 15 ? m : 15));
    if (fresh >= 15)
        o = length(o, fresh - 15);
    memcpy(o, from, fresh);
    o += fresh;
    if (same) {
        *o++ = (uint8_t)back;
        *o++ = (uint8_t)(back >> 8);
        if (m >= 15)
            o = length(o, m - 15);
    }
    return o;
}

static size_t pack(const uint8_t *in, size_t n, uint8_t *out)
{
    static uint32_t seen[1 << 14];               /* where four bytes with this hash were last, and one */
    const uint8_t *p = in, *from = in, *end = in + n;
    uint8_t *o = out;
    memset(seen, 0, sizeof seen);
    while (p + 12 < end) {
        uint32_t v, w, h;
        const uint8_t *m;
        size_t k;
        memcpy(&v, p, 4);
        h = v * 2654435761u >> 18;
        m = in + seen[h] - 1;
        w = seen[h];
        seen[h] = (uint32_t)(p - in) + 1;
        if (!w || p - m > 65535 || memcmp(m, p, 4)) {
            p += 1 + ((size_t)(p - from) >> 6);  /* what does not pack is gone through faster and faster */
            continue;
        }
        for (k = 4; p + k < end && m[k] == p[k]; k++)
            ;
        o = piece(o, from, (size_t)(p - from), k, (size_t)(p - m));
        p += k;
        from = p;
    }
    return (size_t)(piece(o, from, (size_t)(end - from), 0, 0) - out);
}

static int unpack(const uint8_t *p, size_t n, uint8_t *out, size_t room)
{
    const uint8_t *end = p + n;
    uint8_t *o = out, *stop = out + room;
    while (p < end) {
        unsigned t = *p++;
        size_t fresh = t >> 4, same = t & 15, back;
        if (fresh == 15)
            do {
                if (p == end)
                    return 0;
                fresh += *p;
            } while (*p++ == 255);
        if (fresh > (size_t)(end - p) || fresh > (size_t)(stop - o))
            return 0;
        memcpy(o, p, fresh);
        o += fresh;
        p += fresh;
        if (p == end)
            break;
        if (end - p < 2)
            return 0;
        back = p[0] | (size_t)p[1] << 8;
        p += 2;
        if (same == 15)
            do {
                if (p == end)
                    return 0;
                same += *p;
            } while (*p++ == 255);
        same += 4;
        if (!back || back > (size_t)(o - out) || same > (size_t)(stop - o))
            return 0;
        for (; same; same--, o++)
            *o = *(o - back);
    }
    return o == stop;
}

/* ---- the file --------------------------------------------------------------------------------------- */
static uint32_t mix(uint32_t h, const void *p, size_t n)
{
    const uint8_t *b = (const uint8_t *)p;
    for (; n >= 4; n -= 4, b += 4) {
        uint32_t v;
        memcpy(&v, b, 4);
        h = (h ^ v) * 0x01000193u;
        h ^= h >> 15;
    }
    while (n--)
        h = (h ^ *b++) * 0x01000193u;
    return h;
}

/* where this build has the game's functions and data, and this one's own */
static uint32_t print(void)
{
    static uint32_t s;
    if (!s) {
        s = mix(VERSION, "quick", 5);
        for (int i = 0; i < ff7_func_words_n; i++) {
            int at = REF((void *)ff7_func_words[i].to);
            s = mix(s, &at, sizeof at);
        }
        const int own[] = { REF(ff7_data_at(0x7AC000)), REF(ff7_data_at(0xF42000)), REF((void *)quick_ptr),
                            REF((void *)ff7_run_game), REF((void *)film_quick), REF((void *)snd_quick),
                            (int)ff7_data_split, (int)sizeof(void *) };
        s = mix(s, own, sizeof own);
        s += !s;
    }
    return s;
}

static void file_name(char *out, size_t cap) { snprintf(out, cap, "%s/quick.sav", host_save_dir()); }

static FILE *open_head(Head *h)
{
    char name[1100];
    file_name(name, sizeof name);
    FILE *f = fopen(name, "rb");
    if (f && (fread(h, sizeof *h, 1, f) != 1 || memcmp(h->mark, MARK, sizeof MARK) || h->version != VERSION)) {
        fclose(f);
        f = 0;
    }
    return f;
}

int quick_there(void)
{
    Head h;
    FILE *f = open_head(&h);
    if (!f)
        return 0;
    fclose(f);
    return h.print == print() ? 1 : -1;
}

int quick_get(quick_info *q)
{
    Head h;
    FILE *f = open_head(&h);
    if (!f)
        return 0;
    fclose(f);
    *q = h.info;
    return 1;
}

/* ---- the state ----------------------------------------------------------------------------------- */
/* the port's own variables that are marked KEPT (include/kept.h): from the first to the last of their section */
#if defined(__APPLE__)
extern char kept_first[] __asm("section$start$__DATA$__ff7_kept"), kept_end[] __asm("section$end$__DATA$__ff7_kept");
#elif defined(_WIN32)
__attribute__((used, section(".kept$a"))) static char kept_first[16];
__attribute__((used, section(".kept$z"))) static char kept_end[16];
#else
extern "C" char kept_start[] __asm("__start_ff7_kept"), kept_stop[] __asm("__stop_ff7_kept");
#define kept_first kept_start
#define kept_end kept_stop
#endif

extern "C" void kept_bounds(char **from, char **to)
{
    *from = kept_first;
    *to = kept_end;
}

static void whole(quick_io *q)
{
    os_data_quick(q);
    quick_bytes(q, kept_first, (size_t)(kept_end - kept_first));
    os_mem_quick(q);
    os_clock_quick(q);
    os_files_quick(q);
    if (q->saving)
        KeepSwirlFeed();
    gfx_textures_quick(q);
    gfx_pieces_quick(q);
    gfx_driver_quick(q);
    gfx_frame_quick(q);
    film_quick(q);                               /* opening a film gives the sound an order: before the sound */
    snd_seam_quick(q);
    snd_quick(q);
    quick_bytes(q, touch_texts, sizeof touch_texts);
}

/* a battle's effects are loaded by a thread of their own, which is soon done */
static int alone(void)
{
    for (int i = 0; os_threads(); i++) {
        if (i == 500)
            return 0;
        host_sleep_ms(10);
    }
    return 1;
}

int quick_can_save(void)
{
    if (!pause_in_round() || !gameTimer || !os_mem_plain())
        return 0;
    switch (currentGameMode) {
    case 19: case 20: case 21: case 22: case 25: case 26: case 27: case 28:
        return 0;                                /* the title, the game's start and its end */
    }
    return 1;
}

static void describe(quick_info *q)
{
    int i, fights = currentGameMode == 2;
    memset(q, 0, sizeof *q);
    for (i = 0; i < 3; i++) {
        quick_member *m = &q->party[i];
        int id = partyMembers[i];
        m->id = -1;
        if (id > 10)
            continue;
        m->id = id;
        memcpy(m->name, (const u8 *)&characterRecords[0].name + id * 132, sizeof m->name);
        m->name[sizeof m->name - 1] = 0xFF;
        m->level = *(const u8 *)((const u8 *)&characterRecords[0].level + id * 132);
        m->hp = fights ? battleActors[i].hp : memberStats[i].hp;
        m->hp_most = fights ? battleActors[i].maxHp : memberStats[i].maxHp;
        m->mp = fights ? battleActors[i].mp : memberStats[i].mp;
        m->mp_most = fights ? battleActors[i].maxMp : memberStats[i].maxMp;
    }
    memcpy(q->place, &mapName[0], sizeof q->place);
    q->place[sizeof q->place - 1] = 0xFF;
    q->japanese = language_japanese;
    q->gil = partyGil;
    q->seconds = playSeconds;
}

int quick_save(void)
{
    quick_io q;
    quick_info before;
    Head h;
    char name[1100], fresh[1110];
    uint8_t *packed;
    uint64_t start = host_ticks_ns();
    size_t at, written = 0;
    int ok;
    FILE *f;
    if (!quick_can_save() || !alone())
        return 0;
    memset(&q, 0, sizeof q);
    q.saving = 1;
    whole(&q);
    packed = (uint8_t *)malloc(BLOCK + BLOCK / 128 + 64);
    if (q.bad || !packed) {
        ff7_log("quick save: no memory for it");
        free(packed);
        free(q.data);
        return 0;
    }
    memset(&h, 0, sizeof h);
    memcpy(h.mark, MARK, sizeof MARK);
    h.version = VERSION;
    h.print = print();
    describe(&h.info);
    h.info.number = quick_get(&before) ? before.number + 1 : 1;
    h.size = q.n;
    h.sum = mix(1, q.data, q.n);
    file_name(name, sizeof name);
    snprintf(fresh, sizeof fresh, "%s.new", name);
    f = fopen(fresh, "wb");
    ok = f && fwrite(&h, sizeof h, 1, f) == 1;
    for (at = 0; ok && at < q.n; at += BLOCK) {
        uint32_t n = (uint32_t)pack(q.data + at, q.n - at < BLOCK ? q.n - at : (size_t)BLOCK, packed);
        ok = fwrite(&n, sizeof n, 1, f) == 1 && fwrite(packed, 1, n, f) == n;
        written += n;
    }
    if (f)
        ok = !fclose(f) && ok;
    ok = ok && host_rename(fresh, name);         /* the one before stays until this one is whole */
    if (!ok)
        remove(fresh);
    ff7_log("quick save: %s, %zu KB from %zu KB in %d ms", ok ? "done" : "could not be written", written / 1024, q.n / 1024,
            (int)((host_ticks_ns() - start) / 1000000));
    free(packed);
    free(q.data);
    return ok;
}

static uint8_t *read_all(size_t *size)
{
    Head h;
    FILE *f = open_head(&h);
    uint8_t *all = 0, *packed = 0;
    int ok = f && h.print == print() && h.size < ((uint64_t)1 << 31);
    if (ok) {
        all = (uint8_t *)malloc((size_t)h.size + 1);
        packed = (uint8_t *)malloc(BLOCK * 2);
        ok = all && packed;
        for (size_t at = 0; ok && at < h.size; at += BLOCK) {
            uint32_t n;
            size_t want = h.size - at < BLOCK ? (size_t)h.size - at : (size_t)BLOCK;
            ok = fread(&n, sizeof n, 1, f) == 1 && n <= BLOCK * 2 && fread(packed, 1, n, f) == n
                 && unpack(packed, n, all + at, want);
        }
        ok = ok && mix(1, all, (size_t)h.size) == h.sum;
        if (!ok)
            ff7_log("quick save: the file is damaged");
        *size = (size_t)h.size;
    }
    if (f)
        fclose(f);
    free(packed);
    if (!ok) {
        free(all);
        all = 0;
    }
    return all;
}

static uint8_t *s_next;                          /* read, to be put in place at the top of the next round */
static size_t s_next_n;

static void put_back(uint8_t *data, size_t n)
{
    quick_io q;
    memset(&q, 0, sizeof q);
    q.data = data;
    q.n = n;
    ahead_drop();
    whole(&q);
    if (q.bad || q.at != q.n)
        ff7_die("The quick save does not fit this program.");
    quick_loaded();
    free(data);
    ff7_log("quick save: loaded");
}

int quick_load(void)
{
    size_t n = 0;
    uint8_t *all;
    if (!alone() || !(all = read_all(&n)))
        return 0;
    if (pause_in_round()) {
        put_back(all, n);
        return 1;
    }
    /* Two loops of the game's own stand between here and the main one: they end by themselves when they
     * are told so, and quick_round does the rest. */
    free(s_next);
    s_next = all;
    s_next_n = n;
    fortListClosed = 1;
    quitChoosesNo = 1;
    quitIsAnswered = 1;
    return 1;
}

/* the top of a round (ff7_PeekMessageA) */
extern "C" void quick_round(void)
{
    if (s_next && alone()) {
        uint8_t *all = s_next;
        s_next = 0;
        put_back(all, s_next_n);
    }
    if (check_quick) {
        int what = check_quick, ok;
        check_quick = 0;
        ok = what == 1 ? quick_save() : quick_load();
        fprintf(stderr, "check: quick %s %s\n", what == 1 ? "save" : "load", ok ? "done" : "failed");
    }
}
