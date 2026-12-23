// src/f4staging/f4blk_142010000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>

// @f4 0x142010160
namespace f4m_142010160 {
struct hclBufferLayout
{
    uint8_t m_elementsLayout[16];
    uint8_t m_slots[8];
    uint8_t m_numSlots;
    uint8_t m_triangleFormat;
};

hclBufferLayout* FUN_142010160(hclBufferLayout* apArg1)
{
    *(unsigned int*)((uint8_t*)apArg1 + 0x16) = 0x2000000;
    *(uint32_t*)apArg1 = 0xfa;
    *(uint64_t*)((uint8_t*)apArg1 + 0xc) = 0xfa;
    *(uint32_t*)((uint8_t*)apArg1 + 4) = 0xfa;
    *(uint32_t*)((uint8_t*)apArg1 + 8) = 0xfa;
    apArg1->m_slots[4] = 0x0;
    apArg1->m_slots[5] = 0x0;
    return apArg1;
}
}   // namespace f4m_142010160

// @f4 0x142010590
namespace f4m_142010590 {
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* tag;
        hkUint32 time;
    };

    char* start;
    char* current;
    char* end;
    char* limit;

    void recordTimer(const char* tag)
    {
        if (current < limit)
        {
            TimerCommand* entry = reinterpret_cast<TimerCommand*>(current);
            entry->tag = tag;
            entry->time = static_cast<hkUint32>(__rdtsc());
            current = reinterpret_cast<char*>(entry + 1);
        }
    }
};

enum hclConstraintSetType;

class hclConstraintSet : public hkReferencedObject
{
    hkStringPtr name;
    hclConstraintSetType type;
};

class hclCompressibleLinkConstraintSetMx : public hclConstraintSet
{
    struct Batch;
    struct Single
    {
        float maxDistance;
        float minDistance;
        float weightA;
        float weightB;
        hkUint16 indexA;
        hkUint16 indexB;
    };

    hkArray<Batch> m_batches;
    hkArray<Single> m_singles;
    void _solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const;
};

// src: PC_PDB_2019 0x142010590
void hclCompressibleLinkConstraintSetMx::_solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const
{
    const unsigned int count = m_singles.getSize();
    hkMonitorStream* timer = static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18));
    timer->recordTimer("TtSingle Compressible Links");
    for (unsigned int i = 0; i < count; ++i)
    {
        const Single& link = m_singles[i];
        const hkSimdFloat32 weightA(constraintStiffness.getReal() * link.weightA);
        const hkSimdFloat32 weightB(constraintStiffness.getReal() * link.weightB);
        hkVector4f& a = positions[link.indexA];
        hkVector4f& b = positions[link.indexB];
        const hkSimdFloat32 maxDistance = hkSimdFloat32::fromFloat(link.maxDistance);
        const hkSimdFloat32 minDistance = hkSimdFloat32::fromFloat(link.minDistance);
        hkVector4f direction;
        direction.setSub(b, a);
        const hkSimdFloat32 distance = direction.fastNormalizeWithLength3();
        hkSimdFloat32 correction;
        hkSimdFloat32 zero;
        zero.setZero();
        correction.setSelect(maxDistance.lessEqual(distance), distance - maxDistance, zero);
        correction.setSelect(distance.lessEqual(minDistance), distance - minDistance, correction);
        a.addMul(correction * weightA, direction);
        b.addMul(correction * weightB, direction);
    }
    timer->recordTimer(DAT_142c630d0);
}
}   // namespace f4m_142010590

// @f4 0x1420107e0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1420107e0 {
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#define g_vectorfConstants DAT_143828450

