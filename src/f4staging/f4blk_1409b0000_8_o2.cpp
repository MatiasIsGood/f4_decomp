// src/f4staging/f4blk_1409b0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1409b8020
namespace f4m_1409b8020 {
struct NiPointerActor;

extern "C" {
void __declspec(noalias) FUN_140023740(unsigned int* handle, NiPointerActor* outActor);
void FUN_1409b7c40(void* controller, const void* event);
}

struct Actor;
struct CombatSuppressiveFireRequest;    // src: PDB 1.10.155

struct CombatMember {           // src: PDB 1.10.155
    unsigned int handle;
    char pad[20];
};

struct MemberArray {            // src: PDB 1.10.155 (BSTArray shape)
    CombatMember* pBuffer;
    unsigned __int64 allocator;
    unsigned int size;
};

struct HandleRefObject {        // src: PDB 1.10.155
    virtual void DestroyUnused();
    virtual void DeleteThis();
    volatile long m_uiRefCount;
};

struct Actor {                  // src: PDB 1.10.155
    char pad0[0x20];
    HandleRefObject refObject;
    char pad1[0x2F8];
    void* pCombatController;
};

struct NiPointerActor {         // src: PDB 1.10.155
    Actor* m_pObject;
};

struct CombatHandlePtr {        // src: PDB 1.10.155
    NiPointerActor spObject;
    Actor* pObject;
};

struct CombatGroup {            // src: PDB 1.10.155
    char pad0[0x20];
    MemberArray MemberArray;

    template <class T> void NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const;
};

template <class T>
void CombatGroup::NotifyMembers(const T& arEvent, Actor* apIgnoreMember) const  // src: PC_PDB_2019 0x1409b8020
{
    for (unsigned int i = 0; i < MemberArray.size; ++i)
    {
        CombatHandlePtr spmember;
        spmember.spObject.m_pObject = nullptr;
        unsigned int handle = MemberArray.pBuffer[i].handle;
        FUN_140023740(&handle, &spmember.spObject);
        Actor* m_pObject = spmember.spObject.m_pObject;
        spmember.pObject = m_pObject;
        if (m_pObject != nullptr)
        {
            void* pCombatController = m_pObject->pCombatController;
            if (pCombatController != nullptr && m_pObject != apIgnoreMember)
                FUN_1409b7c40(pCombatController, &arEvent);
            HandleRefObject* ref = &m_pObject->refObject;
            if ((_InterlockedDecrement(&ref->m_uiRefCount) & 0x3FF) == 0)
                ref->DeleteThis();
        }
    }
}

// Instantiate the specialization the game uses.
template void CombatGroup::NotifyMembers<CombatSuppressiveFireRequest>(const CombatSuppressiveFireRequest& arEvent, Actor* apIgnoreMember) const;
}   // namespace f4m_1409b8020

// @f4 0x1409b80e0
namespace f4m_1409b80e0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t FUN_1409b7020(CountedList* list, void* key, uint32_t first, uint32_t last);
void FUN_1409b71d0(CountedList* list, void* key, uint32_t first, uint32_t last);

void FUN_1409b80e0(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = FUN_1409b7020(list, key, 0, last);
            if (found != 0) {
                FUN_1409b71d0(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                FUN_1409b71d0(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_1409b80e0

// @f4 0x1409b8160
namespace f4m_1409b8160 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class CombatSuppressiveFireBehavior;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }

    char* pBuffer;              // 00
    uint32_t uiSize;            // 08
    uint32_t uiCapacity;        // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Remove(const CombatBlackboardKey<T>& arKey);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409b8160
template <>
void CombatBlackboard::Remove<CombatSuppressiveFireBehavior*>(const CombatBlackboardKey<CombatSuppressiveFireBehavior*>& arKey)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    if (Map.m_table.GetAt(&arKey, uiOffset)) {
        if (!(uiOffset & 0xf0000000)) {
            arKey.Destroy(Stack.GetData(uiOffset));
            Map.m_table.SetAt(&arKey, uiOffset | 0xf0000000);
        }
    }
    lock.Release();
}
}   // namespace f4m_1409b8160

// @f4 0x1409b82e0
namespace f4m_1409b82e0 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        const bool bfound = entry != 0;
        if (bfound)
            arValue = entry->value;
        return bfound;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
};

