// src/f4staging/f4blk_1400e0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1400e7130
namespace f4m_1400e7130 {
// Appends a BSFixedString built from a C string to an owner's string array and returns the new element's index.

class BSFixedString
{
public:
    BSFixedString(const char* a_string);

    void* data;
};

struct FixedStringArrayOwner
{
    void* vtable;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    BSTArrayHeapAllocator stringsAllocator;
    BSTArrayBase strings;
};

void* FUN_1400f3000(FixedStringArrayOwner* a_owner);

int FUN_1400e7130(FixedStringArrayOwner* a_owner, const char* a_string)
{
    void* slot = FUN_1400f3000(a_owner);
    new (slot) BSFixedString(a_string);
    return a_owner->strings.size - 1;
}
}   // namespace f4m_1400e7130

// @f4 0x1400e7490
namespace f4m_1400e7490 {
class HandleManager;
class TESObjectCELL;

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

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20, then the base sub-objects listed below)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    bool Is3DCritical() const;              // src: PC_PDB_2019 0x1403f6d20

    // src: RTTI (further base sub-objects, each one virtual table pointer)
    void* activeGraphIfInactiveEventSink;   // 30  BSTEventSink<BSActiveGraphIfInactiveEvent>
    void* animationGraphEventSink;          // 38  BSTEventSink<BSAnimationGraphEvent>
    void* inventoryListEventSink;           // 40  BSTEventSink<BGSInventoryListEvent::Event>
    void* animationGraphManagerHolder;      // 48  IAnimationGraphManagerHolder
    void* keywordFormBase;                  // 50  IKeywordFormBase
    void* actorValueOwner;                  // 58  ActorValueOwner
    // src: RTTI (BSTEventSource<ActorValueEvents::ActorValueChangedEvent> base sub-object, 60 to b8)
    uint64_t unk60;                         // 60
    uint64_t unk68;                         // 68
    uint64_t unk70;                         // 70
    uint64_t unk78;                         // 78
    uint64_t unk80;                         // 80
    uint64_t unk88;                         // 88
    uint64_t unk90;                         // 90
    uint64_t unk98;                         // 98
    uint64_t unka0;                         // a0
    uint64_t unka8;                         // a8
    uint64_t unkb0;                         // b0
    // src: modding-community layout (the parent cell, then a 16-byte rotation and a 16-byte position)
    TESObjectCELL* parentCell;              // b8
    NiPoint3 angle;                         // c0
    float unkcc;                            // cc
    NiPoint3 location;                      // d0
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
    // src: PC_PDB_2019 0x14000ac90
    static bool GetSmartPointer(const BSPointerHandle<T>& handle, NiPointer<T>& pointer);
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

// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0   // src: reasoned name (the value given to references whose 3D is critical)
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    // src: PC_PDB_2019 0x1400f8b00
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPoint);
};

// The game's TES singleton.
extern TES* DAT_145aa4288;     // src: reasoned name (the TES singleton)

// src: RTTI (QueuedReference; its IOTask base, which owns the virtual functions, the count and the priority, is
// folded in)
// src: reasoned name (the priority is a byte at 0f, changed through virtual slot 7)
class QueuedReference
{
public:
    virtual ~QueuedReference();                             // 00
    virtual void Unk01();                                   // 01
    virtual void Unk02();                                   // 02
    virtual void Unk03();                                   // 03
    virtual void Unk04();                                   // 04
    virtual void Unk05();                                   // 05
    virtual void Unk06();                                   // 06
    virtual void SetPriority(IO_TASK_PRIORITY aePriority);  // 07

    long m_uiRefCount;          // 08
    uint8_t state;              // 0c
    uint8_t unk0d;              // 0d
    uint8_t unk0e;              // 0e
    uint8_t priority;           // 0f
};

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
enum ForEachResult
{
    Continue = 1                // src: reasoned name (go on with the next element)
};
}

namespace
{
// src: PC_PDB_2019 (`anonymous namespace'::PriorityUpdater: holds the cell whose references are critical)
struct PriorityUpdater
{
    const TESObjectCELL* pCell;     // 00

    // Q14: the call operator is forced inline; written as a plain in-class member it stays an out-of-line call
    // and the for-each comes out at less than half its size.
    __forceinline BSContainer::ForEachResult operator()(const BSPointerHandle<TESObjectREFR>& ahRef,
                                                        const NiPointer<QueuedReference>& aspQueuedRef) const
    {
        // Look the reference up by its handle; the second holder drops the reference at the end.
        NiPointer<TESObjectREFR> pref;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, pref);
        TESObjectCELL* pRefCell = pref ? pref->parentCell : 0;
        BSScopedHandleRef<TESObjectREFR> spref(pref);
        if (pRefCell) {
            IO_TASK_PRIORITY eOldPriority = (IO_TASK_PRIORITY)aspQueuedRef->priority;
            // A reference in the updater's cell whose 3D is critical gets the top priority; any other one gets
            // the priority of its cell.
            // Q14: the priority is set on both branches; preset to the top priority and changed on the second
            // branch only, the top priority gets a saved register of its own.
            IO_TASK_PRIORITY ePriority;
            if (pRefCell == pCell && spref->Is3DCritical())
                ePriority = IO_TASK_PRIORITY_CRITICAL;
            else
                ePriority = DAT_145aa4288->GetCellPriority(pRefCell, 0);
            // Requeue the entry only when its priority changes.
            if (eOldPriority != ePriority)
                aspQueuedRef->SetPriority(ePriority);
        }
        return BSContainer::Continue;
    }
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage)
struct BSTScatterTableDefaultKVStorage
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTScatterTableDefaultKVStorage>: key 0, value 08, chain link 10)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class KVStorage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* pNext;    // 10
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
typedef BSTScatterTableEntry<RefHandle, NiPointer<QueuedReference>, BSTScatterTableDefaultKVStorage> QueuedRefEntry;
typedef BSTScatterTableBase<BSTScatterTableTraits<RefHandle, NiPointer<QueuedReference>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<RefHandle>,
    BSTScatterTableHeapAllocator<QueuedRefEntry>, 8> > QueuedRefTable;

// src: PC_PDB_2019 0x1400e7490
// Calls the functor with the handle and the queued reference of every used slot of the table.
template <>
template <>
void QueuedRefTable::ForEachImpl<PriorityUpdater>(const PriorityUpdater& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
    {
        // Q14: the handle is copied into a local before the call; passed straight from the slot, the lookup
        // reads it in place and the code differs.
        RefHandle hKey = it->key;
        aFunctor(hKey, it->value);
    }
}
}   // namespace f4m_1400e7490
