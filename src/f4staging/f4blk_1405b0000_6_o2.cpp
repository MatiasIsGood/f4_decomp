// src/f4staging/f4blk_1405b0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405b6f40
namespace f4m_1405b6f40 {
struct HashEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    HashEntry* next;
};

extern HashEntry* DAT_1437153c0;
extern uint32_t DAT_1437153a4;
extern HashEntry* DAT_1437153b0;

void FUN_141b107a0(uint32_t* out, uint32_t key, int seed);
void FUN_141b42850(void* dst, void* src);

struct Source {
    uint8_t pad0[0x14];
    uint32_t id;
};

bool FUN_1405b6f40(Source* src, void* dst)
{
    uint32_t key = src->id;
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    HashEntry* found = 0;
    HashEntry* table = DAT_1437153c0;
    if (table) {
        HashEntry* e = (HashEntry*)((uint8_t*)table + (uint64_t)((DAT_1437153a4 - 1) & hash) * 24);
        if (e && e->next) {
            HashEntry* end = DAT_1437153b0;
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        FUN_141b42850(dst, (uint8_t*)found + 8);
    }
    return ok;
}
}   // namespace f4m_1405b6f40
