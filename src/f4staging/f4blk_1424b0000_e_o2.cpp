// src/f4staging/f4blk_1424b0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <cstdint>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1424be0d0
namespace f4m_1424be0d0 {
extern "C" void FUN_141b138c0(void* q, void* page);
extern "C" void FUN_141b13890(void* q);

struct RefObj_1424be0d0 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;
    uint32_t DecRef() {
        uint32_t r = (uint32_t)_InterlockedDecrement(&refCount);
        if (r == 0) ReleaseThis();
        return r;
    }
};
struct SmartPtr_1424be0d0 {
    RefObj_1424be0d0* ptr;
    ~SmartPtr_1424be0d0() {
        if (ptr) ptr->DecRef();
    }
};
struct Page_1424be0d0 { SmartPtr_1424be0d0 items[128]; Page_1424be0d0* next; };
struct ChunkQueue_1424be0d0 {
    uint64_t unk00; Page_1424be0d0* head; Page_1424be0d0** tailNext; Page_1424be0d0* tail;
    Page_1424be0d0* freeList; SmartPtr_1424be0d0* headPtr; SmartPtr_1424be0d0* curItem; uint32_t count;
    void PopFront() {
        Page_1424be0d0* next = head->next;
        if (head == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        FUN_141b138c0(this, head);
        head = next;
    }
    ~ChunkQueue_1424be0d0();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue_1424be0d0::~ChunkQueue_1424be0d0() {
    while (count != 0) { curItem->~SmartPtr_1424be0d0(); ++curItem; if (curItem >= &head->items[128]) PopFront(); --count; }
    while (head != NULL) { PopFront(); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page_1424be0d0* next = freeList->next; FUN_141b138c0(this, freeList); freeList = next; }
    FUN_141b13890(this);
}
}   // namespace f4m_1424be0d0

// @f4 0x1424be240
namespace f4m_1424be240 {
extern "C" {
void FUN_140747940(void* entry, void* val);
void FUN_141b0f450(void* a, void* b);
void FUN_141b0f2e0(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void FUN_1424be240(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 8)) {
                FUN_140747940(entries, entries + 2);
                *reinterpret_cast<void**>(entries + 8) = nullptr;
            }
            entries += 16;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_1424be240

// @f4 0x1424be300
namespace f4m_1424be300 {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Counts {
    uint32_t count;
    uint32_t field_08;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void FUN_1424c01e0(Entry* entry, Entry* source);
void FUN_141b0f450(void* heap, void* guard);
void FUN_141b0f2e0(void* heap, void* memory, bool flag);
extern char DAT_1438cc980;
extern int DAT_1438cce00;

// Releases every entry's resource, frees the entry block and clears the counts.
void FUN_1424be300(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    FUN_1424c01e0(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace f4m_1424be300

// @f4 0x1424be3c0
namespace f4m_1424be3c0 {
struct HashEntry
{
	uint32_t key;
	uint32_t value;
	HashEntry* next;
};

struct HashTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	HashEntry* sentinel;
	void* allocator;
	HashEntry* entries;
};

void FUN_1424c01f0(HashEntry* entry, uint32_t* value);
void FUN_141b14580(void* allocator, HashEntry* entries);

// Destroys every used entry, frees the entry block and resets the counts.
void FUN_1424be3c0(HashTable* table)
{
	HashEntry* entry = table->entries;
	if (entry)
	{
		uint32_t remaining = table->capacity;
		while (remaining)
		{
			--remaining;
			if (entry->next)
			{
				FUN_1424c01f0(entry, &entry->value);
				entry->next = NULL;
			}
			++entry;
		}
		FUN_141b14580(table->allocator, table->entries);
		table->capacity = 0;
		table->freeCount = 0;
		table->entries = NULL;
	}
	else
	{
		table->capacity = 0;
		table->freeCount = 0;
	}
	table->freeOffset = 0;
}
}   // namespace f4m_1424be3c0

// @f4 0x1424be460
namespace f4m_1424be460 {
// Atomically decrements the count and returns the new value.
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

inline void Free_1424be460(void* block)
{
    GetMemoryManager().Deallocate(block, false);
}

class RefCounted_1424be460
{
public:
    virtual ~RefCounted_1424be460();
    virtual void DeleteThis();      // 0x08

    volatile long refCount;         // 0x08
};

struct HashEntry_1424be460
{
    uint64_t key;                       // 0x00
    RefCounted_1424be460* value;        // 0x08
    HashEntry_1424be460* next;          // 0x10: null when the slot is empty
};

void FUN_1424c0200(HashEntry_1424be460* entry, RefCounted_1424be460** value);

struct HashTable_1424be460
{
    void FUN_1424be460();   // clear

    uint32_t pad00;
    uint32_t capacity;                  // 0x04
    uint32_t free;                      // 0x08
    uint32_t lastFree;                  // 0x0c
    HashEntry_1424be460* sentinel;      // 0x10
    uint64_t pad18;
    HashEntry_1424be460* entries;       // 0x20
};

void HashTable_1424be460::FUN_1424be460()
{
    if (entries)
    {
        HashEntry_1424be460* entry = entries;
        uint32_t count = capacity;
        while (count)
        {
            --count;
            if (entry->next)
            {
                FUN_1424c0200(entry, &entry->value);
                RefCounted_1424be460* value = entry->value;
                entry->next = 0;
                if (value && AtomicDecrement(&value->refCount) == 0)
                    value->DeleteThis();
            }
            ++entry;
        }
        Free_1424be460(entries);
        capacity = 0;
        free = 0;
        entries = 0;
        lastFree = 0;
    }
    else
    {
        capacity = 0;
        free = 0;
        lastFree = 0;
    }
}
}   // namespace f4m_1424be460

// @f4 0x1424be530
namespace f4m_1424be530 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct ScatterEntry;
void FUN_14074b430(ScatterEntry* entry, uint64_t* value);

struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* chain;

    void Clear()
    {
        if (chain)
        {
            FUN_14074b430(this, &value);
            chain = 0;
        }
    }
};

struct ScatterCounts
{
    uint32_t capacity;
    uint32_t freeCount;
};

struct ScatterTable
{
    uint32_t allocatorState;
    ScatterCounts counts;
    uint32_t freeHint;
    ScatterEntry* chainEnd;
    void* allocator;
    ScatterEntry* entries;

    void FUN_1424be530();
};

inline void ReleaseEntries(ScatterEntry* entries)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(&DAT_1438cc980, entries, false);
}

void ScatterTable::FUN_1424be530()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = counts.capacity;
        while (remaining)
        {
            --remaining;
            entry->Clear();
            ++entry;
        }
        ReleaseEntries(entries);
        counts.capacity = counts.freeCount = 0;
        entries = 0;
        freeHint = 0;
    }
    else
    {
        counts.capacity = counts.freeCount = 0;
        freeHint = 0;
    }
}
}   // namespace f4m_1424be530

// @f4 0x1424be780
namespace f4m_1424be780 {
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

