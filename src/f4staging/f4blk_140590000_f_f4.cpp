// src/f4staging/f4blk_140590000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "Setting.h"
#include <intrin.h>

// @f4 0x14059f060
namespace f4m_14059f060 {
// The thread's memory context, set for the length of a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t auiContext) : uiPrevious(DAT_146a8c9c0) { DAT_146a8c9c0 = auiContext; }
    ~MemoryContextScope() { DAT_146a8c9c0 = uiPrevious; }
    uint32_t uiPrevious;
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pPtr(apObject)
    {
        if (pPtr)
            pPtr->IncRefCount();
    }
    ~BSTSmartPointer()
    {
        T* p = pPtr;
        if (p && p->DecRefCount() == 0)
            delete p;
    }

    T* pPtr;
};

class BSIntrusiveRefCounted
{
public:
    BSIntrusiveRefCounted() : uiRefCount(0) {}

    void IncRefCount() { _InterlockedIncrement((long*)&uiRefCount); }
    unsigned int DecRefCount() { return _InterlockedDecrement((long*)&uiRefCount); }

    unsigned int uiRefCount;    // 0x8
};

namespace REFREventCallbacks
{
    class IEventCallback : public BSIntrusiveRefCounted
    {
    public:
        virtual ~IEventCallback() {}
        virtual void Call() = 0;

        static void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }
    };
}

struct TESScenePhaseEvent
{
    enum ScenePhaseEventType
    {
        SCENE_PHASE_BEGIN = 0,
        SCENE_PHASE_END = 1
    };
};

namespace TESObjectREFR_Events
{
    void SendScenePhase(unsigned int auiSceneID, unsigned int auiPhaseIndex, TESScenePhaseEvent::ScenePhaseEventType aeType,
                        unsigned short ausStage, const BSTSmartPointer<REFREventCallbacks::IEventCallback>& aspCallback);
}

namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 aulValue, unsigned int auiSeed);
}

namespace
{
    class ScenePhaseResultsCallBack : public REFREventCallbacks::IEventCallback
    {
    public:
        ScenePhaseResultsCallBack(unsigned int auiSceneID, unsigned int auiPhaseIndex)
            : uiSceneID(auiSceneID), uiPhaseIndex(auiPhaseIndex) {}
        virtual void Call();

        unsigned int uiSceneID;      // 0x10
        unsigned int uiPhaseIndex;   // 0x14
    };
}

struct SCENE_QUESTSTAGEDATA
{
    SCENE_QUESTSTAGEDATA();

    unsigned int uiData;   // 0x0
};

class BGSScenePhase;

// One entry of the phase table (BSTScatterTable<const BGSScenePhase*, SCENE_QUESTSTAGEDATA>).
struct PhaseTableEntry
{
    const BGSScenePhase* pKey;     // 0x0
    SCENE_QUESTSTAGEDATA kValue;   // 0x8
    PhaseTableEntry* pNext;        // 0x10
};

extern unsigned int DAT_143714c14;        // bucket count
extern PhaseTableEntry* DAT_143714c20;    // end-of-chain sentinel
extern PhaseTableEntry* DAT_143714c30;    // entries

class TESCondition
{
public:
    void* pHead;
};

class TESForm
{
public:
    virtual ~TESForm();
    void* pSourceFiles;      // 0x8
    unsigned int iFormFlags; // 0x10
    unsigned int iFormID;    // 0x14
};

class BGSScene : public TESForm
{
};

class BGSScenePhase
{
public:
    void RunEndScript(BGSScene* apParent, unsigned int auiPhaseIndex);

    TESCondition StartConditions;        // 0x0
    TESCondition CompletionConditions;   // 0x8
    unsigned short iPhaseFlags;          // 0x10
    bool bActive;                        // 0x12
    bool bScriptEndRun;                  // 0x13
    bool bRunEnd;                        // 0x14
};

__forceinline PhaseTableEntry* FindPhaseEntry(const BGSScenePhase* apKey)
{
    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)apKey, 0);
    if (!DAT_143714c30)
        return 0;
    PhaseTableEntry* pEntry = &DAT_143714c30[uiHash & (DAT_143714c14 - 1)];
    if (!pEntry || !pEntry->pNext)
        return 0;
    PhaseTableEntry* pEnd = DAT_143714c20;
    PhaseTableEntry* pResult = 0;
    do
    {
        if (pEntry->pKey == apKey)
        {
            pResult = pEntry;
            break;
        }
        pEntry = pEntry->pNext;
        if (!pEntry)
            break;
    } while (pEntry != pEnd);
    return pResult;
}

// src: PC_PDB_2019 0x14059f060
void BGSScenePhase::RunEndScript(BGSScene* apParent, unsigned int auiPhaseIndex)
{
    MemoryContextScope kScope(0x6b);

    bRunEnd = false;

    BSTSmartPointer<REFREventCallbacks::IEventCallback> spcallback(new ScenePhaseResultsCallBack(apParent->iFormID, auiPhaseIndex));

    SCENE_QUESTSTAGEDATA kStageData;
    PhaseTableEntry* pEntry = FindPhaseEntry(this);
    if (pEntry)
        kStageData = pEntry->kValue;

    TESObjectREFR_Events::SendScenePhase(apParent->iFormID, auiPhaseIndex, TESScenePhaseEvent::SCENE_PHASE_END,
                                         (unsigned short)(kStageData.uiData >> 16), spcallback);

    bScriptEndRun = true;
}
}   // namespace f4m_14059f060
