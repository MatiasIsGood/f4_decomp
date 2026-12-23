// src/f4staging/f4blk_141030000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSSpinLock.h"

// @f4 0x141036440
namespace f4m_141036440 {
class HandleManager;

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}


    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

void* FUN_140023740(void*, void*);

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

inline NiPointer<TESObjectREFR> LookupRefByHandle(BSPointerHandle<TESObjectREFR> handle)
{
    NiPointer<TESObjectREFR> spref;
    FUN_140023740(&handle, &spref);
    return spref;
}

class BGSSaveGameBuffer
{
public:

    void SaveFormID(const TESForm* apForm, unsigned int auiFlags);
};

struct lambda_7ac1b1199dc419738dd9bbac4837f23e
{
    BGSSaveGameBuffer*& rpBuffer;

    void operator()(BSPointerHandle<TESObjectREFR> ahRef) const
    {


        BGSSaveGameBuffer* pBuffer = rpBuffer;



        BSScopedHandleRef<TESObjectREFR> spref(LookupRefByHandle(ahRef));
        pBuffer->SaveFormID(spref, 0);
    }
};

struct BSTSetKeyValuePolicy
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, class KeyValuePolicy>
struct BSTScatterTableEntry
{
    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class KeyValuePolicy, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<Key, Value, KeyValuePolicy> EntryType;
};

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::EntryType EntryType;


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


    const_iterator begin() const
    {
        const_iterator it(0, 0);
        if (pTable) {
            it.pEnd = pTable + uiCapacity;
            it.pEntry = pTable;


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


    const_iterator end() const
    {
        EntryType* pEnd = pTable ? pTable + uiCapacity : 0;
        return const_iterator(pEnd, pEnd);
    }

    template <class F>
    void ForEachImpl_141036440(const F& aFunctor) const;

    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    void* pSentinel;
    void* pAllocatorPad;
    EntryType* pTable;
};

template <class Key, template <class> class HashPolicy, template <class> class Allocator>
struct BSTSetTraits
{
};

template <class Traits>
class BSTSetBase
{
public:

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

template <class Traits>
template <class F>
void BSTScatterTableBase<Traits>::ForEachImpl_141036440(const F& aFunctor) const
{
    for (const_iterator it = begin(), itEnd = end(); it != itEnd; ++it)
        aFunctor(*it);
}

typedef RefHandleSet::SetForEachConstShimFunctor<lambda_7ac1b1199dc419738dd9bbac4837f23e> SaveRefShimFunctor;

template void RefHandleTable::ForEachImpl_141036440<SaveRefShimFunctor>(const SaveRefShimFunctor& aFunctor) const;
}   // namespace f4m_141036440

// @f4 0x141036d50
namespace f4m_141036d50 {
// Answers, under the blackboard's read lock, whether the actor-handle set stored under a key holds the given handle
// (false when the key has no set).
// Names from the PDB (src: PDB 1.10.155): CombatBlackboard with HasData, Get and Lock, CombatBlackboardKey, BSTSet and
// GetIsElement (in comments), the pointer handle types with iBits; the lock scope after CommonLibF4 BSLock.h
// (BSAutoReadLock), lock callees after F4SE 0.6.23 GameTypes.h. The types are private stand-ins until include/ has
// them, with offset names for the ranges this function does not touch.

struct BSReadWriteLock
{
    uint8_t unknown000[8];
};

void FUN_141b10930(BSReadWriteLock* lock);  // BSReadWriteLock::LockForRead (src: F4SE 0.6.23 GameTypes.h)
void FUN_141b10bf0(BSReadWriteLock* lock);  // BSReadWriteLock::UnlockRead (src: F4SE 0.6.23 GameTypes.h)

// src: CommonLibF4 BSLock.h (BSAutoReadLock: takes the read lock, releases it when the scope ends)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock* lock) : lock(lock)
    {
        FUN_141b10930(lock);
    }

    ~BSAutoReadLock()
    {
        if (lock)
            FUN_141b10bf0(lock);
    }

private:
    BSReadWriteLock* lock;
};

class Actor;   // src: RTTI

// src: PDB 1.10.155 (member)
class BSUntypedPointerHandle
{
public:
    uint32_t iBits;
};

template <class T>
class BSPointerHandle : public BSUntypedPointerHandle {};   // src: PDB 1.10.155

// src: PDB 1.10.155
template <class T>
class BSTSet
{
public:
    bool FUN_14103b950(const T& element) const;   // GetIsElement (src: PDB 1.10.155)
};

template <class T>
class CombatBlackboardKey;   // src: PDB 1.10.155

typedef BSTSet<BSPointerHandle<Actor> > ActorHandleSet;

// src: PDB 1.10.155 (class, member and function names)
class CombatBlackboard
{
public:
    template <class T, class U>
    bool HasData(const CombatBlackboardKey<BSTSet<T> >& key, const U& data);

    // Get (src: PDB 1.10.155)
    ActorHandleSet* FUN_1410369d0(const CombatBlackboardKey<ActorHandleSet>& key) const;

    uint8_t         unknown000[0x40];
    BSReadWriteLock Lock;   // 40
};

template <>
bool CombatBlackboard::HasData<BSPointerHandle<Actor>, BSPointerHandle<Actor> >(
    const CombatBlackboardKey<ActorHandleSet>& key, const BSPointerHandle<Actor>& data)
{
    BSAutoReadLock lock(&Lock);
    ActorHandleSet* set = FUN_1410369d0(key);
    bool found = set && set->FUN_14103b950(data);
    return found;
}
}   // namespace f4m_141036d50

