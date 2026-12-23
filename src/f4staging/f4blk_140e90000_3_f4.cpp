// src/f4staging/f4blk_140e90000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140e93480
namespace f4m_140e93480 {
class HandleManager;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: reasoned name (the enumerators: 1 lets the walk go on)
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool GetEditorDead() const;     // src: PC_PDB_2019 0x1403f3ae0
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);    // src: PC_PDB_2019 0x14000ab60
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: RTTI (HighActorCuller)
// src: PC_PDB_2019 (its virtual table: the scalar deleting destructor in slot 0, Operate in slot 1)
class HighActorCuller
{
public:
    virtual ~HighActorCuller();
    virtual void Operate(Actor* apActor);   // src: PC_PDB_2019 0x140e92f70
};

// src: PC_PDB_2019 (<lambda_264b37429086d0a338e9691c1c4c186c>, a lambda of Game/AI/HighActorCuller.cpp)
// src: reasoned name (the closure type; it holds the culler pointer it captured by reference)
struct HighActorCullerEditorDeadLambda
{
    HighActorCuller*& rpCuller;

    BSContainer::ForEachResult operator()(const uint32_t& aKey, BSPointerHandle<TESObjectREFR>& ahRef) const;
};

// src: PC_PDB_2019 0x140e93480
BSContainer::ForEachResult HighActorCullerEditorDeadLambda::operator()(const uint32_t&,
                                                                       BSPointerHandle<TESObjectREFR>& ahRef) const
{
    // Look the reference up by its handle.
    // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
    // destructor compiles to different code (the pointer is read from the stack, the saved registers trade roles).
    NiPointer<TESObjectREFR> spLookup;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spLookup);
    BSScopedHandleRef<TESObjectREFR> spref(spLookup);
    if (spref) {
        // Q14: the captured culler is read into a local before the actor test; read through the capture at the
        // call it is loaded after the dead test instead of before it.
        HighActorCuller*& rpCullerLocal = rpCuller;
        // An actor that was placed dead in the editor is handed to the culler.
        Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
        if (pActor->GetEditorDead())
            rpCullerLocal->Operate(pActor);
    }
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace f4m_140e93480

// @f4 0x140e93520
namespace f4m_140e93520 {
class HandleManager;

// src: PC_PDB_2019 (BSContainer::ForEachResult, the answer of a for-each callback)
// src: reasoned name (the enumerators: 1 lets the walk go on)
namespace BSContainer
{
    enum ForEachResult
    {
        FOR_EACH_STOP = 0,
        FOR_EACH_CONTINUE = 1
    };
}

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference, as DecRefCount does on the engine's other counted classes;
    // the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;          // 08
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool GetEditorDead() const;     // src: PC_PDB_2019 0x1403f3ae0
};

// src: RTTI (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
// Holds the pointer only: the reference it stands for is dropped by BSScopedHandleRef below.
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);    // src: PC_PDB_2019 0x14000ab60
};

// src: reasoned name (takes over the reference a handle lookup added and drops it when it goes out of scope)
template <class T>
class BSScopedHandleRef : public NiPointer<T>
{
public:
    explicit BSScopedHandleRef(const NiPointer<T>& arPointer) : NiPointer<T>(arPointer) {}
    ~BSScopedHandleRef()
    {
        if (this->m_pObject)
            this->m_pObject->DecRefCount();
    }

private:
    BSScopedHandleRef(const BSScopedHandleRef&);
    BSScopedHandleRef& operator=(const BSScopedHandleRef&);
};

// src: RTTI (HighActorCuller)
// src: PC_PDB_2019 (its virtual table: the scalar deleting destructor in slot 0, Operate in slot 1)
class HighActorCuller
{
public:
    virtual ~HighActorCuller();
    virtual void Operate(Actor* apActor);   // src: PC_PDB_2019 0x140e92f70
};

// src: PC_PDB_2019 (<lambda_264b37429086d0a338e9691c1c4c186c>, a lambda of Game/AI/HighActorCuller.cpp)
// src: reasoned name (the closure type; it holds the culler pointer it captured by reference)
struct lambda_264b37429086d0a338e9691c1c4c186c
{
    HighActorCuller*& rpCuller;

    BSContainer::ForEachResult operator()(const uint32_t&, BSPointerHandle<TESObjectREFR>& ahRef) const
    {
        // Look the reference up by its handle.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor compiles to a function of another size.
        NiPointer<TESObjectREFR> spLookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spLookup);
        BSScopedHandleRef<TESObjectREFR> spref(spLookup);
        if (spref) {
            // Q14: the captured culler is read into a local before the actor test; read through the capture at
            // the call, the function comes out at another size.
            HighActorCuller*& rpCullerLocal = rpCuller;
            // An actor that was placed dead in the editor is handed to the culler.
            Actor* pActor = spref->cFormType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
            if (pActor->GetEditorDead())
                rpCullerLocal->Operate(pActor);
        }
        return BSContainer::FOR_EACH_CONTINUE;
    }
};

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTScatterTableDefaultKVStorage>: key 0, value 04, chain link 08)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 04
    BSTScatterTableEntry* pNext;    // 08
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,KVStorage,HashPolicy,Allocator,8>)
template <class Key, class Value, class KVStorage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, KVStorage> EntryType;
};