// src: PC_PDB_2019
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t uiWriterThread;    // 00
    volatile long iLock;        // 04
};

// Write-locks a BSReadWriteLock until Release().  src: reasoned name (BSAutoWriteLock)
struct BSAutoWriteLock
{
    BSAutoWriteLock(BSReadWriteLock* apLock) : m_lock(apLock) { m_lock->LockForWrite(); }
    void Release()
    {
        if (m_lock)
            m_lock->UnlockWrite();
    }
    BSReadWriteLock* m_lock;
};

// src: PC_PDB_2019 (vtable: dtor, then pure virtuals)
class CombatBlackboardMemberBase
{
public:
    virtual ~CombatBlackboardMemberBase();
    virtual uint32_t GetSize() const = 0;
    virtual uint32_t GetAlignment() const = 0;
    virtual void Construct(void* apData) const = 0;
    // Destroys the member's value stored at apData.  src: reasoned name
    virtual void Destroy(void* apData) const = 0;

    const char* pName;          // 08
};

// src: PC_PDB_2019
template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase
{
};

class CombatSuppressiveFireBehavior;

typedef BSTScatterTableTraits<const CombatBlackboardMemberBase*, uint32_t, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<const CombatBlackboardMemberBase*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<const CombatBlackboardMemberBase*, uint32_t,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    BlackboardMemberTraits;

// src: PC_PDB_2019 (BSTHashMap<const CombatBlackboardMemberBase*, uint32_t, BSTDefaultScatterTable>)
struct BlackboardMemberMap
{
    uint8_t pad00[0x08];
    BSTScatterTable<BlackboardMemberTraits> m_table;    // 08
};

// src: PC_PDB_2019
class CombatBehaviorStack
{
public:
    void CheckBuffer(uint32_t auiSize);

    // Address of the value stored at auiOffset.  src: reasoned name
    void* GetData(uint32_t auiOffset) const { return pBuffer + auiOffset; }
    // Reserves auiSize bytes (rounded up to 4) on top of the stack.  src: reasoned name
    uint32_t Allocate(uint32_t auiSize)
    {
        const uint32_t uinewSize = ((auiSize + 3) & ~3) + uiSize;
        CheckBuffer(uinewSize);
        const uint32_t uioffset = uiSize;
        uiSize = uinewSize;
        return uioffset;
    }

    char* pBuffer;              // 00
    uint32_t uiCapacity;        // 08
    uint32_t uiSize;            // 0c
};

// src: PC_PDB_2019
class CombatBlackboard
{
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arData);

    BlackboardMemberMap Map;        // 00
    CombatBehaviorStack Stack;      // 30
    BSReadWriteLock Lock;           // 40
    uint32_t uiFlags;               // 48
};

// src: PC_PDB_2019 0x1409b82e0
template <>
void CombatBlackboard::Set<CombatSuppressiveFireBehavior*>(const CombatBlackboardKey<CombatSuppressiveFireBehavior*>& arKey,
                                                          CombatSuppressiveFireBehavior* const& arData)
{
    BSAutoWriteLock lock(&Lock);
    uint32_t uiOffset;
    const bool bfound = Map.m_table.GetAt(&arKey, uiOffset);
    if (!bfound || (uiOffset & 0xf0000000)) {
        if (bfound && uiOffset != 0xffffffff)
            uiOffset &= 0x0fffffff;
        else
            uiOffset = Stack.Allocate(arKey.GetSize());
        arKey.Construct(Stack.GetData(uiOffset));
        Map.m_table.SetAt(&arKey, uiOffset);
    }
    *(CombatSuppressiveFireBehavior**)Stack.GetData(uiOffset) = arData;
    lock.Release();
}
}   // namespace f4m_1409b82e0

