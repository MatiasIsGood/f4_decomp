// src/f4staging/f4blk_140280000_8_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x140288060
namespace f4m_140288060 {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t FUN_140288060(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace f4m_140288060

// @f4 0x1402880a0
namespace f4m_1402880a0 {
// MemoryManager: the game's heap.
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void FUN_141b0f450(char* object, uint32_t* state);
    // MemoryManager::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_141b0efd0(size_t size, uint32_t alignment, bool aligned);
};

extern MemoryManager g_1438cc980;  // the MemoryManager singleton
extern uint32_t g_1438cce00;       // its init state (2 when ready)

inline MemoryManager& GetMemoryManager()
{
    if (g_1438cce00 != 2) {
        MemoryManager::FUN_141b0f450(reinterpret_cast<char*>(&g_1438cc980), &g_1438cce00);
    }
    return g_1438cc980;
}

// BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>: one slot of the hash table.
struct BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry {
    void* key;
    void* value;
    BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* next;
};

// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>>
struct BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntryAllocator {
    // BSTScatterTableHeapAllocator::Allocate  // src: modding community (Buffout 4 PDB)
    void* FUN_1402880a0(uint32_t count);
};

// Allocates the entry block for count entries.
void* BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntryAllocator::FUN_1402880a0(uint32_t count)
{
    return GetMemoryManager().FUN_141b0efd0(count * sizeof(BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry), 0, false);
}
}   // namespace f4m_1402880a0

// @f4 0x1402880f0
namespace f4m_1402880f0 {
struct RefBase_1402880f0 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_1402880f0 {
    RefBase_1402880f0* obj;
};
struct Elem16_1402880f0 {
    RefBase_1402880f0* obj;
    uint64_t unk08;
};

struct ScrapArr_1402880f0 {
    Elem8_1402880f0* data;
    uint64_t cap;
    uint32_t size;

