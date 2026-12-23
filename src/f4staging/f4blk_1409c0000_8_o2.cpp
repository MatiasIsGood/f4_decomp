// src/f4staging/f4blk_1409c0000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include "BSTArray.h"

// @f4 0x1409c8020
namespace f4m_1409c8020 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void FUN_141b0f450(uint64_t* heap, int* state);
void FUN_141b0f2e0(uint64_t* heap, OwnedObject* object, int mode);

void* FUN_1409c8020(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1409c8020

// @f4 0x1409c8070
namespace f4m_1409c8070 {
class RefrInteraction;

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

// src: RTTI (IBSTCreator<RefrInteraction> vtable slot 0, the scalar deleting destructor)
IBSTCreator<RefrInteraction>* IBSTCreator_RefrInteraction_ScalarDeletingDestructor(IBSTCreator<RefrInteraction>* creator, uint32_t flags)
{
    creator->IBSTCreator<RefrInteraction>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1409c8070

// @f4 0x1409c80c0
namespace f4m_1409c80c0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_140f1c6c0(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1409c80c0(void* apArg1, int apArg2)
{
    FUN_140f1c6c0(apArg1, apArg2);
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
}   // namespace f4m_1409c80c0

// @f4 0x1409c8160
namespace f4m_1409c8160 {
struct Result1;

struct Result1
{
	void** pVtable;
	char pad08[0x18];
	unsigned __int64 u20;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern void* DAT_142d10c88[];
void FUN_141b0f450(void*, void*);
void FUN_140f1c610(Result1*);

Result1* FUN_1409c8160()
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	Result1* r1 = static_cast<Result1*>(DAT_1438cc980.Allocate(0x28, 0, false));
	if (r1)
	{
	FUN_140f1c610(r1);
	r1->u20 = 0;
	r1->pVtable = DAT_142d10c88;
	return r1;
	}
	return r1;
}
}   // namespace f4m_1409c8160

// @f4 0x1409c81e0
namespace f4m_1409c81e0 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void FUN_1409c81e0(DeletableObject* object) const;
};

void ObjectDeleter::FUN_1409c81e0(DeletableObject* object) const
{
    delete object;
}
}   // namespace f4m_1409c81e0

// @f4 0x1409c8200
namespace f4m_1409c8200 {
void FUN_1409c8200(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_1409c8200

// @f4 0x1409c8210
namespace f4m_1409c8210 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* FUN_1409c8210(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::FUN_1409c8210(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_1409c8210

// @f4 0x1409c8280
namespace f4m_1409c8280 {
void FUN_141b107a0(int* apOut, int aiA, int aiB);

int FUN_1409c8280(void* apThis, int* apValue)
{
	int iResult;
	FUN_141b107a0(&iResult, *apValue, 0);
	return iResult;
}
}   // namespace f4m_1409c8280

// @f4 0x1409c82f0
namespace f4m_1409c82f0 {
// Does nothing (an empty override or callback).
void FUN_1409c82f0()
{
}
}   // namespace f4m_1409c82f0

// @f4 0x1409c8300
namespace f4m_1409c8300 {
// src: PC_PDB_2019 0x1409c8300
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<RefrInteraction>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class RefrInteraction { public: enum INTERACT_METHOD : int; };
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char DAT_143758578;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143758578), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<RefrInteraction::INTERACT_METHOD, IBSTCreator<RefrInteraction>, 2, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a5f490;
extern uint32_t DAT_145a5f588;
extern FactoryInstance DAT_145a5f4a0;
void FUN_142bc6310();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a5f490;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a5f490, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = DAT_145a5f490;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a5f588 & 1))
    {
        DAT_145a5f588 |= 1;
        new (&DAT_145a5f4a0) FactoryInstance;
        atexit(FUN_142bc6310);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a5f490 = 2;
    }
    return DAT_145a5f4a0;
}
}   // namespace f4m_1409c8300

// @f4 0x1409c8440
namespace f4m_1409c8440 {
class EntryKey;
class EntryValue;

// src: reasoned name. A table at +8 that stores values under keys.
class EntryTable {
public:
    void FUN_1409c8690(EntryKey* key, EntryValue** value);  // stores the value (taken by address)
};

// src: reasoned name. An owner with its table at +8.
class EntryTableOwner {
public:
    bool FUN_1409c8440(EntryKey* key, EntryValue* value);

    void* unk00;       // 00
    EntryTable table;  // 08
};

// Stores the value under the key; always succeeds.
bool EntryTableOwner::FUN_1409c8440(EntryKey* key, EntryValue* value)
{
    table.FUN_1409c8690(key, &value);
    return true;
}
}   // namespace f4m_1409c8440

// @f4 0x1409c8460
namespace f4m_1409c8460 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_1409c8540(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1409c8460(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                FUN_141b107a0(&hash, *reinterpret_cast<uint32_t*>(oldEntries), 0);
                FUN_1409c8540(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1409c8460

// @f4 0x1409c8540
namespace f4m_1409c8540 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* FUN_1409c8210(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_1409c8540(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = FUN_1409c8210(table, entries);
            uint32_t residentHash;
            FUN_141b107a0(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_1409c8540

// @f4 0x1409c8690
namespace f4m_1409c8690 {
// Retry helper: builds a key from a value, then asks the owner object to
// accept the key, advancing it once per attempt until it is accepted.

struct Unk1402cd100 {
    uint8_t pad[0xd8];
    void* field_d8;
};

extern void FUN_141b107a0(uint32_t* out, uint32_t value, uint32_t arg);
extern bool FUN_1409c78a0(Unk1402cd100* self, void* field, uint32_t key, uint32_t* value, void* extra,
                          void* result);
extern void FUN_1409c8460(Unk1402cd100* self);

void FUN_1409c8690(Unk1402cd100* self, uint32_t* value, void* extra)
{
    uint32_t key;
    uint8_t result;

    FUN_141b107a0(&key, *value, 0);
    uint32_t id = key;
    if (!FUN_1409c78a0(self, self->field_d8, id, value, extra, &result)) {
        do {
            FUN_1409c8460(self);
        } while (!FUN_1409c78a0(self, self->field_d8, id, value, extra, &result));
    }
}
}   // namespace f4m_1409c8690

// @f4 0x1409c87e0
namespace f4m_1409c87e0 {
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
bool FUN_1409c87e0(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        FUN_14000eea0(DAT_1458cd0a0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1409c87e0

// @f4 0x1409c8830
namespace f4m_1409c8830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_1409c8830(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        FUN_14000e040(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1409c8830

// @f4 0x1409c8880
namespace f4m_1409c8880 {
extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
void FUN_141b111f0(uint64_t);
void FUN_141b10fc0(uint64_t);
void FUN_141b11250(uint64_t);
void FUN_141b0f450(uint64_t, uint64_t);
void FUN_141b0f2e0(uint64_t, uint64_t, uint64_t);

void FUN_1409c8880(int64_t *argument1)

{
  int64_t *value1;
  
  value1 = (int64_t *)*argument1;
  if ((value1 != (int64_t *)0x0) && (*value1 != 0)) {
    FUN_141b111f0((uint64_t)(value1));
    *(uint32_t *)(value1 + 2) = 0;
  }
  value1 = (int64_t *)*argument1;
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      FUN_141b111f0((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    FUN_141b10fc0((uint64_t)(value1 + 2));
    FUN_141b11250((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  value1 = (int64_t *)argument1[2];
  if ((value1 != (int64_t *)0x0) && (*value1 != 0)) {
    FUN_141b111f0((uint64_t)(value1));
    *(uint32_t *)(value1 + 2) = 0;
  }
  value1 = (int64_t *)argument1[2];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      FUN_141b111f0((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    FUN_141b10fc0((uint64_t)(value1 + 2));
    FUN_141b11250((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  value1 = (int64_t *)argument1[1];
  if ((value1 != (int64_t *)0x0) && (*value1 != 0)) {
    FUN_141b111f0((uint64_t)(value1));
    *(uint32_t *)(value1 + 2) = 0;
  }
  value1 = (int64_t *)argument1[1];
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      FUN_141b111f0((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    FUN_141b10fc0((uint64_t)(value1 + 2));
    FUN_141b11250((uint64_t)(value1));
    if (DAT_1438cce00 != 2) {
      FUN_141b0f450((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(reinterpret_cast<uintptr_t>(&DAT_1438cce00)));
    }
    FUN_141b0f2e0((uint64_t)(reinterpret_cast<uintptr_t>(DAT_1438cc980)),(uint64_t)(value1),(uint64_t)(0));
  }
  return;
}
}   // namespace f4m_1409c8880

// @f4 0x1409c8a00
namespace f4m_1409c8a00 {
class Actor;
class BGSPerk;
class PerkRankData;
class ReferenceCountedPerk;

extern "C" char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void* Allocate(size_t size, unsigned int alignment, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned int* initState);
};

extern "C" void FUN_141b10fd0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10d00(BSTArrayBase* array);
extern "C" bool FUN_141b10d50(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& allocator,
                               uint32_t capacity, uint32_t itemSize);

template <class T, class Allocator = BSTArrayHeapAllocator> class BSTArray : public Allocator, public BSTArrayBase {
public:

    unsigned int Find(const T& value) const
    {
        unsigned int found = -1;
        for (unsigned int i = 0; i < size; ++i) {
            if (found != static_cast<unsigned int>(-1))
                break;
            if (static_cast<const T*>(data)[i] == value)
                found = i;
        }
        return found;
    }

    void Add(const T& value)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const unsigned int index = AddUninitialized(allocator, capacity, sizeof(T));
        if (index != static_cast<unsigned int>(-1)) {
            T* item = static_cast<T*>(data) + index;
            if (item)
                *item = value;
        }
    }
};

class Perks {
public:
    void AddPerk(Actor& owner, BGSPerk* perk, unsigned char rank);

private:
    bool AddPerkImpl(Actor& owner, BGSPerk* perk, unsigned char rank);

    BSTArray<PerkRankData*>* perkRanks;
    BSTArray<BGSPerk*>* permanentPerks;
    BSTArray<ReferenceCountedPerk>* temporaryPerks;
};

// src: PC_PDB_2019 0x1409c8a00
void Perks::AddPerk(Actor& owner, BGSPerk* perk, unsigned char rank)
{
    AddPerkImpl(owner, perk, rank);
    typedef BSTArray<BGSPerk*> PerkArray;
    PerkArray* perks = permanentPerks;
    if (!perks) {
        void* storage = MemoryManager::GetSingleton().Allocate(sizeof(PerkArray), 0, false);
        if (storage) {
            perks = static_cast<PerkArray*>(storage);
            FUN_141b10fd0(perks);
            FUN_141b10d00(perks);
            const BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(perks);
            FUN_141b10d50(perks, allocator, 4, sizeof(BGSPerk*));
        } else {
            perks = nullptr;
        }
    }
    permanentPerks = perks;
    if (perks->Find(perk) == static_cast<unsigned int>(-1))
        perks->Add(perk);
}
}   // namespace f4m_1409c8a00

// @f4 0x1409c8b30
namespace f4m_1409c8b30 {
extern "C" void* DAT_145ac64f0;
extern "C" void FUN_140d5d960(void* self, void* a2, void* a3, int a4);

struct Node_1409c8b30 {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
};

struct Obj_1409c8b30 {
    Node_1409c8b30* unk00;
    Node_1409c8b30* unk08;
    Node_1409c8b30* unk10;
};

extern "C" void FUN_1409c8b30(Obj_1409c8b30* self, void* a2, void* a3)
{
    if (a3 == nullptr) {
        return;
    }
    Node_1409c8b30* n = self->unk00;
    if (n != nullptr && n->unk10 != 0) {
        FUN_140d5d960(DAT_145ac64f0, a2, a3, 0);
        return;
    }
    n = self->unk08;
    if (n != nullptr && n->unk10 != 0) {
        FUN_140d5d960(DAT_145ac64f0, a2, a3, 0);
        return;
    }
    n = self->unk10;
    if (n == nullptr || n->unk10 == 0) {
        return;
    }
    FUN_140d5d960(DAT_145ac64f0, a2, a3, 0);
}
}   // namespace f4m_1409c8b30

// @f4 0x1409c8b80
namespace f4m_1409c8b80 {
class Actor;
class BGSPerk;

struct ReferenceCountedPerk {
    BGSPerk* pPerk;
    unsigned int uiRefCount;
};

extern const void* DAT_142c4a948[];
extern void FUN_141b10fd0(void* self) throw();
extern void FUN_141b10d00(void* self) throw();
struct ArrayFunctor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

template <class T> class BSTArrayIterator {
public:
    T* current;
    BSTArrayIterator(T* p) : current(p) {}
    bool operator!=(const BSTArrayIterator& o) const { return current != o.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T& operator*() const { return *current; }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    T& operator[](unsigned i) { return GetData()[i]; }
    bool empty() const { return size == 0; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(empty() ? 0 : GetData()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(empty() ? 0 : GetData() + size); }

    void Reserve(uint32_t auiCount) {
        ArrayFunctor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        InitialReserve(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), auiCount, sizeof(T));
    }
    template <class U> unsigned int Add(U apItem);
};

template <class T, class U> static __forceinline unsigned int FindIndex(BSTArray<T, BSTArrayHeapAllocator>& arr, U apItem) {
    unsigned int index = (unsigned int)-1;
    unsigned int count = arr.size;
    for (unsigned int i = 0; i < count && index == (unsigned int)-1; ++i) {
        if (arr[i] == apItem)
            index = i;
    }
    return index;
}

class Perks {
public:
    void AddTemporaryPerk(Actor& arOwner, BGSPerk* apPerk);

    BSTArray<void*, BSTArrayHeapAllocator>* pPerkRankA;
    BSTArray<BGSPerk*, BSTArrayHeapAllocator>* pPermanentPerksA;
    BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>* pTemporaryPerksA;

private:
    bool AddPerkImpl(Actor& arOwner, BGSPerk* apPerk, unsigned char acRank);
};

typedef BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator> PerkArray;
static __forceinline PerkArray* Construct(void* apMemory) {
    PerkArray* pArray = static_cast<PerkArray*>(apMemory);
    FUN_141b10fd0(static_cast<BSTArrayHeapAllocator*>(pArray));
    FUN_141b10d00(static_cast<BSTArrayBase*>(pArray));
    pArray->Reserve(4);
    return pArray;
}

// src: PC_PDB_2019 0x1409c8b80
void Perks::AddTemporaryPerk(Actor& arOwner, BGSPerk* apPerk) {
    if (!apPerk)
        return;
    PerkArray* pArray = pTemporaryPerksA;
    if (!pArray) {
        void* pMemory = MemoryManager::Instance().Allocate(sizeof(PerkArray), 0, false);
        pArray = pMemory ? Construct(pMemory) : 0;
    }
    pTemporaryPerksA = pArray;
    for (ReferenceCountedPerk& perk : *pArray) {
        if (perk.pPerk == apPerk) {
            ++perk.uiRefCount;
            return;
        }
    }
    pArray->Add(apPerk);
    if (!pPermanentPerksA || FindIndex(*pPermanentPerksA, apPerk) == (unsigned int)-1)
        AddPerkImpl(arOwner, apPerk, 1);
}
}   // namespace f4m_1409c8b80

// @f4 0x1409c8cf0
namespace f4m_1409c8cf0 {
class EventSource;
class EventSink;
class EventManager;

extern EventManager* DAT_145ac64f0;  // the manager singleton

void FUN_140d5d960(EventManager* manager, EventSource* source, EventSink* sink, bool flag);

// src: reasoned name. Registers a non-null sink for the source with the manager (flag = true).
void FUN_1409c8cf0(void* unused, EventSource* source, EventSink* sink)
{
    if (sink) {
        FUN_140d5d960(DAT_145ac64f0, source, sink, true);
    }
}
}   // namespace f4m_1409c8cf0

// @f4 0x1409c8d10
namespace f4m_1409c8d10 {
void FUN_1409c9f10(void* apObject);

void FUN_1409c8d10(void** apThis)
{
	if (*apThis)
		FUN_1409c9f10(*apThis);
}
}   // namespace f4m_1409c8d10

// @f4 0x1409c8d30
namespace f4m_1409c8d30 {
void FUN_141b10fd0(BSTArrayHeapAllocator* apThis) throw();   // BSTArrayHeapAllocator::BSTArrayHeapAllocator; Q14: nothrow
void FUN_141b10d00(BSTArrayBase* apThis) throw();            // BSTArrayBase::BSTArrayBase; Q14: nothrow
bool FUN_141b10d50(BSTArrayBase* apThis, const BSTArrayBase::IAllocatorFunctor& arAllocator, uint32_t auiCount, uint32_t auiItemSize) throw();   // BSTArrayBase::InitialReserve; Q14: nothrow

namespace BSContainer { enum ForEachResult { STOP = 0, CONTINUE = 1 }; }

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    __forceinline BSTArray(uint32_t auiReserve)
    {
        FUN_141b10fd0(this);
        FUN_141b10d00(this);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        FUN_141b10d50(this, kFunctor, auiReserve, sizeof(T));
    }
    T* begin() const { return size == 0 ? 0 : (T*)data; }
    T* end() const { return size == 0 ? 0 : (T*)data + size; }

    template <class F>
    void ForEach(F& arFunctor) const
    {
        T* p = begin();
        T* pEnd = end();
        for (; p != pEnd; ++p)
            if (arFunctor(*p) != BSContainer::CONTINUE)
                break;
    }
};

class Actor;
class BGSPerk;
struct PerkRankData;
struct ReferenceCountedPerk;

class PerkRankVisitor
{
public:
    virtual BSContainer::ForEachResult operator()(PerkRankData* apData);
};

class BGSPerk
{
public:
    class ApplyPerksVisitor : public PerkRankVisitor
    {
    public:
        ApplyPerksVisitor(Actor& arOwner) : pOwner(&arOwner) {}
        virtual BSContainer::ForEachResult operator()(PerkRankData* apData);
        Actor* pOwner;
    };
};

class Perks
{
public:
    void ApplyPerksFromBase(Actor& arOwner);
    BSTArray<PerkRankData*>* pPerkRankA;          // 00
    BSTArray<BGSPerk*>* pPermanentPerksA;         // 08
    BSTArray<ReferenceCountedPerk>* pTemporaryPerksA;   // 10
};

// src: PC_PDB_2019 0x1409c8d30
void Perks::ApplyPerksFromBase(Actor& arOwner)
{
    BSTArray<PerkRankData*>* pArray = pPerkRankA;
    if (!pArray)
        pArray = new BSTArray<PerkRankData*>(4);
    pPerkRankA = pArray;
    BGSPerk::ApplyPerksVisitor visitor(arOwner);
    if (pArray)
        pArray->ForEach(visitor);
}
}   // namespace f4m_1409c8d30

// @f4 0x1409c8e50
namespace f4m_1409c8e50 {
class Actor;
class BGSPerk;

struct ReferenceCountedPerk {
    BGSPerk* pPerk;
    unsigned int uiRefCount;
};

extern bool FUN_1409c98c0(const ReferenceCountedPerk* self, BGSPerk* apPerk);

template <class T> class BSTArrayIterator {
public:
    T* current;
    BSTArrayIterator(T* p) : current(p) {}
    bool operator!=(const BSTArrayIterator& o) const { return current != o.current; }
    BSTArrayIterator& operator++() { ++current; return *this; }
    T& operator*() const { return *current; }
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    T* GetData() { return static_cast<T*>(this->data); }
    T& operator[](unsigned i) { return GetData()[i]; }
    bool empty() const { return size == 0; }
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(empty() ? 0 : GetData()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(empty() ? 0 : GetData() + size); }

    void RemoveFast(unsigned int aiIndex, unsigned int aiHowMany);
};

template <class T, class U> static __forceinline unsigned int FindIndex(BSTArray<T, BSTArrayHeapAllocator>& arr, U apItem) {
    unsigned int index = (unsigned int)-1;
    unsigned int count = arr.size;
    for (unsigned int i = 0; i < count && index == (unsigned int)-1; ++i) {
        if (arr[i] == apItem)
            index = i;
    }
    return index;
}

static __forceinline bool operator==(const ReferenceCountedPerk& arPerk, BGSPerk* apPerk) {
    return FUN_1409c98c0(&arPerk, apPerk);
}

class Perks {
public:
    void DoRemovePerk(Actor& arOwner, BGSPerk* apPerk, bool abTemporary);

    BSTArray<void*, BSTArrayHeapAllocator>* pPerkRankA;
    BSTArray<BGSPerk*, BSTArrayHeapAllocator>* pPermanentPerksA;
    BSTArray<ReferenceCountedPerk, BSTArrayHeapAllocator>* pTemporaryPerksA;

private:
    void RemovePerkImpl(Actor& arOwner, BGSPerk* apPerk);
};

// src: PC_PDB_2019 0x1409c8e50
void Perks::DoRemovePerk(Actor& arOwner, BGSPerk* apPerk, bool abTemporary) {
    if (!apPerk)
        return;
    if (!abTemporary) {
        if (!pTemporaryPerksA || FindIndex(*pTemporaryPerksA, apPerk) == (unsigned int)-1)
            RemovePerkImpl(arOwner, apPerk);
        if (pPermanentPerksA) {
            unsigned int index = FindIndex(*pPermanentPerksA, apPerk);
            if (index < (unsigned int)-1)
                pPermanentPerksA->RemoveFast(index, 1);
        }
    } else if (pTemporaryPerksA) {
        unsigned int index = 0;
        for (ReferenceCountedPerk& perk : *pTemporaryPerksA) {
            if (perk.pPerk == apPerk) {
                if (--perk.uiRefCount == 0 && index < (unsigned int)-1) {
                    pTemporaryPerksA->RemoveFast(index, 1);
                    if (!pPermanentPerksA || FindIndex(*pPermanentPerksA, apPerk) == (unsigned int)-1)
                        RemovePerkImpl(arOwner, apPerk);
                }
                return;
            }
            ++index;
        }
    }
}
}   // namespace f4m_1409c8e50