    void FUN_1424be780();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_1424be780()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_1424be780

// @f4 0x1424be880
namespace f4m_1424be880 {
// BSPathingDoor  // src: PDB 1.10.155
struct BSPathingDoor
{
    virtual ~BSPathingDoor();
    virtual uint32_t GetType();
    virtual uint32_t GetNumericID();
};

// BSNavmeshClosedDoorInfo  // src: PDB 1.10.155
struct BSNavmeshClosedDoorInfo
{
    BSPathingDoor* spDoor;
    uint16_t iTriangleIndex;

    // BSNavmeshClosedDoorInfo::operator==  // src: PDB 1.10.155
    bool FUN_1424be880(const BSNavmeshClosedDoorInfo* arPortal) const;
};

bool BSNavmeshClosedDoorInfo::FUN_1424be880(const BSNavmeshClosedDoorInfo* arPortal) const
{
    return arPortal->spDoor->GetNumericID() == spDoor->GetNumericID() &&
           arPortal->iTriangleIndex == iTriangleIndex;
}
}   // namespace f4m_1424be880

// @f4 0x1424bea40
namespace f4m_1424bea40 {
static inline float AbsFloat(float x)
{
    return (x < 0.0f) ? -x : x;
}

struct AngleSinCos
{
    float fCos;
    float fSin;

