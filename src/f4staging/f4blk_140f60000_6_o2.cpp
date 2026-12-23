// src/f4staging/f4blk_140f60000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <atomic>
#include "MemoryManager.h"
#include <stdlib.h>

// @f4 0x140f660a0
namespace f4m_140f660a0 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct RefCounted_140f660a0
{
    void* vtable;
    volatile long refCount;     // 0x08
};

struct NamedRef_140f660a0
{
    NamedRef_140f660a0(const BSFixedString& n, RefCounted_140f660a0* const* source);

    BSFixedString name;             // 0x00
    RefCounted_140f660a0* object;   // 0x08
};

NamedRef_140f660a0::NamedRef_140f660a0(const BSFixedString& n, RefCounted_140f660a0* const* source) : name(n)
{
    object = *source;
    RefCounted_140f660a0* p = *source;
    if (p)
        _InterlockedIncrement(&p->refCount);
}
}   // namespace f4m_140f660a0

// @f4 0x140f660e0
namespace f4m_140f660e0 {
uint64_t FUN_141b41d70(uint64_t, uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t FUN_140f660e0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_141b41d70(arg1, arg3);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = value2;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg4);
    if (value4 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
        return arg1;
    }
    _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value4)->value);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    return arg1;
}
}   // namespace f4m_140f660e0

// @f4 0x140f66280
namespace f4m_140f66280 {
struct ResponseAction;
struct ResponseEntry;
struct ResponseKey;

struct ActionDispatch
{
    ResponseAction* (*destroy)(ResponseAction* action, uint32_t flags);
};

struct ResponseAction
{
    const ActionDispatch* dispatch;
    volatile long references;
};

struct ResponseTable
{
    uint32_t hashState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ResponseEntry* chainEnd;
    void* allocator;
    ResponseEntry* entries;
};

struct ActorResponse
{
    const void* dispatch;
    void* owner;
    void* filters;
    ResponseTable responses;
    ResponseAction* defaultAction;
};

extern const char DAT_142d4bc60;
extern const char DAT_142d4bc50;

void FUN_140f66d00(ResponseKey* key, ResponseAction** action);
void FUN_140f64b90(ResponseTable* table, void (*onRemove)(ResponseKey*, ResponseAction**), bool releaseStorage);

void FUN_140f66280(ActorResponse* response)
{
    response->dispatch = &DAT_142d4bc60;
    ResponseAction* action = response->defaultAction;
    if (action && !_InterlockedDecrement(&action->references))
        action->dispatch->destroy(action, 1);

    FUN_140f64b90(&response->responses, FUN_140f66d00, true);
    response->dispatch = &DAT_142d4bc50;
}
}   // namespace f4m_140f66280

// @f4 0x140f66370
namespace f4m_140f66370 {
struct InternedString
{
    const char* entry;
};

struct Resource;
struct ResourceEntry
{
    InternedString key;
    Resource* value;
    ResourceEntry* next;
};

void FUN_140f66cf0(InternedString* key, Resource** value);
void FUN_141b41e60(InternedString* key);

struct ResourceTable
{
    struct Counts
    {
        uint32_t capacity;
        uint32_t freeSlots;
    };

    uint32_t hashSeed;
    Counts counts;
    uint32_t freeHint;
    ResourceEntry* chainEnd;
    ResourceEntry inlineEntries[256];
    ResourceEntry* entries;

    void FUN_140f66370();
};

void ResourceTable::FUN_140f66370()
{
    ResourceEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = counts.capacity; remaining; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                FUN_140f66cf0(&entry->key, &entry->value);
                entry->next = 0;
                FUN_141b41e60(&entry->key);
            }
        }
        counts.capacity = 0;
        counts.freeSlots = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        counts.capacity = 0;
        counts.freeSlots = 0;
        freeHint = 0;
    }
}
}   // namespace f4m_140f66370

// @f4 0x140f66430
namespace f4m_140f66430 {
uint64_t FUN_141b41e60(uint64_t);
class DispatchInterface140f66430_20 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

uint64_t FUN_140f66430(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (value1 == 0) {
        return FUN_141b41e60(arg1);
    }
    const uint32_t atomicValue2 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value1 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue2 != 0) {
        return FUN_141b41e60(arg1);
    }
    reinterpret_cast<DispatchInterface140f66430_20*>(value1)->Invoke(1);
    return FUN_141b41e60(arg1);
}
}   // namespace f4m_140f66430

// @f4 0x140f66470
namespace f4m_140f66470 {
extern "C" long _InterlockedDecrement(long* value);

struct RefCounted
{
    virtual void unknown000(int value);
    long refCount;
};

struct Owner
{
    uint8_t unknown000[0x8];
    RefCounted* refCounted;
    uint64_t unknown010;
};

void FUN_141b41e60(Owner* object);

void FUN_140f66470(Owner* object)
{
    object->unknown010 = 0;
    RefCounted* refCounted = object->refCounted;
    if (refCounted != NULL && _InterlockedDecrement(&refCounted->refCount) == 0)
        refCounted->unknown000(1);
    FUN_141b41e60(object);
}
}   // namespace f4m_140f66470

