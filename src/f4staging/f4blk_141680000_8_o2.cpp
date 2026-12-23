// src/f4staging/f4blk_141680000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141688270
namespace f4m_141688270 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_141688270 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_141688270 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_141688270*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_141688270 { uint8_t data[48]; };

struct DynamicStack_141688270 {
    Slot_141688270* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_141688270* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_141688270(int32_t cap);
    __forceinline ~DynamicStack_141688270();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_141688270 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_141688270* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_141688270* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_141688270(hkLifoAllocator_141688270* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_141688270(hkLifoAllocator_141688270* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_141688270::DynamicStack_141688270(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_141688270* alloc = (hkLifoAllocator_141688270*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_141688270) + 0x7f) & ~0x7f;
    Slot_141688270* p = (Slot_141688270*)FastBlockAlloc_141688270(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_141688270::~DynamicStack_141688270() {
    Slot_141688270* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_141688270) + 0x7f) & ~0x7f;
    hkLifoAllocator_141688270* alloc = (hkLifoAllocator_141688270*)TlsGetValue(DAT_145b02960);
    FastBlockFree_141688270(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_141688270));
    }
}

extern "C" void FUN_1416870e0(const void* tree, DynamicStack_141688270& stack, void* query);

// src: PC_PDB_2019 0x141688270
void unary_141688270(const void* tree, void* query) {
    DynamicStack_141688270 stack(64);
    FUN_1416870e0(tree, stack, query);
}
}   // namespace f4m_141688270

// @f4 0x1416883a0
namespace f4m_1416883a0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

struct hkLifoAllocator_1416883a0 {
    uint8_t unk00[0x10];
    int32_t slabSize;
    uint8_t* cur;
    uint8_t* end;
    uint8_t* firstNonLifoEnd;
};

struct hkMemoryAllocator_1416883a0 {
    void (**vtbl)(void);
    __forceinline void bufFree(void* p, int32_t numBytes) {
        ((void (*)(hkMemoryAllocator_1416883a0*, void*, int32_t))vtbl[4])(this, p, numBytes);
    }
};

struct Slot_1416883a0 { uint8_t data[48]; };

struct DynamicStack_1416883a0 {
    Slot_1416883a0* data;
    int32_t size;
    uint32_t capacityAndFlags;
    Slot_1416883a0* initialStorage;
    int32_t initialCapacity;

    __forceinline DynamicStack_1416883a0(int32_t cap);
    __forceinline ~DynamicStack_1416883a0();
};

extern "C" {
extern uint32_t DAT_145b02960;
extern hkMemoryAllocator_1416883a0 DAT_14382a4d0;
void* FUN_141506f20(hkLifoAllocator_1416883a0* self, int32_t numBytes);
void FUN_141507190(hkLifoAllocator_1416883a0* self, void* p, int32_t numBytes);
}

static __forceinline void* FastBlockAlloc_1416883a0(hkLifoAllocator_1416883a0* alloc, int32_t numBytes) {
    uint8_t* p = alloc->cur;
    uint8_t* next = p + numBytes;
    if (alloc->slabSize >= numBytes && next <= alloc->end) {
        alloc->cur = next;
        return p;
    }
    return FUN_141506f20(alloc, numBytes);
}

static __forceinline void FastBlockFree_1416883a0(hkLifoAllocator_1416883a0* alloc, void* p, int32_t numBytes) {
    int32_t aligned = (numBytes + 0xf) & ~0xf;
    if (numBytes <= alloc->slabSize && (uint8_t*)p + aligned == alloc->cur && alloc->firstNonLifoEnd != p) {
        alloc->cur = (uint8_t*)p;
        return;
    }
    FUN_141507190(alloc, p, aligned);
}

__forceinline DynamicStack_1416883a0::DynamicStack_1416883a0(int32_t cap) {
    data = 0;
    size = 0;
    capacityAndFlags = 0x80000000u;
    initialCapacity = cap;
    hkLifoAllocator_1416883a0* alloc = (hkLifoAllocator_1416883a0*)TlsGetValue(DAT_145b02960);
    int32_t bytes = (cap * (int32_t)sizeof(Slot_1416883a0) + 0x7f) & ~0x7f;
    Slot_1416883a0* p = (Slot_1416883a0*)FastBlockAlloc_1416883a0(alloc, bytes);
    data = p;
    initialStorage = p;
    capacityAndFlags = (uint32_t)cap | 0x80000000u;
}

