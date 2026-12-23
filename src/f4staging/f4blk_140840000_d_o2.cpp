// src/f4staging/f4blk_140840000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14084df20
namespace f4m_14084df20 {
namespace BSRandom
{
    float Float(float afMin, float afMax);
}

extern float DAT_14371fef8;
extern float DAT_14371ff28;
extern float DAT_14371ff40;
extern float DAT_145ac7a08;

struct CombatBehaviorContextEntry
{
    void* pType;
    uint32_t uiOffset;
};

struct CombatBehaviorContextStack
{
    char* pBase;
    void* pPad08;
    uint32_t uiFlags;
    union {
        CombatBehaviorContextEntry* pHeap;
        CombatBehaviorContextEntry Local[1];
    };
    CombatBehaviorContextEntry* GetData() { return (uiFlags & 0x80000000) ? Local : pHeap; }
};

class CombatBehaviorThread
{
public:
    void SetFailed(bool abFailed);
    void Ascend();
    void* GetContext() const { return pStack->pBase + pStack->GetData()[uiIndex].uiOffset; }

    char cPad[0x128];
    CombatBehaviorContextStack* pStack;
    uint32_t uiIndex;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class CombatBehaviorContextChargingMovement
{
public:
    char cPad[0x30];
    float fRetryTime;
    char cPad34[0x20];
    bool bFlag;
};

class CombatBehaviorFlipDynamicObject
{
public:
    void FailAndWaitBeforeRetry(bool abQuick);
    static CombatBehaviorContextChargingMovement* GetContext()
    {
        return (CombatBehaviorContextChargingMovement*)DAT_146a8c8f0->GetContext();
    }

    void* pVtbl;
    void* spPath;
    void* spAimController;
    float fFlipTimer[2];
    float AllowRecheckPath;
    uint32_t hRefToFlip;
    uint32_t ePhase;
};

// src: PC_PDB_2019 0x14084df20
void CombatBehaviorFlipDynamicObject::FailAndWaitBeforeRetry(bool abQuick)
{
    ePhase = 0;
    float fDelay = abQuick ? DAT_14371fef8 : BSRandom::Float(DAT_14371ff28, DAT_14371ff40);
    GetContext()->fRetryTime = DAT_145ac7a08 + fDelay;
    GetContext()->bFlag = false;
    CombatBehaviorThread* pThread = DAT_146a8c8f0;
    pThread->SetFailed(true);
    pThread->Ascend();
}
}   // namespace f4m_14084df20
