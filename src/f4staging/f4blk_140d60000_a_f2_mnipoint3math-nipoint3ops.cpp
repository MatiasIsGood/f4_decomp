// src/f4staging/f4blk_140d60000_a_f2_mnipoint3math-nipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x140d6a5b0
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140d6a5b0 {
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

struct PlayerCharacter_140d6a5b0
{
    uint8_t pad00[0xe00];
    uint8_t flags; // 0xe00
};

struct PlayerSmartPtr_140d6a5b0
{
    PlayerCharacter_140d6a5b0* pPlayer;

    PlayerCharacter_140d6a5b0* operator->() const
    {
        return pPlayer;
    }

    operator bool() const
    {
        return pPlayer != 0;
    }
};

extern PlayerSmartPtr_140d6a5b0 DAT_145aa4388;
extern NiPoint3 DAT_145ac6638;
extern float DAT_145ac65a8[2]; // fLevelDistancesDegrade

// src: PC_PDB_2019 0x140d6a5b0
unsigned int GetDesiredDegradeLevel(const NiPoint3& arLocation, float afAdditionalRadius)
{
    unsigned int uiLevel = 0;
    if (DAT_145aa4388 && (DAT_145aa4388->flags & 0x10) != 0)
        return uiLevel + 2;

    float fDistance = (arLocation - DAT_145ac6638).Length() - afAdditionalRadius;

    const float* pfThreshold = DAT_145ac65a8;
    do
    {
        if (!(fDistance > *pfThreshold))
            break;
        ++uiLevel;
        pfThreshold = DAT_145aa4388 ? pfThreshold + 1 : pfThreshold + 1; // Q14:
    } while (uiLevel < 2);
    return uiLevel;
}
}   // namespace f4m_140d6a5b0
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
