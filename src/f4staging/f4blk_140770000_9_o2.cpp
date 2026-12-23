// src/f4staging/f4blk_140770000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>

// @f4 0x140779200
namespace f4m_140779200 {
void FUN_140779770(char* entry, void** value);

// Destroys every occupied entry and resets the hash map to empty.
void FUN_140779200(char* map)
{
    char* entry = *(char**)(map + 0x618);
    if (entry)
    {
        unsigned int count = *(unsigned int*)(map + 4);
        while (count)
        {
            --count;
            if (*(void**)(entry + 0x10))
            {
                FUN_140779770(entry, (void**)(entry + 8));
                *(void**)(entry + 0x10) = 0;
            }
            entry += 0x18;
        }
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(char**)(map + 0x618) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
    else
    {
        *(unsigned int*)(map + 4) = 0;
        *(unsigned int*)(map + 8) = 0;
        *(unsigned int*)(map + 0xc) = 0;
    }
}
}   // namespace f4m_140779200

// @f4 0x140779350
namespace f4m_140779350 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffac8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_140779350(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffac8;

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
}   // namespace f4m_140779350

// @f4 0x1407793a0
namespace f4m_1407793a0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cffac8;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407793a0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cffac8;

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
}   // namespace f4m_1407793a0

// @f4 0x1407793f0
namespace f4m_1407793f0 {
// Forward declarations for MemoryManager globals and functions
extern void *DAT_142cffac8;
extern void *DAT_1438cc980;
extern unsigned int DAT_1438cce00;

extern void FUN_141b0f450(void *param1, unsigned int *param2);
extern void FUN_141b0f2e0(void *param1, void *param2, int param3);

struct BSTDerivedCreator_PathingDoor {
    void *vtable;
};

// scalar deleting destructor // src: PDB 1.10.155
BSTDerivedCreator_PathingDoor *FUN_1407793f0(BSTDerivedCreator_PathingDoor *thisPtr, char shouldDelete) {
    thisPtr->vtable = &DAT_142cffac8;
    if (shouldDelete & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, thisPtr, 0);
    }
    return thisPtr;
}
}   // namespace f4m_1407793f0

// @f4 0x140779440
namespace f4m_140779440 {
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

void* FUN_140779440(OwnedObject* object, uint32_t flags)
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
}   // namespace f4m_140779440

// @f4 0x140779490
namespace f4m_140779490 {
class BSPathingDoor;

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

// src: RTTI (IBSTCreator<BSPathingDoor> vtable slot 0, the scalar deleting destructor)
IBSTCreator<BSPathingDoor>* IBSTCreator_BSPathingDoor_ScalarDeletingDestructor(IBSTCreator<BSPathingDoor>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingDoor>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140779490

// @f4 0x1407794e0
namespace f4m_1407794e0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cff988;

void FUN_141b0f450(void* heap, void* state);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* FUN_1407794e0(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cff988;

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
}   // namespace f4m_1407794e0

// @f4 0x140779530
namespace f4m_140779530 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);

struct Member_FUN_1424891c0
{
	~Member_FUN_1424891c0() throw();
	char data[0x10];
};

class BSPathingDoor
{
public:
	virtual ~BSPathingDoor() throw() {}
	char pad08[0x10];
};

// src: RTTI (class name)
class PathingDoor : public BSPathingDoor
{
public:
	virtual ~PathingDoor() throw() {}

	static void operator delete(void* memory)
	{
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
	}

	void* FUN_140779530(uint32_t flags);

	Member_FUN_1424891c0 first;     // 0x18
	char pad28[0x20];
	Member_FUN_1424891c0 second;    // 0x48
};

void* PathingDoor::FUN_140779530(uint32_t flags)
{
	this->PathingDoor::~PathingDoor();
	if (flags & 1)
		operator delete(this);
	return this;
}
}   // namespace f4m_140779530

// @f4 0x140779680
#pragma push_macro("BSPathingDoor_DESTRUCTOR_DECLARED")
namespace f4m_140779680 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingDoor_DESTRUCTOR_DECLARED
#define BSPathingDoor_DESTRUCTOR_DECLARED
class BSPathingDoor {
public:
    virtual ~BSPathingDoor();
};
#endif

void FUN_140779680(void*, BSPathingDoor* product)
{
    delete product;
}
}   // namespace f4m_140779680
#pragma pop_macro("BSPathingDoor_DESTRUCTOR_DECLARED")

