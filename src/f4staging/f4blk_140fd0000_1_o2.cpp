// src/f4staging/f4blk_140fd0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140fd1d60
namespace f4m_140fd1d60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BGSMaterialType;
class Projectile;
class TESObjectREFR;
class NiPoint3;
class NiNode;

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    LIMB_NONE = 0
};
}

struct hknpCollisionResult {
    uint8_t unknown000[0x40];
    uint32_t unknown040;
    uint8_t unknown044[0x4];
    uint32_t unknown048;
    uint32_t unknown04c;
};

BGSMaterialType* FUN_140fd1da0(
    Projectile* projectile,
    TESObjectREFR* target,
    const NiPoint3& point,
    uint32_t firstValue,
    uint32_t secondValue,
    uint32_t thirdValue,
    NiNode* node,
    BGSBodyPartDefs::LIMB_ENUM limb);

BGSMaterialType* FUN_140fd1d60(
    Projectile* projectile,
    TESObjectREFR* target,
    const NiPoint3& point,
    const hknpCollisionResult& collisionResult,
    NiNode* node,
    BGSBodyPartDefs::LIMB_ENUM limb)
{
    uint32_t thirdValue = collisionResult.unknown048;
    return FUN_140fd1da0(
        projectile,
        target,
        point,
        collisionResult.unknown04c,
        collisionResult.unknown040,
        thirdValue,
        node,
        limb);
}
}   // namespace f4m_140fd1d60