// src: PC_PDB_2019 (BSTScatterTableBase<Traits>; 0x28 bytes, the entries at 20)
// src: modding-community layout (the BSTScatterTableKernel members)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;

    // src: reasoned name (walks the used slots; it stops at the end of the slot array)
    struct const_iterator
    {
        const_iterator(EntryType* apEntry, EntryType* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        const EntryType& operator*() const { return *pEntry; }
        const EntryType* operator->() const { return pEntry; }
        const_iterator& operator++()
        {
            do {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        EntryType* pEntry;
        EntryType* pEnd;
    };

    // src: reasoned name (the first used slot, or no slot when the table has no slot array)
    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;
            // Q14: the search for the first used slot stops through a found flag; the plain
            // 'while (entry < end && entry is free) ++entry;' is compiled with its test moved to the bottom.
            bool bFound = false;
            while (!bFound && it.pEntry < it.pEnd) {
                if (it.pEntry->pNext)
                    bFound = true;
                else
                    ++it.pEntry;
            }
        }
        return it;
    }

    // src: reasoned name (one past the last slot, or no slot when the table has no slot array)
    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl(const F& aFunctor) const;

    uint32_t uiPad00;           // 00
    uint32_t uiCapacity;        // 04  number of slots
    uint32_t uiFree;            // 08  number of free slots
    uint32_t uiLastFree;        // 0c
    void* pSentinel;            // 10
    void* pAllocatorPad;        // 18
    EntryType* pTable;          // 20
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableEntry<uint32_t, RefHandle, BSTScatterTableDefaultKVStorage> RefHandleEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<uint32_t, RefHandle, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<uint32_t>, BSTScatterTableHeapAllocator<RefHandleEntry>, 8> > RefHandleTable;

// src: PC_PDB_2019 0x140e93520
// Calls the functor with the key and a copy of the handle of every used slot of the table.
template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ForEachImpl(const F& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it) {
        RefHandle hValue = it->value;
        aFunctor(it->key, hValue);
    }
}

template void RefHandleTable::ForEachImpl<lambda_264b37429086d0a338e9691c1c4c186c>(
    const lambda_264b37429086d0a338e9691c1c4c186c& aFunctor) const;
}   // namespace f4m_140e93520

// @f4 0x140e93ae0
namespace f4m_140e93ae0 {
template <int INDEX_BITS, int AGE_BITS>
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

    long m_uiRefCount;   // +0x08
};

// The low 10 bits of the count are references, the rest are handle data.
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
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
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

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
    uint64_t uiUnknown18;   // meaning unknown
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

class Actor : public TESObjectREFR
{
public:
    void SetMountDismount(bool abMountDismount);
};

class HandleManager;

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
    // Inline in the engine header; the game keeps an out-of-line copy of it per type (0x140023740 for Actor).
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
                ahHandle.uiHandle = 0;
                aspObject = 0;
            }
        }
        else
        {
            aspObject = 0;
        }
        return aspObject != 0;
    }
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(&pPtr->uiRefCount);
    }
    ~BSTSmartPointer()
    {
        T* pObject = pPtr;
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }

    T* pPtr;
};

class SyncQueueObj
{
public:
    enum SYNC_STATUS
    {
        SYNC_STATUS_0 = 0,   // names unknown
        SYNC_STATUS_1 = 1,
        SYNC_STATUS_2 = 2
    };

    virtual ~SyncQueueObj();

    volatile long uiRefCount;   // +0x08
};

class BGSActionData
{
public:
    virtual ~BGSActionData();
    virtual void UnknownVirtual08();   // placeholder, unused here
    virtual void UnknownVirtual10();   // placeholder, unused here
    virtual void UnknownVirtual18();   // placeholder, unused here
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt();
};

class TESActionData : public BGSActionData
{
};

enum INTERACTION_EXIT
{
    INTERACTION_EXIT_2 = 2   // name unknown
};

class RefrInteraction : public SyncQueueObj
{
public:
    static bool EndInteraction(const BSTSmartPointer<RefrInteraction>& aspInteraction, INTERACTION_EXIT aeExit);
    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;

protected:
    bool GetTargetHas3D() const;

public:
    BSPointerHandle<Actor> hActor;   // +0x10, name is a guess
};

class ProcessLists
{
public:
    void AddToSyncQueue(const BSTSmartPointer<SyncQueueObj>& aspObj);
};