    void FUN_141b111f0();
    void FUN_1402880f0(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_1402880f0::FUN_1402880f0(bool freeMem) {
    Elem8_1402880f0* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            FUN_141b111f0();
        }
        size = 0;
    }
}
}   // namespace f4m_1402880f0

// @f4 0x140288200
namespace f4m_140288200 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140288200(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140288200

// @f4 0x140288240
namespace f4m_140288240 {
extern "C" void FUN_140287a10(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_140288240 {
    uint8_t unk00[0x18];
    volatile long refCount;
};

extern "C" void FUN_140288240(Cls_140288240* self)
{
    if (_InterlockedDecrement(&self->refCount) == 0 && self != nullptr) {
        FUN_140287a10(self);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
}
}   // namespace f4m_140288240

// @f4 0x1402882b0
namespace f4m_1402882b0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_1402882b0(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_1402882b0

// @f4 0x140288320
namespace f4m_140288320 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* FUN_140288320(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::FUN_140288320(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140288320

// @f4 0x140288380
namespace f4m_140288380 {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
void FUN_140287ca0(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool FUN_140288380(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        FUN_140287ca0(destination, &found->value);
    return result;
}
}   // namespace f4m_140288380

// @f4 0x140288430
namespace f4m_140288430 {
// BSTScatterTableEntry<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>>: one slot of the hash table.
struct BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry {
    void* key;
    void* value;
    BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values NiPointer<BSNavmeshObstacleCoverDataArray>: the counts of a hash table.
struct BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* FUN_140288430(BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntryKernel::FUN_140288430(BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* entries)
{
    BSFixedStringNiPointerBSNavmeshObstacleCoverDataArrayEntry* entry = nullptr;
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
}   // namespace f4m_140288430

// @f4 0x140288510
namespace f4m_140288510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void FUN_140288510()
{
}
}   // namespace f4m_140288510

// @f4 0x140288570
#pragma push_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace f4m_140288570 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void FUN_141b0f450(void* manager, uint32_t* state);
extern void* FUN_141b0efd0(void* manager, uint64_t size, uint32_t alignment, bool aligned);
extern void FUN_141b0f2e0(void* manager, void* object, bool aligned);
extern void FUN_141b10830(uint32_t* hash, uint64_t key, uint32_t seed);
extern bool FUN_140288700(unsigned char* table, void* entries, uint32_t hash, const void* item);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

#ifndef F4_SCATTER_GROW_SLOT_DEFINED
#define F4_SCATTER_GROW_SLOT_DEFINED
template <class Key, size_t PayloadSize>
struct ScatterGrowSlot {
    union {
        Key key;
        unsigned char item[PayloadSize];
    };
    ScatterGrowSlot* next;
};
#endif

void FUN_140288570(unsigned char* table)
{
    typedef ScatterGrowSlot<uint64_t, 16> Slot;
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    Slot*& entries = *reinterpret_cast<Slot**>(table + 0x20);
    Slot* oldEntries = entries;
    uint32_t oldCapacity = counts.capacity;
    uint32_t capacity = oldCapacity ? oldCapacity * 2 : 8;
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    Slot* allocated = static_cast<Slot*>(FUN_141b0efd0(DAT_1438cc980, sizeof(Slot) * capacity, 0, false));
    counts.capacity = capacity;
    counts.freeCount = capacity;
    entries = allocated;
    counts.freeOffset = capacity;
    if (allocated) {
        Slot* slot = allocated;
        for (uint32_t remaining = capacity; remaining--; ++slot) {
            slot->next = 0;
        }
    }
    if (oldEntries) {
        Slot* slot = oldEntries;
        for (uint32_t remaining = oldCapacity; remaining--; ++slot) {
            if (slot->next) {
                uint32_t hash;
                FUN_141b10830(&hash, slot->key, 0);
                FUN_140288700(table, entries, hash, slot->item);
            }
        }
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140288570
#pragma pop_macro("F4_SCATTER_GROW_SLOT_DEFINED")
#pragma pop_macro("SCATTER_TABLE_COUNTS_DECLARED")

// @f4 0x1402886a0
namespace f4m_1402886a0 {
struct MemoryManager;
struct ObjectCollection;
struct ReferencedObject;
struct ObjectArray
{
    ReferencedObject** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;
};
struct ReferencedArray
{
    ObjectArray objects;
    long referenceCount;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_140287a10(ReferencedArray* array);

void FUN_1402886a0(ObjectCollection* collection, ReferencedArray* array)
{
    if (array && _InterlockedDecrement(&array->referenceCount) == 0)
    {
        FUN_140287a10(array);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, array, false);
    }
}
}   // namespace f4m_1402886a0

// @f4 0x140288700
namespace f4m_140288700 {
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

extern HashEntry* FUN_140288430(HashTable* table, HashEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

bool FUN_140288700(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = FUN_140288430(table, entries);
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
}   // namespace f4m_140288700

// @f4 0x140288850
namespace f4m_140288850 {
struct HashMap_140288850
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_140287470(HashMap_140288850* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_140288570(HashMap_140288850* map);

void FUN_140288850(HashMap_140288850* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_140287470(map, map->entries, keyHash, key, value, &result))
        FUN_140288570(map);
}
}   // namespace f4m_140288850

// @f4 0x140288920
namespace f4m_140288920 {
extern "C" void FUN_1424c1f50(void* self);
extern "C" void FUN_14077ff40(void* self);
extern "C" void FUN_140780110(void* self);
extern "C" void* DAT_142c69cb8;

extern "C" void* FUN_140288920(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    FUN_1424c1f50(p);
    *reinterpret_cast<void**>(p) = &DAT_142c69cb8;
    FUN_14077ff40(p + 0x140);
    FUN_140780110(p + 0x140);
    return p;
}
}   // namespace f4m_140288920

// @f4 0x140288970
namespace f4m_140288970 {
struct Member140
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x138];
	Member140 k140;
};
extern void* DAT_142c69cb8[];
void FUN_140780030(void* apThis);
void FUN_1424c2110(Object* apThis);

void FUN_140288970(Object* apThis)
{
	apThis->pVtable = DAT_142c69cb8;
	FUN_140780030(&apThis->k140);
	FUN_1424c2110(apThis);
}
}   // namespace f4m_140288970

// @f4 0x1402889b0
namespace f4m_1402889b0 {
extern int DAT_1458e1bf8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1402889b0()
{
    if (DAT_1458e1bf8 == 0)
    {
        FUN_141b10470(&DAT_1458e1bf8, "QuestPathingRequest", 0, 0);
    }
    return DAT_1458e1bf8;
}
}   // namespace f4m_1402889b0

// @f4 0x1402889f0
namespace f4m_1402889f0 {
extern int DAT_1458e1bf8;
void FUN_141b10470(void*, const char*, int, int);

int FUN_1402889f0()
{
    if (DAT_1458e1bf8 == 0)
    {
        FUN_141b10470(&DAT_1458e1bf8, "QuestPathingRequest", 0, 0);
    }
    return DAT_1458e1bf8;
}
}   // namespace f4m_1402889f0

// @f4 0x140288a30
namespace f4m_140288a30 {
struct Obj {
    char m_pad[0x139];
    unsigned char m_value;
};

void FUN_140288a30(Obj* self, unsigned char v) { self->m_value = v; }
}   // namespace f4m_140288a30

// @f4 0x140288a40
namespace f4m_140288a40 {
// movzx eax, byte ptr [rcx + 0x139]. // src: reasoned name

unsigned char FUN_140288a40(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x139);
}
}   // namespace f4m_140288a40

// @f4 0x140288a50
namespace f4m_140288a50 {
// Does nothing (an empty override or callback).
void FUN_140288a50()
{
}
}   // namespace f4m_140288a50

// @f4 0x140288a60
namespace f4m_140288a60 {
extern "C" void FUN_1424c2b00(void* self, void* a, uint32_t b, float c, uint8_t d);
extern "C" float DAT_142c4b1f0;

extern "C" void FUN_140288a60(void* self, void* a, void* b)
{
    FUN_1424c2b00(self, a, 0, DAT_142c4b1f0, 0);
    FUN_1424c2b00(self, b, 0, DAT_142c4b1f0, 0);
}
}   // namespace f4m_140288a60

// @f4 0x140288ac0
namespace f4m_140288ac0 {
extern "C" void FUN_1424c2480(void* self, void* stream);
// src: PC_PDB_2019 0x140288ac0
void FUN_140288ac0(void* self, void* stream) { FUN_1424c2480(self, stream); }
}   // namespace f4m_140288ac0

// @f4 0x140288ad0
namespace f4m_140288ad0 {
void FUN_1424c25b0();

void FUN_140288ad0(void)
{
    FUN_1424c25b0();
    return;
}
}   // namespace f4m_140288ad0

// @f4 0x140288ae0
namespace f4m_140288ae0 {
struct BSPathingLocation { uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18; uint64_t unk20; uint64_t unk28; };
struct BSPathingNodeEntry : BSPathingLocation { uint64_t unk30; };

struct QuestPathingRequest {
    uint64_t unk00;
    uint64_t unk08;
    BSPathingLocation kStart;
    uint64_t unk40[3];
    BSPathingLocation kEnd;
    uint64_t unk88[0x13];
    BSPathingNodeEntry* pEntries;
    uint64_t unk128;
    uint32_t uiCount;
    uint32_t unk134;
    bool unk138;
    bool bFlag139;
    uint8_t unk13a[0x4e];
    bool bResult;
};

struct BSVirtualPathingNodeArray {
    uint64_t unk00;
};
void FUN_140288d40(BSVirtualPathingNodeArray* apArray, const BSPathingLocation* apValue);

struct BSPathingSolution {
    uint64_t unk00;
    BSVirtualPathingNodeArray kNodes;
    uint8_t unk10[0x9c];
    bool bFlag;
};

template <class T> struct BSTSmartPointer { T* pPtr; };
struct BSTSmartPointerIntrusiveRefCount;

typedef BSTSmartPointer<QuestPathingRequest> ReqPtr;
typedef BSTSmartPointer<BSPathingSolution> SolPtr;

class QuestPathingRequestBuilder {
public:
    bool BuildPath(const ReqPtr& arspRequest, const SolPtr& arspSolution) const;
};

bool FUN_140288c30(const QuestPathingRequestBuilder* apBuilder, const ReqPtr& arspRequest, BSPathingLocation& arStart, BSPathingLocation& arEnd, bool abFlag);
BSPathingLocation* FUN_142488de0(BSPathingLocation* apThis, const BSPathingLocation& arSource);


// src: PC_PDB_2019 0x140288ae0
bool QuestPathingRequestBuilder::BuildPath(const ReqPtr& arspRequest, const SolPtr& arspSolution) const
{
    bool bFlag = arspRequest.pPtr->bFlag139;
    BSPathingLocation* pStart = &arspRequest.pPtr->kStart;
    BSPathingLocation* pEnd = &arspRequest.pPtr->kEnd;
    bool bResult = false;
    if (FUN_140288c30(this, arspRequest, *pStart, *pEnd, bFlag)) {
        bResult = true;
        arspRequest.pPtr->bResult = false;
    } else if (arspRequest.pPtr->uiCount >= 2) {
        bResult = FUN_140288c30(this, arspRequest, *arspRequest.pPtr->pEntries, *pEnd, bFlag);
        if (!bResult)
            bResult = FUN_140288c30(this, arspRequest, *pStart, arspRequest.pPtr->pEntries[arspRequest.pPtr->uiCount - 1], bFlag);
        arspRequest.pPtr->bResult = bResult;
    }
    if (bResult) {
        BSPathingLocation kTemp;
        BSPathingSolution* pSolution = arspSolution.pPtr;
        FUN_140288d40(&pSolution->kNodes, FUN_142488de0(&kTemp, arspRequest.pPtr->kStart));
        pSolution = arspSolution.pPtr;
        FUN_140288d40(&pSolution->kNodes, FUN_142488de0(&kTemp, arspRequest.pPtr->kStart));
    }
    arspSolution.pPtr->bFlag = false;
    return bResult;
}
}   // namespace f4m_140288ae0

// @f4 0x140288c30
namespace f4m_140288c30 {
// src: PC_PDB_2019 0x140288c30

class BSPathingLocation;
class BSPathingCell;
class TeleportPath;
class BSPathingLockData;
namespace BSPathing { enum DOOR_LOCK_DISPOSITION; }

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Traits>
class BSTSmartPointer {
public:
    T* pPtr;
};

typedef BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> BSPathingCellPtr;

class TeleportPath {
public:
    void Clear();
};

class QuestPathingRequest {
public:
    char pad000[0xd0];
    void* pLockData;
    unsigned int flags;
    bool IsLocked() const { return (flags & 0xc) == 4; }
    char pad0dc[0x64];
    TeleportPath teleportPath;
};

class BSPathingLocation {
public:
    float Location[3];
    void const* pNavMesh;
    void const* pNavMeshes;
    char pad020[0x10];
    BSPathingCellPtr spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;

    BSPathingCellPtr const& GetCell() const;
};

class BSPathingCell {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual bool CanPathTo(BSPathingCellPtr const&);
};

extern void* DAT_1458cd038;

bool FUN_14076ad80(void*, BSPathingLocation&, BSPathingLocation&, TeleportPath*);
bool FUN_14076aea0(void*, BSPathingLocation&, BSPathingLocation&, TeleportPath*,
                   BSPathingLockData*, BSPathing::DOOR_LOCK_DISPOSITION, bool);

class QuestPathingRequestBuilder {
public:
    bool BuildPathInternal(
        BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
        BSPathingLocation& arPathingStart,
        BSPathingLocation& arPathingEnd,
        bool aUseStraightLinePath) const;
};

bool QuestPathingRequestBuilder::BuildPathInternal(
    BSTSmartPointer<QuestPathingRequest, BSTSmartPointerIntrusiveRefCount> const& arspRequest,
    BSPathingLocation& arPathingStart,
    BSPathingLocation& arPathingEnd,
    bool aUseStraightLinePath) const {
    arspRequest.pPtr->teleportPath.Clear();

    if (aUseStraightLinePath) {
        if (arPathingStart.GetCell().pPtr != 0 && arPathingEnd.GetCell().pPtr != 0) {
            if (arPathingStart.GetCell().pPtr->CanPathTo(arPathingEnd.GetCell())) {
                return FUN_14076ad80(
                    DAT_1458cd038, arPathingStart, arPathingEnd, &arspRequest.pPtr->teleportPath);
            }
        }
    }

    void* lockData = arspRequest.pPtr->pLockData;
   return FUN_14076aea0(
        DAT_1458cd038, arPathingStart, arPathingEnd, &arspRequest.pPtr->teleportPath,
        (BSPathingLockData*)lockData, (BSPathing::DOOR_LOCK_DISPOSITION)(arspRequest.pPtr->IsLocked() ? 1 : 2), true);
}
}   // namespace f4m_140288c30

// @f4 0x140288e00
namespace f4m_140288e00 {
class BSPathingLocation;

extern void FUN_1424891c0(BSPathingLocation*) throw();

class BSPathingLocation {
public:
    ~BSPathingLocation() { FUN_1424891c0(this); }

    float position[3];
    void* world;
    void* cell;
    void* navmesh;
    unsigned short triangle;
    unsigned char locationType;
    unsigned char flags;
};

template<unsigned N>
class BSTSmallArrayHeapAllocator {
public:
    unsigned capacityAndFlags;
    union {
        unsigned char local[N];
        void* heap;
    };
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

class BSVirtualPathingNode;
extern void FUN_1424fb570(BSVirtualPathingNode*, const BSPathingLocation&) throw();
class BSVirtualPathingNode {
    BSPathingLocation location;
    unsigned char nodeData[8];
public:
    explicit BSVirtualPathingNode(const BSPathingLocation& source) throw() {
        FUN_1424fb570(this, source);
    }
};

template<> template<>
// src: PC_PDB_2019 0x140288e00
void BSTArray<BSVirtualPathingNode, BSTSmallArrayHeapAllocator<112> >::ConstructItems<BSPathingLocation>(
    unsigned aiStartIndex, unsigned aiCount, BSPathingLocation aP0)
{
    void* storage = capacityAndFlags & 0x80000000u ? local : heap;
    BSVirtualPathingNode* next = static_cast<BSVirtualPathingNode*>(storage) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSVirtualPathingNode(aP0);
}
}   // namespace f4m_140288e00

// @f4 0x140288e70
namespace f4m_140288e70 {
struct Entry {
    uint64_t header;
    void* payload;
    void* handle;
};

struct Owner {
    uint32_t unk00;
    uint32_t count;
    uint32_t countMirrorA;
    uint32_t countMirrorB;
    uint8_t unk10[0x608];
    Entry* entries;
};

void FUN_140288e70(Owner* self, void (*destroy)(void*, void*), bool releaseStorage) {
    Entry* entries = self->entries;
    if (entries != nullptr) {
        uint32_t remaining = self->count;
        while (remaining != 0) {
            --remaining;
            if (entries->handle != nullptr) {
                destroy(entries, &entries->payload);
                entries->handle = nullptr;
            }
            ++entries;
        }
        if (releaseStorage) {
            self->count = 0;
            self->entries = nullptr;
        }
    } else {
        self->count = 0;
    }
    self->countMirrorA = self->count;
    self->countMirrorB = self->count;
}
}   // namespace f4m_140288e70

// @f4 0x140288f00
namespace f4m_140288f00 {
typedef void (*VisitFn)(void* key, void* val);

void FUN_140288f00(void* self, VisitFn fn, bool resetCount)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint8_t* entries = *reinterpret_cast<uint8_t**>(base + 0x618);
    if (entries != nullptr) {
        uint32_t cap = *reinterpret_cast<uint32_t*>(base + 4);
        while (cap != 0) {
            --cap;
            if (*reinterpret_cast<void**>(entries + 0x10) != nullptr) {
                fn(entries, entries + 8);
                *reinterpret_cast<void**>(entries + 0x10) = nullptr;
            }
            entries += 0x18;
        }
        if (resetCount) {
            *reinterpret_cast<uint32_t*>(base + 4) = 0;
            *reinterpret_cast<void**>(base + 0x618) = nullptr;
        }
    } else {
        *reinterpret_cast<uint32_t*>(base + 4) = 0;
    }
    uint32_t cap = *reinterpret_cast<uint32_t*>(base + 4);
    *reinterpret_cast<uint32_t*>(base + 8) = cap;
    *reinterpret_cast<uint32_t*>(base + 0xc) = cap;
}
}   // namespace f4m_140288f00

// @f4 0x140288f90
namespace f4m_140288f90 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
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

extern HashEntry* FUN_14028a250(HashTable* table, HashEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool FUN_140288f90(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = FUN_14028a250(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    FUN_141b107a0(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140288f90
