// src/f4staging/f4blk_141530000_5_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <xmmintrin.h>
#include <stdint.h>

// @f4 0x1415355a0
namespace f4m_1415355a0 {
// A per-lane comparison result (all bits set where true).
struct LaneMask_1415355a0 {
    __m128 mask;

    void SetLessEqual(const __m128& a_left, const __m128& a_right) { mask = _mm_cmple_ps(a_left, a_right); }
    void SetAnd(const LaneMask_1415355a0& a_left, const LaneMask_1415355a0& a_right) { mask = _mm_and_ps(a_left.mask, a_right.mask); }
    int AllXYZ() const { return (_mm_movemask_ps(mask) & 7) == 7; }
};

// A SIMD vector (x, y, z, unused).
struct Vector_1415355a0 {
    __m128 quad;

    void SetMin(const Vector_1415355a0& a_left, const Vector_1415355a0& a_right) { quad = _mm_min_ps(a_left.quad, a_right.quad); }
    void SetMax(const Vector_1415355a0& a_left, const Vector_1415355a0& a_right) { quad = _mm_max_ps(a_left.quad, a_right.quad); }
    void SetSelect(const LaneMask_1415355a0& a_mask, const Vector_1415355a0& a_true, const Vector_1415355a0& a_false)
    {
        quad = _mm_or_ps(_mm_and_ps(a_mask.mask, a_true.quad), _mm_andnot_ps(a_mask.mask, a_false.quad));
    }
};

// Two corners of a box.
struct BoxCorners_1415355a0 {
    Vector_1415355a0 lower;
    Vector_1415355a0 upper;
};

// A pair of boxes: a reference box (+0x10, +0x20) and bounds that are clipped against it (+0x30, +0x40).
struct BoxClip_1415355a0 {
    Vector_1415355a0 unk00;
    Vector_1415355a0 referenceLower;
    Vector_1415355a0 referenceUpper;
    Vector_1415355a0 clipUpper;
    Vector_1415355a0 clipLower;

    int FUN_1415355a0(const BoxCorners_1415355a0& a_box);
};

// Per axis: where the reference box does not reach a_box, the clip bounds are widened to a_box's corner; true when the
// boxes overlap on x, y and z.
int BoxClip_1415355a0::FUN_1415355a0(const BoxCorners_1415355a0& a_box)
{
    LaneMask_1415355a0 upperInside;
    upperInside.SetLessEqual(referenceLower.quad, a_box.upper.quad);
    LaneMask_1415355a0 lowerInside;
    lowerInside.SetLessEqual(a_box.lower.quad, referenceUpper.quad);
    Vector_1415355a0 widenedUpper;
    widenedUpper.SetMax(clipUpper, a_box.upper);
    Vector_1415355a0 widenedLower;
    widenedLower.SetMin(clipLower, a_box.lower);
    clipUpper.SetSelect(upperInside, clipUpper, widenedUpper);
    clipLower.SetSelect(lowerInside, clipLower, widenedLower);
    LaneMask_1415355a0 overlap;
    overlap.SetAnd(upperInside, lowerInside);
    return overlap.AllXYZ();
}
}   // namespace f4m_1415355a0

// @f4 0x141535610
namespace f4m_141535610 {
// A per-lane comparison result (all bits set where true).
struct LaneMask_141535610 {
    __m128 mask;

    void SetLessEqual(const __m128& a_left, const __m128& a_right) { mask = _mm_cmple_ps(a_left, a_right); }
    void SetAnd(const LaneMask_141535610& a_left, const LaneMask_141535610& a_right) { mask = _mm_and_ps(a_left.mask, a_right.mask); }
    int AllXYZ() const { return (_mm_movemask_ps(mask) & 7) == 7; }
};

// A SIMD vector (x, y, z, unused).
struct Vector_141535610 {
    __m128 quad;

    void SetMin(const Vector_141535610& a_left, const Vector_141535610& a_right) { quad = _mm_min_ps(a_left.quad, a_right.quad); }
    void SetMax(const Vector_141535610& a_left, const Vector_141535610& a_right) { quad = _mm_max_ps(a_left.quad, a_right.quad); }
    void SetSelect(const LaneMask_141535610& a_mask, const Vector_141535610& a_true, const Vector_141535610& a_false)
    {
        quad = _mm_or_ps(_mm_and_ps(a_mask.mask, a_true.quad), _mm_andnot_ps(a_mask.mask, a_false.quad));
    }
};

// Two corners of a box.
struct BoxCorners_141535610 {
    Vector_141535610 lower;
    Vector_141535610 upper;
};

// A pair of boxes: a reference box (+0x10, +0x20) and bounds that are clipped against it (+0x30, +0x40).
struct BoxClip_141535610 {
    Vector_141535610 unk00;
    Vector_141535610 referenceLower;
    Vector_141535610 referenceUpper;
    Vector_141535610 clipUpper;
    Vector_141535610 clipLower;

