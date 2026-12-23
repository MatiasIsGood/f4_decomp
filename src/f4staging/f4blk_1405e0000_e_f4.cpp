// src/f4staging/f4blk_1405e0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1405ee390
namespace f4m_1405ee390 {
class BGSLocAlias;
class BGSLocation;
class BGSKeyword;

template <class T>
class BSScrapArray;

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer() : m_pObject(0) {}

    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(const NiPointer& arOther)
    {
        if (m_pObject != arOther.m_pObject)
        {
            T* pOld = m_pObject;
            T* pNew = arOther.m_pObject;
            if (pNew)
            {
                pNew->IncRefCount();
            }
            m_pObject = pNew;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }
};

class TESQuest
{
public:
    static NiPointer<TESObjectREFR> GetGoodLocationsTestCharacter();
};

namespace
{

class GetAllGoodLocationsFunctor
{
public:
    GetAllGoodLocationsFunctor(
        BGSLocAlias* apAlias,
        TESQuest const* apQuest,
        BSScrapArray<BGSLocation*>& arClearedLocs,
        BSScrapArray<BGSLocation*>& arUnclearedLocs,
        BGSKeyword* apForcedKeyword);

    BGSLocAlias* pAlias;
    NiPointer<TESObjectREFR> spCharacter;
    BSScrapArray<BGSLocation*>& rClearedLocs;
    BSScrapArray<BGSLocation*>& rUnclearedLocs;
    TESQuest const* pQuest;
    BGSKeyword* pForcedKeyword;
    bool bFoundGoodLocation;
};

// src: PC_PDB_2019 0x1405ee390
GetAllGoodLocationsFunctor::GetAllGoodLocationsFunctor(
    BGSLocAlias* apAlias,
    TESQuest const* apQuest,
    BSScrapArray<BGSLocation*>& arClearedLocs,
    BSScrapArray<BGSLocation*>& arUnclearedLocs,
    BGSKeyword* apForcedKeyword)
    : pAlias(apAlias)
    , spCharacter()
    , rClearedLocs(arClearedLocs)
    , rUnclearedLocs(arUnclearedLocs)
    , pQuest(apQuest)
    , pForcedKeyword(apForcedKeyword)
    , bFoundGoodLocation(false)
{
    spCharacter = TESQuest::GetGoodLocationsTestCharacter();
}

}
}   // namespace f4m_1405ee390

// @f4 0x1405ee570
namespace f4m_1405ee570 {
void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
void FUN_141b10d00(BSTArrayBase* base);

template <class T>
class BSTArray
{
public:
    BSTArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL,
    IO_TASK_PRIORITY_HIGH,
    IO_TASK_PRIORITY_MID,
    IO_TASK_PRIORITY_LOW
};

class IOTask
{
public:
    IOTask(IO_TASK_PRIORITY aePriority, bool abStart);
    virtual ~IOTask();

    char taskState[0x38];
};

class TESObjectREFR;
class TESQuest;
class TESForm;

class QueuedPromoteReferencesTask : public IOTask
{
public:
    QueuedPromoteReferencesTask(TESForm* apOwner) : IOTask(IO_TASK_PRIORITY_MID, true), pOwner(apOwner) {}
    virtual ~QueuedPromoteReferencesTask();

    BSTArray<TESObjectREFR*> PromotedRefsA;
    BSTArray<TESObjectREFR*> PendingRefsA;
    TESForm* pOwner;
};

class QueuedPromoteQuestTask : public QueuedPromoteReferencesTask
{
public:
    QueuedPromoteQuestTask(TESQuest* apQuest);
    virtual ~QueuedPromoteQuestTask();

    TESQuest* pQuest;
    BSTArray<TESObjectREFR*> LocationReferencesArray;
};

// src: PC_PDB_2019 0x1405ee570
QueuedPromoteQuestTask::QueuedPromoteQuestTask(TESQuest* apQuest)
    : QueuedPromoteReferencesTask(reinterpret_cast<TESForm*>(apQuest)), pQuest(apQuest)
{
}
}   // namespace f4m_1405ee570
