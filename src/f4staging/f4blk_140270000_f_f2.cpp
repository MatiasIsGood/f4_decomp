// src/f4staging/f4blk_140270000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include "NiPoint3.h"

// @f4 0x14027f400
namespace f4m_14027f400 {
struct Quat_14027f400
{
    float x, y, z, w;
};

void FUN_14027f400(Quat_14027f400* q)
{
    float len = sqrtf(q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w);
    float inv = 1.0f / len;
    q->x = q->x * inv;
    q->y = q->y * inv;
    q->z = q->z * inv;
    q->w = q->w * inv;
}
}   // namespace f4m_14027f400

// @f4 0x14027f540
namespace f4m_14027f540 {
extern "C" void FUN_141b10740(uint32_t* hash, const void* key, uint64_t length, uint32_t seed);

struct BSTScatterTableEntry_NiPoint3_uint {
    NiPoint3 key;
    uint8_t pad0C[4];
    BSTScatterTableEntry_NiPoint3_uint* next;
};

struct BSTScatterTableBase_NiPoint3_uint {
    uint8_t pad0[4];
    uint32_t capacity;
    uint8_t pad8[8];
    BSTScatterTableEntry_NiPoint3_uint* sentinel;
    uint8_t pad18[8];
    BSTScatterTableEntry_NiPoint3_uint* pTable;

    bool QContainsKeyImpl(const NiPoint3& aKey) const;
};

// src: PC_PDB_2019 0x14027f540
bool BSTScatterTableBase_NiPoint3_uint::QContainsKeyImpl(const NiPoint3& aKey) const
{
    uint32_t hash;
    FUN_141b10740(&hash, &aKey, 12, 0);
    BSTScatterTableEntry_NiPoint3_uint* result = 0;
    if (pTable) {
        BSTScatterTableEntry_NiPoint3_uint* entry = &pTable[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key.x == aKey.x && entry->key.y == aKey.y && entry->key.z == aKey.z) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return result ? true : false;
}
}   // namespace f4m_14027f540