// @f4 0x1407796a0
namespace f4m_1407796a0 {
void FUN_1407796a0(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace f4m_1407796a0

// @f4 0x1407796b0
namespace f4m_1407796b0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* FUN_1407796b0(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_1407796b0

// @f4 0x140779770
namespace f4m_140779770 {
// Does nothing (an empty override or callback).
void FUN_140779770()
{
}
}   // namespace f4m_140779770

// @f4 0x140779780
namespace f4m_140779780 {
// src: PC_PDB_2019 0x140779780
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<BSPathingDoor>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class BSPathingDoor;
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
extern char DAT_143744d20;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&DAT_143744d20), pEntries(0) {}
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

typedef BSTFactoryManager<unsigned int, IBSTCreator<BSPathingDoor>, 64, BSTSingletonImplicit> FactoryInstance;

extern unsigned int DAT_145a06778;
extern uint32_t DAT_145a06da8;
extern FactoryInstance DAT_145a06780;
void FUN_142bbe150();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = DAT_145a06778;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&DAT_145a06778, 1, 0);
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
                uiBarrier = DAT_145a06778;
            } while (uiBarrier == 1);
        }
    }

    if (!(DAT_145a06da8 & 1))
    {
        DAT_145a06da8 |= 1;
        new (&DAT_145a06780) FactoryInstance;
        atexit(FUN_142bbe150);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        DAT_145a06778 = 2;
    }
    return DAT_145a06780;
}
}   // namespace f4m_140779780

// @f4 0x1407798b0
namespace f4m_1407798b0 {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool FUN_1407798b0(Arg* first, Arg* second);
};

void FUN_140779ae0(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::FUN_1407798b0(Arg* first, Arg* second)
{
    FUN_140779ae0(&member, first, &second);
    return true;
}
}   // namespace f4m_1407798b0

// @f4 0x1407798d0
namespace f4m_1407798d0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);
extern void FUN_140779990(void* table, void* entries, uint32_t hash, void* entry);

