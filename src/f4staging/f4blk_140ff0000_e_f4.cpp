// src/f4staging/f4blk_140ff0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x140ffe210
namespace f4m_140ffe210 {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = DAT_1438cd030[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// src: RTTI (Actor)
class Actor : public TESObjectREFR {
};

// What a container's visitor tells the loop after one item.  src: PC_PDB_2019 BSContainer::ForEachResult
namespace BSContainer {
enum ForEachResult {
    FOR_EACH_STOP = 0,
    FOR_EACH_CONTINUE = 1
};
}

// The save-game writer.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID)
class BGSSaveGameBuffer {
public:
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);

    // Saves the form ID of the handle's object.  src: f4decomp_symbols.json (BGSSaveGameBuffer::SaveFormID<T,H>)
    template <class T, class H>
    void SaveFormID(BSPointerHandle<T, H> ahHandle, unsigned int auiFlags)
    {
        NiPointer<T> spObject;
        BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ahHandle, spObject);
        SaveFormID(spObject, auiFlags);
    }
};

namespace CombatBlackboardUtilities {

// Saves one blackboard value.  src: f4decomp_symbols.json (CombatBlackboardUtilities::SaveObject<T>)
template <class T>
void SaveObject(BGSSaveGameBuffer* apSaveGameBuffer, T& arObject)
{
    apSaveGameBuffer->SaveFormID(arObject, 0);
}

}

// The captures of the lambda: the save-game buffer, by reference.
struct Unknown140ffe210Lambda {
    // Saves one reference.
    BSContainer::ForEachResult FUN_140ffe210(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& data) const;

    BGSSaveGameBuffer*& rpBuffer;
};

// src: PC_PDB_2019 0x140ffe210 (a lambda's operator())
BSContainer::ForEachResult Unknown140ffe210Lambda::FUN_140ffe210(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& data) const
{
    CombatBlackboardUtilities::SaveObject(rpBuffer, data);
    return BSContainer::FOR_EACH_CONTINUE;
}
}   // namespace f4m_140ffe210

// @f4 0x140ffe890
namespace f4m_140ffe890 {
class HandleManager;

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
    BSPointerHandle() {}
    // Q14: a written copy constructor; with the implicit one the handle is not stored to its own stack copy and the
    // function comes out shorter.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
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
    // src: PC_PDB_2019 0x14000ab60
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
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

// src: reasoned name (looks a reference up by a copy of its handle; the pointer comes back holding one reference)
// Q14: the handle is taken by value; taken by reference, the second copy of the handle is not made and the pointer
// slot is zeroed later.
inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, spref);
    return spref;
}

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    // src: PC_PDB_2019 0x140d09aa0
    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

// src: PC_PDB_2019 (<lambda_7ac1b1199dc419738dd9bbac4837f23e>, a lambda of Game/AI/Combat/CombatArea.cpp)
// src: reasoned name (the closure type: it saves the form ID of the reference behind each handle into the save
// buffer it captured by reference)
struct lambda_7ac1b1199dc419738dd9bbac4837f23e
{
    BGSSaveGameBuffer*& rpBuffer;

    void operator()(BSPointerHandle<TESObjectREFR> ahRef) const
    {
        // Q14: the save buffer is read into a local before the lookup; read at the call, it is loaded after the
        // lookup and the function comes out shorter.
        BGSSaveGameBuffer* pBuffer = rpBuffer;
        // Look the reference up; the holder drops the reference after its form ID is saved.
        // Q14: the looked-up pointer is copied into a second holder that owns the release; one holder handed
        // straight to the lookup is read back from the stack after the save.
        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahRef));
        pBuffer->SaveFormID(spref, 0);
    }
};

// src: PC_PDB_2019 (BSTSetKeyValuePolicy)
struct BSTSetKeyValuePolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<Key>)
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key,Value,BSTSetKeyValuePolicy>: the key at 0, the chain link at 08)
// src: modding-community layout (a slot is free while its chain link is empty)
template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    BSTScatterTableEntry* pNext;    // 08
};

// src: PC_PDB_2019 (BSTScatterTableHeapAllocator<Entry>)
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: PC_PDB_2019 (BSTScatterTableTraits<Key,Value,KeyValuePolicy,HashPolicy,Allocator,8>)
template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> EntryType;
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

// src: PC_PDB_2019 (BSTSetTraits<Key,BSTScatterTableDefaultHashPolicy,BSTScatterTableHeapAllocator>)
template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
};

// src: PC_PDB_2019 (BSTSetBase<Traits>)
template <class Traits>
class BSTSetBase
{
public:
    // src: PC_PDB_2019 (BSTSetBase<...>::SetForEachConstShimFunctor<F>: hands the key of each slot to the functor)
    template <class F>
    struct SetForEachConstShimFunctor
    {
        const F& rFunctor;

        template <class Entry>
        void operator()(const Entry& arEntry) const { rFunctor(arEntry.key); }
    };
};

typedef BSPointerHandle<TESObjectREFR> RefHandle;
typedef BSTScatterTableBase<BSTScatterTableTraits<RefHandle, RefHandle, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<RefHandle>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<RefHandle, RefHandle, BSTSetKeyValuePolicy> >, 8> > RefHandleTable;
typedef BSTSetBase<BSTSetTraits<RefHandle, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> > RefHandleSet;

// src: PC_PDB_2019 0x140ffe890
// Calls the functor for every used slot of the table.
template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ForEachImpl(const F& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        aFunctor(*it);
}

typedef RefHandleSet::SetForEachConstShimFunctor<lambda_7ac1b1199dc419738dd9bbac4837f23e> SaveRefShimFunctor;

template void RefHandleTable::ForEachImpl<SaveRefShimFunctor>(const SaveRefShimFunctor& aFunctor) const;
}   // namespace f4m_140ffe890

// @f4 0x140ffedb0
namespace f4m_140ffedb0 {
// FUN_140ffedb0: under the object's spin lock, looks up the entry for the key in DAT_145ad7398 and, when there is
// one, returns what FUN_1408a5250 says for its value and the argument; false otherwise. The shared BSSpinLock (scoped
// lock and unlock after CommonLibF4's BSAutoLock); BSTScatterTable after CommonLibF4; the object, the table and the
// value are private stand-ins.

void FUN_1400244d0(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock)
    {
        FUN_1400244d0(this->lock, 0);
    }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);  // CalculateCRC32_32 (src: F4SE 0.6.23 GameUtilities.cpp)

inline uint32_t HashKey(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

class Value;

class ScatterTable
{
public:
    struct Entry
    {
        uint32_t key;
        uint8_t unknown004[4];
        Value* value;
        Entry* next;
    };

    bool GetAt(const uint32_t& key, Value*& value)
    {
        uint32_t hash = HashKey(key);
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool result = found != 0;
        if (result)
            value = found->value;
        return result;
    }

    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    Entry* sentinel;
    uint8_t unknown018[8];
    Entry* entries;
};

class Argument;

extern uint32_t DAT_145ad7398;

bool FUN_1408a5250(Value* value, Argument* argument);

struct LockedTable
{
    bool FUN_140ffedb0(Argument* argument);

    uint8_t unknown000[8];
    ScatterTable table;
    BSSpinLock lock;
};

bool LockedTable::FUN_140ffedb0(Argument* argument)
{
    AutoLock guard(lock);
    bool result = false;
    uint32_t key = DAT_145ad7398;
    Value* value;
    if (table.GetAt(key, value))
        result = FUN_1408a5250(value, argument);
    return result;
}
}   // namespace f4m_140ffedb0