    bool IsNotEqual(const AngleSinCos& aOther, float afTolerance = 0.01f) const
    {
        return AbsFloat(fCos - aOther.fCos) > afTolerance ||
               AbsFloat(fSin - aOther.fSin) > afTolerance;
    }

    AngleSinCos operator-(const AngleSinCos& aOther) const
    {
        AngleSinCos kResult;
        kResult.fCos = fCos * aOther.fCos + fSin * aOther.fSin;
        kResult.fSin = fSin * aOther.fCos - fCos * aOther.fSin;
        return kResult;
    }

    int GetQuadrant() const
    {
        int iQuad = 0;
        if (!(fSin >= 0.0f))
            iQuad = 3;
        if (!(fCos >= 0.0f))
            iQuad ^= 1;
        return iQuad;
    }

    bool operator>(const AngleSinCos& aOther) const
    {
        int iQuad1 = GetQuadrant();
        int iQuad2 = aOther.GetQuadrant();
        return (iQuad1 > iQuad2) ||
               (iQuad1 == iQuad2 &&
                (((iQuad1 == 0 || iQuad1 == 3) && fSin > aOther.fSin) ||
                 ((iQuad1 == 1 || iQuad1 == 2) && !(fSin >= aOther.fSin))));
    }
};

enum ANGLE_DIRECTION
{
    ANGLE_DIRECTION_CW = 0,
    ANGLE_DIRECTION_CCW = 1
};

struct SphereEdgeIntersection
{
    int iEdgeIndex;
    AngleSinCos Angle;
    AngleSinCos StartAngle;
    ANGLE_DIRECTION Dir;