__forceinline DynamicStack_1416883a0::~DynamicStack_1416883a0() {
    Slot_1416883a0* init = initialStorage;
    if (init == data) {
        size = 0;
    }
    int32_t bytes = (initialCapacity * (int32_t)sizeof(Slot_1416883a0) + 0x7f) & ~0x7f;
    hkLifoAllocator_1416883a0* alloc = (hkLifoAllocator_1416883a0*)TlsGetValue(DAT_145b02960);
    FastBlockFree_1416883a0(alloc, init, bytes);
    size = 0;
    int32_t capFlags = (int32_t)capacityAndFlags;
    if (capFlags >= 0) {
        int32_t cap = capFlags & 0x3fffffff;
        DAT_14382a4d0.bufFree(data, cap * (int32_t)sizeof(Slot_1416883a0));
    }
}

extern "C" void FUN_141687980(const void* tree, DynamicStack_1416883a0& stack, void* query);

// src: PC_PDB_2019 0x1416883a0
void unary_1416883a0(const void* tree, void* query) {
    DynamicStack_1416883a0 stack(64);
    FUN_141687980(tree, stack, query);
}
}   // namespace f4m_1416883a0

// @f4 0x1416884d0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416884d0 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfda0;

// src: PC_PDB_2019 0x1416884d0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x1416884d0
template <>
void hkcdSimdTreeUtils::updateNmp<1>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfda0);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}
}   // namespace f4m_1416884d0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688760
#pragma push_macro("g_vectorfConstants")
namespace f4m_141688760 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd90;

// src: PC_PDB_2019 0x141688760
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141688760
template <>
void hkcdSimdTreeUtils::updateNmp<2>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd90);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_141688760
#pragma pop_macro("g_vectorfConstants")

// @f4 0x1416889f0
#pragma push_macro("g_vectorfConstants")
namespace f4m_1416889f0 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd80;

// src: PC_PDB_2019 0x1416889f0
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x1416889f0
template <>
void hkcdSimdTreeUtils::updateNmp<3>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd80);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_1416889f0
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688c80
#pragma push_macro("g_vectorfConstants")
namespace f4m_141688c80 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd70;

// src: PC_PDB_2019 0x141688c80
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141688c80
template <>
void hkcdSimdTreeUtils::updateNmp<4>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd70);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_141688c80
#pragma pop_macro("g_vectorfConstants")

// @f4 0x141688f10
#pragma push_macro("g_vectorfConstants")
namespace f4m_141688f10 {
#define g_vectorfConstants DAT_143828450
#undef g_vectorfConstants

extern "C" const __m128 DAT_142dbfd60;

// src: PC_PDB_2019 0x141688f10
struct hkcdFourAabb
{
    hkVector4f m_lx;
    hkVector4f m_hx;
    hkVector4f m_ly;
    hkVector4f m_hy;
    hkVector4f m_lz;
    hkVector4f m_hz;
};

struct hkcdSimdTree
{
    struct Node : hkcdFourAabb
    {
        unsigned int m_data[4];
    };

