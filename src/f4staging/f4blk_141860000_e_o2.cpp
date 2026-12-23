// src/f4staging/f4blk_141860000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x14186ed10
namespace f4m_14186ed10 {
extern "C" {
extern const __m128 DAT_143828730;
extern const int DAT_142dcb9d0[16];
}

namespace hkcdSimdTreeUtils {
struct CompactAndCount_GenericSimd {
    static int compactAndCount(const hkVector4fComparison& comp, const hkIntVector& vIn0,
                               const hkIntVector& vIn1, hkIntVector* __restrict vOut0,
                               hkIntVector* __restrict vOut1);
};
}

// src: PC_PDB_2019 0x14186ed10
int hkcdSimdTreeUtils::CompactAndCount_GenericSimd::compactAndCount(
    const hkVector4fComparison& comp, const hkIntVector& vIn0,
    const hkIntVector& vIn1, hkIntVector* __restrict vOut0,
    hkIntVector* __restrict vOut1)
{
    hkVector4f keys;
    keys.m_quad = _mm_and_ps(comp.m_mask, DAT_143828730);

    hkIntVector s0, s1;
    {
        hkVector4f kSwap, kHigh, kLow;
        kSwap.setPermutation<hkVectorPermutation::YXWZ>(keys);
        kHigh.setPermutation<hkVectorPermutation::YYWW>(keys);
        kLow.setPermutation<hkVectorPermutation::XXZZ>(keys);
        const hkVector4fComparison cmp = kLow.less(kHigh);
        keys.setSelect(cmp, kSwap, keys);

        hkIntVector t0, t1;
        t0.setPermutation<hkVectorPermutation::YXWZ>(vIn0);
        t1.setPermutation<hkVectorPermutation::YXWZ>(vIn1);
        s0.setSelect(cmp, t0, vIn0);
        s1.setSelect(cmp, t1, vIn1);
    }
    {
        hkVector4f kSwap, kLow, kHigh;
        kSwap.setPermutation<hkVectorPermutation::ZWXY>(keys);
        kLow.setPermutation<hkVectorPermutation::XYXY>(keys);
        kHigh.setPermutation<hkVectorPermutation::ZWZW>(keys);
        const hkVector4fComparison cmp = kLow.less(kHigh);
        keys.setSelect(cmp, kSwap, keys);

        hkIntVector t0, t1;
        t0.setPermutation<hkVectorPermutation::ZWXY>(s0);
        t1.setPermutation<hkVectorPermutation::ZWXY>(s1);
        s0.setSelect(cmp, t0, s0);
        s1.setSelect(cmp, t1, s1);
    }
    {
        hkVector4f kSwap, kLow, kHigh;
        kSwap.setPermutation<hkVectorPermutation::XZYW>(keys);
        kLow.setPermutation<hkVectorPermutation::XYYW>(keys);
        kHigh.setPermutation<hkVectorPermutation::XZZW>(keys);
        const hkVector4fComparison cmp = kLow.less(kHigh);
        keys.setSelect(cmp, kSwap, keys);

        hkIntVector t0, t1;
        t0.setPermutation<hkVectorPermutation::XZYW>(s0);
        t1.setPermutation<hkVectorPermutation::XZYW>(s1);
        s0.setSelect(cmp, t0, s0);
        s1.setSelect(cmp, t1, s1);
    }
    vOut0->m_quad = s0.m_quad;
    vOut1->m_quad = s1.m_quad;
    return DAT_142dcb9d0[comp.getMask()];
}
}   // namespace f4m_14186ed10

// @f4 0x14186ef70
namespace f4m_14186ef70 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    Object2* m800; // +0x800
    int m808; // +0x808
};

struct Object2
{
    virtual void vf0();
    virtual void vf1(Object*, void*, int);
};


void FUN_14186ef70(Object* apArg1)
{
    if (apArg1->m808 > 0)
    {
        apArg1->m800->vf1(apArg1, &apArg1->m400, apArg1->m808);
        apArg1->m808 = 0;
    }
}
}   // namespace f4m_14186ef70

// @f4 0x14186efe0
namespace f4m_14186efe0 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x400];
    unsigned char m400; // +0x400
    uint8_t pad401[0x3ff];
    Object3* m800; // +0x800
    int m808; // +0x808
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(void*, void*, int);
};


void FUN_14186efe0(Object* apArg1)
{
    void* value2 = apArg1->m10;
    if (apArg1->m10->m808 >= 0xc0)
    {
        Object2* value = apArg1->m10;
        apArg1->m10->m800->vf1(apArg1->m10, &apArg1->m10->m400, apArg1->m10->m808);
        value->m808 = 0;
        value2 = value;
    }
}
}   // namespace f4m_14186efe0
