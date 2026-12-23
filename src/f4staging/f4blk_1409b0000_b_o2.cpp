// src/f4staging/f4blk_1409b0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include "BSTArray.h"
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"

// @f4 0x1409bb070
namespace f4m_1409bb070 {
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

// src: PC_PDB_2019
class AITimer
{
public:
    float fStartTime;           // 00
    float fTargetTime;          // 04
};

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

// src: PC_PDB_2019 0x1409bb070
template <>
void CombatBlackboard::Set<AITimer>(const CombatBlackboardKey<AITimer>& arKey, const AITimer& arData)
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
    *(AITimer*)Stack.GetData(uiOffset) = arData;
    lock.Release();
}
}   // namespace f4m_1409bb070

// @f4 0x1409bb260
namespace f4m_1409bb260 {
extern float DAT_145ac7a08;  // the current game time, in seconds

// src: reasoned name. A value stamped with the time it was taken.
struct TimedValue {
    float time;   // 00
    float value;  // 04
};

void FUN_1409bb070(void* owner, void* key, const TimedValue* entry);  // records the entry

// src: reasoned name. Records the value stamped with the current game time.
void FUN_1409bb260(void* owner, void* key, const float* value)
{
    TimedValue entry;
    entry.time = DAT_145ac7a08;
    entry.value = *value;
    FUN_1409bb070(owner, key, &entry);
}
}   // namespace f4m_1409bb260

// @f4 0x1409bb2b0
namespace f4m_1409bb2b0 {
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

extern char DAT_142d102a0;
extern char DAT_142d102e0;
extern unsigned int DAT_145a5d170;
extern unsigned int DAT_145a5d174;

unsigned int FUN_14108a550(const char* name);
Holder* FUN_140879650();
void FUN_141b107a0(unsigned int* result, unsigned int key, int flag);
bool FUN_14085b100(Manager* manager, void* table, unsigned int handle, unsigned int* key, Registrant** object, char* extra);
void FUN_14087a680(Manager* manager);

// Registers the object with the factory manager, retrying until it is accepted.
Registrant* FUN_1409bb2b0(Registrant* object)
{
    if ((DAT_145a5d174 & 1) == 0) {
        DAT_145a5d174 |= 1;
        DAT_145a5d170 = FUN_14108a550("CombatTunnelPathController");
    }
    unsigned int handle;
    unsigned int id = DAT_145a5d170;
    unsigned int key = id;
    char extra;
    Registrant* target = object;
    object->vtable = &DAT_142d102a0;
    Manager* manager = &FUN_140879650()->manager;
    FUN_141b107a0(&handle, id, 0);
    id = handle;
    while (!FUN_14085b100(manager, manager->table, id, &key, &target, &extra)) {
        FUN_14087a680(manager);
    }
    object->vtable = &DAT_142d102e0;
    return object;
}
}   // namespace f4m_1409bb2b0

