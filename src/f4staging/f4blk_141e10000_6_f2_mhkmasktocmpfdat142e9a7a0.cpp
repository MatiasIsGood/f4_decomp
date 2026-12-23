// src/f4staging/f4blk_141e10000_6_f2_mhkmasktocmpfdat142e9a7a0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HK_MASKTOCMP_F DAT_142e9a7a0
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
extern "C"
{
    extern const __declspec(align(16)) int DAT_142e9a7a0[16 * 4];   // comparison masks
    extern const float DAT_142c9bdc0;                               // smallest positive float
}

// @f4 0x141e169a0
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141e169a0 {
// Mask table of this unit's Havok build: 16 entries of four lanes, indexed by
// the comparison mask in hkVector4fComparison::set().

#define HK_MASKTOCMP_F DAT_142e9a7a0


// src: PDB 1.10.155
class bhkCharacterController;

// The base only contributes the vtable pointer and the reference count, so the
// support arrays of the derived controller start at offset 0x10.
// src: PDB 1.10.155
class bhkICharOrientationController : public hkReferencedObject
{
public:
    virtual void UpdateSupportQueryLocationsImpl(bhkCharacterController* character);
    virtual void AddToClosestSupportImpl(const hkVector4f& arPosC);
};

// src: PDB 1.10.155
class bhkQuadOrientationController : public bhkICharOrientationController
{
public:
    hkVector4f SupportQueryPosA_WS[4];      // 0x10
    hkVector4f SupportQueryPosA_BS[4];      // 0x50
    hkVector4f SupportHeight[4];            // 0x90
    unsigned int SupportHeightCount[4];     // 0xd0

    // src: PC_PDB_2019 0x141e169a0
    virtual void AddToClosestSupportImpl(const hkVector4f& arPosC);
};

// Adds the world position to the support height of the closest of the four
// support query positions, in the horizontal plane.
void bhkQuadOrientationController::AddToClosestSupportImpl(const hkVector4f& arPosC)
{
    hkSimdFloat32 closestLenSqr;
    hkUint32 closest = 0;

    for (hkUint32 i = 0; i < 4; ++i)
    {
        hkVector4f delta;
        delta.setSub(arPosC, SupportQueryPosA_WS[i]);

        const hkSimdFloat32 lenSqr = delta.dot<2>(delta);
        if ( i == 0 )
        {
            closestLenSqr = lenSqr;
        }
        else if ( closestLenSqr.isGreater(lenSqr) )
        {
            closest = i;
            closestLenSqr = lenSqr;
        }
    }

    // A support height that still holds the reset value has not been
    // accumulated yet.
    if ( SupportHeight[closest].getComponent(2).getReal() == DAT_142c9bdc0 )
        SupportHeight[closest] = arPosC;
    else
        SupportHeight[closest].add(arPosC);

    ++SupportHeightCount[closest];
}
}   // namespace f4m_141e169a0
#pragma pop_macro("HK_MASKTOCMP_F")
