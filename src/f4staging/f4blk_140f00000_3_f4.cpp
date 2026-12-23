// src/f4staging/f4blk_140f00000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include "BSTEventSink.h"
#include <intrin.h>

// @f4 0x140f03ba0
namespace f4m_140f03ba0 {
class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

class TESObjectCELL {
public:
    // src: PC_PDB_2019 0x1404996a0 (one instantiation of this template)
    template <class Func>
    BSContainer::ForEachResult ForEachReference(const Func& func)
    {
        BSAutoLock<BSSpinLock> guard(spinLock);
        BSContainer::ForEachResult result = BSContainer::kContinue;
        for (int32_t i = static_cast<int32_t>(referenceCount.size) - 1; i >= 0 && result == BSContainer::kContinue; --i) {
            NiPointer<TESObjectREFR>* refs = static_cast<NiPointer<TESObjectREFR>*>(references.data);
            result = func(refs[static_cast<uint32_t>(i)]);
        }
        return result;
    }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    BSTArrayHeapAllocator references;     // src: reasoned name
    BSTArrayBase referenceCount;          // src: reasoned name
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    BSSpinLock spinLock;                  // src: reasoned name
};

// Resets the animation pose of each actor of a cell.  src: reasoned name
struct ActorAnimationPose_FUN_140f19450 {
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& ref) const;  // 0x140f19450
};

class ProcessLists {
public:
    void ProcessActorsAnimationPose(TESObjectCELL* cell);

    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint32_t unk210;
    uint16_t unk214;
    uint8_t unk216;
    bool processingAnimationPose;         // src: reasoned name
};

// src: PC_PDB_2019 0x140f03ba0
void ProcessLists::ProcessActorsAnimationPose(TESObjectCELL* cell)
{
    ActorAnimationPose_FUN_140f19450 functor;
    cell->ForEachReference(functor);
    processingAnimationPose = false;
}
}   // namespace f4m_140f03ba0

// @f4 0x140f03c70
namespace f4m_140f03c70 {
class HandleManager;

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    enum
    {
        INDEX_MASK = (1u << INDEX_BITS) - 1,
        AGE_MASK = ((1u << AGE_BITS) - 1) << INDEX_BITS,
        IN_USE_BIT = 1u << (INDEX_BITS + AGE_BITS)
    };

    uint32_t uiHandle;   // name is a guess
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;  // +08
};