// @f4 0x141036e30
namespace f4m_141036e30 {
// Takes the spin lock, spinning with the given pause count.
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool FUN_1408a5250(void* object, void* argument);

extern uint32_t DAT_145ad739c;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock_141036e30 {
    ScopedSpinLock_141036e30(BSSpinLock* lock) : lock(lock)
    {
        FUN_1400244d0(lock, 0);
    }
    ~ScopedSpinLock_141036e30()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct LockedHashTable_141036e30 {
    uint64_t header;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* endOfChain;
    uint64_t unk20;
    HashEntry* entries;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        HashEntry* result = 0;
        if (entries) {
            HashEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
};

bool FUN_141036e30(LockedHashTable_141036e30* table, void* argument)
{
    ScopedSpinLock_141036e30 guard(&table->lock);
    uint32_t key = DAT_145ad739c;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = FUN_1408a5250(value, argument);
    }
    return result;
}
}   // namespace f4m_141036e30

// @f4 0x141036f20
namespace f4m_141036f20 {
// Takes the spin lock, spinning with the given pause count.
void FUN_1400244d0(BSSpinLock* lock, uint32_t pauseCount);
// Computes the hash of a 32-bit key.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
// Forwards the request to the stored object.
bool FUN_1408a5250(void* object, void* argument);

extern uint32_t DAT_145ad73a0;

// Holds a spin lock for the lifetime of a scope.
struct ScopedSpinLock_141036f20 {
    ScopedSpinLock_141036f20(BSSpinLock* lock) : lock(lock)
    {
        FUN_1400244d0(lock, 0);
    }
    ~ScopedSpinLock_141036f20()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// One bucket of the hash table: key, value and the next entry of the chain.
struct HashEntry {
    uint32_t key;
    void* value;
    HashEntry* next;
};

// A hash table keyed by a 32-bit value, guarded by a spin lock.
struct LockedHashTable_141036f20 {
    uint64_t header;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    HashEntry* endOfChain;
    uint64_t unk20;
    HashEntry* entries;
    BSSpinLock lock;

    bool GetAt(uint32_t key, void*& value)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        HashEntry* result = 0;
        if (entries) {
            HashEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != endOfChain);
            }
        }
        bool found = result != 0;
        if (found) {
            value = result->value;
        }
        return found;
    }
};

bool FUN_141036f20(LockedHashTable_141036f20* table, void* argument)
{
    ScopedSpinLock_141036f20 guard(&table->lock);
    uint32_t key = DAT_145ad73a0;
    bool result = false;
    void* value;
    if (table->GetAt(key, value)) {
        result = FUN_1408a5250(value, argument);
    }
    return result;
}
}   // namespace f4m_141036f20