// @f4 0x1409b84d0
namespace f4m_1409b84d0 {
class SortedArray;
struct ArrayEntry;

extern int32_t FUN_1409b7320(const SortedArray* entries, const ArrayEntry& entry);
extern void FUN_1409b90d0(SortedArray* entries, uint32_t index, const ArrayEntry& entry);

int32_t FUN_1409b84d0(SortedArray* entries, const ArrayEntry& entry)
{
    const int32_t index = FUN_1409b7320(entries, entry);
    if (index != -1)
        FUN_1409b90d0(entries, index, entry);
    return index;
}
}   // namespace f4m_1409b84d0

// @f4 0x1409b8510
namespace f4m_1409b8510 {
struct Manager {
    char field_0000[0x3018];
    void* table;
};

struct Holder {
    void* field_0000;
    Manager manager;
};

struct Registrant {
    void* vtable;
};

extern char DAT_142d0ff08;
extern char DAT_142d0ff48;
extern unsigned int DAT_145a5d100;
extern unsigned int DAT_145a5d104;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1409b8510(Registrant* object)
{
    if ((DAT_145a5d104 & 1) == 0) {
        DAT_145a5d104 |= 1;
        DAT_145a5d100 = FUN_14108a550("CombatSuppressiveFireBehavior");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5d100;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d0ff08;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d0ff48;
    return object;
}
}   // namespace f4m_1409b8510

// @f4 0x1409b8600
namespace f4m_1409b8600 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatSuppressiveFireBehavior;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<CombatObjectBase>* creator = this;
        FUN_140879650()->creators.FUN_14087d810(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<CombatSuppressiveFireBehavior, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > : public AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<CombatSuppressiveFireBehavior, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >(key)
{
}
}   // namespace f4m_1409b8600

// @f4 0x1409b8650
namespace f4m_1409b8650 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatSuppressiveFireBehavior;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool FUN_14087d810(uint32_t& key, IBSTCreator<CombatObjectBase>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* FUN_140879650();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1409b8650

// @f4 0x1409b86a0
namespace f4m_1409b86a0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409b86a0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409b86a0* FUN_1409b86a0();
};

extern void FUN_141b10d00(void*);

Cls1409b86a0* Cls1409b86a0::FUN_1409b86a0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1409b86a0

// @f4 0x1409b86d0
namespace f4m_1409b86d0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409b86d0 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409b86d0* FUN_1409b86d0();
};

extern void FUN_141b10d00(void*);

Cls1409b86d0* Cls1409b86d0::FUN_1409b86d0()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1409b86d0

// @f4 0x1409b8700
namespace f4m_1409b8700 {
void FUN_141b10fd0(void* alloc);
void FUN_141b10d00(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* FUN_1409b8700(Obj* self)
{
    FUN_141b10fd0(self);
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_1409b8700

// @f4 0x1409b8720
namespace f4m_1409b8720 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409b8720 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409b8720* FUN_1409b8720();
};

extern void FUN_141b10d00(void*);

Cls1409b8720* Cls1409b8720::FUN_1409b8720()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1409b8720

// @f4 0x1409b8750
namespace f4m_1409b8750 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls1409b8750 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls1409b8750* FUN_1409b8750();
};

extern void FUN_141b10d00(void*);

Cls1409b8750* Cls1409b8750::FUN_1409b8750()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    FUN_141b10d00(&f18);
    return this;
}
}   // namespace f4m_1409b8750

// @f4 0x1409b8810
namespace f4m_1409b8810 {
extern void* DAT_142d0fe88[];  // the vtable of CombatBlackboardKey<CombatSuppressiveFireBehavior*> (src: RTTI)
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<CombatSuppressiveFireBehavior*>), seen as its vtable.
struct CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr {
    void** vtable;  // 00
};

void FUN_141001360(CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* key);  // the base part's constructor
CombatBlackboardKeyRegistry* FUN_14088d9d0();  // the registry
void FUN_141001b70(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* key);  // registers the key