    int FUN_141535610(const BoxCorners_141535610& a_box);
};

// Per axis: where the reference box does not reach a_box, the clip bounds are widened to a_box's corner; true when the
// boxes overlap on x, y and z.
int BoxClip_141535610::FUN_141535610(const BoxCorners_141535610& a_box)
{
    LaneMask_141535610 upperInside;
    upperInside.SetLessEqual(referenceLower.quad, a_box.upper.quad);
    LaneMask_141535610 lowerInside;
    lowerInside.SetLessEqual(a_box.lower.quad, referenceUpper.quad);
    Vector_141535610 widenedUpper;
    widenedUpper.SetMax(clipUpper, a_box.upper);
    Vector_141535610 widenedLower;
    widenedLower.SetMin(clipLower, a_box.lower);
    clipUpper.SetSelect(upperInside, clipUpper, widenedUpper);
    clipLower.SetSelect(lowerInside, clipLower, widenedLower);
    LaneMask_141535610 overlap;
    overlap.SetAnd(upperInside, lowerInside);
    return overlap.AllXYZ();
}
}   // namespace f4m_141535610

// @f4 0x141535c00
namespace f4m_141535c00 {
struct hkMemoryAllocator_141535c00 {
    virtual void Pad0() = 0;
    virtual void Pad1() = 0;
    virtual void Pad2() = 0;
    virtual void Pad3() = 0;
    virtual void BlockFree(void* p, int32_t numBytes) = 0;
};

extern "C" {
extern uint32_t DAT_145b02960;
extern uint8_t DAT_14382a4d0[];
__declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
void* __fastcall FUN_141506f20(void* lifo, int32_t alignedBytes);
void __fastcall FUN_141507190(void* lifo, void* ptr, int32_t numBytes);
void __fastcall FUN_1415392d0(const void* tree, void* stack, void* wrapper);
}

struct Elem_141535c00 {
    uint8_t raw[2];
};

struct hkLifoAllocator_141535c00 {
    uint8_t pad00[0x10];
    int32_t m_slabSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
    void* m_firstNonCachedChunk;
};

struct hkLocalArray_141535c00 {
    Elem_141535c00* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
    Elem_141535c00* m_localMemory;
    int32_t m_initialCapacity;

    __forceinline hkLocalArray_141535c00(int32_t capacity)
        : m_data(0)
        , m_size(0)
        , m_capacityAndFlags(static_cast<int32_t>(0x80000000u))
        , m_initialCapacity(capacity)
    {
        hkLifoAllocator_141535c00* lifo = static_cast<hkLifoAllocator_141535c00*>(TlsGetValue(DAT_145b02960));
        int32_t alignedBytes = ((capacity * static_cast<int32_t>(sizeof(Elem_141535c00))) + 0x7f) & ~0x7f;
        uint8_t* cur = lifo->m_cur;
        uint8_t* next = cur + alignedBytes;
        Elem_141535c00* mem;
        if (alignedBytes <= lifo->m_slabSize && next <= lifo->m_end) {
            lifo->m_cur = next;
            mem = reinterpret_cast<Elem_141535c00*>(cur);
        } else {
            mem = static_cast<Elem_141535c00*>(FUN_141506f20(lifo, alignedBytes));
        }
        m_data = mem;
        m_localMemory = mem;
        m_capacityAndFlags = capacity | static_cast<int32_t>(0x80000000u);
    }

    __forceinline ~hkLocalArray_141535c00() {
        if (m_localMemory == m_data) {
            m_size = 0;
        }
        Elem_141535c00* mem = m_localMemory;
        int32_t alignedBytes = ((m_initialCapacity * static_cast<int32_t>(sizeof(Elem_141535c00))) + 0x7f) & ~0x7f;
        hkLifoAllocator_141535c00* lifo = static_cast<hkLifoAllocator_141535c00*>(TlsGetValue(DAT_145b02960));
        int32_t chunkSize = (alignedBytes + 0xf) & ~0xf;
        if (alignedBytes <= lifo->m_slabSize
            && reinterpret_cast<uint8_t*>(mem) + chunkSize == lifo->m_cur
            && lifo->m_firstNonCachedChunk != mem) {
            lifo->m_cur = reinterpret_cast<uint8_t*>(mem);
        } else {
            FUN_141507190(lifo, mem, chunkSize);
        }
        int32_t cap = m_capacityAndFlags;
        m_size = 0;
        if ((cap & static_cast<int32_t>(0x80000000u)) == 0) {
            reinterpret_cast<hkMemoryAllocator_141535c00*>(DAT_14382a4d0)->BlockFree(
                m_data, (cap & 0x3fffffff) * static_cast<int32_t>(sizeof(Elem_141535c00)));
        }
    }
};

struct Ray_141535c00 {
    __m128 v0;
    __m128 v1;
    __m128 v2;
};

struct Wrapper_141535c00 {
    void* collector;
    uint64_t pad08;
    Ray_141535c00 ray;
    uint32_t pad40;
};

// Allocates a LIFO-backed traversal stack and runs a ray cast tree query.
// src: PC_PDB_2019 0x141535c00
void hkcdTreeQueries_rayCast_141535c00(const void* tree, const Ray_141535c00& ray, void* collector) {
    Wrapper_141535c00 w;
    w.collector = collector;
    w.ray = ray;
    w.pad40 = 0xffffffffu;
    hkLocalArray_141535c00 stack(0x40);
    FUN_1415392d0(tree, &stack, &w);
}
}   // namespace f4m_141535c00
