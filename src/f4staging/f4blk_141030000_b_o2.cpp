// src/f4staging/f4blk_141030000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <new>
#include "BSTArray.h"
#include <float.h>
#include <intrin.h>
#include <stdint.h>
#include "BSScrapArray.h"

// @f4 0x14103b050
namespace f4m_14103b050 {
struct TupleEntry
{
    uint32_t first;   // 00
    uint32_t second;  // 04
    float third;      // 08
};

struct TupleBlock
{
    TupleEntry items[128];  // 000
    TupleBlock* next;       // 600
};

class BSTObjectArenaScrapAlloc
{
public:
    void FUN_141b138c0(TupleBlock* block);

    void* heap;  // 00
};

struct TupleArena
{
    BSTObjectArenaScrapAlloc allocator;  // 00
    TupleBlock* head;                    // 08
    TupleBlock** tailLink;               // 10
    TupleBlock* tail;                    // 18
    TupleBlock* freeBlocks;              // 20
    TupleEntry* writePos;                // 28
    TupleEntry* readPos;                 // 30
    int32_t count;                       // 38

    void FUN_14103b050(bool freeMemory);
};

// Drops the front entry; a block that runs empty is freed or kept for reuse.
void TupleArena::FUN_14103b050(bool freeMemory)
{
    ++readPos;
    if (readPos >= head->items + 128)
    {
        TupleBlock* next = head->next;
        if (head == tail)
        {
            tailLink = &head;
            writePos = 0;
            readPos = 0;
            tail = 0;
        }
        else
            readPos = next->items;
        if (freeMemory)
            allocator.FUN_141b138c0(head);
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_14103b050

// @f4 0x14103b0e0
namespace f4m_14103b0e0 {
// The page allocator of an object arena: pages from the scrap heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaScrapAlloc {
public:
    // BSTObjectArenaScrapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void FUN_141b138c0(void* block);

    void* heap;  // src: reasoned (8 bytes before the arena's fields)
};

// A stand-in for BSTTuple<Actor*,CombatMember*> (16 bytes, read from the page size).  src: reasoned
struct BSTTupleActorCombatMemberItem {
    uint8_t bytes[0x10];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void ClearFront(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Drops the front item (it needs no destructor); past the end of the first page, removes that page (RemoveHeadPage,
// with the page's link address kept).  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<BSTTupleActorCombatMemberItem, BSTObjectArenaScrapAlloc, 32>::ClearFront(bool freePage)
{
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<BSTTupleActorCombatMemberItem*>(link)) {
        Page* next = *link;
        if (page == last) {
            tail = &head;
            back = 0;
            front = 0;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePage) {
            FUN_141b138c0(page);
            head = next;
        } else {
            *link = freePages;
            freePages = head;
            head = next;
        }
    }
    --size;
}
}   // namespace f4m_14103b0e0

// @f4 0x14103b180
namespace f4m_14103b180 {
struct CombatSearchDoor
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned short unk08;
    bool unk0a;

    CombatSearchDoor() : unk00(0), unk04(0), unk08(0), unk0a(false) {}
};

struct SearchDoorArrayData
{
    CombatSearchDoor* items;     // 0x00
};

// Builds new entries in place; called by BSTArray<CombatSearchDoor>::SetSize when the array grows.
void FUN_14103b180(SearchDoorArrayData* doors, unsigned int first, unsigned int count)
{
    CombatSearchDoor* door = doors->items + first;
    for (unsigned int i = 0; i < count; ++i, ++door)
        new (door) CombatSearchDoor();
}
}   // namespace f4m_14103b180

// @f4 0x14103b1f0
namespace f4m_14103b1f0 {
struct Item
{
    uint32_t unknown000;
    uint8_t unknown004[0x8];
    uint32_t unknown00c;
    uint64_t unknown010;
};

struct ItemPointer
{
    Item* items;
};

void FUN_14103b1f0(ItemPointer* object, uint32_t index, uint32_t count)
{
    Item* item = &object->items[index];
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            if (item != nullptr)
            {
                item->unknown000 = 0;
                item->unknown00c = 0;
                item->unknown010 = 0;
            }
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace f4m_14103b1f0

// @f4 0x14103b220
namespace f4m_14103b220 {
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

extern const NiPoint3 DAT_145c08da0;

class TESWorldSpace;
struct CombatPosition {
    NiPoint3 position;
    TESWorldSpace* worldSpace;
    CombatPosition() : position(DAT_145c08da0), worldSpace(nullptr) {}
};

class CombatSearchLocation {
    CombatPosition location;
    unsigned flags;
    float radius;
    float score;
    float distance;
    unsigned searchIndex;
public:
    CombatSearchLocation() :
        flags(0), score(-FLT_MAX), searchIndex(0) {}
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

template <>
// src: PC_PDB_2019 0x14103b220
void BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    CombatSearchLocation* next = static_cast<CombatSearchLocation*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CombatSearchLocation;
}
}   // namespace f4m_14103b220

// @f4 0x14103b280
namespace f4m_14103b280 {
class TESForm;
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};
extern const NiPoint3 DAT_145c08da0;
struct BGSWorldLocation {
    NiPoint3 Point;
    TESForm* pSpace;
    BGSWorldLocation() : Point(DAT_145c08da0), pSpace(0) {}
};
struct AITimeStamp {
    float fTimeStamp;
    AITimeStamp() : fTimeStamp(-FLT_MAX) {}
};
struct DetectionLevels {
    short sVisualLevel, sSoundLevel;
    DetectionLevels() : sVisualLevel(-1000), sSoundLevel(-1000) {}
};
struct CombatActor {
    unsigned hActor;
    float fWeightedDPS, fCombatStrength;
    int Flags;
    CombatActor() : hActor(0), Flags(0) {}
};
class CombatTarget : public CombatActor {
    DetectionLevels DetectionLevel;
    float fStealthPoints;
    BGSWorldLocation LastKnownLocation, LastDetectedLocation, LastSeenLocation;
    BGSWorldLocation LastVisibleLocation, LastAttackLocation, LastDetectedEventLocation;
    AITimeStamp fLastSeenTimeStamp, fLastDetectedTimeStamp, fLastKnownTimeStamp;
    AITimeStamp fLastAttackTimeStamp, fLastDetectedEventTimeStamp, fSuspectedTimeStamp, fLostTimeStamp;
    unsigned hDetectingMember;
    unsigned short usAttackerCount;
public:
    CombatTarget() : hDetectingMember(0) {}
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount);
};

// src: PC_PDB_2019 0x14103b280
template <> void BSTArray<CombatTarget, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount) {
    CombatTarget* next = static_cast<CombatTarget*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) CombatTarget;
}
}   // namespace f4m_14103b280

// @f4 0x14103b420
namespace f4m_14103b420 {
struct FUN_14103b420_Pair
{
    uint32_t id;     // 0x00
    void*    object; // 0x08
};

// Reasoned: constructs a pair in place (the storage may be NULL).
void FUN_14103b420(FUN_14103b420_Pair* pair, void* object, const uint32_t& id)
{
    if (pair)
    {
        new (&pair->id) uint32_t(id);
        pair->object = object;
    }
}
}   // namespace f4m_14103b420

// @f4 0x14103b430
namespace f4m_14103b430 {
class MemoryManager {
public:
    void FUN_141b0f2e0(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void FUN_141b0f450(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class CombatCluster;

class CombatObjectBase;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
CombatObjectBase* FUN_1410387a0(void* memory);  // CombatCluster's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<CombatCluster, CombatObjectBase>'s vtable, shared by the factory classes built on it). Makes a new CombatCluster on the
// engine heap for this creator.
CombatObjectBase* Create(BSTDerivedCreator<CombatCluster, CombatObjectBase>* creator)
{
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = FUN_141b0efd0(&DAT_1438cc980, 0xa0, 0, false);
    if (memory) {
        return FUN_1410387a0(memory);
    }
    return 0;
}
}   // namespace f4m_14103b430

// @f4 0x14103b480
namespace f4m_14103b480 {
struct TableSentinel;
// The marker that ends every chain of an empty table.
extern const TableSentinel DAT_1437b84a4;

// A set of actor handles, laid out as the engine's scatter table.  src: modding community (field names)
struct ActorHandleSet {
    ActorHandleSet(const ActorHandleSet& other) throw() : capacity(0), free(0), good(0), sentinel(&DAT_1437b84a4), entries(0)
    {
        other.FUN_141034140(this);
    }

    void FUN_141034140(ActorHandleSet* destination) const throw();

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    const TableSentinel* sentinel;
    uint64_t unk20;
    void* entries;
};

struct CombatBlackboardSetMember {
    void FUN_14103b480(void* storage, const ActorHandleSet& value);
};

// Builds a copy of the value in the given storage; null storage is ignored.
void CombatBlackboardSetMember::FUN_14103b480(void* storage, const ActorHandleSet& value)
{
    new (storage) ActorHandleSet(value);
}
}   // namespace f4m_14103b480

// @f4 0x14103b4b0
namespace f4m_14103b4b0 {
extern char DAT_1437b84a4[];
struct StringSlot_14103b4b0 { char pad[0xc]; uint32_t a, b, c; const char* str; uint64_t pad2; void* d; };
void ConstructStringSlot_14103b4b0(void* self, StringSlot_14103b4b0* p) { if (p) { p->a = 0; p->b = 0; p->c = 0; p->str = DAT_1437b84a4; p->d = 0; } }
}   // namespace f4m_14103b4b0

// @f4 0x14103b4d0
namespace f4m_14103b4d0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_14103b4d0(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14103b4d0

// @f4 0x14103b510
#pragma push_macro("CombatObjectBase_DESTRUCTOR_DECLARED")
namespace f4m_14103b510 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef CombatObjectBase_DESTRUCTOR_DECLARED
#define CombatObjectBase_DESTRUCTOR_DECLARED
class CombatObjectBase {
public:
    virtual ~CombatObjectBase();
};
#endif

void FUN_14103b510(void*, CombatObjectBase* product)
{
    delete product;
}
}   // namespace f4m_14103b510
#pragma pop_macro("CombatObjectBase_DESTRUCTOR_DECLARED")

// @f4 0x14103b530
namespace f4m_14103b530 {
void FUN_141039450(void* object);

// src: reasoned — tail call on a sub-object at offset 8
void FUN_14103b530(void* self, void* object)
{
    FUN_141039450((char*)object + 8);
}
}   // namespace f4m_14103b530

// @f4 0x14103b540
namespace f4m_14103b540 {
struct Self14103b540 {
    void* f000;
    void* value;
};

// src: reasoned - field accessor at offset 0x8
void FUN_14103b540(Self14103b540* self)
{
    self->value = nullptr;
}
}   // namespace f4m_14103b540

// @f4 0x14103b550
namespace f4m_14103b550 {
// Does nothing (an empty override or callback).
void FUN_14103b550()
{
}
}   // namespace f4m_14103b550

// @f4 0x14103b560
namespace f4m_14103b560 {
// Does nothing (an empty override or callback).
void FUN_14103b560()
{
}
}   // namespace f4m_14103b560

// @f4 0x14103b570
namespace f4m_14103b570 {
// Does nothing (an empty override or callback).
void FUN_14103b570()
{
}
}   // namespace f4m_14103b570

// @f4 0x14103b580
namespace f4m_14103b580 {
// Does nothing (an empty override or callback).
void FUN_14103b580()
{
}
}   // namespace f4m_14103b580

// @f4 0x14103b590
namespace f4m_14103b590 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void FUN_14103b590(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_14103b590

// @f4 0x14103b5e0
namespace f4m_14103b5e0 {
class CombatCluster {
public:
    virtual ~CombatCluster();
    virtual void DeleteThis();
    long refCount;
};

class CombatMember {
public:
    ~CombatMember() {
        CombatCluster* cluster = pCluster;
        if (cluster && _InterlockedDecrement(&cluster->refCount) == 0)
            cluster->DeleteThis();
    }
private:
    unsigned actorHandle;
    int iGroupStrategyAssignment;
    float fDamagePerSecond;
    float fCombatStrength;
    CombatCluster* pCluster;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x14103b5e0
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount) {
    T* next = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        next->~T();
}

template void BSTArray<CombatMember, BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace f4m_14103b5e0

// @f4 0x14103b7a0
namespace f4m_14103b7a0 {
extern void FUN_141b107a0(uint32_t* outHash, uint32_t key, uint32_t seed);

bool FUN_14103b7a0(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x0);
    }
    return ok;
}
}   // namespace f4m_14103b7a0

// @f4 0x14103b880
namespace f4m_14103b880 {
extern uint32_t DAT_145ad7724;
extern const char DAT_142d5bbc8[];
extern uint32_t DAT_145ad7720;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_14103b880()
{
    if ((DAT_145ad7724 & 1) == 0) {
        DAT_145ad7724 |= 1;
        DAT_145ad7720 = FUN_14108a550(DAT_142d5bbc8);
    }
    return DAT_145ad7720;
}
}   // namespace f4m_14103b880

// @f4 0x14103b950
namespace f4m_14103b950 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_14103b950 { uint32_t key; Entry_14103b950* next; };

struct Table_14103b950 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_14103b950* sentinel;
    uint8_t pad18[0x8];
    Entry_14103b950* entries;

    __forceinline Entry_14103b950* find(const uint32_t& key)
    {
        uint32_t hash;
        FUN_141b107a0(&hash, key, 0);
        Entry_14103b950* result = 0;
        if (entries) {
            Entry_14103b950* e = &entries[hash & (capacity - 1)];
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

struct Owner_14103b950 {
    uint8_t pad0[0x8];
    Table_14103b950 table;
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains_14103b950(Owner_14103b950* table, const uint32_t& key)
{
    return table->table.find(key) ? true : false;
}
}   // namespace f4m_14103b950

// @f4 0x14103b9e0
namespace f4m_14103b9e0 {
struct HashEntry_14103b9e0
{
    uint64_t value;     // 00
    HashEntry_14103b9e0* next;    // 08
};

struct HashTable_14103b9e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_14103b9e0* FUN_14103b9e0(HashTable_14103b9e0* table, HashEntry_14103b9e0* entries)
{
    HashEntry_14103b9e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_14103b9e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_14103b9e0

// @f4 0x14103ba30
namespace f4m_14103ba30 {
// Returns the fixed value 0x30; what the value means is not known yet.
int FUN_14103ba30()
{
    return 0x30;
}
}   // namespace f4m_14103ba30

// @f4 0x14103ba40
namespace f4m_14103ba40 {
// FUN_14103ba40: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_14103ba40 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_14103ba40(const Entry_14103ba40* a_it, const Entry_14103ba40* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_14103ba40* FUN_14103ba40(Entry_14103ba40* a_begin, Entry_14103ba40* a_end)
{
    while (IsEmpty_14103ba40(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_14103ba40

// @f4 0x14103ba60
namespace f4m_14103ba60 {
struct Self14103ba60 {
    void* f000; void* f008; void* f010; void* f018; void* f020; void* f028; void* f030;
    float value;
};

// src: reasoned - float accessor at offset 0x38
float FUN_14103ba60(Self14103ba60* self)
{
    return self->value;
}
}   // namespace f4m_14103ba60

// @f4 0x14103ba70
namespace f4m_14103ba70 {
extern "C" uint64_t FUN_14103ba70(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14103ba70

// @f4 0x14103ba90
namespace f4m_14103ba90 {
extern "C" uint64_t FUN_14103ba90(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_14103ba90

// @f4 0x14103bab0
namespace f4m_14103bab0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_14103bab0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_14103bab0

// @f4 0x14103bac0
namespace f4m_14103bac0 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14103bac0(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14103bac0(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 32);
}
}   // namespace f4m_14103bac0

// @f4 0x14103bb00
namespace f4m_14103bb00 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void FUN_14103bb00(uint32_t count);
};

void FUN_141b10d50(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::FUN_14103bb00(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    FUN_141b10d50(&base, functor, count, 24);
}
}   // namespace f4m_14103bb00

// @f4 0x14103bb60
namespace f4m_14103bb60 {
// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>::Insert  // src: PDB 1.10.155

class Actor;

// BSTTuple<Actor *,float>  // src: PDB 1.10.155
struct BSTTupleActorFloat
{
    Actor* First;
    float Second;
};

struct ScrapHeap;

extern const unsigned char DAT_142c49db8[];  // BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vftable  // src: PDB 1.10.155

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator>  // src: PDB 1.10.155
struct ScrapAllocatorFunctor
{
    const unsigned char* vftable;
    BSScrapArrayAllocator* pAllocator;

    ScrapAllocatorFunctor(BSScrapArrayAllocator* allocator) : pAllocator(allocator), vftable(DAT_142c49db8) {}
};

// BSTArray<BSTTuple<Actor *,float>,BSScrapArrayAllocator>  // src: PDB 1.10.155
struct BSTTupleActorFloatArray : BSScrapArrayAllocator, BSTArrayBase
{
    bool FUN_14103bb60(unsigned int aiIndex, const BSTTupleActorFloat& aValue);
};

extern "C" bool FUN_141b10e10(BSTArrayBase* apBase, BSTArrayBase::IAllocatorFunctor& arFunctor,
                              void* pBuffer, unsigned int uiAllocSize, unsigned int aiIndex,
                              unsigned int uiElementSize);

bool BSTTupleActorFloatArray::FUN_14103bb60(unsigned int aiIndex, const BSTTupleActorFloat& aValue)
{
    unsigned int uiAllocSize = this->capacity;
    void* pBuffer = this->data;
    ScrapAllocatorFunctor arFunctor(this);
    bool result = FUN_141b10e10(this, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&arFunctor),
                                pBuffer, uiAllocSize, aiIndex, 0x10u);
    if (result)
    {
        BSTTupleActorFloat* slot = (BSTTupleActorFloat*)this->data + aiIndex;
        if (slot != nullptr)
        {
            slot->First = aValue.First;
            slot->Second = aValue.Second;
        }
    }
    return result;
}
}   // namespace f4m_14103bb60

// @f4 0x14103bbe0
namespace f4m_14103bbe0 {
uint32_t FUN_141b10e10(char*, void*, char*, uint32_t, uint32_t, uint32_t);
extern char DAT_142c49db8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t FUN_14103bbe0(char* arg0, uint32_t arg1)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    out1.f8 = arg0;
    out1.f0 = DAT_142c49db8;
    uint32_t result3 = FUN_141b10e10((arg0 + 0x18), &out1, value2, value1, arg1, 0x10);
    return result3;
}
}   // namespace f4m_14103bbe0

// @f4 0x14103bc20
namespace f4m_14103bc20 {
void FUN_141037120(void *first, void *second);

void FUN_14103bc20(void *, void *first, void *second) {
  FUN_141037120(first, second);
}
}   // namespace f4m_14103bc20

// @f4 0x14103bc30
namespace f4m_14103bc30 {
struct CombatBlackboardActorSet;

struct CombatBlackboardSetMember {
	void* vtable;
	CombatBlackboardActorSet* set;
};

extern void FUN_141036540(void* set, void* handleRef);

// Forwards the handle to the other member's actor set.
void FUN_14103bc30(CombatBlackboardSetMember* self, uint64_t value, CombatBlackboardSetMember* other)
{
	uint64_t handle = value;
	uint64_t* valuePtr = &handle;
	FUN_141036540(&other->set, &valuePtr);
}
}   // namespace f4m_14103bc30

// @f4 0x14103bc60
namespace f4m_14103bc60 {
struct CombatMember;  // CombatMember

// BSTArray<CombatMember, BSTArrayHeapAllocator>
struct CombatMemberArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatMemberArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 24  /* sizeof(CombatMember) */);
}
}   // namespace f4m_14103bc60

// @f4 0x14103bc90
namespace f4m_14103bc90 {
struct CombatSearchLocation;  // CombatSearchLocation

// BSTArray<CombatSearchLocation, BSTArrayHeapAllocator>
struct CombatSearchLocationArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatSearchLocationArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 48  /* sizeof(CombatSearchLocation) */);
}
}   // namespace f4m_14103bc90

// @f4 0x14103bcc0
namespace f4m_14103bcc0 {
struct CombatTarget;  // CombatTarget

// BSTArray<CombatTarget, BSTArrayHeapAllocator>
struct CombatTargetArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void CombatTargetArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 208  /* sizeof(CombatTarget) */);
}
}   // namespace f4m_14103bcc0

// @f4 0x14103bcf0
namespace f4m_14103bcf0 {
// Does nothing (an empty override or callback).
void FUN_14103bcf0()
{
}
}   // namespace f4m_14103bcf0

// @f4 0x14103bd00
namespace f4m_14103bd00 {
// FUN_14103bd00: returns address 0x600 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_14103bd00(void* self) { return (char*)self + 0x600; }
}   // namespace f4m_14103bd00

// @f4 0x14103bd10
namespace f4m_14103bd10 {
void* FUN_14103bd10(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_14103bd10

// @f4 0x14103bd20
namespace f4m_14103bd20 {
// FUN_14103bd20: returns address 0x600 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* FUN_14103bd20(void* self) { return (char*)self + 0x600; }
}   // namespace f4m_14103bd20

// @f4 0x14103bd30
namespace f4m_14103bd30 {
void* FUN_14103bd30(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_14103bd30