// src: RTTI (CombatBlackboardKey<CombatSuppressiveFireBehavior*>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* FUN_1409b8810(CombatBlackboardKeyView_CombatSuppressiveFireBehaviorPtr* key)
{
    FUN_141001360(key);
    key->vtable = DAT_142d0fe88;
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    FUN_141001b70(FUN_14088d9d0(), key);
    DAT_146a8c9c0 = saved;
    return key;
}
}   // namespace f4m_1409b8810

// @f4 0x1409b8880
namespace f4m_1409b8880 {
extern char DAT_142d0fe38;

struct VtableObject {
    void* vtable;
};

void FUN_141001360(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1409b8880(VtableObject* object)
{
    FUN_141001360(object);
    object->vtable = &DAT_142d0fe38;
    return object;
}
}   // namespace f4m_1409b8880

// @f4 0x1409b88f0
namespace f4m_1409b88f0 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId(void);

struct OwnedUnlock_1409b88f0
{
    BSSpinLock* lock;
    OwnedUnlock_1409b88f0* FUN_1409b88f0(BSSpinLock* l);
};

OwnedUnlock_1409b88f0* OwnedUnlock_1409b88f0::FUN_1409b88f0(BSSpinLock* l)
{
    BSSpinLock* p = (l->owningThread == GetCurrentThreadId()) ? l : 0;
    lock = p;
    if (p)
    {
        uint32_t expected = p->lockCount;
        uint32_t count = expected - 1;
        if (count == 0)
        {
            p->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&p->lockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&p->lockCount);
        }
    }
    return this;
}
}   // namespace f4m_1409b88f0

// @f4 0x1409b89c0
namespace f4m_1409b89c0 {
struct BSTTupleBGSExplosionFloat;  // BSTTuple<BGSExplosion*,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<BGSExplosion*,float>, BSScrapArrayAllocator>
struct BSTTupleBGSExplosionFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1409b89c0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBGSExplosionFloatArrayScrap::FUN_1409b89c0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1409b89c0

// @f4 0x1409b89f0
namespace f4m_1409b89f0 {
struct BSTTupleBSPointerHandleActorBSUntypedPointerHandle215Float;  // BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>,float>
class ScrapHeap;

// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);

// BSTArray<BSTTuple<BSPointerHandle<Actor,BSUntypedPointerHandle<21,5>>,float>, BSScrapArrayAllocator>
struct BSTTupleBSPointerHandleActorBSUntypedPointerHandle215FloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void FUN_1409b89f0();  // BSScrapArray::~BSScrapArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructor.
void BSTTupleBSPointerHandleActorBSUntypedPointerHandle215FloatArrayScrap::FUN_1409b89f0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
}
}   // namespace f4m_1409b89f0

// @f4 0x1409b8a20
namespace f4m_1409b8a20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1409b8a20();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1409b8a20()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1409b8a20

// @f4 0x1409b8a50
namespace f4m_1409b8a50 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_1409b8a50();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1409b8a50()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1409b8a50