class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        T* pObject = m_pObject;
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* const& apObject)
    {
        if (m_pObject != apObject)
        {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (TESForm); only what this function uses
class TESForm
{
public:
    virtual ~TESForm();
    void SetNeedToChangeProcess(bool abNeed);

    void* pSourceFiles;         // +08
    unsigned int uiFormFlags;   // +10
    unsigned int uiFormID;      // +14
    unsigned short usInGameFormFlags;   // +18
    unsigned char cFormType;    // +1A
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class PlayerCharacter
{
public:
    bool IsSleepingorResting();
};

// One slot of the global reference handle table (names are guesses).
struct HandleEntry
{
    uint32_t uiBits;             // +0x00 age bits and the in-use bit, as in a handle
    BSHandleRefObject* pObject;  // +0x08
};

extern HandleEntry DAT_1438cd030[];  // the handle table of HandleManager

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // Inline in the engine header; the game keeps an out-of-line copy of it per type. This form clears a stale handle.
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspObject)
    {
        typedef BSUntypedPointerHandle<21, 5> Handle;
        uint32_t uiHandle = ahHandle.uiHandle;
        if (uiHandle)
        {
            uint32_t uiIndex = uiHandle & Handle::INDEX_MASK;
            uint32_t uiAge = uiHandle & Handle::AGE_MASK;
            HandleEntry& rEntry = DAT_1438cd030[uiIndex];
            aspObject = static_cast<T*>(rEntry.pObject);
            // The handle index is kept in the upper bits of the object's reference count.
            if (!(rEntry.uiBits & Handle::IN_USE_BIT) || (rEntry.uiBits & Handle::AGE_MASK) != uiAge
                || (static_cast<uint32_t>(aspObject->m_uiRefCount) >> 11) != uiIndex)
            {
                aspObject = 0;
                ahHandle.uiHandle = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

namespace DeferredDeleter
{
    void Add(const BSPointerHandle<TESObjectREFR>& ahRef);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apEntry) : pEntry(apEntry) {}
        iterator(BSTArray& arArray, unsigned int auiIndex)
            : pEntry(arArray.size == 0 ? 0 : static_cast<T*>(arArray.data) + auiIndex) {}
        ~iterator() {}

        iterator& operator=(const iterator& arOther)
        {
            if (this != &arOther)
                pEntry = arOther.pEntry;
            return *this;
        }
        T& operator*() const { return *pEntry; }
        iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        T* pEntry;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
        {
            if (this->data)
                size = 0;
        }
        else
        {
            MoveItems(this->data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    iterator RemoveAt(const iterator& aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->data));
        Remove(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    __forceinline void ConditionalRemove(const F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
                it = RemoveAt(it);
            else
                ++it;
        }
    }
};

class BSTObjectArenaScrapAllocBase
{
public:
    BSTObjectArenaScrapAllocBase();

    void* pScrapHeap;   // name is a guess
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase
{
};

// A list of items kept in fixed-size pages.  src: PC_PDB_2019 (class name); field names are guesses
template <class T, class Allocator, unsigned int PageCount>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        T Items[PageCount];
        Page* pNext;
    };

    class iterator
    {
    public:
        iterator(T* apEntry, Page* apPage) : pEntry(apEntry), pPage(apPage) {}

        T& operator*() const { return *pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            if (pEntry >= pPage->Items + PageCount)
            {
                pPage = pPage->pNext;
                if (pPage)
                    pEntry = pPage->Items;
            }
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pEntry != arOther.pEntry; }

        T* pEntry;
        Page* pPage;
    };

    BSTObjectArena() : pHead(0), ppTail(&pHead), pCurr(0), pAvail(0), pAddPos(0), pHeadPos(0), uiSize(0) {}
    ~BSTObjectArena();

    iterator end()
    {
        T* pPos = pAddPos;
        if (pCurr && pPos >= pCurr->Items + PageCount && pCurr->pNext)
            pPos = pCurr->pNext->Items;
        return iterator(pPos, 0);
    }
    iterator begin()
    {
        return pHeadPos == pAddPos ? end() : iterator(pHead ? pHeadPos : 0, pHead);
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    T* pAddPos;
    T* pHeadPos;
    unsigned int uiSize;
};

// The thread's memory context.
extern __declspec(thread) unsigned int DAT_146a8c9c0;

// Files the thread's allocations under one memory context while it lives.  src: PC_PDB_2019 0x1400078e0 (constructor)
enum MEM_CONTEXT
{
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT eContext, bool bUnknown, const char* pFile, int iLine)
        : eOldContext(static_cast<MEM_CONTEXT>(DAT_146a8c9c0))
    {
        DAT_146a8c9c0 = eContext;
    }
    ~AutoMemContext() { DAT_146a8c9c0 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

extern BSSpinLock DAT_145ac8ec8;          // TempChangeListLock
extern PlayerCharacter* DAT_145aa4388;    // the player

class ProcessLists;
typedef BSTObjectArena<BSPointerHandle<TESObjectREFR>, BSTObjectArenaScrapAlloc, 32> RefHandleArena;

struct lambda_af77669a1150b59012f88097e8934466;

// The lambda's operator(), compiled by the game as its own function; called with the closure first.
BSContainer::ForEachResult FUN_140f13180(const lambda_af77669a1150b59012f88097e8934466* apClosure, BSPointerHandle<TESObjectREFR>& ahItem, bool& abShouldDelete);

// The test run on each queued reference.  src: PC_PDB_2019 (lambda in ChangeProcessLevelTempList)
struct lambda_af77669a1150b59012f88097e8934466
{
    ProcessLists* pThis;
    RefHandleArena* pRefsToDeferDeleteA;

    BSContainer::ForEachResult operator()(BSPointerHandle<TESObjectREFR>& ahItem, bool& abShouldDelete) const
    {
        return FUN_140f13180(this, ahItem, abShouldDelete);
    }
};

class Actor;
class Crime;
class BSTempEffect;
class MuzzleFlash;
struct PositionPlayerEvent;
struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 (BSSemaphore, 8 bytes); its members are not used here
struct BSSemaphore
{
    unsigned __int64 uiUnknown00;   // meaning unknown
};

// src: PC_PDB_2019 (BSTSingletonSDM base at +008); its contents are not used here
template <class T, class Policy>
struct BSTSingletonSDM
{
    unsigned char ucUnknown00;   // meaning unknown
};

// src: PC_PDB_2019 (ProcessLists, 536 bytes); members past TempShouldMoveArray are left out
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    void ChangeProcessLevelTempList();

    BSSemaphore MovementSyncSema;                                       // +010
    float fCrimeUpdateTimer;                                            // +018
    float fRemoveExcessDeadTimer;                                       // +01C
    int iNumberHighActors;                                              // +020
    int iNumberFullyEnabledHighActors;                                  // +024
    int iCrimeNumber;                                                   // +028
    BSPointerHandle<Actor> hStatdetect;                                 // +02C
    bool bRunDetection;                                                 // +030
    bool bShowDetectionStats;                                           // +031
    bool bProcessHigh;                                                  // +032
    bool bProcessLow;                                                   // +033
    bool bProcessMHigh;                                                 // +034
    bool bProcessMLow;                                                  // +035
    bool bProcessSche;                                                  // +036
    bool bShowSubtitle;                                                 // +037
    bool bUpdatingLowList;                                              // +038
    float fSecondsPassedNoProcess;                                      // +03C
    BSTArray<BSPointerHandle<Actor> > HighActorHandleArray;             // +040
    BSTArray<BSPointerHandle<Actor> > LowActorHandleArray;              // +058
    BSTArray<BSPointerHandle<Actor> > MiddleHighActorHandleArray;       // +070
    BSTArray<BSPointerHandle<Actor> > MiddleLowActorHandleArray;        // +088
    BSTArray<BSPointerHandle<Actor> >* AllProcessArrays[4];             // +0A0
    BSSimpleList<Crime*>* GlobalCrimeListArray[7];                      // +0C0
    BSTArray<NiPointer<BSTempEffect> > GlobalTempEffectA;               // +0F8
    BSSpinLock GlobalEffectsLock;                                       // +110
    BSTArray<NiPointer<BSTempEffect> > MagicEffectA;                    // +118
    BSSpinLock MagicEffectsLock;                                        // +130
    BSTArray<NiPointer<BSTempEffect> > InterfaceEffectA;                // +138
    BSSpinLock InterfaceEffectsLock;                                    // +150
    BSSimpleList<MuzzleFlash*> ReferenceMuzzleFlashList;                // +158
    BSTArray<BSPointerHandle<TESObjectREFR> > TempShouldMoveArray;      // +168
};

// src: PC_PDB_2019 0x140f03c70
void ProcessLists::ChangeProcessLevelTempList()
{
    BSAutoLock<BSSpinLock> kLock(DAT_145ac8ec8);
    AutoMemContext kMemContext(static_cast<MEM_CONTEXT>(0x70), false, 0, 0);
    if (!DAT_145aa4388->IsSleepingorResting())
    {
        RefHandleArena refsToDeferDeleteA;
        lambda_af77669a1150b59012f88097e8934466 kTest = { this, &refsToDeferDeleteA };
        TempShouldMoveArray.ConditionalRemove(kTest, false);

        for (RefHandleArena::iterator it = refsToDeferDeleteA.begin(), e = refsToDeferDeleteA.end(); it != e; ++it)
        {
            BSPointerHandle<TESObjectREFR> href = *it;
            DeferredDeleter::Add(href);
        }

        BSTArray<BSPointerHandle<TESObjectREFR> >& kArray = TempShouldMoveArray;
        BSTArray<BSPointerHandle<TESObjectREFR> >::iterator it(0);
        it = kArray.begin();
        for (BSTArray<BSPointerHandle<TESObjectREFR> >::iterator e = kArray.end(); it != e; ++it)
        {
            BSPointerHandle<TESObjectREFR> hitem = *it;
            NiPointer<TESObjectREFR> spref;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hitem, spref);
            if (spref)
                spref->SetNeedToChangeProcess(true);
        }
    }
}
}   // namespace f4m_140f03c70