// @f4 0x140f66530
namespace f4m_140f66530 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_140f66530(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140f66530

// @f4 0x140f66570
namespace f4m_140f66570 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

RefCounted** FUN_140f66570(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (apObject != pOld)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140f66570

// @f4 0x140f66610
namespace f4m_140f66610 {
void FUN_140f67140(void*);

int FUN_140f66610(void* apArg1)
{
    void* v1 = *(void**)apArg1;
    v1 = (void*)((uintptr_t)v1 + 8);
    FUN_140f67140(v1);
    return 1;
}
}   // namespace f4m_140f66610

// @f4 0x140f66640
namespace f4m_140f66640 {
// Hash map owner: the table header (bucket mask at +4, chain sentinel at +0x10) starts at
// +0x08 and its bucket array pointer sits at +0x20 inside the table (+0x28 in the owner).

struct HashTable
{
    char unknown[0x20];
    void* entries; // bucket array operated on by FUN_140dda610
};

struct HashMapOwner
{
    char unknown[8];
    HashTable table;
};

void FUN_141b10830(unsigned int* out, void* value, unsigned int seed);
bool FUN_140dda610(HashTable* table, void* entries, unsigned int hash, void** key, void** valueCell);

// Hashes the pointer stored at *key (seed 0) and forwards the pair to the table op.
inline bool InsertEntry(HashTable* table, void** key, void** valueCell)
{
    unsigned int hash;
    FUN_141b10830(&hash, *key, 0);
    return FUN_140dda610(table, table->entries, hash, key, valueCell);
}

void FUN_140f66640(HashMapOwner** self, void** key, void** valueCell)
{
    HashMapOwner* owner = *self;
    InsertEntry(&owner->table, key, valueCell);
}
}   // namespace f4m_140f66640

// @f4 0x140f666a0
namespace f4m_140f666a0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x27];
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_142d4bc50[];
extern unsigned char DAT_142d4bc60[];
extern unsigned char DAT_1438cc980[];
void* FUN_140f64b90(void*, void (*)(), unsigned char);
void FUN_140f66d00();
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);

