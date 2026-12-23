#include "f4_common.h"

extern "C" {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

__int64 FUN_141b0efd0(__int64, __int64, int, int);  // MemoryManager::Allocate
void FUN_141b0f2e0(__int64, __int64, int);         // MemoryManager::Deallocate
void FUN_141b0f450(__int64, __int64);              // MemoryManager::UpdateInitState
}

inline void* operator new[](size_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
    return (void*)FUN_141b0efd0((__int64)DAT_1438cc980, count, 0, 0);
}

struct TESQuest;        // src: PDB 1.10.155
struct TESQuestTarget;  // src: PDB 1.10.155

struct BGSQuestObjective  // src: PDB 1.10.155
{
    char strDisplayText[8];
    TESQuest* pOwnerQuest;
    TESQuestTarget** pTargetsA;
    unsigned int uiNumTargets;
    unsigned short usIndex;
    bool bInitialized;
    char cState;
    unsigned int uiFlags;

    void AddTarget(TESQuestTarget* apTarget);  // src: PC_PDB_2019 0x140577550
};

void BGSQuestObjective::AddTarget(TESQuestTarget* apTarget)
{
    if (apTarget == nullptr)
        return;

    TESQuestTarget** newTargets = new TESQuestTarget*[uiNumTargets + 1];

    for (unsigned int i = 0; i < uiNumTargets; ++i)
        newTargets[i] = pTargetsA[i];
    newTargets[uiNumTargets] = apTarget;
    ++uiNumTargets;

    TESQuestTarget** oldTargets = pTargetsA;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450((__int64)DAT_1438cc980, (__int64)&DAT_1438cce00);
    FUN_141b0f2e0((__int64)DAT_1438cc980, (__int64)oldTargets, 0);
    pTargetsA = newTargets;
}
