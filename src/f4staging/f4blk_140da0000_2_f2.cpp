// src/f4staging/f4blk_140da0000_2_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "NiPoint3.h"

// @f4 0x140da2650
namespace f4m_140da2650 {
namespace hknpCharacterState
{
    enum hknpCharacterStateType
    {
        HK_CHARACTER_ON_GROUND = 0
    };
}

struct hknpCharacterContext
{
    hknpCharacterState::hknpCharacterStateType getState() const;
    char padding[0x60];
};

struct bhkCharacterController
{
    float GetRadius() const;
    char padding0[0x2a0];
    hknpCharacterContext context;
    unsigned char iFlags;
};

bhkCharacterController* FUN_140e72d50(AIProcess* pProcess);
float FUN_140d866a0(Actor* pActor);

extern float DAT_143792610;

// src: PC_PDB_2019 0x140da2650
bool FUN_140da2650(Actor* pActor, const NiPoint3& aPoint, float afRadius, bool abExpandRadius, bool abAlwaysTestHeight)
{
    bhkCharacterController* pCharController;
    AIProcess* pCurrentProcess = pActor->pCurrentProcess;
    if (pCurrentProcess != nullptr)
        pCharController = FUN_140e72d50(pCurrentProcess);
    else
        pCharController = nullptr;

    float fDeltaX;
    float fDeltaY;
    float fDeltaZ;
    NiPoint3A& kLocation = pActor->data.Location;
    fDeltaX = kLocation.x - aPoint.x;
    fDeltaY = kLocation.y - aPoint.y;
    fDeltaZ = kLocation.z - aPoint.z;

    if (!abAlwaysTestHeight && pCharController != nullptr && pCharController->context.getState() != hknpCharacterState::HK_CHARACTER_ON_GROUND)
    {
        fDeltaZ = 0.0f;
    }
    else
    {
        float fHeight = FUN_140d866a0(pActor);
        if (fHeight == 0.0f)
            fHeight = 128.0f;
        float fPointZ = aPoint.z;
        if (fPointZ > kLocation.z - 30.0f && fPointZ < kLocation.z + fHeight + 30.0f)
            fDeltaZ = 0.0f;
    }

    if (abExpandRadius)
    {
        float fExpandRadius = 32.0f;
        if (pCharController != nullptr)
        {
            float fCharRadius = pCharController->GetRadius();
            fExpandRadius = DAT_143792610 * fCharRadius;
            if ((pCharController->iFlags & 1) != 0)
                fExpandRadius *= 2.0f;
            if (fExpandRadius < 32.0f)
                fExpandRadius = 32.0f;
        }
        afRadius += fExpandRadius;
    }

    float fDistanceSqr = fDeltaY * fDeltaY + fDeltaX * fDeltaX + fDeltaZ * fDeltaZ;
    float fRadiusSqr = afRadius * afRadius;
    int iCompare = 0;
    if (fDistanceSqr < fRadiusSqr)
        iCompare = -1;
    else
        iCompare = fDistanceSqr > fRadiusSqr;
    return iCompare <= 0;
}
}   // namespace f4m_140da2650
