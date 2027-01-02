#pragma once
#include <pthread.h>
#include <stdatomic.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <unistd.h>

typedef struct {
    int64_t off;
    uint8_t orig[4];
    float orig_w;
} gup_bg_ent;

typedef struct {
    const char *name;
    uint64_t fsize;
    uint16_t start;
    uint16_t count;
} gup_bg_file;

static const gup_bg_ent GUP_BG_ENTS[] = {
    {0x19f4, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level0 r36 */
    {0x5334, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level17 r210 */
    {0x3e1c, {0x00, 0x00, 0x00, 0x45}, 2048.0f}, /* level17 r166 BoardDOWN */
    {0x4ad0, {0x00, 0x00, 0x00, 0x45}, 2048.0f}, /* level17 r192 BoardUP */
    {0x2784, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level20 r94 */
    {0x337c, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level20 r119 dot */
    {0x5848, {0x00, 0x00, 0xfa, 0x44}, 2000.0f}, /* level22 r145 */
    {0x21ac4, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level26 r1287 */
    {0x252dc, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level26 r1405 */
    {0x220ec, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level27 r1226 */
    {0x6f64, {0x00, 0x00, 0x00, 0x45}, 2048.0f}, /* level28 r173 */
    {0x2724, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level32 r100 */
    {0x79ec, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level34 r158 */
    {0x49594, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level35 r670 */
    {0x49934, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level35 r678 */
    {0x7434, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level36 r167 */
    {0x537c, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level37 r56 */
    {0x1fdac, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level38 r1204 */
    {0x23b44, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* level38 r1333 */
    {0x58eb84c, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* sharedassets0.assets r4768 */
    {0x2391d1c, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* sharedassets2.assets r5017 */
    {0x2396c14, {0x00, 0x00, 0x00, 0x45}, 2048.0f}, /* sharedassets2.assets r5187 */
    {0x2397464, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* sharedassets2.assets r5205 */
    {0x2398214, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* sharedassets2.assets r5233 */
    {0x2398a24, {0x00, 0x00, 0x00, 0x45}, 2048.0f}, /* sharedassets2.assets r5249 */
    {0x239b2ec, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* sharedassets2.assets r5331 dot */
    {0xb7954, {0x00, 0x00, 0xf0, 0x44}, 1920.0f}, /* sharedassets24.assets r1179 */
};

static const gup_bg_file GUP_BG_FILES[] = {
    {"level0", 10244ULL, 0, 1},
    {"level17", 42692ULL, 1, 3},
    {"level20", 24604ULL, 4, 2},
    {"level22", 45244ULL, 6, 1},
    {"level26", 337900ULL, 7, 2},
    {"level27", 286072ULL, 9, 1},
    {"level28", 48552ULL, 10, 1},
    {"level32", 21476ULL, 11, 1},
    {"level34", 56048ULL, 12, 1},
    {"level35", 374268ULL, 13, 2},
    {"level36", 53972ULL, 15, 1},
    {"level37", 27332ULL, 16, 1},
    {"level38", 315700ULL, 17, 2},
    {"sharedassets0.assets", 94526036ULL, 19, 1},
    {"sharedassets2.assets", 38544208ULL, 20, 6},
    {"sharedassets24.assets", 1052276ULL, 26, 1},
};

typedef struct {
    const char *name;
    uint64_t fsize;
    int64_t off;
    uint8_t orig[20];
    uint8_t repl[20];
} gup_bg_fix;

static const gup_bg_fix GUP_BG_FIXES[] = {
    /* level0 cam22: cf=1->2, bg=(0.19,0.30,0.47,0)->(1,1,1,1) */
    {"level0", 10244ULL, 0x15d0,
     {0x01,0x00,0x00,0x00, 0xc5,0xc4,0x44,0x3e, 0x9b,0x9a,0x9a,0x3e, 0xf3,0xf2,0xf2,0x3e, 0x00,0x00,0x00,0x00},
     {0x02,0x00,0x00,0x00, 0x00,0x00,0x80,0x3f, 0x00,0x00,0x80,0x3f, 0x00,0x00,0x80,0x3f, 0x00,0x00,0x80,0x3f}},
    /* level17 cam85: cf=1->2, bg=(0.19,0.30,0.47,0)->(1,1,1,1) */
    {"level17", 42692ULL, 0x3228,
     {0x01,0x00,0x00,0x00, 0xc5,0xc4,0x44,0x3e, 0x9b,0x9a,0x9a,0x3e, 0xf3,0xf2,0xf2,0x3e, 0x00,0x00,0x00,0x00},
     {0x02,0x00,0x00,0x00, 0x00,0x00,0x80,0x3f, 0x00,0x00,0x80,0x3f, 0x00,0x00,0x80,0x3f, 0x00,0x00,0x80,0x3f}},
};
enum { GUP_BG_NFIXES = (int)(sizeof(GUP_BG_FIXES) / sizeof(GUP_BG_FIXES[0])) };

enum { GUP_BG_NFILES = (int)(sizeof(GUP_BG_FILES) / sizeof(GUP_BG_FILES[0])) };
static _Atomic uint8_t g_bg_fd[65536];
static pthread_mutex_t g_bg_mu = PTHREAD_MUTEX_INITIALIZER;
static struct { uint64_t h; uint8_t fid; } g_bg_img[64];

static inline int gup_bg_is_gup(void) {
    const char *pid = getenv("DM_PROGRAM_ID");
    if (pid && *pid) return strtoull(pid, NULL, 16) == 0x01006DD00CC96000ULL;
#ifdef DM_GAME_PROGRAM_ID
    if ((uint64_t)DM_GAME_PROGRAM_ID == 0x01006DD00CC96000ULL) return 1;
#endif
    const char *bid = getenv("PN_BUILD_ID");
    return bid && strncasecmp(bid, "02DD0DF281384E4F98A90EA9E7725D93", 32) == 0;
}

static inline double gup_bg_shape(void) {
    if (!gup_bg_is_gup()) return 0.0;
    const char *e = getenv("DM_VK_PICTURE_ASPECT");
    int w = 0, h = 0; char tail = 0;
    if (!e || sscanf(e, "%d:%d%c", &w, &h, &tail) != 2 || w <= 0 || h <= 0) return 0.0;
    double a = (double)w / (double)h;
    return (a > (16.0 / 9.0) + 0.02 && a < 4.0) ? a : 0.0;
}

static inline uint8_t gup_bg_lookup(const char *path, uint64_t fsize) {
    if (!gup_bg_is_gup()) return 0;
    if (!path || !fsize) return 0;
    const char *b = strrchr(path, '/');
    b = b ? b + 1 : path;
    const char *c = strrchr(b, ':');
    if (c) b = c + 1;
    for (int i = 0; i < GUP_BG_NFILES; i++) {
        if (fsize == GUP_BG_FILES[i].fsize && strcasecmp(b, GUP_BG_FILES[i].name) == 0) {
            fprintf(stderr, "[gup_bg] MATCH %s sz=%llu shape=%.3f\n", b, (unsigned long long)fsize, gup_bg_shape());
            return (uint8_t)(i + 1);
        }
    }
    return 0;
}

static inline void gup_bg_open_fd(int fd, const char *path, uint64_t fsize) {
    if (fd < 0 || fd >= 65536) return;
    atomic_store(&g_bg_fd[fd], gup_bg_lookup(path, fsize));
}

static inline void gup_bg_close_fd(int fd) {
    if (fd < 0 || fd >= 65536) return;
    atomic_store(&g_bg_fd[fd], 0);
}

static inline void gup_bg_open_img(uint64_t h, const char *path, uint64_t fsize) {
    if (!h) return;
    uint8_t fid = gup_bg_lookup(path, fsize);
    pthread_mutex_lock(&g_bg_mu);
    int slot = -1;
    for (int i = 0; i < 64; i++) {
        if (g_bg_img[i].h == h) {
            if (!fid) { g_bg_img[i].h = 0; g_bg_img[i].fid = 0; }
            else g_bg_img[i].fid = fid;
            pthread_mutex_unlock(&g_bg_mu);
            return;
        }
        if (slot < 0 && g_bg_img[i].h == 0) slot = i;
    }
    if (fid && slot >= 0) { g_bg_img[slot].h = h; g_bg_img[slot].fid = fid; }
    pthread_mutex_unlock(&g_bg_mu);
}

static inline void gup_bg_close_img(uint64_t h) {
    if (!h) return;
    pthread_mutex_lock(&g_bg_mu);
    for (int i = 0; i < 64; i++) {
        if (g_bg_img[i].h == h) { g_bg_img[i].h = 0; g_bg_img[i].fid = 0; break; }
    }
    pthread_mutex_unlock(&g_bg_mu);
}

static inline uint8_t gup_bg_find_img(uint64_t h) {
    if (!h) return 0;
    uint8_t fid = 0;
    pthread_mutex_lock(&g_bg_mu);
    for (int i = 0; i < 64; i++) {
        if (g_bg_img[i].h == h) { fid = g_bg_img[i].fid; break; }
    }
    pthread_mutex_unlock(&g_bg_mu);
    return fid;
}

static inline void gup_bg_apply(uint8_t fid, int fd, int64_t base, int64_t off,
                                uint8_t *buf, size_t n,
                                const uint8_t *full, size_t full_sz) {
    if (!fid || !buf || !n || off < 0) return;
    double shape = gup_bg_shape();
    if (shape <= 0.0) return;
    const gup_bg_file *f = &GUP_BG_FILES[fid - 1];
    int64_t r0 = off, r1 = off + (int64_t)n;
    for (uint16_t i = 0; i < f->count; i++) {
        const gup_bg_ent *e = &GUP_BG_ENTS[f->start + i];
        int64_t p0 = e->off, p1 = p0 + 4;
        if (r1 <= p0 || r0 >= p1) continue;
        float nw = (float)(e->orig_w * (shape / (16.0 / 9.0)) + 128.0);
        uint8_t nb[4];
        memcpy(nb, &nw, 4);
        int64_t a = r0 > p0 ? r0 : p0;
        int64_t b = r1 < p1 ? r1 : p1;
        int ok = 0;
        if (a == p0 && b == p1) {
            ok = memcmp(buf + (p0 - r0), e->orig, 4) == 0;
        } else if (full && (uint64_t)p1 <= (uint64_t)full_sz) {
            ok = memcmp(full + p0, e->orig, 4) == 0;
        } else if (fd >= 0) {
            uint8_t tmp[4];
            ok = pread(fd, tmp, 4, base + p0) == 4 && memcmp(tmp, e->orig, 4) == 0;
        }
        if (ok) { memcpy(buf + (a - r0), nb + (a - p0), (size_t)(b - a)); fprintf(stderr, "[gup_bg] PATCH %s off=%#llx -> %.1f\n", f->name, (unsigned long long)p0, nw); }
    }
    for (int i = 0; i < GUP_BG_NFIXES; i++) {
        const gup_bg_fix *fx = &GUP_BG_FIXES[i];
        if (fx->fsize != f->fsize || strcasecmp(fx->name, f->name) != 0) continue;
        int64_t p0 = fx->off, p1 = p0 + 20;
        if (r1 <= p0 || r0 >= p1) continue;
        int64_t a = r0 > p0 ? r0 : p0;
        int64_t b = r1 < p1 ? r1 : p1;
        int ok = 0;
        uint8_t tmp[20];
        const uint8_t *g = NULL;
        if (a == p0 && b == p1) {
            g = (const uint8_t *)(buf + (p0 - r0));
            ok = memcmp(g, fx->orig, 20) == 0;
        } else if (full && (uint64_t)p1 <= (uint64_t)full_sz) {
            g = (const uint8_t *)(full + p0);
            ok = memcmp(g, fx->orig, 20) == 0;
        } else if (fd >= 0 && pread(fd, tmp, 20, base + p0) == 20) {
            g = tmp;
            ok = memcmp(g, fx->orig, 20) == 0;
        }
        if (ok) {
            memcpy(buf + (a - r0), fx->repl + (a - p0), (size_t)(b - a));
            fprintf(stderr, "[gup_bg] FIX %s off=%#llx -> solid white\n", fx->name, (unsigned long long)p0);
        } else if (g) {
            fprintf(stderr, "[gup_bg] FIX_MISS %s off=%#llx got=", fx->name, (unsigned long long)p0);
            for (int k = 0; k < 20; k++) fprintf(stderr, "%02x%s", g[k], k == 19 ? "\n" : " ");
        }
    }
}

static inline void gup_bg_apply_fd(int fd, int64_t base, int64_t off, uint8_t *buf, size_t n) {
    if (fd < 0 || fd >= 65536) return;
    gup_bg_apply(atomic_load(&g_bg_fd[fd]), fd, base, off, buf, n, NULL, 0);
}

static inline void gup_bg_apply_img(uint64_t h, int64_t off, uint8_t *buf, size_t n,
                                    const uint8_t *full, size_t full_sz) {
    gup_bg_apply(gup_bg_find_img(h), -1, 0, off, buf, n, full, full_sz);
}

static inline void gup_bg_apply_img_fd(uint64_t h, int fd, int64_t base, int64_t off,
                                       uint8_t *buf, size_t n) {
    gup_bg_apply(gup_bg_find_img(h), fd, base, off, buf, n, NULL, 0);
}