void FUN_1407798d0(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0x618);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x40;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0x618) = newEntries;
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
                FUN_140779990(self, *reinterpret_cast<void**>(base + 0x618), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace f4m_1407798d0

// @f4 0x140779990
namespace f4m_140779990 {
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

extern ScatterEntry* FUN_1407796b0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_140779990(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_1407796b0(table, entries);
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
}   // namespace f4m_140779990

// @f4 0x140779ae0
namespace f4m_140779ae0 {
void FUN_141b107a0(uint32_t* a_hash, uint32_t a_value, uint32_t a_seed);
bool FUN_140778d60(char* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, void* a_value, bool* a_inserted);
void FUN_1407798d0(char* a_map);

// Inserts a key/value pair into the hash map, growing the table until the
// insert succeeds.
void FUN_140779ae0(char* a_map, const uint32_t* a_key, void* a_value)
{
	uint32_t hashOut;
	FUN_141b107a0(&hashOut, *a_key, 0);
	const uint32_t hash = hashOut;
	bool inserted;
	while (!FUN_140778d60(a_map, *reinterpret_cast<void**>(a_map + 0x618), hash, a_key, a_value, &inserted)) {
		FUN_1407798d0(a_map);
	}
}
}   // namespace f4m_140779ae0

// @f4 0x140779c10
namespace f4m_140779c10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void FUN_14000eea0(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool FUN_140779c10(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        FUN_14000eea0(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140779c10

// @f4 0x140779c60
namespace f4m_140779c60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void FUN_14000e040(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool FUN_140779c60(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140779c60

// @f4 0x140779cb0
namespace f4m_140779cb0 {
struct Member18
{
	char data[0x28];
};

struct Object
{
	void** pVtable;
	volatile unsigned int u8;
	char pad0c[0x4];
	volatile unsigned int u10;
	char pad14[0x4];
	Member18 k18;
	volatile unsigned char u40;
};
extern void* DAT_142cffd78[];
void FUN_14030acc0(void* apThis);

Object* FUN_140779cb0(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142cffd78;
	apThis->u10 = 0;
	FUN_14030acc0(&apThis->k18);
	apThis->u40 = 1;
	return apThis;
}
}   // namespace f4m_140779cb0

// @f4 0x140779cf0
namespace f4m_140779cf0 {
uint8_t* InitializeFields0And8And10And18And20(uint8_t* fields) throw();

struct RefHolder_140779cf0
{
    virtual void Dummy0();
    virtual void Destroy() throw();
    volatile long refCount;
};

struct Found_140779cf0
{
    uint8_t pad[0x20];
    RefHolder_140779cf0 holder;     // 0x20
};

struct Temp_FUN_14030afc0
{
    ~Temp_FUN_14030afc0() throw();
    uint8_t data[0x30];
};

Temp_FUN_14030afc0* FUN_14030adc0(Temp_FUN_14030afc0* self, Found_140779cf0* found) throw();
void FUN_14030b020(void* dest, Temp_FUN_14030afc0* src) throw();
void FUN_140023740(const uint32_t* id, Found_140779cf0** out) throw();

struct Head_140779cf0
{
    Head_140779cf0() throw() : field08(0) {}
    uint32_t field08;               // 0x08
};

class PathingLockData : public Head_140779cf0
{
public:
    PathingLockData(const uint32_t* id, bool locked) throw();
    virtual void Dummy0();

    uint32_t pad0c;
    uint32_t field10;               // 0x10
    uint32_t pad14;
    uint8_t fields18[0x28];         // 0x18
    bool locked;                    // 0x40
};

PathingLockData::PathingLockData(const uint32_t* id, bool lockedFlag) throw() : field10(*id)
{
    InitializeFields0And8And10And18And20(fields18);
    locked = lockedFlag;
    Found_140779cf0* found = 0;
    FUN_140023740(id, &found);
    Found_140779cf0* f = found;
    if (f)
    {
        {
            Temp_FUN_14030afc0 tmp;
            FUN_14030b020(fields18, FUN_14030adc0(&tmp, f));
        }
        RefHolder_140779cf0* h = &f->holder;
        if (((_InterlockedExchangeAdd(&h->refCount, -1) - 1) & 0x3ff) == 0)
            h->Destroy();
    }
}
}   // namespace f4m_140779cf0

// @f4 0x140779db0
namespace f4m_140779db0 {
struct Member18
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
};
extern void* DAT_142cffd78[];
void FUN_14030afc0(void* apThis);
extern void* DAT_142cffd38[];

void FUN_140779db0(Object* apThis)
{
	apThis->pVtable = DAT_142cffd78;
	FUN_14030afc0(&apThis->k18);
	apThis->pVtable = DAT_142cffd38;
}
}   // namespace f4m_140779db0

// @f4 0x140779df0
namespace f4m_140779df0 {
void FUN_141b10470(uint32_t* id, const char* name, void* a, void* b);

// Reasoned: the id registered for "PathingLockData".
uint32_t FUN_140779df0(void* unused)
{
    uint32_t id;
    FUN_141b10470(&id, "PathingLockData", NULL, NULL);
    return id;
}
}   // namespace f4m_140779df0

// @f4 0x140779e20
namespace f4m_140779e20 {
uint64_t FUN_141b10470(uint64_t, uint64_t, uint32_t, uint32_t);

extern unsigned char DAT_142cffe38[];

uint32_t FUN_140779e20()
{
    uint32_t outputValue1;
    FUN_141b10470(reinterpret_cast<uintptr_t>(&outputValue1), reinterpret_cast<uintptr_t>(DAT_142cffe38), 0, 0);
    const uint32_t value2 = outputValue1;
    return value2;
}
}   // namespace f4m_140779e20

// @f4 0x140779e50
namespace f4m_140779e50 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern char DAT_142cffd78[];
void FUN_141b0f450(void*, void*);
void* FUN_141b0efd0(void*, size_t, int, bool);
void FUN_14030acc0(void*);
void FUN_14030b020(void*, void*);

struct Source {
    uint8_t pad0[0x10];
    uint32_t value;
};

void* FUN_140779e50(Source* src)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    uint8_t* mem = (uint8_t*)FUN_141b0efd0(DAT_1438cc980, 0x48, 0, false);
    uint8_t* obj;
    if (mem)
    {
        *(uint32_t*)(mem + 8) = 0;
        ((void**)mem)[0] = (void*)DAT_142cffd78;
        *(uint32_t*)(mem + 0x10) = 0;
        FUN_14030acc0(mem + 0x18);
        mem[0x40] = 1;
        obj = mem;
    }
    else
    {
        obj = nullptr;
    }
    *(uint32_t*)(obj + 0x10) = src->value;
    FUN_14030b020(obj + 0x18, (uint8_t*)src + 0x18);
    return obj;
}
}   // namespace f4m_140779e50

// @f4 0x140779ef0
namespace f4m_140779ef0 {
// Reasoned: calls the fourth virtual with a zero value.
class FUN_140779ef0_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();    virtual void Apply(void* arg, float* value); // 0x18

    void FUN_140779ef0(void* arg);
};

void FUN_140779ef0_Object::FUN_140779ef0(void* arg)
{
    float value = 0.0f;
    Apply(arg, &value);
}
}   // namespace f4m_140779ef0

// @f4 0x140779f20
namespace f4m_140779f20 {
// Reasoned: virtual 0x10 with an output flag that starts false.
class FUN_140779f20_Object
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void* Query(void* a, void* b, bool* found); // 0x10

    void* FUN_140779f20(void* a, void* b);
};

void* FUN_140779f20_Object::FUN_140779f20(void* a, void* b)
{
    bool found = false;
    return Query(a, b, &found);
}
}   // namespace f4m_140779f20
