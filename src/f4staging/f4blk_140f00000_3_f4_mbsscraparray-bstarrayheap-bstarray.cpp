// src/f4staging/f4blk_140f00000_3_f4_mbsscraparray-bstarrayheap-bstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSTEventSink.h"
#include "BSTSingletonSDM.h"
#include "TESForm.h"
#include "BSFixedString.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"

// @f4 0x140f03a20
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140f03a20 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

extern "C"
{
    __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
}

namespace
{
    // Q14: spin-wait counter matching the inlined BSSpinLock::Lock (0x1400244d0) register allocation.
    struct SpinLockWaiter
    {
        uint32_t count;

        SpinLockWaiter() : count(0) {}

        void Wait()
        {
            if (count < 10000)
            {
                ++count;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
        }
    };

    // Inlined body of BSSpinLock::Lock (0x1400244d0), written as a free helper so BSSpinLock is not modified.
    inline void AcquireSpinLock(BSSpinLock& arLock)
    {
        const uint32_t currentThread = GetCurrentThreadId();
        if (arLock.owningThread == currentThread)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(const_cast<uint32_t*>(&arLock.lockCount)));
        }
        else
        {
            SpinLockWaiter waiter;
            while (_InterlockedCompareExchange(reinterpret_cast<long*>(const_cast<uint32_t*>(&arLock.lockCount)), 1, 0) != 0)
            {
                waiter.Wait();
            }
            arLock.owningThread = currentThread;
            _mm_mfence();
        }
    }
}

class Actor;
class TESObjectREFR;
class TESObjectLAND;
class NavMeshArray;
class TESWorldSpace;
struct LOADED_CELL_DATA;
class BGSLightingTemplate;
class TESObjectCELL;

namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

// src: PC_PDB_2019 (NiPointer<T>, 8 bytes)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 (BSScrapArray<T> : BSTArray<T, BSScrapArrayAllocator>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    ~BSScrapArray() { Clear(true); }

    T& operator[](unsigned int auiIndex)
    {
        return static_cast<T*>(this->QBuffer())[auiIndex];
    }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = this->size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory)
            {
                this->Deallocate();
            }
            this->size = 0;
        }
    }
};

struct PositionPlayerEvent;
template <class TEvent> class BSTEventSource;

enum BSEventNotifyControl
{
    kContinue = 0,
    kStop = 1
};

// src: PC_PDB_2019 (ProcessLists, bases BSTEventSink<PositionPlayerEvent> and BSTSingletonSDM)
class ProcessLists
    : public BSTEventSink<PositionPlayerEvent>
    , public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    virtual ~ProcessLists();
    virtual BSEventNotifyControl ProcessEvent(const PositionPlayerEvent& arEvent, BSTEventSource<PositionPlayerEvent>* apSource);

    void ChangeProcessLevel(TESObjectCELL* apCell, bool abChangeLevel, bool abForceLastSeenTime);
    void AddActorToTempChangeList(Actor* apActor);

    static ProcessLists* GetSingleton();
};

extern ProcessLists* DAT_1458cee98;

inline ProcessLists* ProcessLists::GetSingleton()
{
    return DAT_1458cee98;
}

namespace
{
    // src: PC_PDB_2019 (ChangeProcessLevelFunctor, 0x28 bytes)
    struct ChangeProcessLevelFunctor
    {
        ChangeProcessLevelFunctor(bool abChangeLevel, bool abForceLastSeenTime)
            : bStartOver(false)
            , bForceLastTimeSeen(abForceLastSeenTime)
            , bChangeLevel(abChangeLevel)
        {
        }

        BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& aspRef);
        bool QStartOver() const { return bStartOver; }

        BSScrapArray<Actor*> ActorForTempchange;
        bool bStartOver;
        bool bForceLastTimeSeen;
        bool bChangeLevel;
    };
}

// src: PC_PDB_2019 (TESFullName, 0x10 bytes)
class TESFullName : public BaseFormComponent
{
public:
    BSFixedString cFullName;
};

// src: PC_PDB_2019 (TESObjectCELL, 0xf0 bytes; ReferencesA at 0x70, kSpinLock at 0xc0)
class TESObjectCELL : public TESForm, public TESFullName
{
public:
    template <class TFunctor>
    BSContainer::ForEachResult ForEachReference(TFunctor& aFunctor)
    {
        AcquireSpinLock(kSpinLock);
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (int i = static_cast<int>(ReferencesA.size) - 1; i >= 0 && eResult == BSContainer::Continue; --i)
        {
            NiPointer<TESObjectREFR>& rRef = static_cast<NiPointer<TESObjectREFR>*>(ReferencesA.QBuffer())[static_cast<unsigned int>(i)];
            eResult = aFunctor(rRef);
        }
        kSpinLock.Unlock();
        return eResult;
    }

    BSSpinLock GrassCreateLock;                                                              // 0x30
    BSSpinLock GrassTaskLock;                                                                // 0x38
    unsigned short sCellFlags;                                                               // 0x40
    unsigned short sCellGameFlags;                                                           // 0x42
    unsigned char cCellState;                                                                // 0x44
    bool bAutoWaterLoaded;                                                                   // 0x45
    bool bCellDetached;                                                                      // 0x46
    BSTSmartPointer<ExtraDataList, BSTSmartPointerIntrusiveRefCount> spExtraList;            // 0x48
    void* pCellData;                                                                         // 0x50
    TESObjectLAND* pCellLand;                                                                // 0x58
    float fWaterHeight;                                                                      // 0x60
    NavMeshArray* pNavMeshes;                                                                // 0x68
    BSTArray<NiPointer<TESObjectREFR>, BSTArrayHeapAllocator> ReferencesA;                   // 0x70
    void* spAutoWater;                                                                       // 0x88
    uint64_t waterSetUnk90;                                                                  // 0x90
    uint64_t waterSetUnk98;                                                                  // 0x98
    uint64_t waterSetUnkA0;                                                                  // 0xa0
    uint64_t waterSetUnkA8;                                                                  // 0xa8
    uint64_t waterSetUnkB0;                                                                  // 0xb0
    uint64_t waterSetUnkB8;                                                                  // 0xb8
    BSSpinLock kSpinLock;                                                                    // 0xc0
    TESWorldSpace* pWorldSpace;                                                              // 0xc8
    LOADED_CELL_DATA* pLoadedData;                                                           // 0xd0
    BGSLightingTemplate* pLightingTemplate;                                                  // 0xd8
    uint64_t hVisibilityData;                                                                // 0xe0
    unsigned int RootVisibilityCellID;                                                       // 0xe8
    unsigned short usVisCalcDate;                                                            // 0xec
    unsigned short usPreCombineDate;                                                         // 0xee
};

// src: PC_PDB_2019 0x140f03a20
void ProcessLists::ChangeProcessLevel(TESObjectCELL* apCell, bool abChangeLevel, bool abForceLastSeenTime)
{
    bool bStartOver = false;
    do
    {
        ChangeProcessLevelFunctor func(abChangeLevel, abForceLastSeenTime);
        apCell->ForEachReference(func);
        bStartOver = func.QStartOver();
        for (unsigned int i = 0; i < func.ActorForTempchange.size; ++i)
        {
            GetSingleton()->AddActorToTempChangeList(func.ActorForTempchange[i]);
        }
    } while (bStartOver);
}
}   // namespace f4m_140f03a20
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