// @f4 0x1409bb3a0
namespace f4m_1409bb3a0 {
class CombatTunnelPathController;
class CombatObjectBase;

template<class Derived, class Base>
struct BSTDerivedCreator
{
    virtual Base* Create() const;
};

struct FactoryTable;
struct CombatFactoryManager
{
    void* registrationState;
    FactoryTable* Table()
    {
        return reinterpret_cast<FactoryTable*>(this + 1);
    }
};

CombatFactoryManager* FUN_140879650();
void FUN_14087d810(FactoryTable* table, const uint32_t* key, const void* creator);

template<class Key, class Base, unsigned Capacity>
class BSTCreateFactoryManager;

template<class Creator, class Manager>
class AutoRegisterFactory : public Creator
{
public:
    AutoRegisterFactory(const uint32_t* key)
    {
        AutoRegisterFactory* creator = this;
        FUN_14087d810(FUN_140879650()->Table(), key, &creator);
    }
};

template<class Derived, class Manager>
class AutoRegisterCreator :
    public AutoRegisterFactory<BSTDerivedCreator<Derived, CombatObjectBase>, Manager>
{
public:
    AutoRegisterCreator(const uint32_t* key)
        : AutoRegisterFactory<BSTDerivedCreator<Derived, CombatObjectBase>, Manager>(key) {}
    AutoRegisterCreator* FUN_1409bb3a0(const uint32_t* key);
};

typedef BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512> Manager;

template<>
AutoRegisterCreator<CombatTunnelPathController, Manager>*
AutoRegisterCreator<CombatTunnelPathController, Manager>::FUN_1409bb3a0(const uint32_t* key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1409bb3a0

// @f4 0x1409bb3f0
namespace f4m_1409bb3f0 {
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class CombatObjectBase;
class CombatTunnelPathController;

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
AutoRegisterFactory<BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase >, BSTCreateFactoryManager<uint32_t, CombatObjectBase, 512 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<CombatObjectBase>* creator = this;
    FUN_140879650()->creators.FUN_14087d810(key, creator);
}
}   // namespace f4m_1409bb3f0

// @f4 0x1409bb450
namespace f4m_1409bb450 {
extern void* DAT_142d10218[];  // the vtable of CombatBlackboardKey<AITimer> (src: RTTI)
extern __declspec(thread) uint32_t DAT_146a8c9c0;  // this thread's context word

class CombatBlackboardKeyRegistry;

// src: RTTI (CombatBlackboardKey<AITimer>), seen as its vtable.
struct CombatBlackboardKeyView_AITimer {
    void** vtable;  // 00
};

void FUN_141001360(CombatBlackboardKeyView_AITimer* key);  // the base part's constructor
CombatBlackboardKeyRegistry* FUN_14088d9d0();  // the registry
void FUN_141001b70(CombatBlackboardKeyRegistry* registry, CombatBlackboardKeyView_AITimer* key);  // registers the key

// src: RTTI (CombatBlackboardKey<AITimer>'s constructor, written out as a free function). Builds the base part,
// sets the vtable and registers the key with the thread's context word set to 0x71 for the call; returns it.
CombatBlackboardKeyView_AITimer* FUN_1409bb450(CombatBlackboardKeyView_AITimer* key)
{
    FUN_141001360(key);
    key->vtable = DAT_142d10218;
    uint32_t saved = DAT_146a8c9c0;
    DAT_146a8c9c0 = 0x71;
    FUN_141001b70(FUN_14088d9d0(), key);
    DAT_146a8c9c0 = saved;
    return key;
}
}   // namespace f4m_1409bb450

// @f4 0x1409bb4c0
namespace f4m_1409bb4c0 {
extern char DAT_142d101c8;

struct VtableObject {
    void* vtable;
};

void FUN_141001360(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* FUN_1409bb4c0(VtableObject* object)
{
    FUN_141001360(object);
    object->vtable = &DAT_142d101c8;
    return object;
}
}   // namespace f4m_1409bb4c0

// @f4 0x1409bb4f0
namespace f4m_1409bb4f0 {
struct Object_1409bb4f0;

Object_1409bb4f0* FUN_1409b3be0(Object_1409bb4f0* object, uint64_t arg); // base constructor

struct Object_1409bb4f0
{
    Object_1409bb4f0* FUN_1409bb4f0(uint64_t arg, uint64_t value);

