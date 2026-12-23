// src/f4staging/f4blk_140340000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140349150
namespace f4m_140349150 {
// src: PC_PDB_2019 0x140349150
// Copy the bow ranged data into the instance, allocating a default block first
// when the source still holds all default values.

namespace TESObjectWEAP
{
    struct RangedData
    {
        void* pOverrideProjectile;
        float fFireSeconds;
        float fFiringRumbleLeftMotorStrength;
        float fFiringRumbleRightMotorStrength;
        float fFiringRumbleDuration;
        float fReloadSeconds;
        float fBoltChargeSeconds;
        float fSightedTransitionSeconds;
        unsigned int fRumblePeriod;
        unsigned int eRumblePattern;
        unsigned char cNumProjectiles;
    };

    struct InstanceData
    {
        unsigned char reserved[0x98];
        RangedData* pRangedData;
        void SetupBowData(const RangedData& arRangedData);
    };
}

struct CtxSaved { unsigned int value; };

class MemoryManager
{
    friend void TESObjectWEAP::InstanceData::SetupBowData(const TESObjectWEAP::RangedData&);
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apiState);
public:
    void* Allocate(unsigned __int64 auiSize, unsigned int auiFlags, bool abZero);
};
extern MemoryManager DAT_1438cc980;
extern unsigned int DAT_1438cce00;
extern unsigned int _tls_index;
static __declspec(thread) unsigned char tlsLead[0x9c0];
extern __declspec(thread) unsigned int DAT_146a8c9c0;



void TESObjectWEAP::InstanceData::SetupBowData(const RangedData& arRangedData)
{
    if (!pRangedData)
    {
        if (0.0f != arRangedData.fFireSeconds ||
            0.5f != arRangedData.fFiringRumbleLeftMotorStrength ||
            1.0f != arRangedData.fFiringRumbleRightMotorStrength ||
            0.33f != arRangedData.fFiringRumbleDuration ||
            0.0f != arRangedData.fReloadSeconds ||
            0.0f != arRangedData.fBoltChargeSeconds ||
            0.25f != arRangedData.fSightedTransitionSeconds ||
            1 != arRangedData.cNumProjectiles ||
            nullptr != arRangedData.pOverrideProjectile ||
            0 != arRangedData.eRumblePattern ||
            0 != arRangedData.fRumblePeriod)
        {
            CtxSaved savedCtx; savedCtx.value = DAT_146a8c9c0; DAT_146a8c9c0 = 0x62;
            if (DAT_1438cce00 != 2)
                MemoryManager::UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
            RangedData* pNew = (RangedData*)DAT_1438cc980.Allocate(0x30, 0, false);
            if (pNew)
            {
                pNew->pOverrideProjectile = nullptr;
                pNew->fFireSeconds = 0.0f;
                pNew->fFiringRumbleLeftMotorStrength = 0.5f;
                pNew->fFiringRumbleRightMotorStrength = 1.0f;
                pNew->fFiringRumbleDuration = 0.33f;
                pNew->fReloadSeconds = 0.0f;
                pNew->fBoltChargeSeconds = 0.0f;
                pNew->fSightedTransitionSeconds = 0.25f;
                pNew->fRumblePeriod = 0;
                pNew->eRumblePattern = 0;
                pNew->cNumProjectiles = 1;
            }
            else
                pNew = 0;
            pRangedData = pNew;
            DAT_146a8c9c0 = savedCtx.value;
        }
    }
    if (pRangedData)
        *pRangedData = arRangedData;
}
}   // namespace f4m_140349150
