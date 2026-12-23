// src/f4staging/f4blk_140c50000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <float.h>

// @f4 0x140c5daf0
namespace f4m_140c5daf0 {
// src: PC_PDB_2019 0x140c5daf0 (`anonymous namespace'::FindNearestObjective, Game/Magic/GuideEffect.cpp)

class TESQuest;
class TESQuestTarget;
class QuestTargetArray;

// BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >
class ObjectRefHandle
{
public:
    ObjectRefHandle& operator=(const ObjectRefHandle& arRHS)
    {
        uiHandle = arRHS.uiHandle;
        return *this;
    }

    unsigned int uiHandle;
};

// src: PC_PDB_2019 (ClosestQuestTarget)
struct ClosestQuestTarget
{
    TESQuest* pQuest;                 // 00
    TESQuestTarget* pTarget;          // 08
    ObjectRefHandle hTrackingRef;     // 10
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

struct QuestTargetEntry
{
    TESQuest* pKey;                   // 00
    QuestTargetArray* pValue;         // 08
    QuestTargetEntry* pNext;          // 10
};

struct QuestTargetMap
{
    unsigned int uiPad;               // 00
    unsigned int uiSize;              // 04
    unsigned int uiFree;              // 08
    unsigned int uiLastFree;          // 0c
    QuestTargetEntry* pTerminator;    // 10
    void* pAllocator;                 // 18
    QuestTargetEntry* pTable;         // 20
};

class PlayerCharacter
{
public:
    char pad[0x630];
    BSSpinLock QuestTargetLock;       // 630
    char pad2[0x7f8 - 0x638];
    QuestTargetMap QuestTargets;      // 7f8
};

extern PlayerCharacter* DAT_145aa4388;     // PlayerCharacter singleton
extern ObjectRefHandle DAT_1438cce04;        // invalid reference handle

struct FindNearestObjectiveFunctor;
BSContainer::ForEachResult FUN_140c5e600(FindNearestObjectiveFunctor* apFunctor, TESQuest* const& apQuest, QuestTargetArray* apTargets);

// `anonymous namespace'::FindNearestObjectiveFunctor
struct FindNearestObjectiveFunctor
{
    TESQuest* pQuest;                 // 00
    TESQuestTarget* pTarget;          // 08
    ObjectRefHandle hTrackingRef;     // 10
    float fBestDistance;              // 14

    BSContainer::ForEachResult operator()(TESQuest* const& apQuest, QuestTargetArray* apTargets)
    {
        return FUN_140c5e600(this, apQuest, apTargets);
    }
};

namespace
{
bool FindNearestObjective(ClosestQuestTarget& arResult)
{
    arResult.pQuest = 0;
    arResult.pTarget = 0;
    arResult.hTrackingRef = DAT_1438cce04;
    FindNearestObjectiveFunctor kFunctor;
    kFunctor.pQuest = 0;
    kFunctor.pTarget = 0;
    kFunctor.hTrackingRef.uiHandle = 0;
    kFunctor.fBestDistance = FLT_MAX;
    {
        PlayerCharacter* pPlayer = DAT_145aa4388;
        BSAutoLock<BSSpinLock> kLock(pPlayer->QuestTargetLock);
        const QuestTargetMap* pMap = &pPlayer->QuestTargets;
        QuestTargetEntry* pEntry = 0;
        QuestTargetEntry* pTableEnd = 0;
        if (pMap->pTable)
        {
            pEntry = pMap->pTable;
            pTableEnd = pMap->pTable + pMap->uiSize;
            bool bFound = false;
            while (!bFound && pEntry < pTableEnd)
            {
                if (pEntry->pNext)
                    bFound = true;
                else
                    ++pEntry;
            }
        }
        QuestTargetEntry* pEnd = pMap->pTable ? pMap->pTable + pMap->uiSize : 0;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pEntry != pEnd && eResult == BSContainer::kContinue)
        {
            eResult = kFunctor(pEntry->pKey, pEntry->pValue);
            do
                ++pEntry;
            while (pEntry < pTableEnd && !pEntry->pNext);
        }
    }
    arResult.pQuest = kFunctor.pQuest;
    arResult.pTarget = kFunctor.pTarget;
    arResult.hTrackingRef = kFunctor.hTrackingRef;
    return arResult.pTarget != 0;
}
}
}   // namespace f4m_140c5daf0
