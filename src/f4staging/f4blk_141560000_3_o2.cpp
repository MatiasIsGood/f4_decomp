// src/f4staging/f4blk_141560000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <emmintrin.h>

// @f4 0x141563680
namespace f4m_141563680 {
struct Filter {
    uint64_t pad0[4];
    uint32_t* bits;
};

struct Inner {
    uint64_t pad0;
    Filter* filter;
};

struct BoxA {
    Inner* inner;
    __m128 minA;
    __m128 maxA;
    __m128 minB;
    __m128 maxB;
};

struct BoxB {
    __m128 min;
    __m128 max;
    int32_t id;
};

int FUN_141563680(BoxA* a, BoxB* b)
{
    Filter* filter = a->inner->filter;
    if (filter)
    {
        int id = b->id;
        if (((filter->bits[id / 32] >> (id % 32)) & 1) == 0)
        {
            return 0;
        }
    }

    __m128 mask2 = _mm_cmple_ps(a->minA, b->max);
    __m128 mask1 = _mm_cmple_ps(b->min, a->maxA);

    __m128 newMin = _mm_max_ps(a->minB, b->max);
    __m128 newMax = _mm_min_ps(a->maxB, b->min);

    a->minB = _mm_or_ps(_mm_andnot_ps(mask2, newMin), _mm_and_ps(a->minB, mask2));
    a->maxB = _mm_or_ps(_mm_and_ps(a->maxB, mask1), _mm_andnot_ps(mask1, newMax));

    return (_mm_movemask_ps(_mm_and_ps(mask1, mask2)) & 7) == 7;
}
}   // namespace f4m_141563680

// @f4 0x141563740
namespace f4m_141563740 {
// src: PC_PDB_2019 0x141563740
// hkcdTreeQueries<Dynamic,64,0>::AabbOverlapsNearMissAabbWrapper<...>::processNode

struct BitFilter { char pad0[0x20]; unsigned int* m_bits; };
struct QueryObj { char pad0[8]; BitFilter* m_filter; };
struct NodeSlot { hkAabb m_aabb; int m_key; char pad2[0x0c]; };
struct NodeContext : NodeSlot { const void* m_node; char pad3[8]; };
struct Wrapper { QueryObj* m_query; char pad0[8]; hkAabb m_aabb; hkAabb m_nearMissAabb; };

extern "C" unsigned int FUN_141563740(Wrapper* self, const NodeContext& node)
{
    QueryObj* q = self->m_query;
    BitFilter* filter = q->m_filter;
    if (filter)
    {
        unsigned int* bits = filter->m_bits;
        int key = node.m_key;
        int word = key / 32;
        int bit = key % 32;
        if (((bits[word] >> bit) & 1) == 0)
            return 0;
    }
    return self->m_aabb.overlapsUpdateSmallestNonExtraHitAabb(node.m_aabb, self->m_nearMissAabb);
}
}   // namespace f4m_141563740

// @f4 0x141563800
namespace f4m_141563800 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t FUN_141563800(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace f4m_141563800

// @f4 0x141563870
namespace f4m_141563870 {
// src: reasoned (segment clip against a four-vector bound pair)
//
// Two inclusive range tests build the two masks, then each of the two stored
// bound vectors is blended between "keep" and "clamp", and the caller learns
// whether all three axes overlapped.
__declspec(align(16)) struct Bounds
{
    char pad0[0x10];
    __m128 loA;    // +0x10
    __m128 hiA;    // +0x20
    __m128 loB;    // +0x30
    __m128 hiB;    // +0x40
};

__declspec(align(16)) struct Input
{
    __m128 low;    // +0
    __m128 high;   // +0x10
};

uint32_t FUN_141563800(Bounds *self, Input *in)
{
    __m128 maskHigh;
    auto t1 = self->loA;
    maskHigh = _mm_cmple_ps((t1), (in->high));
    __m128 maskLow;
    auto t2 = in->low;
    maskLow = _mm_cmple_ps((t2), self->hiA);

    __m128 upper = _mm_or_ps(_mm_and_ps(self->loB, maskHigh),
                             _mm_andnot_ps(maskHigh, _mm_max_ps(self->loB, in->high)));
    __m128 lower = _mm_or_ps(_mm_andnot_ps(maskLow, _mm_min_ps(self->hiB, in->low)), _mm_and_ps(self->hiB, maskLow));

    self->loB = upper;
    self->hiB = lower;

    return (7 & _mm_movemask_ps(_mm_and_ps(maskLow, maskHigh))) == 7;
}
}   // namespace f4m_141563870
