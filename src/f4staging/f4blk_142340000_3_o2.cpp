// src/f4staging/f4blk_142340000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>

// @f4 0x142343c30
namespace f4m_142343c30 {
struct Entry24_142343c30 { int value; char pad[20]; };
extern Entry24_142343c30 DAT_142eeb890[][4];
int FUN_1423410b0(void* self);
int LookupTableValue_142343c30(void* self, int i) { int k = FUN_1423410b0(self); return DAT_142eeb890[k][i].value; }
}   // namespace f4m_142343c30

// @f4 0x142343cd0
namespace f4m_142343cd0 {
// Reasoned: whether a kind is one of 0-3.
bool FUN_142343cd0(int32_t kind)
{
    bool result = false;
    switch (kind)
    {
    case 0: result = true; break;
    case 1: result = true; break;
    case 2: result = true; break;
    case 3: result = true; break;
    }
    return result;
}
}   // namespace f4m_142343cd0

// @f4 0x142343d50
namespace f4m_142343d50 {
extern const char DAT_142efe9f0[];
extern const char DAT_142eff5b0[];

// src: PC_PDB_2019 0x142343d50
static inline void Help_1(int8_t& ch, const char*& p)
{
    ch = *p++;
}

const char* FUN_142343d50(int errorCode)
{
    const char* p = DAT_142efe9f0;
    for (; errorCode > 0; --errorCode)
    {
        int8_t ch;
        do
        {
            {
                int8_t& ch_in1 = ch;
                const char*& p_in1 = p;
                ch_in1 = *p_in1++;
            }
        } while (ch != '\0');
        if (*p == '\0')
        {
            return DAT_142eff5b0;
        }
    }
    return p;
}
}   // namespace f4m_142343d50

// @f4 0x142343d80
namespace f4m_142343d80 {
typedef uint64_t vfunc_t(...);

extern uint8_t * DAT_1438a0480;
extern uint8_t * DAT_1438a0488;

uint32_t FUN_142343d80(int64_t a1)
{
    int v1;
    int64_t v2;
    struct { int v; } w_v3;

    v1 = *(int *)(a1 + 0x60);
    w_v3.v = v1 * 2;
    if (0x64000 < w_v3.v) {
        w_v3.v = 0x64000;
    }
    if ((v1 < 0x64000) && (100 <= w_v3.v - v1)) {
        v2 = ((int64_t (*)(int64_t))((vfunc_t *)DAT_1438a0480))((int64_t)w_v3.v);
        if (v2 == 0) {
            return 0x15;
        }
        memcpy((void *)(v2),(const void *)(*(uint64_t *)(a1 + 0x20)),(int64_t)*(int *)(a1 + 0x60));
        *(int64_t *)(a1 + 0x48) = *(int64_t *)(a1 + 0x48) + (v2 - *(int64_t *)(a1 + 0x20));
        if (0x1000 < *(int *)(a1 + 0x60)) {
            ((void (*)(int64_t))((vfunc_t *)DAT_1438a0488))(*(int64_t *)(a1 + 0x20));
        }
        *(int64_t *)(a1 + 0x20) = v2;
        *(int *)(a1 + 0x60) = w_v3.v;
        return 0;
    }
    return 0x48;
}
}   // namespace f4m_142343d80

// @f4 0x142343e30
namespace f4m_142343e30 {
// PCRE 8.21 digitab (pcre_compile.c): character class table; bit 0x04 (ctype_digit) marks the decimal digits
extern const unsigned char DAT_142eff4b0[];

// src: PCRE 8.21 (pcre_compile.c); static there
// checks whether the text after a { is a counted repeat: {n}, {n,} or {n,m}
int is_counted_repeat(const unsigned char* p)
{
    if ((DAT_142eff4b0[*p++] & 0x04) == 0) return 0;
    while ((DAT_142eff4b0[*p] & 0x04) != 0) p++;
    if (*p == '}') return 1;

    if (*p++ != ',') return 0;
    if (*p == '}') return 1;

    if ((DAT_142eff4b0[*p++] & 0x04) == 0) return 0;
    while ((DAT_142eff4b0[*p] & 0x04) != 0) p++;

    return (*p == '}');
}
}   // namespace f4m_142343e30