    struct TransposedAabb : hkcdFourAabb
    {
    };
};

namespace hkcdSimdTreeUtils
{
template <int Mask>
void updateNmp(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp);
}

// src: PC_PDB_2019 0x141688f10
template <>
void hkcdSimdTreeUtils::updateNmp<5>(const hkcdSimdTree::Node* node,
    const hkcdSimdTree::TransposedAabb* __restrict aabb,
    hkcdSimdTree::TransposedAabb* __restrict nmp)
{
    const hkcdFourAabb& query = *aabb;
    const hkcdFourAabb& nodeBounds = *node;
    hkcdFourAabb& region = *nmp;

    hkVector4f ms_lo_x, ms_hi_x, ms_lo_y, ms_hi_y, ms_lo_z, ms_hi_z;
    ms_hi_x.setSub(nodeBounds.m_hx, aabb->m_lx);
    ms_lo_x.setSub(nodeBounds.m_lx, query.m_hx);
    ms_hi_y.setSub(nodeBounds.m_hy, aabb->m_ly);
    ms_lo_y.setSub(nodeBounds.m_ly, query.m_hy);
    ms_hi_z.setSub(nodeBounds.m_hz, query.m_lz);
    ms_lo_z.setSub(nodeBounds.m_lz, query.m_hz);

    hkVector4f zero = hkVector4f::getZero();
    hkVector4f clp_x, clp_y, clp_z;
    clp_x.setMin(zero, ms_hi_x);
    clp_x.setMax(clp_x, ms_lo_x);
    clp_y.setMin(zero, ms_hi_y);
    clp_y.setMax(clp_y, ms_lo_y);
    clp_z.setMin(zero, ms_hi_z);
    clp_z.setMax(clp_z, ms_lo_z);

    hkVector4f sq_x, sq_y, sq_z;
    sq_x.setMul(clp_x, clp_x);
    sq_y.setMul(clp_y, clp_y);
    sq_z.setMul(clp_z, clp_z);

    const hkVector4fComparison neg_x = clp_x.lessZero();
    const hkVector4fComparison neg_y = clp_y.lessZero();
    const hkVector4fComparison neg_z = clp_z.lessZero();

    hkVector4f h_bounds = hkVector4f::getConstant<HK_QUADREAL_MAX>();
    hkVector4f l_bounds;
    l_bounds.setZero();
    l_bounds.sub(h_bounds);

    const hkVector4fComparison c_m = hkVector4fComparison::convert(DAT_142dbfd60);

    // Use the axes with the greatest separation in each active lane.
    hkVector4fComparison invalid_x, invalid_y, invalid_z;
    invalid_x.setOr(sq_x.less(sq_z), sq_x.less(sq_y));
    invalid_y.setOr(sq_y.less(sq_z), sq_y.less(sq_x));
    invalid_z.setOr(sq_z.less(sq_y), sq_z.less(sq_x));
    invalid_x.setOr(invalid_x, c_m);
    invalid_y.setOr(invalid_y, c_m);
    invalid_z.setOr(invalid_z, c_m);

    hkVector4f prj_x, prj_y, prj_z;
    prj_x.setSelect(neg_x, aabb->m_lx, query.m_hx);
    prj_x.add(clp_x);
    prj_y.setSelect(neg_y, aabb->m_ly, query.m_hy);
    prj_y.add(clp_y);
    prj_z.setSelect(neg_z, query.m_lz, query.m_hz);
    prj_z.add(clp_z);

    hkVector4f c_x, c_y, c_z;
    c_x.setSelect(neg_x, l_bounds, h_bounds);
    c_y.setSelect(neg_y, l_bounds, h_bounds);
    c_z.setSelect(neg_z, l_bounds, h_bounds);

    hkVector4f bnd_x, bnd_y, bnd_z;
    bnd_x.setSelect(invalid_x, c_x, prj_x);
    bnd_y.setSelect(invalid_y, c_y, prj_y);
    bnd_z.setSelect(invalid_z, c_z, prj_z);

    c_x.setSelect(neg_x, h_bounds, l_bounds);
    c_y.setSelect(neg_y, h_bounds, l_bounds);
    c_z.setSelect(neg_z, h_bounds, l_bounds);

    hkVector4f lo_x, hi_x, lo_y, hi_y, lo_z, hi_z;
    lo_x.setMin(bnd_x, c_x);
    lo_x.setMax(lo_x, region.m_lx);
    lo_y.setMin(bnd_y, c_y);
    lo_y.setMax(lo_y, region.m_ly);
    lo_z.setMin(bnd_z, c_z);
    lo_z.setMax(lo_z, region.m_lz);
    hi_x.setMax(bnd_x, c_x);
    hi_x.setMin(hi_x, region.m_hx);
    hi_y.setMax(bnd_y, c_y);
    hi_y.setMin(hi_y, region.m_hy);
    hi_z.setMax(bnd_z, c_z);
    hi_z.setMin(hi_z, region.m_hz);

    region.m_lx = lo_x;
    region.m_ly = lo_y;
    region.m_lz = lo_z;
    region.m_hx = hi_x;
    region.m_hy = hi_y;
    region.m_hz = hi_z;
}




}   // namespace f4m_141688f10
#pragma pop_macro("g_vectorfConstants")
