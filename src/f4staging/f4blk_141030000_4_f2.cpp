// src/f4staging/f4blk_141030000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "AITimeStamp.h"
#include "BSTArray_inst.h"
#include "BSTArray.h"
#include "Setting.h"
#include <float.h>

// @f4 0x141034950
namespace f4m_141034950 {
extern const float DAT_142c48d68;
extern float DAT_145ac7a08;
extern SettingT<GameSettingCollection>* DAT_1437b83e8[16];
extern SettingT<GameSettingCollection>* DAT_1437b8408[4];

struct CombatSearchLocation
{
    uint8_t pad00[0x18];
    uint32_t actorHandle;
    int32_t typeIndex;
    AITimeStamp timestamp;
    uint8_t pad24[0x04];
    uint8_t flags;
    uint8_t pad29[0x07];
};

struct CombatTargetHandle
{
    uint32_t handle;
};

static inline int GetLocationPriority(float afScore)
{
    for (int i = 3; i > 0; --i)
    {
        if (afScore >= DAT_1437b8408[i]->uValue.f)
            return i;
    }
    return 0;
}

struct CombatSearchLocationFunctor
{
    CombatTargetHandle** ppTarget;

    bool operator()(const CombatSearchLocation& arLocation, const int&) const
    {
        if (arLocation.actorHandle != (*ppTarget)->handle)
            return false;

        float fScore = DAT_1437b83e8[arLocation.typeIndex]->uValue.f;
        if (GetLocationPriority(fScore) >= 2 && (arLocation.flags & 1) == 0)
        {
            float fTimestamp = arLocation.timestamp.fTimeStamp;
            float fRemaining = 0.0f;
            if (fTimestamp > -FLT_MAX && fTimestamp < DAT_142c48d68)
                fRemaining = fScore - (DAT_145ac7a08 - fTimestamp);
            if (fRemaining > 0.0f)
                return true;
        }
        return false;
    }
};

// src: PC_PDB_2019 0x141034950
unsigned int FUN_141034950(const BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>& arArray,
                           const int& arValue,
                           unsigned int aiStartIndex,
                           const CombatSearchLocationFunctor& arFunctor)
{
    unsigned int uiResult = 0xffffffffu;
    for (unsigned int i = aiStartIndex; i < arArray.BSTArrayBase::size && uiResult == 0xffffffffu; ++i)
    {
        const CombatSearchLocation* pData = static_cast<const CombatSearchLocation*>(arArray.BSTArrayHeapAllocator::data);
        if (arFunctor(pData[i], arValue))
            uiResult = i;
    }
    return uiResult;
}
}   // namespace f4m_141034950