    uint8_t  unk00[0x10];
    uint64_t value; // 0x10
};

// Constructor: builds the base, then stores the value.
Object_1409bb4f0* Object_1409bb4f0::FUN_1409bb4f0(uint64_t arg, uint64_t value)
{
    FUN_1409b3be0(this, arg);
    this->value = value;
    return this;
}
}   // namespace f4m_1409bb4f0

// @f4 0x1409bb5c0
namespace f4m_1409bb5c0 {
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long referenceCount;
};

struct ReferenceOwner : NiRefObject
{
    NiRefObject* object;
};

void FUN_14108a530(NiRefObject* owner);

void FUN_1409bb5c0(ReferenceOwner* owner)
{
    NiRefObject* object = owner->object;
    if (object && !_InterlockedDecrement(&object->referenceCount))
    {
        object->DeleteThis();
    }
    return FUN_14108a530(owner);
}
}   // namespace f4m_1409bb5c0

// @f4 0x1409bb630
namespace f4m_1409bb630 {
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
void* FUN_1409bb630(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1409bb630

// @f4 0x1409bb680
namespace f4m_1409bb680 {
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
void* FUN_1409bb680(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1409bb680

// @f4 0x1409bb6d0
namespace f4m_1409bb6d0 {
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
void* FUN_1409bb6d0(PolymorphicObject* object, uint32_t flags)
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
}   // namespace f4m_1409bb6d0

// @f4 0x1409bb720
namespace f4m_1409bb720 {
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
//   BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<CombatObjectBase>* BSTDerivedCreator_CombatTunnelPathController_ScalarDeletingDestructor(IBSTCreator<CombatObjectBase>* creator, uint32_t flags)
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
}   // namespace f4m_1409bb720

// @f4 0x1409bb770
namespace f4m_1409bb770 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141001390(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409bb770(void* apArg1, int apArg2)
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
}   // namespace f4m_1409bb770

// @f4 0x1409bb7d0
namespace f4m_1409bb7d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141001390(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409bb7d0(void* apArg1, int apArg2)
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
}   // namespace f4m_1409bb7d0

// @f4 0x1409bb830
namespace f4m_1409bb830 {
// src: modding community (an NiRefObject seen through its first two virtual slots: destructor, then DeleteThis;
// reference count at +8). Named apart from the NiRefObject stand-ins already in these units.
class CountedRefObject {
public:
    virtual ~CountedRefObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: reasoned name. An object that holds a counted reference at +0x10 on top of its base part.
struct CountedRefMemberHolder10 {
    char base[0x10];          // 00 (destroyed by the base destructor)
    CountedRefObject* member;  // 10
};

void FUN_14108a530(void* object);  // the base part's destructor

// src: reasoned name (the scalar deleting destructor of such an object, written out). Drops the counted
// reference, runs the base destructor, and returns the memory to the engine heap when bit 0 of flags is set.
CountedRefMemberHolder10* FUN_1409bb830(CountedRefMemberHolder10* object, uint32_t flags)
{
    CountedRefObject* member = object->member;
    if (member && _InterlockedDecrement(&member->refCount) == 0) {
        member->DeleteThis();
    }
    FUN_14108a530(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1409bb830

// @f4 0x1409bb8a0
namespace f4m_1409bb8a0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_1409b97a0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409bb8a0(void* apArg1, int apArg2)
{
    FUN_1409b97a0(apArg1, apArg2);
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
}   // namespace f4m_1409bb8a0

// @f4 0x1409bb900
namespace f4m_1409bb900 {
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

// The base of this kind of combat object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class CombatPathController : public CombatObjectBase {
public:
    CombatPathController() : path(0) {}
    virtual ~CombatPathController();

    void* path;
};

// Moves a combat actor through a tunnel.  src: RTTI (vtable name); layout src: reasoned
class CombatTunnelPathController : public CombatPathController {
public:
    CombatTunnelPathController()
    {
    }
    ~CombatTunnelPathController();

    Counter state;
    uint32_t unknown1c;
    NiPointer<void> entry;
    NiPointer<void> exit;
    FloatRange enterTime;
    FloatRange exitTime;
    Counter count;
};

// Allocates and constructs a new CombatTunnelPathController.  src: modding community (Buffout 4 PDB)
template <>
CombatObjectBase* BSTDerivedCreator<CombatTunnelPathController, CombatObjectBase>::Create()
{
    void* memory = GetMemoryManager().FUN_141b0efd0(0x48, 0, false);  // sizeof(CombatTunnelPathController)
    return memory ? new (memory) CombatTunnelPathController : 0;
}
}   // namespace f4m_1409bb900

// @f4 0x1409bb9a0
namespace f4m_1409bb9a0 {
// src: reasoned name. A pointer-sized item.
struct PlacedPointerItem {
    void* value;
};

// src: reasoned name (one instance of a container template; the first parameter is the unused owner). Copies the
// value into the slot when there is one (placement new).
void FUN_1409bb9a0(void* owner, PlacedPointerItem* slot, const PlacedPointerItem* value)
{
    new (slot) PlacedPointerItem(*value);
}
}   // namespace f4m_1409bb9a0

// @f4 0x1409bb9b0
namespace f4m_1409bb9b0 {
// src: reasoned name. A pair of float bounds.
struct FloatBounds {
    float low;   // 00
    float high;  // 04
};

// src: reasoned name (one instance of a reset helper). Sets both bounds of a non-null pair to -FLT_MAX; the first
// argument is unused.
void FUN_1409bb9b0(void* unused, FloatBounds* bounds)
{
    if (bounds) {
        bounds->low = -FLT_MAX;
        bounds->high = -FLT_MAX;
    }
}
}   // namespace f4m_1409bb9b0

// @f4 0x1409bb9d0
namespace f4m_1409bb9d0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1409bb9d0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1409bb9d0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409bb9d0

// @f4 0x1409bb9f0
namespace f4m_1409bb9f0 {
// Does nothing (an empty override or callback).
void FUN_1409bb9f0()
{
}
}   // namespace f4m_1409bb9f0

// @f4 0x1409bba00
namespace f4m_1409bba00 {
// Does nothing (an empty override or callback).
void FUN_1409bba00()
{
}
}   // namespace f4m_1409bba00

// @f4 0x1409bba10
namespace f4m_1409bba10 {
// Does nothing (an empty override or callback).
void FUN_1409bba10()
{
}
}   // namespace f4m_1409bba10

// @f4 0x1409bba20
namespace f4m_1409bba20 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a template). Looks the name up and returns the id it gives.
uint32_t FUN_1409bba20(const char* name)
{
    uint32_t id;
    FUN_141b10470(&id, name, 0, 0);
    return id;
}
}   // namespace f4m_1409bba20

// @f4 0x1409bba50
namespace f4m_1409bba50 {
extern uint32_t DAT_145a5d188;
extern uint32_t DAT_145a5d180;
extern uint32_t DAT_145a5d17c;
extern uint32_t DAT_145a5d184;

extern "C" void FUN_141b10470(uint32_t* hash, const char* string, int unk1, int unk2);
extern "C" uint32_t FUN_14108a550(const char* name);

struct CombatPathTeleportEvent {
};

struct CombatPathMovementMessage {
};

template <typename T>
struct CombatPathMovementMessageEvent : CombatPathMovementMessage {
    static uint32_t GetClassType();
};

inline uint32_t GetCombatPathTeleportEventCRC()
{
    if (!(DAT_145a5d180 & 1)) {
        DAT_145a5d180 |= 1;
        uint32_t hash;
        FUN_141b10470(&hash, "CombatPathTeleportEvent", 0, 0);
        DAT_145a5d17c = hash;
    }
    return DAT_145a5d17c;
}

// src: PC_PDB_2019 0x1409bba50
uint32_t CombatPathMovementMessageEvent<CombatPathTeleportEvent>::GetClassType()
{
    if (!(DAT_145a5d188 & 1)) {
        DAT_145a5d188 |= 1;
        uint32_t crc = GetCombatPathTeleportEventCRC();
        DAT_145a5d184 = FUN_14108a550("CombatPathMovementMessageEvent") ^ crc;
    }
    return DAT_145a5d184;
}
}   // namespace f4m_1409bba50

// @f4 0x1409bbae0
namespace f4m_1409bbae0 {
uint32_t* FUN_141b10470(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t DAT_145a5d180;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t DAT_145a5d17c;  // the cached type id

// src: STRING "CombatPathTeleportEvent" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t FUN_1409bbae0()
{
    uint32_t id;
    if (!(DAT_145a5d180 & 1)) {
        DAT_145a5d180 |= 1;
        FUN_141b10470(&id, "CombatPathTeleportEvent", 0, 0);
        DAT_145a5d17c = id;
    }
    return DAT_145a5d17c;
}
}   // namespace f4m_1409bbae0

// @f4 0x1409bbb30
namespace f4m_1409bbb30 {
extern uint32_t DAT_145a5d174;
extern const char DAT_142d10180[];
extern uint32_t DAT_145a5d170;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_1409bbb30()
{
    if ((DAT_145a5d174 & 1) == 0) {
        DAT_145a5d174 |= 1;
        DAT_145a5d170 = FUN_14108a550(DAT_142d10180);
    }
    return DAT_145a5d170;
}
}   // namespace f4m_1409bbb30

// @f4 0x1409bbb70
namespace f4m_1409bbb70 {
// Returns the fixed value 0x8; what the value means is not known yet.
int FUN_1409bbb70()
{
    return 0x8;
}
}   // namespace f4m_1409bbb70

// @f4 0x1409bbb80
namespace f4m_1409bbb80 {
// Does nothing (an empty override or callback).
void FUN_1409bbb80()
{
}
}   // namespace f4m_1409bbb80

// @f4 0x1409bbbb0
namespace f4m_1409bbbb0 {
struct Object_1409bbbb0
{
    uint32_t FUN_1409bbbb0() const;

    uint8_t unk00[0x2B];
    uint8_t unkBits : 3; // 0x2B
    uint8_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object_1409bbbb0::FUN_1409bbbb0() const
{
    return flag;
}
}   // namespace f4m_1409bbbb0

// @f4 0x1409bbbc0
namespace f4m_1409bbbc0 {
void FUN_140e8f110(void*, void*, void*);

void FUN_1409bbbc0(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140e8f110(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1409bbbc0

// @f4 0x1409bbbd0
namespace f4m_1409bbbd0 {
// src: reasoned name. Two floats compared by their sum.
struct FloatPair {
    float first;   // 00
    float second;  // 04
};

// src: reasoned name (one instance of a min-by-sum template; the first parameter is unused). Keeps in the first
// pair whichever of the two has the smaller sum.
void FUN_1409bbbd0(void* owner, FloatPair* pair, const FloatPair* other)
{
    const FloatPair* smaller = (pair->second + pair->first > other->second + other->first) ? other : pair;
    *pair = *smaller;
}
}   // namespace f4m_1409bbbd0

// @f4 0x1409bbc00
namespace f4m_1409bbc00 {
struct Object_1409bbc00
{
    uint32_t FUN_1409bbc00() const;

    uint8_t unk00[0x7C];
    uint32_t unkBits : 2; // 0x7C
    uint32_t flag : 1;    // bit 2
};

// Returns flag bit 2.
uint32_t Object_1409bbc00::FUN_1409bbc00() const
{
    return flag;
}
}   // namespace f4m_1409bbc00

// @f4 0x1409bbc10
namespace f4m_1409bbc10 {
extern uint32_t DAT_145a5d178;  // a 32-bit setting or counter

// src: reasoned name (one instance of a value getter). Returns the value.
uint32_t FUN_1409bbc10()
{
    return DAT_145a5d178;
}
}   // namespace f4m_1409bbc10

// @f4 0x1409bbc20
namespace f4m_1409bbc20 {
bool FUN_1409bbc20(unsigned* flags, uint32_t mask)
{
    return (flags[16] & mask) != 0;
}
}   // namespace f4m_1409bbc20

// @f4 0x1409bbc30
namespace f4m_1409bbc30 {
// src: reasoned name. An owner with an embedded member at +0x8.
struct MemberOwner8 {
    char unk00[0x8];
    char member[1];  // 8
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* FUN_1409bbc30(MemberOwner8* owner)
{
    return owner->member;
}
}   // namespace f4m_1409bbc30

// @f4 0x1409bbc40
namespace f4m_1409bbc40 {
// src: reasoned name. An object with a uint32_t field at +0x420.
struct FieldHolder_u32_420 {
    char unk00[0x420];
    uint32_t field;  // 420
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t FUN_1409bbc40(const FieldHolder_u32_420* holder)
{
    return holder->field;
}
}   // namespace f4m_1409bbc40

// @f4 0x1409bbc50
namespace f4m_1409bbc50 {
// src: reasoned name. An object with a uint32_t field at +0x41c.
struct FieldHolder_u32_41c {
    char unk00[0x41c];
    uint32_t field;  // 41c
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t FUN_1409bbc50(const FieldHolder_u32_41c* holder)
{
    return holder->field;
}
}   // namespace f4m_1409bbc50

// @f4 0x1409bbc60
namespace f4m_1409bbc60 {
void FUN_140e8f060(void*, void*, void*);

void FUN_1409bbc60(void* apArg1, void* apArg2, void* apArg3)
{
    FUN_140e8f060(apArg3, apArg2, apArg3);
}
}   // namespace f4m_1409bbc60

// @f4 0x1409bbc70
namespace f4m_1409bbc70 {
// src: reasoned name. An object with a 32-bit flag word at +0x144.
class FlaggedObject144 {
public:
    void FUN_1409bbc70(uint32_t mask, bool set);

    char unk000[0x144];
    uint32_t flags;  // 144
};

// Sets or clears the given flags.
void FlaggedObject144::FUN_1409bbc70(uint32_t mask, bool set)
{
    if (set) {
        flags |= mask;
    } else {
        flags &= ~mask;
    }
}
}   // namespace f4m_1409bbc70

// @f4 0x1409bbc90
namespace f4m_1409bbc90 {
// An object with 32-bit flags at +0x40.  src: reasoned name
struct Flags {
    char unknown000[0x40];
    uint32_t bits;

    void FUN_1409bbc90(uint32_t mask, bool on);
};

// Sets or clears the masked flags.
void Flags::FUN_1409bbc90(uint32_t mask, bool on)
{
    if (on)
        bits |= mask;
    else
        bits &= ~mask;
}
}   // namespace f4m_1409bbc90

// @f4 0x1409bbca0
namespace f4m_1409bbca0 {
// src: reasoned name. The fields this function touches.
struct Record_1409bbca0 {
    char unk0[0x144];
    uint32_t flags;  // 144
};

// src: reasoned name. Stores the 2-bit value in the top bits of the flags.
void FUN_1409bbca0(Record_1409bbca0* record, uint32_t value)
{
    record->flags &= 0x3FFFFFFF;
    record->flags |= value << 30;
}
}   // namespace f4m_1409bbca0

// @f4 0x1409bbcc0
namespace f4m_1409bbcc0 {
// Does nothing (an empty override or callback).
void FUN_1409bbcc0()
{
}
}   // namespace f4m_1409bbcc0

// @f4 0x1409bbcd0
namespace f4m_1409bbcd0 {
// Does nothing (an empty override or callback).
void FUN_1409bbcd0()
{
}
}   // namespace f4m_1409bbcd0

// @f4 0x1409bbce0
namespace f4m_1409bbce0 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* FUN_1409bbce0(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_1409bbce0

// @f4 0x1409bbd00
namespace f4m_1409bbd00 {
extern "C" void FUN_141b45660();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool FUN_1409bbd00(void **item);
};

bool HolderStub::FUN_1409bbd00(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&FUN_141b45660;
    void *incoming = (*item == 0) ? 0 : (void *)&FUN_141b45660;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1409bbd00

// @f4 0x1409bbd40
namespace f4m_1409bbd40 {
// src: reasoned name. A 32-bit handle or value wrapper.
struct Handle32 {
    Handle32& FUN_1409bbd40(const Handle32& other);

    uint32_t value;  // 00
};

// Copies the other's value (one instance of the wrapper's assignment).
Handle32& Handle32::FUN_1409bbd40(const Handle32& other)
{
    value = other.value;
    return *this;
}
}   // namespace f4m_1409bbd40

// @f4 0x1409bbd50
namespace f4m_1409bbd50 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1458cd0a0;  // the host singleton

void FUN_14000eea0(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool FUN_1409bbd50(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409bbd50

// @f4 0x1409bbda0
namespace f4m_1409bbda0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry1409bbda0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager1409bbda0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager1409bbda0* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void FUN_14000e040(void* list, Entry1409bbda0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool FUN_1409bbda0(void* context, Entry1409bbda0** item)
{
    EntryManager1409bbda0* manager = DAT_1458cd0a0;
    Entry1409bbda0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        FUN_14000e040(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_1409bbda0

// @f4 0x1409bbdf0
namespace f4m_1409bbdf0 {
void FUN_1408a0a00(void* target, void* controller);

extern long DAT_145c08e70;

class NiRefObject {
public:
    NiRefObject()
    {
        refCount = 0;
        _InterlockedIncrement(&DAT_145c08e70);
    }

    virtual void Slot0();

    uint32_t refCount;
};

struct CombatZero {
    CombatZero()
    {
        value = 0;
    }

    int value;
};

class CombatViewController : public NiRefObject {
public:
    CombatViewController(void* target, int mode);

    virtual void Slot1();

    char unknown10[0x10];
    void* target;
    int mode;
    CombatZero unknown2C;
};

// src: RTTI
CombatViewController::CombatViewController(void* target, int mode) : target(target), mode(mode)
{
    FUN_1408a0a00(this->target, this);
}
}   // namespace f4m_1409bbdf0

// @f4 0x1409bbe40
namespace f4m_1409bbe40 {
extern "C" void* DAT_142d10448;
extern "C" void FUN_1408a0a70(void* self, void* owner);
extern "C" void FUN_14108a530(void* self);

struct CombatViewController_1409bbe40 {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

extern "C" void FUN_1409bbe40(CombatViewController_1409bbe40* self)
{
    self->vtable = &DAT_142d10448;
    void* p = self->unk20;
    if (p != nullptr) {
        FUN_1408a0a70(p, self);
    }
    FUN_14108a530(self);
}
}   // namespace f4m_1409bbe40

// @f4 0x1409bbe80
namespace f4m_1409bbe80 {
// Does nothing (an empty override or callback).
void FUN_1409bbe80()
{
}
}   // namespace f4m_1409bbe80

// @f4 0x1409bbe90
namespace f4m_1409bbe90 {
struct PlacedObject
{
    uint64_t unk00;
    uint64_t unk08;
    NiPoint3 position;    // 0x10
    uint64_t unk1c;
    uint32_t unk24;
    uint32_t dirtyFlags;  // 0x2c
};

// Copies the new position into the object and marks it changed.
void FUN_1409bbe90(PlacedObject* object, const NiPoint3* newPosition)
{
    NiPoint3* destination = &object->position;
    *destination = *newPosition;
    object->dirtyFlags |= 1;
}
}   // namespace f4m_1409bbe90

// @f4 0x1409bbeb0
namespace f4m_1409bbeb0 {
// ClearLowBit of the flag word at +0x2C.
// src: reasoned name

class FlagWordOwner
{
public:
    void ClearLowBit();

    char pad00[0x2C];
    unsigned int m_flags;   // +0x2C
};

void FlagWordOwner::ClearLowBit()
{
    m_flags &= 0xfffffffe;
}
}   // namespace f4m_1409bbeb0

// @f4 0x1409bbec0
namespace f4m_1409bbec0 {
extern "C" void FUN_14108be50();
extern "C" void FUN_140d0a110(void* self, uint32_t size);
extern "C" void FUN_140d09eb0(void* self, void* src, uint32_t a, uint32_t b, uint32_t c);
extern "C" void FUN_1408ab100(void* self, void* writer);

struct Cls_1409bbec0 {
    uint8_t unk00[0x10];
    float unk10;
    float unk14;
    float unk18;
    uint8_t unk1c[0xc];
    uint8_t unk28[4];
    uint8_t unk2c[4];
};

struct Writer_1409bbec0 {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t size;
};

extern "C" void FUN_1409bbec0(Cls_1409bbec0* self, Writer_1409bbec0* writer)
{
    FUN_14108be50();
    uint32_t newSize = writer->size + 0xc;
    float f0 = self->unk10;
    float f1 = self->unk14;
    float f2 = self->unk18;
    if (newSize > writer->capacity) {
        FUN_140d0a110(writer, newSize);
    }
    uint8_t* dst = writer->data + writer->size;
    *reinterpret_cast<float*>(dst) = f0;
    *reinterpret_cast<float*>(dst + 4) = f1;
    *reinterpret_cast<float*>(dst + 8) = f2;
    writer->size = newSize;
    FUN_140d09eb0(writer, self->unk28, 4, 4, 0);
    FUN_1408ab100(self->unk2c, writer);
}
}   // namespace f4m_1409bbec0

// @f4 0x1409bbf80
namespace f4m_1409bbf80 {
extern "C" void FUN_14108b4c0(void* self);
extern "C" void FUN_140d06e20(void* self, void* dest, uint32_t count, uint32_t itemSize);
extern "C" void FUN_1408ab020(void* self, void* src);

struct Cls_1409bbf80 {
    uint8_t unk00[0x10];
    uint8_t unk10[0x10];
    void* ptr20;
    uint8_t unk28[4];
    uint8_t unk2c[4];
};

extern "C" void FUN_1409bbf80(Cls_1409bbf80* self, void* src)
{
    FUN_14108b4c0(self);
    self->ptr20 = nullptr;
    FUN_140d06e20(src, self->unk10, 12, 4);
    FUN_140d06e20(src, self->unk28, 4, 4);
    FUN_1408ab020(self->unk2c, src);
}
}   // namespace f4m_1409bbf80

// @f4 0x1409bbff0
namespace f4m_1409bbff0 {
// Does nothing (an empty override or callback).
void FUN_1409bbff0()
{
}
}   // namespace f4m_1409bbff0