extern ProcessLists* DAT_1458cee98;   // ProcessLists::pinstanceS

class MountInteraction : public RefrInteraction
{
protected:
    virtual SyncQueueObj::SYNC_STATUS BeginInteractionImpl(TESActionData& arActionData, bool abInstant);

private:
    void BeginMountState();
};

// src: PC_PDB_2019 0x140e93ae0
SyncQueueObj::SYNC_STATUS MountInteraction::BeginInteractionImpl(TESActionData& arActionData, bool abInstant)
{
    SyncQueueObj::SYNC_STATUS eStatus = SYNC_STATUS_2;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    NiPointer<Actor> spmount;
    if (spactor && GetTargetAsActor(spmount))
    {
        if (abInstant || arActionData.DoIt())
        {
            BeginMountState();
            if (!GetTargetHas3D())
            {
                DAT_1458cee98->AddToSyncQueue(BSTSmartPointer<SyncQueueObj>(this));
                eStatus = SYNC_STATUS_1;
            }
            else
            {
                eStatus = SYNC_STATUS_0;
            }
            if (abInstant)
            {
                spactor->SetMountDismount(false);
                spmount->SetMountDismount(false);
            }
        }
        else
        {
            EndInteraction(BSTSmartPointer<RefrInteraction>(this), INTERACTION_EXIT_2);
        }
    }
    return eStatus;
}
}   // namespace f4m_140e93ae0

// @f4 0x140e93c70
namespace f4m_140e93c70 {
// src: PC_PDB_2019 0x140e93c70

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCountAndHandleBits) & 0x3FF) == 0) DeleteThis();
    }

    long uiRefCountAndHandleBits;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() {
        if (pObject) pObject->DecRefCount();
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount {};

class BSIntrusiveRefCounted {
public:
    virtual ~BSIntrusiveRefCounted();
    long uiRefCount;
};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() {
        T* pTemp = pObject;
        if (pTemp && !_InterlockedDecrement(&pTemp->uiRefCount)) delete pTemp;
    }
    T* operator->() const { return pObject; }

    T* pObject;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {};
class MovementControllerNPC;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline void clear() {
        T* pData = (T*)this->data;
        if (pData) {
            uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i) pData[i].~T();
            size = 0;
        }
    }
};

typedef BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ChannelArray;

class BSAnimationGraphManager : public BSIntrusiveRefCounted {
public:
    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager,
                                const ChannelArray& arChannels);
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspManager) const;
};

class Actor;

enum SIT_SLEEP_STATE { SIT_SLEEP_STATE_NORMAL = 0 };

class AIProcess {
public:
    void SetSitSleepState(Actor* apActor, SIT_SLEEP_STATE aeState);
};

class MovementControllerNPC {
public:
    void SetAIDriven();
};

class Actor {
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
    float GetLooking() const;
    void SetLooking(float afLooking);

    char pad00[0x20];
    BSHandleRefObject handleRefObject;          // 0x20
    char pad30[0x18];
    IAnimationGraphManagerHolder animGraphHolder;   // 0x48
    char pad50[0x2B0];
    AIProcess* currentProcess;                  // 0x300

    void DecRefCount() { handleRefObject.DecRefCount(); }
};

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    __declspec(noalias) static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

class BGSActionData {
public:
    virtual ~BGSActionData();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual BGSActionData* Clone() const;
    virtual bool Process();
};

class TESActionData : public BGSActionData {};

class RefrInteraction {
public:
    virtual ~RefrInteraction();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void EndInteraction(bool abSuccess, bool abNotify);
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void ClearActors();

    bool GetTargetAsActor(NiPointer<Actor>& arspActor) const;

    char pad08[0x8];
    BSPointerHandle<Actor> hActor;              // 0x10
    char pad14[0xC];
};

class MountInteraction : public RefrInteraction {
protected:
    virtual bool EndInteractionImpl(TESActionData& arActionData, bool abInstant);

    ChannelArray CopyOnMountChannelA;           // 0x20
};

bool MountInteraction::EndInteractionImpl(TESActionData& arActionData, bool abInstant) {
    bool bResult = false;
    NiPointer<Actor> spactor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spactor);
    NiPointer<Actor> spmount;
    if (spactor && GetTargetAsActor(spmount)) {
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmountGraphManager;
        BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> spmyGraphManager;
        if (spmount->animGraphHolder.GetAnimationGraphManagerImpl(spmountGraphManager) &&
            spactor->animGraphHolder.GetAnimationGraphManagerImpl(spmyGraphManager)) {
            spmountGraphManager->RemoveDependentManager(spmyGraphManager, CopyOnMountChannelA);
            CopyOnMountChannelA.clear();
        }
        bResult = arActionData.Process();
        spmount->QMovementControllerNPC()->SetAIDriven();
        spactor->SetLooking(spmount->GetLooking());
        if (abInstant || !bResult) {
            if (spactor->currentProcess) spactor->currentProcess->SetSitSleepState(spactor, SIT_SLEEP_STATE_NORMAL);
            ClearActors();
        }
    }
    bool bSuccess = true;
    EndInteraction(bSuccess, bSuccess);
    return bResult;
}
}   // namespace f4m_140e93c70