void* FUN_140f666a0(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d4bc60;
    if (apArg1->m40 != 0)
    {
        Object2* value = apArg1->m40;
        if (_InterlockedDecrement((long*)&apArg1->m40->m8) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_140f64b90(&apArg1->m18, FUN_140f66d00, 1);
    apArg1->m0 = DAT_142d4bc50;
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
}   // namespace f4m_140f666a0

// @f4 0x140f66740
namespace f4m_140f66740 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_140f66740(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_140f66740

// @f4 0x140f667a0
namespace f4m_140f667a0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    virtual void* vf0(int);
    int m8; // +0x8
};


extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_140f667a0(Object* apArg1, int apArg2)
{
    apArg1->m10 = 0;
    if (apArg1->m8 != 0)
    {
        Object2* value = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value->vf0(1);
        }
    }
    FUN_141b41e60(apArg1);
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
}   // namespace f4m_140f667a0

// @f4 0x140f66820
namespace f4m_140f66820 {
void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class BSFixedString;

template <class T> class DoNothingUnhandledPolicy;

// src: RTTI (.?AV?$DoNothingUnhandledPolicy@VBSFixedString@@@@)
template <>
class DoNothingUnhandledPolicy<BSFixedString> {
public:
    virtual ~DoNothingUnhandledPolicy() {}
};

// src: RTTI (slot 0 of DoNothingUnhandledPolicy<BSFixedString>'s vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DoNothingUnhandledPolicy<BSFixedString>* object, unsigned int flags)
{
    object->DoNothingUnhandledPolicy<BSFixedString>::~DoNothingUnhandledPolicy();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140f66820

// @f4 0x140f66870
namespace f4m_140f66870 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_140f66870(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140f66870

// @f4 0x140f66900
namespace f4m_140f66900 {
struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void FUN_141b41d70(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void FUN_140f66900(TargetObject* object, void* value, void* context, RefCounted** source)
{
    if (object == NULL)
        return;
    FUN_141b41d70(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement(&(*source)->refCount);
    object->unknown010 = value;
}
}   // namespace f4m_140f66900

// @f4 0x140f66950
namespace f4m_140f66950 {
class BSFixedString;
class FactoryManager_140f66950;

class FactoryCreator_140f66950
{
public:
    virtual ~FactoryCreator_140f66950();
    virtual void* Create();
};

FactoryManager_140f66950* FUN_140f66d10();
FactoryCreator_140f66950* FUN_140f66b70(FactoryManager_140f66950* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_140f66950(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_140f66950* creator = FUN_140f66b70(FUN_140f66d10(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_140f66950

// @f4 0x140f66990
namespace f4m_140f66990 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140f66990(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140f66990

// @f4 0x140f669f0
namespace f4m_140f669f0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	long iRefCount;
};

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aOther);
	~BSFixedString();
	void* pData;
};
inline void* operator new(unsigned __int64, void* apWhere) throw()
{
	return apWhere;
}

void FUN_140f669f0(void** apThis)
{
	apThis[2] = 0;
	RefCounted* pObject = static_cast<RefCounted*>(apThis[1]);
	if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
		pObject->Dtor(1);
	reinterpret_cast<BSFixedString*>(apThis)->~BSFixedString();
}
}   // namespace f4m_140f669f0

// @f4 0x140f66a70
namespace f4m_140f66a70 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* FUN_140f66a70(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace f4m_140f66a70

// @f4 0x140f66ad0
namespace f4m_140f66ad0 {
// FUN_140f66ad0: looks a 64-bit key up in a scatter table that keeps its entries in a fixed block inside the table;
// when it is there, copies its value out. Returns whether it was found.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    FUN_141b10830(&hash, key, 0);
    return hash;
}

// A BSTScatterTable with a fixed in-place allocator of 256 entries (field names after CommonLibF4); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    bool FUN_140f66ad0(const uint64_t& key, uint64_t& value) const;

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    unsigned char unknown018[0x1800];
    Entry* entries;
};

bool ScatterTable::FUN_140f66ad0(const uint64_t& key, uint64_t& value) const
{
    uint32_t hash = HashKey(key);
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        value = result->value;
    return found;
}
}   // namespace f4m_140f66ad0

// @f4 0x140f66b70
namespace f4m_140f66b70 {
extern "C" void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);

struct Entry_140f66b70 { uint64_t key; void* value; Entry_140f66b70* next; };

struct Table_140f66b70 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140f66b70* sentinel;
    uint8_t pad18[0x1800];
    Entry_140f66b70* entries;

    __forceinline Entry_140f66b70* find(const uint64_t& key)
    {
        uint32_t hash;
        FUN_141b10830(&hash, key, 0);
        Entry_140f66b70* result = 0;
        if (entries) {
            Entry_140f66b70* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140f66b70 {
    uint8_t pad0[0x8];
    Table_140f66b70 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140f66b70(Owner_140f66b70* table, const uint64_t& key)
{
    void* value = 0;
    Entry_140f66b70* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140f66b70

// @f4 0x140f66c00
namespace f4m_140f66c00 {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<IHandlerFunctor<Actor,BSFixedString>,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerIHandlerFunctorActorBSFixedStringBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace f4m_140f66c00

// @f4 0x140f66cf0
namespace f4m_140f66cf0 {
// Does nothing (an empty override or callback).
void FUN_140f66cf0()
{
}
}   // namespace f4m_140f66cf0

// @f4 0x140f66d00
namespace f4m_140f66d00 {
// Does nothing (an empty override or callback).
void FUN_140f66d00()
{
}
}   // namespace f4m_140f66d00

// @f4 0x140f66d10
namespace f4m_140f66d10 {
// src: PC_PDB_2019 0x140f66d10
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<IHandlerFunctor<Actor,BSFixedString> >,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class Actor; template<class Owner,class Name> class IHandlerFunctor;
class BSFixedString { const char* m_data; };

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
extern char DAT_14379b728;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_14379b728), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[N];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<BSFixedString, IBSTCreator<IHandlerFunctor<Actor,BSFixedString> >, 256, BSTSingletonImplicit> HandlerFactory;

extern unsigned int DAT_145ad49d8;
extern uint32_t DAT_145ad6208;
extern HandlerFactory DAT_145ad49e0;
void FUN_142be72f0();

template <>
HandlerFactory& BSTSingletonImplicit<HandlerFactory>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145ad49d8;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145ad49d8, 1, 0);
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
                uiBarrier = DAT_145ad49d8;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145ad6208 & 1))
    {
        DAT_145ad6208 |= 1;
        new (&DAT_145ad49e0) HandlerFactory;
        atexit(FUN_142be72f0);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145ad49d8 = 2;
    }
    return DAT_145ad49e0;
}
}   // namespace f4m_140f66d10

// @f4 0x140f66ea0
namespace f4m_140f66ea0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b10830(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_140f66ff0(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_140f66ea0();
};

void BSTScatterTable::FUN_140f66ea0() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        FUN_141b0efd0(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                FUN_141b10830(&hash, entry->key, 0);
                FUN_140f66ff0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140f66ea0

// @f4 0x140f66ff0
namespace f4m_140f66ff0 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* FUN_140f66c00(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140f66ff0(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140f66c00(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_140f66ff0
