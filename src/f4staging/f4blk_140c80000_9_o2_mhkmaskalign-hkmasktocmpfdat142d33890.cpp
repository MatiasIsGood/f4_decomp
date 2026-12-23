// src/f4staging/f4blk_140c80000_9_o2_mhkmaskalign-hkmasktocmpfdat142d33890.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142d33890
#include "f4_common.h"
#include "NiPoint3.h"
#include "hkPlanarPrelude.h"

// @f4 0x140c890c0
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_140c890c0 {
// The unit's float comparison mask table (the SDK declares it 16 byte aligned).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F DAT_142d33890

class hknpBSMouseSpringAction;

// hknpBSMouseSpringAction::getLocalPosition
extern const hkVector4f* FUN_141dc20e0(hknpBSMouseSpringAction* action);

// The closure of the lambda TelekinesisEffect.cpp reads a spring action's position with: it captures the point to fill in.
class lambda_0804e018db01211287b2a60eebab23ea
{
public:
    int operator()(const hkRefPtr<hknpBSMouseSpringAction>& arSpringAction) const;

    NiPoint3* pkPosition;   // 0x00: the captured NiPoint3, by reference
};

// Copies the spring action's local position into the captured point, scaled from Havok units to game units
// (69.99125f is the scale the executable keeps as the float constant fHk2BSScaleSC).
// src: PC_PDB_2019 0x140c890c0
int lambda_0804e018db01211287b2a60eebab23ea::operator()(const hkRefPtr<hknpBSMouseSpringAction>& arSpringAction) const
{
    const hkVector4f* worldPosition = FUN_141dc20e0(arSpringAction.val());
    NiPoint3* out = pkPosition;

    // Q14: each component goes through a named float; multiplied straight out of the extraction the registers differ
    hkFloat32 vx = (hkFloat32)worldPosition->getComponent(0);
    out->x = vx * 69.99125f;
    hkFloat32 vy = (hkFloat32)worldPosition->getComponent(1);
    out->y = vy * 69.99125f;
    hkFloat32 vz = (hkFloat32)worldPosition->getComponent(2);
    out->z = vz * 69.99125f;

    return 0;
}
}   // namespace f4m_140c890c0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
