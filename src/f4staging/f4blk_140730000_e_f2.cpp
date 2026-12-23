// src/f4staging/f4blk_140730000_e_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x14073e4e0
namespace f4m_14073e4e0 {
struct Point3_14073e4e0
{
    float x;
    float y;
    float z;
    Point3_14073e4e0() {}
    Point3_14073e4e0(const Point3_14073e4e0& o) : x(o.x), y(o.y), z(o.z) {}
    Point3_14073e4e0& operator=(const Point3_14073e4e0& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct HitObject_14073e4e0
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void Release() = 0;

    union
    {
        long countAndFlags;
        struct
        {
            uint16_t count;
            uint16_t flags;
        };
    };
};

struct Query_14073e4e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint32_t unkA8;
    uint32_t material;
    uint64_t unkB0;
    uint64_t unkB8;
    HitObject_14073e4e0* hit;
    uint64_t unkC8;
    uint64_t unkD0;
};

void FUN_140105f20(Query_14073e4e0* query, uint32_t flags, const Point3_14073e4e0* from, const Point3_14073e4e0* to);
void* FUN_1403b49a0(void* cell);
bool FUN_141d70640(void* world, Query_14073e4e0* query);
float FUN_141d72ff0(Query_14073e4e0* query);
extern "C" float sqrtf(float value);
extern float DAT_142c4b1f0;

static inline void RemoveReference(HitObject_14073e4e0* o)
{
    if (o != 0 && o->flags != 0)
    {
        long current;
        long newRefCount;
        do
        {
            current = o->countAndFlags;
            newRefCount = (current & 0xffff0000) | ((current - 1) & 0xffff);
        } while (_InterlockedCompareExchange(&o->countAndFlags, newRefCount, current) != current);
        if ((newRefCount & 0xffff) == 0)
            o->Release();
    }
}

// src: PC_PDB_2019 0x14073e4e0
float FUN_14073e4e0(void* cell, const Point3_14073e4e0* point1, const Point3_14073e4e0* point2)
{
    float dx = point1->x - point2->x;
    float dy = point1->y - point2->y;
    float dz = point1->z - point2->z;
    Query_14073e4e0 query;
    FUN_140105f20(&query, 0x6002a, point1, point2);

    void* world = FUN_1403b49a0(cell);
    float result;
    if (FUN_141d70640(world, &query))
    {
        float fraction = FUN_141d72ff0(&query);
        result = fraction * sqrtf(dy * dy + dx * dx + dz * dz);
        uint32_t surface = query.material & 0x7f;
    if (surface == 3 || surface == 26 || surface == 28)
            result = DAT_142c4b1f0;
    }

    else
        result = DAT_142c4b1f0;

    RemoveReference(query.hit);
    return result;
}
}   // namespace f4m_14073e4e0
