// src/f4staging/f4blk_140390000_3_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140393e90
namespace f4m_140393e90 {
class HandleManager;
class DoorTeleportData;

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
    DoorTeleportData* GetTeleport() const;      // src: PC_PDB_2019 0x14047fc20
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

// src: PC_PDB_2019 (TESObjectCELL)
class TESObjectCELL;

// src: PC_PDB_2019 (DoorTeleportData; 0x28 bytes)
class DoorTeleportData
{
public:
    TESObjectCELL* pTransitionCell;     // 00  the cell on the other side of the door
};

// src: PC_PDB_2019 (BGSOpenCloseForm)
class BGSOpenCloseForm
{
public:
    // src: PC_PDB_2019 (BGSOpenCloseForm::OPEN_STATE)
    // src: reasoned name (the enumerators: 1 is a door that stands open)
    enum OPEN_STATE
    {
        BGSOPEN_NONE = 0,
        BGSOPEN_OPEN = 1
    };

    static OPEN_STATE GetOpenState(const TESObjectREFR* apRef);    // src: PC_PDB_2019 0x1401439b0
};

// src: PC_PDB_2019 (TESObjectDOOR)
class TESObjectDOOR
{
public:
    static void AttachTransitionCell(TESObjectREFR& arDoor);      // src: PC_PDB_2019 0x14033e510
};

// src: reasoned name (what the loader works on: the cell it brings in is its first member)
struct ExteriorCellLoadData
{
    TESObjectCELL* pCell;       // 00
};

// src: PC_PDB_2019 (<lambda_67051cf450bbd97d8509da78b2530e03>, a lambda of Shared/TESForms/World/ExteriorCellLoader.cpp)
// src: reasoned name (the closure type; it holds the load data pointer it captured by reference)
struct lambda_67051cf450bbd97d8509da78b2530e03
{
    ExteriorCellLoadData*& rpLoadData;

    BSContainer::ForEachResult operator()(const uint32_t&, BSPointerHandle<TESObjectREFR>& ahRef) const
    {
        // Look the door up by its handle.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; a single holder with a
        // destructor compiles to a function of another size.
        NiPointer<TESObjectREFR> spLookup;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahRef, spLookup);
        BSScopedHandleRef<TESObjectREFR> spref(spLookup);
        if (spref) {
            // Q14: the captured load data is read into a local before the door tests; read through the capture at
            // the comparison, the function comes out at another size.
            ExteriorCellLoadData*& rpData = rpLoadData;
            // An open door that leads into the cell being loaded gets its transition cell attached.
            if (BGSOpenCloseForm::GetOpenState(spref) == BGSOpenCloseForm::BGSOPEN_OPEN) {
                DoorTeleportData* pTeleport = spref->GetTeleport();
                if (pTeleport && pTeleport->pTransitionCell == rpData->pCell)
                    TESObjectDOOR::AttachTransitionCell(*spref);
            }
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

// src: PC_PDB_2019 0x140393e90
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

template void RefHandleTable::ForEachImpl<lambda_67051cf450bbd97d8509da78b2530e03>(
    const lambda_67051cf450bbd97d8509da78b2530e03& aFunctor) const;
}   // namespace f4m_140393e90