// @f4 0x1409b8c60
namespace f4m_1409b8c60 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1409b8c60(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1409b8c60

// @f4 0x1409b8cb0
namespace f4m_1409b8cb0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1409b8cb0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1409b8cb0

// @f4 0x1409b8d00
namespace f4m_1409b8d00 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d096b8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1409b8d00(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d096b8;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }

        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1409b8d00

// @f4 0x1409b8d50
namespace f4m_1409b8d50 {
class CombatObjectBase;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void FUN_141b0f450(void* pool, int* initState);
void FUN_141b0f2e0(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatSuppressiveFireBehavior_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
{
    creator->IBSTCreator<CombatObjectBase>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409b8d50

// @f4 0x1409b8da0
namespace f4m_1409b8da0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141001390(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409b8da0(void* apArg1, int apArg2)
{
    FUN_141001390(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409b8da0

// @f4 0x1409b8e00
namespace f4m_1409b8e00 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141001390(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409b8e00(void* apArg1, int apArg2)
{
    FUN_141001390(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_1409b8e00

// @f4 0x1409b8e60
namespace f4m_1409b8e60 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager*, int32_t*);
void FUN_141b0f2e0(MemoryManager*, void*, bool);

class CombatSuppressiveFireBehavior
{
public:
    virtual ~CombatSuppressiveFireBehavior();
    CombatSuppressiveFireBehavior* FUN_1409b8e60(uint32_t deletionFlags);
};

void FUN_1409b4f20(CombatSuppressiveFireBehavior* behavior);
void FUN_14108a530(CombatSuppressiveFireBehavior* behavior);

inline CombatSuppressiveFireBehavior::~CombatSuppressiveFireBehavior()
{
    FUN_1409b4f20(this);
    FUN_14108a530(this);
}

CombatSuppressiveFireBehavior* CombatSuppressiveFireBehavior::FUN_1409b8e60(
    uint32_t deletionFlags)
{
    this->CombatSuppressiveFireBehavior::~CombatSuppressiveFireBehavior();
    if (deletionFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1409b8e60

// @f4 0x1409b8f10
namespace f4m_1409b8f10 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1409b8f10(bool enable);
};

void NiCamera::FUN_1409b8f10(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1409b8f10

// @f4 0x1409b8f40
namespace f4m_1409b8f40 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_1409b8f40(bool enable);
};

void NiCamera::FUN_1409b8f40(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_1409b8f40

// @f4 0x1409b8f70
namespace f4m_1409b8f70 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Makes objects of a class derived from Base.  src: modding community (Buffout 4 PDB)
template <class T, class Base>
struct BSTDerivedCreator {
    Base* Create();
};

// How many NiRefObjects exist.  src: reasoned (.data)
extern long volatile DAT_145c08e70;

// An object with a reference count.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class NiRefObject {
public:
    NiRefObject() : refCount(0) { _InterlockedIncrement(&DAT_145c08e70); }
    virtual ~NiRefObject();

    uint32_t refCount;
};

// The base of the combat AI objects.  src: modding community (Buffout 4 PDB, name)
class CombatObjectBase : public NiRefObject {
public:
    virtual ~CombatObjectBase();
};

// A counted pointer to a NiRefObject.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
template <class T>
struct NiPointer {
    NiPointer() : object(0) {}

    T* object;
};

// A number that starts at zero.  src: reasoned
struct Counter {
    Counter() : value(0) {}

    uint32_t value;
};

// A time that starts at the lowest float.  src: reasoned
struct Timestamp {
    Timestamp() : value(-3.402823466e+38f) {}

    float value;
};

// A pair of floats that start at the lowest float.  src: reasoned
struct FloatRange {
    FloatRange() : low(-3.402823466e+38f), high(-3.402823466e+38f) {}

    float low;
    float high;
};

// A byte that starts at 0xFF.  src: reasoned
struct ByteIndex {
    ByteIndex() : value(-1) {}

    int8_t value;
};

// Fires at where a target hides.  src: RTTI (vtable name); layout src: reasoned
class CombatSuppressiveFireBehavior : public CombatObjectBase {
public:
    CombatSuppressiveFireBehavior()
    {
    }
    ~CombatSuppressiveFireBehavior();

    uint8_t unknown10[0xc];
    Counter shots;
    Counter hits;
    FloatRange time;
    uint32_t unknown2c;
    Counter state;
    uint32_t unknown34;
};

// Allocates and constructs a new CombatSuppressiveFireBehavior.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatSuppressiveFireBehavior, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x38, 0, false);  // sizeof(CombatSuppressiveFireBehavior)
    return memory ? new (memory) CombatSuppressiveFireBehavior : 0;
}
}   // namespace f4m_1409b8f70

// @f4 0x1409b8ff0
namespace f4m_1409b8ff0 {
// src: reasoned name. A pointer-sized item.
struct PlacedPointerItem {
    void* value;
};

// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Copies the
// value into the slot when there is one (placement new).
void FUN_1409b8ff0(void* owner, PlacedPointerItem* slot, const PlacedPointerItem* value)
{
    new (slot) PlacedPointerItem(*value);
}
}   // namespace f4m_1409b8ff0