// src: PC_PDB_2019 0x1420107e0
unsigned hkcdIntersectAabbTriangle(const hkAabb &aabb, const hkVector4f &triA,
                                   const hkVector4f &triB,
                                   const hkVector4f &triC) {
  hkAabb triangleBounds;
  triangleBounds.m_max = triA;
  triangleBounds.m_min = triA;
  triangleBounds.includePoint(triB);
  triangleBounds.includePoint(triC);
  if (!aabb.overlaps(triangleBounds))
    return 0;
  hkVector4f center, half;
  aabb.getCenter(center);
  aabb.getHalfExtents(half);
  hkVector4f a, b, c, ab, bc, ca;
  a.setSub(triA, center);
  b.setSub(triB, center);
  c.setSub(triC, center);
  ab.setSub(triB, triA);
  bc.setSub(triC, triB);
  ca.setSub(triA, triC);
  for (int axis = 0; axis < 3; ++axis) {
    const hkVector4f &basis =
        hkVector4f::getConstant(hkVectorConstant(HK_QUADREAL_1000 + axis));
    hkVector4f u, v, w;
    u.setCross(basis, ab);
    v.setCross(basis, bc);
    w.setCross(basis, ca);
    hkVector4f pa, pb, pc;
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(a, u, v, w, pa);
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(b, u, v, w, pb);
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(c, u, v, w, pc);
    hkVector4f lo, hi;
    lo.setMin(pa, pb);
    lo.setMin(lo, pc);
    hi.setMax(pa, pb);
    hi.setMax(hi, pc);
    hi.setNeg<4>(hi);
    hi.setMax(hi, lo);
    u.setAbs(u);
    v.setAbs(v);
    w.setAbs(w);
    hkVector4f radii;
    hkVector4UtilImpl<hkFloat32>::dot3_1vs3(half, u, v, w, radii);
    if (radii.less(hi).anyIsSet<hkVector4ComparisonMask::MASK_XYZ>())
      return 0;
  }
  hkVector4f plane;
  plane.setCross(ab, bc);
  plane.normalize<3>();
  plane.setW(-plane.dot<3>(a));
  plane.setAbs(plane);
  return plane.getComponent<3>() <= plane.dot<3>(half);
}
}   // namespace f4m_1420107e0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x142010e50
namespace f4m_142010e50 {
// hkMonitorStream thread-local slot and the shared timer-end marker string.
extern unsigned long DAT_145b02f18;
extern const char DAT_142c630d0[];

class hkMonitorStream
{
public:
    struct TimerCommand
    {
        const char* m_commandAndMonitor;
        hkUint32 m_time0;
        hkUint32 m_time1;
    };

    static hkMonitorStream* getInstance() { return static_cast<hkMonitorStream*>(TlsGetValue(DAT_145b02f18)); }

    void timerCommand(const char* commandAndMonitor)
    {
        if (m_end < m_capacityMinus16)
        {
            TimerCommand* command = reinterpret_cast<TimerCommand*>(m_end);
            command->m_commandAndMonitor = commandAndMonitor;
            command->m_time0 = static_cast<hkUint32>(__rdtsc());
            m_end = reinterpret_cast<char*>(command + 1);
        }
    }

    char* m_start;
    char* m_end;
    char* m_capacity;
    char* m_capacityMinus16;
};

class hclConstraintSet : public hkReferencedObject
{
public:
    const char* m_name;
    hkUint32 m_constraintId;
    hkUint32 m_type;
};

class hclStretchLinkConstraintSetMx : public hclConstraintSet
{
public:
    struct Batch
    {
        hkReal m_data[16];
    };

    struct Single
    {
        hkReal m_restLength;
        hkReal m_stiffness;
        hkUint32 m_particleA;
        hkUint32 m_particleB;
    };

    void _solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const;

    hkArray<Batch, hkContainerHeapAllocator> m_batches;    // 0x20
    hkArray<Single, hkContainerHeapAllocator> m_singles;   // 0x30
};

// src: PC_PDB_2019 0x142010e50
void hclStretchLinkConstraintSetMx::_solveSingles(hkVector4f* positions, const hkSimdFloat32& constraintStiffness) const
{
    const hkUint32 numSingles = m_singles.getSize();
    hkMonitorStream* monitor = hkMonitorStream::getInstance();
    monitor->timerCommand("TtSingle Stretch Links");

    const Single* single = m_singles.begin();
    for (hkUint32 i = 0; i < numSingles; ++i)
    {
        hkMath::prefetch128(single + 1);

        // Q14: the link's rest length and stiffness are read before the particle references (read after them, the
        // stiffness and the direction trade xmm registers)
        const hkSimdFloat32 restLength = hkSimdFloat32::fromFloat(single->m_restLength);
        const hkSimdFloat32 stiffness = hkSimdFloat32::fromFloat(single->m_stiffness);
        hkVector4f& particleB = positions[single->m_particleB];
        const hkVector4f& particleA = positions[single->m_particleA];

        hkVector4f direction; direction.setSub(particleB, particleA);
        const hkSimdFloat32 lengthSquared = direction.dot<3>(direction);
        const hkSimdFloat32 invLength = lengthSquared.sqrtInverse<HK_ACC_12_BIT, HK_SQRT_SET_ZERO>();
        direction.mul(invLength);   // Q14: normalized before the length is formed (game order of the two multiplies)
        hkSimdFloat32 length; length.setMul(invLength, lengthSquared);
        hkSimdFloat32 correction; correction.setSub(restLength, length);
        correction.setMin(correction, hkSimdFloat32(0.0f));
        correction.mul(stiffness);
        correction.mul(constraintStiffness);

        particleB.addMul(correction, direction);
    }

    monitor->timerCommand(DAT_142c630d0);
}
}   // namespace f4m_142010e50