    bool operator>(const SphereEdgeIntersection& aIntersection) const;
};

// src: PC_PDB_2019 0x1424bea40
bool SphereEdgeIntersection::operator>(const SphereEdgeIntersection& aIntersection) const
{
    if (!Angle.IsNotEqual(StartAngle))
        return Dir == ANGLE_DIRECTION_CCW;
    if (!aIntersection.Angle.IsNotEqual(StartAngle))
        return Dir == ANGLE_DIRECTION_CW;

    return (Angle - StartAngle) > (aIntersection.Angle - StartAngle);
}
}   // namespace f4m_1424bea40

// @f4 0x1424beb70
namespace f4m_1424beb70 {
struct Object_1424beb70;
struct Object2_1424beb70;
struct Object3_1424beb70;
struct Object4_1424beb70;

struct Object_1424beb70
{
    Object3_1424beb70* m0; // +0x0
    unsigned short m8; // +0x8
};

struct Object2_1424beb70
{
    Object4_1424beb70* m0; // +0x0
    unsigned short m8; // +0x8
};

struct Object3_1424beb70
{
    virtual void unk0();
    virtual void unk8();
    virtual int unk10(Object2_1424beb70*, Object_1424beb70*);
};

struct Object4_1424beb70
{
    virtual void unk0();
    virtual void unk8();
    virtual int unk10();
};


unsigned char FUN_1424beb70(void* apArg1, Object2_1424beb70* apArg2, Object_1424beb70* apArg3)
{
    Object4_1424beb70* value = apArg2->m0;
    int result = apArg3->m0->unk10(apArg2, apArg3);
    int result2 = value->unk10();
    unsigned char value4;
    if (result == result2 && apArg3->m8 == apArg2->m8)
    {
        value4 = 1;
    }
    else
    {
        value4 = 0;
    }
    return value4;
}
}   // namespace f4m_1424beb70

// @f4 0x1424bebd0
namespace f4m_1424bebd0 {
// Registers the value with the given owner.  src: reasoned name
void FUN_1424b7f90(void* owner, uint32_t value, uint8_t mode);

// Holder forwarding a value to its owner.  src: reasoned name
struct Forwarder {
    void* owner;        // +0
};

// Forwards the value to the owner's owner.  src: reasoned name
int32_t FUN_1424bebd0(Forwarder* self, uint32_t* value)
{
    void* owner = self->owner;
    uint32_t v = *value;
    FUN_1424b7f90(*(void**)owner, v, 1);
    return 1;
}
}   // namespace f4m_1424bebd0

// @f4 0x1424bec50
namespace f4m_1424bec50 {
namespace BSContainer { enum ForEachResult : uint32_t { kContinue = 1, kStop = 0, kOther = 1 }; }
class BSScrapArrayAllocator {
public:
    void* unk00;
    uint16_t* data;
    uint32_t capacity;
    uint32_t unk14;
};
struct OrphanVertexArray : BSScrapArrayAllocator {
    BSTArrayBase array;
    BSContainer::ForEachResult FUN_1424bec50(unsigned short ausIndex);
};

BSContainer::ForEachResult OrphanVertexArray::FUN_1424bec50(unsigned short ausIndex) {
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = array.AddUninitialized(functor, capacity, sizeof(uint16_t));
    switch (index) { case 0xFFFFFFFFu: break; default: goto after; }
    return BSContainer::kContinue;
after:
    uint16_t* slot = data + index;
    if (!slot) return BSContainer::kContinue;
    *slot = ausIndex;
    return BSContainer::kContinue;
}
}   // namespace f4m_1424bec50

// @f4 0x1424becc0
namespace f4m_1424becc0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424be460(void*, int);

void* FUN_1424becc0(void* apArg1, int apArg2)
{
    FUN_1424be460((char*)apArg1 + 8, apArg2);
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
}   // namespace f4m_1424becc0

// @f4 0x1424bed20
namespace f4m_1424bed20 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424bed20(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424bed20

// @f4 0x1424bed70
namespace f4m_1424bed70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424bed70(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424bed70

// @f4 0x1424bedc0
namespace f4m_1424bedc0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_1424bedc0(void** self, uint32_t flags) {
    self[2] = nullptr;
    void** ref = static_cast<void**>(self[1]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1424bedc0

// @f4 0x1424bee30
namespace f4m_1424bee30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_1424aca20(void*, int);

void* FUN_1424bee30(void* apArg1, int apArg2)
{
    FUN_1424aca20(apArg1, apArg2);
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
}   // namespace f4m_1424bee30

// @f4 0x1424bee90
namespace f4m_1424bee90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_1424bee90(void* apArg1, unsigned char apArg2)
{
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
}   // namespace f4m_1424bee90

// @f4 0x1424beee0
namespace f4m_1424beee0 {
// BSTArray<ushort, BSTArrayHeapAllocator>
struct UshortArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(uint16_t&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t UshortArray::Add(uint16_t&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(uint16_t));
    new (&static_cast<uint16_t*>(data)[index]) uint16_t(static_cast<uint16_t&&>(item));
    return index;
}
}   // namespace f4m_1424beee0

// @f4 0x1424bef40
namespace f4m_1424bef40 {
struct IndexArray
{
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;

    uint32_t FUN_1424bef40(const uint32_t& value);
};

uint32_t IndexArray::FUN_1424bef40(const uint32_t& value)
{
    const uint32_t capacity = storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&storage);
    const uint32_t index = count.AddUninitialized(functor, capacity, sizeof(uint32_t));
    if (index != uint32_t(-1)) {
        uint32_t* slot = static_cast<uint32_t*>(storage.data) + index;
        if (slot) {
            *slot = value;
        }
    }
    return index;
}
}   // namespace f4m_1424bef40

// @f4 0x1424befa0
namespace f4m_1424befa0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    uint32_t FUN_1424befa0();
};

// Makes room for one more item; returns its index.
uint32_t Array::FUN_1424befa0()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 12);
}
}   // namespace f4m_1424befa0

// @f4 0x1424befe0
namespace f4m_1424befe0 {
struct SourceObject
{
    void* unknown000;
};

struct TargetObject
{
    uint8_t unknown000[0x38];
    uint32_t unknown038;
};

struct ResultObject
{
    void* unknown000;
};

struct RefCounted
{
    uint8_t unknown000[8];
    long refCount;
};

extern "C" long _InterlockedIncrement(long* addend);

extern "C" ResultObject* FUN_1424c1110();

uint32_t FUN_1424befe0(TargetObject* object, SourceObject* source)
{
    ResultObject* result = FUN_1424c1110();
    if (result != NULL)
    {
        result->unknown000 = source->unknown000;
        RefCounted* value = (RefCounted*)source->unknown000;
        if (value != NULL)
            _InterlockedIncrement(&value->refCount);
        result->unknown000 = value;
    }
    return object->unknown038 - 1;
}
}   // namespace f4m_1424befe0
