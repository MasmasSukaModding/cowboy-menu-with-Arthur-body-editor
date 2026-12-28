// Menu "Body Arthur": ukuran badan (eksperimen)
#include <stdio.h>
#include "natives.h"
#include "offsets.h"
#include "ui.h"

#define HASH_SET_CHAR_EXPRESSION 0x5653AB26C82938CFULL
#define HASH_UPDATE_PED_VARIATION 0xCC8CA3E88256E58FULL
#define HASH_SET_PED_SCALE 0x25ACFC650B65C538ULL

#ifndef BODY_HOST_TEST
extern int32_t kQueryProt(void *addr, void **start, void **end, int *prot)
    __asm__("sceKernelQueryMemoryProtection");
#endif

// cari "mov rcx,hash" lalu "lea rdx,[rip+disp]" (cara yang sama dengan offsets.h)
static uint64_t scan_handler(const uint8_t *p, const uint8_t *end, uint64_t hash) {
    for (; p + 32 <= end; p++) {
        if (p[0] != 0x48 || p[1] != 0xB9 || memcmp(p + 2, &hash, 8)) continue;
        for (const uint8_t *q = p + 10; q < p + 24; q++) {
            if (q[0] == 0x48 && q[1] == 0x8D && q[2] == 0x15) {
                int32_t d;
                memcpy(&d, q + 3, 4);
                return (uint64_t)(uintptr_t)(q + 7 + d);
            }
        }
    }
    return 0;
}

static uint64_t s_expr, s_update, s_scale;   // offset relatif terhadap g_base

static uint64_t find_native(uint64_t hash) {
    void *start = 0, *end = 0;
    int prot = 0;
    if (kQueryProt((void *)(uintptr_t)(g_base + OFF_PLAYER_PED_ID), &start, &end, &prot) != 0) return 0;
    if (!(prot & 1)) return 0;   // memori kode tidak bisa dibaca
    uint64_t h = scan_handler(start, end, hash);
    if (h < (uint64_t)(uintptr_t)start || h >= (uint64_t)(uintptr_t)end) return 0;
    return h - g_base;
}

static const char *const NAMES[] = {"Leher", "Bahu", "Dada", "Lengan atas", "Lengan bawah",
                                    "Pinggang", "Pinggul", "Paha", "Betis"};
static const int IDS[] = {36277, 50039, 27779, 46032, 8420, 50460, 49787, 64834, 42067};
#define PARTS 9
static int s_val[PARTS];          // -20..30 berarti -2.0..3.0
static int s_height = 100;        // persen

static uint64_t fbits(float f) { uint32_t u; memcpy(&u, &f, 4); return u; }

static void apply(void) {
    if (!s_expr) s_expr = find_native(HASH_SET_CHAR_EXPRESSION);
    if (!s_update) s_update = find_native(HASH_UPDATE_PED_VARIATION);
    if (!s_scale) s_scale = find_native(HASH_SET_PED_SCALE);
    uint64_t ped = nat_call(g_base, OFF_PLAYER_PED_ID, 0, 0);
    if (s_scale) {
        uint64_t a[2] = {ped, fbits(s_height / 100.0f)};
        nat_call(g_base, s_scale, a, 2);
    }
    if (!s_expr || !s_update) { ui_notify("Native expression tidak ketemu"); return; }
    for (int i = 0; i < PARTS; i++) {
        uint64_t a[3] = {ped, (uint64_t)IDS[i], fbits(s_val[i] / 10.0f)};
        nat_call(g_base, s_expr, a, 3);
    }
    uint64_t u[6] = {ped, 0, 1, 1, 1, 0};
    nat_call(g_base, s_update, u, 6);
    ui_notify("Ukuran badan diterapkan");
}

static void reset(void) {
    for (int i = 0; i < PARTS; i++) s_val[i] = 0;
    s_height = 100;
    apply();
}

void body_page(void) {
    ui_title("Body Arthur");
    for (int i = 0; i < PARTS; i++) ui_scroll_int(NAMES[i], &s_val[i], -20, 30, 5);
    ui_scroll_int("Seluruh badan %", &s_height, 50, 200, 10);
    ui_action("Terapkan", apply);
    ui_action("Reset", reset);
}