// @f4 0x140e93fa0
namespace f4m_140e93fa0 {
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    volatile long uiRefCount;
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

template <class T> class NiPointer {
public:
    NiPointer() : pObject(0) {}
    ~NiPointer() throw() {
        if (pObject)
            pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = pObject;
        if (pOld != apObject) {
            if (apObject)
                _InterlockedIncrement(&apObject->uiRefCount);
            pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return pObject; }
    T* operator->() const { return pObject; }
    T* pObject;
};

class BSIntrusiveRefCounted {
public:
    long uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() throw() {
        T* p = pObject;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
    T* operator->() const { return pObject; }
    T* pObject;
};

class BSAnimationGraphChannel : public BSIntrusiveRefCounted {
public:
    virtual ~BSAnimationGraphChannel();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() throw() { return static_cast<T*>(this->data); }
    __forceinline void DestructItems(uint32_t start, uint32_t count) throw() {
        T* first = GetData() + start;
        for (uint32_t i = 0; i < count; ++i)
            first[i].~T();
    }
    __forceinline void clear() throw() {
        if (GetData()) {
            DestructItems(0, size);
            size = 0;
        }
    }
};

typedef BSTArray<BSTSmartPointer<BSAnimationGraphChannel, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ChannelArray;

class BSAnimationGraphManager {
public:
    virtual ~BSAnimationGraphManager();
    long uiRefCount;
    bool RemoveDependentManager(const BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& aspGraphManager, const ChannelArray& arAdditionalChannelsToUnlink) throw();
};

class IAnimationGraphManagerHolder {
public:
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraphImpl(const void* arEventName);
    virtual void EventSuccessfullyProcessed();
    virtual bool ModifyInitialAnimationStateImpl(bool);
    virtual bool GetAnimationGraphManagerImpl(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspGraphManager) const;
    bool GetAnimationGraphManager(BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount>& arspGraphManager) const throw() {
        return GetAnimationGraphManagerImpl(arspGraphManager);
    }
};

class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    char formState[8];
};

class BSTEventSinkStub { public: virtual ~BSTEventSinkStub(); };
class IMovementProcessMessageInterface { public: virtual ~IMovementProcessMessageInterface(); };
class IPostAnimationChannelUpdateFunctor { public: virtual ~IPostAnimationChannelUpdateFunctor(); };

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkStub,
                      public IMovementProcessMessageInterface, public IPostAnimationChannelUpdateFunctor,
                      public IAnimationGraphManagerHolder {
};

class Actor : public TESObjectREFR {
};

namespace TESObjectREFRSync {
    void Remove(TESObjectREFR* apRef) throw();
}

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    uint32_t uiHandle;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};

struct HandleEntry {
    uint32_t iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned int iBits = aHandle.uiHandle;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
            aHandle.uiHandle = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.pObject != 0;
}

class SyncQueueObj {
public:
    virtual ~SyncQueueObj();
    volatile long uiRefCount;
protected:
    virtual bool DesyncImpl(bool abEventSent, bool abDeleting);
};

class RefrInteraction : public SyncQueueObj {
public:
    BSPointerHandle<Actor> hActor;
    BSPointerHandle<TESObjectREFR> hTarget;
    bool bSynced;
};

class MountInteraction : public RefrInteraction {
protected:
    virtual bool DesyncImpl(bool abEventSent, bool abDeleting);
    ChannelArray CopyOnMountChannelA;
};

// src: PC_PDB_2019 0x140e93fa0
bool MountInteraction::DesyncImpl(bool abEventSent, bool abDeleting)
{
    bool bResult = false;
    NiPointer<Actor> sprider;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, sprider);
    if (sprider) {
        TESObjectREFRSync::Remove(sprider);
        if (abDeleting)
            bSynced = false;
        bResult = true;
    }
    if (!abEventSent) {
        NiPointer<TESObjectREFR> spmount;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, spmount);
        BSTSmartPointer<BSAnimationGraphManager> spmountGraphManager;
        BSTSmartPointer<BSAnimationGraphManager> spmyGraphManager;
        if (sprider && spmount && spmount->GetAnimationGraphManager(spmountGraphManager)
            && sprider->GetAnimationGraphManager(spmyGraphManager)) {
            spmountGraphManager->RemoveDependentManager(spmyGraphManager, CopyOnMountChannelA);
            CopyOnMountChannelA.clear();
        }
    }
    return bResult;
}
}   // namespace f4m_140e93fa0
