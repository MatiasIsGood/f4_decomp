// src/f4staging/f4blk_140400000_c_o2_mhkmasktocmpfdat142c87890.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142c87890
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"
extern "C" __declspec(align(16)) const int DAT_142c87890[16 * 4];

// @f4 0x14040c4f0
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("REFR_SLOT")
#pragma push_macro("REFR_TEN_SLOTS")
namespace f4m_14040c4f0 {

#define HK_MASKTOCMP_F DAT_142c87890

class NiAVObject;

// src: PC_PDB_2019 0x141d7f8a0
class bhkNPCollisionObject {
public:
    bool GetLinearVelocity(hkVector4f& velocity) const;
};

namespace bhkUtilFunctions {
// src: PC_PDB_2019 0x141d8ce70
bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* object);
}

extern "C" const NiPoint3 DAT_145c08da0;

// src: RTTI
class TESObjectREFR {
    // Preserve the primary virtual slots preceding the scene graph accessor.
#define REFR_SLOT(n) virtual void UnmappedSlot##n() = 0;
#define REFR_TEN_SLOTS(n) REFR_SLOT(n##0) REFR_SLOT(n##1) REFR_SLOT(n##2) REFR_SLOT(n##3) REFR_SLOT(n##4) REFR_SLOT(n##5) REFR_SLOT(n##6) REFR_SLOT(n##7) REFR_SLOT(n##8) REFR_SLOT(n##9)
    REFR_TEN_SLOTS(0)
    REFR_TEN_SLOTS(1)
    REFR_TEN_SLOTS(2)
    REFR_TEN_SLOTS(3)
    REFR_TEN_SLOTS(4)
    REFR_TEN_SLOTS(5)
    REFR_TEN_SLOTS(6)
    REFR_TEN_SLOTS(7)
    REFR_TEN_SLOTS(8)
    REFR_TEN_SLOTS(9)
    REFR_TEN_SLOTS(10)
    REFR_TEN_SLOTS(11)
    REFR_TEN_SLOTS(12)
    REFR_TEN_SLOTS(13)

public:
    virtual NiAVObject* Get3D() const; // src: PC_PDB_2019 0x140405e50

private:
    REFR_SLOT(141)
    REFR_SLOT(142)
    REFR_SLOT(143)
    REFR_SLOT(144)
    REFR_SLOT(145)
    REFR_SLOT(146)
    REFR_SLOT(147)
    REFR_SLOT(148)
    REFR_SLOT(149)
    REFR_TEN_SLOTS(15)
    REFR_TEN_SLOTS(16)
    REFR_SLOT(170)
    REFR_SLOT(171)
#undef REFR_TEN_SLOTS
#undef REFR_SLOT

public:
    virtual void GetLinearVelocity(NiPoint3& arVelocity) const;
};

// src: PC_PDB_2019 0x14040c4f0
void TESObjectREFR::GetLinearVelocity(NiPoint3& arVelocity) const
{
    arVelocity.x = DAT_145c08da0.x;
    arVelocity.y = DAT_145c08da0.y;
    arVelocity.z = DAT_145c08da0.z;

    if (NiAVObject* object = Get3D()) {
        hkVector4f linVel = hkVector4f::getConstant<HK_QUADREAL_0>();
        bhkNPCollisionObject* collision = bhkUtilFunctions::FindFirstCollisionObject(object);
        if (collision && collision->GetLinearVelocity(linVel)) {
            // Q14: Use the shared SIMD scale for each component conversion.
            const __m128 scale = _mm_set_ss(1.0f / 0.0142875f);
            _mm_store_ss(&arVelocity.x, _mm_mul_ss(linVel.getComponent(0).m_real, scale));
            arVelocity.y = linVel.getComponent(1).getReal() * _mm_cvtss_f32(scale);
            _mm_store_ss(&arVelocity.z, _mm_mul_ss(linVel.getComponent(2).m_real, scale));
        }
    }
}
}   // namespace f4m_14040c4f0
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("REFR_SLOT")
#pragma pop_macro("REFR_TEN_SLOTS")
