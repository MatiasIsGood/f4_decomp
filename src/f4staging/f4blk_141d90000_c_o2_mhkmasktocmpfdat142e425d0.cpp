// src/f4staging/f4blk_141d90000_c_o2_mhkmasktocmpfdat142e425d0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142e425d0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
extern "C"
{
    extern const __declspec(align(16)) int DAT_142e425d0[16 * 4];
}

// @f4 0x141d9cc10
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141d9cc10 {

#define HK_MASKTOCMP_F DAT_142e425d0


extern const float DAT_1438532c8;

struct BSBound {
    char pad00[0x18];
    NiPoint3 Center;
    NiPoint3 Extents;
};

class bhkCharacterController {
public:
    char pad00[0x1a0];
    hkVector4f RotCenter;

    // src: PC_PDB_2019 0x141d9cc10
    void CreateBoundFromAABB(const hkAabb& arAABB, BSBound& arBound);
};

static __forceinline NiPoint3 hkVectorToNiPoint3(const hkVector4f& src, float scale)
{
    NiPoint3 dst;
    dst.x = src.getComponent(0).getReal() * scale;
    dst.y = src.getComponent(1).getReal() * scale;
    dst.z = src.getComponent(2).getReal() * scale;
    return dst;
}

// src: PC_PDB_2019 0x141d9cc10
void bhkCharacterController::CreateBoundFromAABB(const hkAabb& arAABB, BSBound& arBound)
{
    hkVector4f extents;
    arAABB.getHalfExtents(extents);

    hkVector4f center;
    arAABB.getCenter(center);
    center.add(RotCenter);

    arBound.Center = hkVectorToNiPoint3(center, 69.99125f);
    arBound.Extents = hkVectorToNiPoint3(extents, 69.99125f);
}
}   // namespace f4m_141d9cc10
#pragma pop_macro("HK_MASKTOCMP_F")
