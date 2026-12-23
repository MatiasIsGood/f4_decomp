// src/f4staging/f4blk_140d70000_0_o2_mhkmasktocmpfdat142d3f0a0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142d3f0a0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int DAT_142d3f0a0[16 * 4];

// @f4 0x140d703b0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("g_vectorfConstants")
namespace f4m_140d703b0 {
#define HK_MASKTOCMP_F DAT_142d3f0a0
#define g_vectorfConstants DAT_143828450

#undef g_vectorfConstants

extern "C" const hkSimdReal DAT_145ac67c0; // Havok-to-world distance scale.

class __declspec(align(16)) NiPoint3A {
public:
    NiPoint3A(const NiPoint3A& point) {
        const __m128 pointX = _mm_load_ss(&point.x);
        const __m128 pointY = _mm_load_ss(&point.y);
        const __m128 pointZ = _mm_load_ss(&point.z);
        _mm_store_ss(&x, pointX);
        _mm_store_ss(&y, pointY);
        _mm_store_ss(&z, pointZ);
    }
    void SetFromHavok(const hkVector4& point) {
        hkVector4 world = point;
        world.mul(DAT_145ac67c0);
        _mm_store_ps(&x, world.getQuad());
    }

private:
    float x, y, z;
};

class bhkNPCollisionObject {
public:
    bool GetAabb(hkAabb& bounds) const;
};

class AIProcess {
public:
    bhkNPCollisionObject* GetPoseBound() const;
};

class Actor {
public:
    NiPoint3A GetUnderWaterLocationOnReference() const;
    bool ShouldBeRagdolled() const;

private:
    uint8_t referenceData[0xD0];
    NiPoint3A location;
    uint8_t actorData[0x300 - 0xE0];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140d703b0
NiPoint3A Actor::GetUnderWaterLocationOnReference() const {
    NiPoint3A result(location);
    if (ShouldBeRagdolled() && pCurrentProcess) {
        const bhkNPCollisionObject* poseBound = pCurrentProcess->GetPoseBound();
        if (poseBound) {
            hkAabb bounds;
            if (poseBound->GetAabb(bounds)) {
                hkVector4 center;
                hkVector4 halfExtents;
                bounds.getCenter(center);
                bounds.getHalfExtents(halfExtents);
                hkSimdReal zero;
                zero.setZero();
                halfExtents.setComponent(0, zero);
                halfExtents.setComponent(1, zero);
                halfExtents.setComponent(3, zero);
                center.sub(halfExtents);
                result.SetFromHavok(center);
            }
        }
    }
    return result;
}
}   // namespace f4m_140d703b0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("g_vectorfConstants")
