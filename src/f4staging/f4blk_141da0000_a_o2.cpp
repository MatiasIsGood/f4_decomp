// src/f4staging/f4blk_141da0000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "BSTArray.h"
#include "BSFixedString.h"
#include "MemoryManager.h"

// @f4 0x141daa010
namespace f4m_141daa010 {
extern "C" void FUN_141b114b0(void* self);
extern "C" void FUN_141b10fc0(void* self);
extern "C" void FUN_141daa5c0(void* self, uint8_t flag);

struct Cls_141daa010 {
    uint8_t unk00[8];
    void* unk08;
    uint8_t unk10[0x20];
    void* unk30;
    uint32_t unk38;
};

struct Sub_141daa010 {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
    uint8_t unk18[8];
    uint32_t unk20;
};

extern "C" void FUN_141daa010(Cls_141daa010* self, uint8_t flag)
{
    Sub_141daa010* rdi = static_cast<Sub_141daa010*>(self->unk30);
    if (rdi->unk10 != nullptr) {
        FUN_141b114b0(&rdi->unk08);
        rdi->unk20 = 0;
    }
    FUN_141b10fc0(&rdi->unk20);
    void* rax = static_cast<uint8_t*>(self->unk08) + 0x500;
    self->unk30 = static_cast<uint8_t*>(self->unk30) + 0x28;
    if (self->unk30 < rax) {
        --self->unk38;
        return;
    }
    FUN_141daa5c0(self, flag);
    --self->unk38;
}
}   // namespace f4m_141daa010

// @f4 0x141daa0c0
namespace f4m_141daa0c0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct hkRefPtr_141daa0c0 {
    // Takes a reference.
    hkRefPtr_141daa0c0(const hkRefPtr_141daa0c0& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object paired with a second pointer.  src: reasoned
struct hkRefPtrPair_141daa0c0 {
    // Copies the reference, keeps the pointer.
    hkRefPtrPair_141daa0c0(void* second, const hkRefPtr_141daa0c0& first) : first(first), second(second) {}
    hkRefPtr_141daa0c0 first;
    void* second;
};

// src: reasoned name (constructs a pair in place)
void ConstructHavokReferencePair_141daa0c0(void* where, void* second, const hkRefPtr_141daa0c0& first)
{
    new (where) hkRefPtrPair_141daa0c0(second, first);
}
}   // namespace f4m_141daa0c0

// @f4 0x141daa110
namespace f4m_141daa110 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_141daa110(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_141daa110

// @f4 0x141daa170
namespace f4m_141daa170 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray_141daa170 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_141daa170(hkRefPtrArray_141daa170* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_141daa170

// @f4 0x141daa1f0
namespace f4m_141daa1f0 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void unk10();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray_141daa1f0 {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences_141daa1f0(hkRefPtrArray_141daa1f0* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}
}   // namespace f4m_141daa1f0

// @f4 0x141daa2e0
namespace f4m_141daa2e0 {
struct HashEntry_141daa2e0
{
    uint64_t value;     // 00
    HashEntry_141daa2e0* next;    // 08
};

struct HashTable_141daa2e0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_141daa2e0* FUN_141daa2e0(HashTable_141daa2e0* table, HashEntry_141daa2e0* entries)
{
    HashEntry_141daa2e0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_141daa2e0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_141daa2e0

// @f4 0x141daa330
namespace f4m_141daa330 {
// FUN_141daa330: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_141daa330 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_141daa330(const Entry_141daa330* a_it, const Entry_141daa330* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_141daa330* FUN_141daa330(Entry_141daa330* a_begin, Entry_141daa330* a_end)
{
    while (IsEmpty_141daa330(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_141daa330

// @f4 0x141daa350
namespace f4m_141daa350 {
struct NiRTTI;
extern const NiRTTI DAT_146544210;

class BSClothExtraData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSClothExtraData::GetRTTI() const
{
    return &DAT_146544210;
}
}   // namespace f4m_141daa350

// @f4 0x141daa360
namespace f4m_141daa360 {
void FUN_141b10830(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t FUN_141daa360(void* unused, const uint64_t* value)
{
    uint32_t hash;
    FUN_141b10830(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_141daa360

// @f4 0x141daa3d0
namespace f4m_141daa3d0 {
// Does nothing (an empty override or callback).
void FUN_141daa3d0()
{
}
}   // namespace f4m_141daa3d0

// @f4 0x141daa3e0
namespace f4m_141daa3e0 {
void* FUN_141daa3e0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_141daa3e0

// @f4 0x141daa3f0
namespace f4m_141daa3f0 {
void* FUN_141daa3f0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_141daa3f0

// @f4 0x141daa400
namespace f4m_141daa400 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
};
int FUN_141daa400(const UnknownRecord* record)
{
    return record->unk08;
}
}   // namespace f4m_141daa400

// @f4 0x141daa410
namespace f4m_141daa410 {
bool FUN_141daa410(const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x38) == 0;
}
}   // namespace f4m_141daa410

// @f4 0x141daa420
namespace f4m_141daa420 {
void* FUN_141daa420(void* value)
{
    return value;
}
}   // namespace f4m_141daa420

// @f4 0x141daa430
namespace f4m_141daa430 {
void* FUN_141daa430(void* value)
{
    return value;
}
}   // namespace f4m_141daa430

// @f4 0x141daa440
namespace f4m_141daa440 {
// Returns its argument unchanged.
void* FUN_141daa440(void* object)
{
    return object;
}
}   // namespace f4m_141daa440

// @f4 0x141daa450
namespace f4m_141daa450 {
// mov eax, dword ptr [rip -> DAT_146542c38]. // src: reasoned name

extern "C" { extern int DAT_146542c38; }

int FUN_141daa450(void)
{
    return DAT_146542c38;
}
}   // namespace f4m_141daa450

// @f4 0x141daa460
namespace f4m_141daa460 {
// mov rax, qword ptr [rcx + 0x30]. // src: reasoned name

void* FUN_141daa460(void* self, void* a2)
{
    return *(void**)((char*)self + 0x30);
}
}   // namespace f4m_141daa460

// @f4 0x141daa470
namespace f4m_141daa470 {
extern char DAT_1438537d8;

char *FUN_141daa470() { return &DAT_1438537d8; }
}   // namespace f4m_141daa470

// @f4 0x141daa480
namespace f4m_141daa480 {
void* FUN_141daa480(void* value)
{
    return value;
}
}   // namespace f4m_141daa480

// @f4 0x141daa490
namespace f4m_141daa490 {
void* FUN_141daa490(void* value)
{
    return value;
}
}   // namespace f4m_141daa490

// @f4 0x141daa4a0
namespace f4m_141daa4a0 {
void* FUN_141daa4a0(void* value)
{
    return value;
}
}   // namespace f4m_141daa4a0

// @f4 0x141daa4b0
namespace f4m_141daa4b0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b10830(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_141daa4b0
{
    unsigned __int64 key;
    Entry_FUN_141daa4b0* next;
};

struct Table_FUN_141daa4b0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_141daa4b0* entries;
};

void FUN_141daa680(Table_FUN_141daa4b0* table, Entry_FUN_141daa4b0* entries, unsigned int hash, Entry_FUN_141daa4b0* source);

void FUN_141daa4b0(Table_FUN_141daa4b0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_141daa4b0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_141daa4b0* entries = (Entry_FUN_141daa4b0*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_141daa4b0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_141daa4b0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b10830(&hash, e->key, 0);
                FUN_141daa680(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_141daa4b0

// @f4 0x141daa5c0
namespace f4m_141daa5c0 {
// Scrap-arena page. The link / cell pointer sits at offset 0x500.
struct ClothArenaPage
{
    char reserved[0x500];
    union
    {
        char* cBuffer;
        ClothArenaPage* pNext;
    };
};

// Object arena state.
struct ClothObjectArena
{
    char reserved0[8];
    ClothArenaPage* pHead;
    ClothArenaPage** ppTail;
    ClothArenaPage* pCurr;
    ClothArenaPage* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
};

extern "C" void FUN_141b138c0(ClothObjectArena* arena, ClothArenaPage* page);

// BSTObjectArena<BSClothUtils::BSInstantiationUtil::Mesh, BSTObjectArenaScrapAlloc, 32>::RemoveHeadPage  // src: PDB 1.10.155
void FUN_141daa5c0(ClothObjectArena* arena, bool abFreeMemory)
{
    ClothArenaPage** headSlot = &arena->pHead;
    ClothArenaPage* head = arena->pHead;
    char* cell = head->cBuffer;

    if (head == arena->pCurr)
    {
        arena->ppTail = headSlot;
        arena->pCurrAddPos = nullptr;
        arena->pCurrHeadPos = nullptr;
        arena->pCurr = nullptr;
    }
    else
    {
        arena->pCurrHeadPos = cell;
    }

    if (abFreeMemory)
    {
        FUN_141b138c0(arena, head);
        *headSlot = reinterpret_cast<ClothArenaPage*>(cell);
    }
    else
    {
        head->pNext = arena->pAvail;
        ClothArenaPage* previousHead = *headSlot;
        *headSlot = reinterpret_cast<ClothArenaPage*>(cell);
        arena->pAvail = previousHead;
    }
}
}   // namespace f4m_141daa5c0

// @f4 0x141daa640
namespace f4m_141daa640 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141daa640(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_141daa640(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_141daa640

// @f4 0x141daa680
namespace f4m_141daa680 {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool FUN_141daa680(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    FUN_141b10830(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_141daa680

// @f4 0x141daa820
namespace f4m_141daa820 {
struct HashMap_141daa820
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
bool FUN_141da8970(HashMap_141daa820* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void FUN_141daa4b0(HashMap_141daa820* map);

void FUN_141daa820(HashMap_141daa820* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    FUN_141b10830(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!FUN_141da8970(map, map->entries, keyHash, key, value, &result))
        FUN_141daa4b0(map);
}
}   // namespace f4m_141daa820

// @f4 0x141daa8c0
namespace f4m_141daa8c0 {
extern "C" {
bool FUN_141b10ff0(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11070(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b112d0(void* alloc, uint32_t count, uint32_t itemSize);
bool FUN_141b11360(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool FUN_141b119a0(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool FUN_141b11a60(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void FUN_141b11be0(void* alloc);
void FUN_141b10fc0(void* base);
void FUN_140021bd0(void* ptr);
}

extern "C" void FUN_141daa170(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc_141daa8c0 : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return FUN_141b10ff0(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return FUN_141b11070(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct hkRefObj_141daa8c0 {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem_141daa8c0 {
    hkRefObj_141daa8c0* ptr;
    Elem_141daa8c0() : ptr(0) {}
    ~Elem_141daa8c0() {
        if (ptr) {
            ptr->removeReference();
        }
        ptr = 0;
    }
};

class BSTArraySetSize_141daa8c0 : public HeapAlloc_141daa8c0, public BSTArrayBase {
public:

    void ConstructDefaultItemsInline(uint32_t startIndex, uint32_t count) {
        Elem_141daa8c0* p = static_cast<Elem_141daa8c0*>(GetData()) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_141daa8c0();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141daa8c0
bool BSTArraySetSize_141daa8c0::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            Elem_141daa8c0* p = static_cast<Elem_141daa8c0*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_141daa8c0();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_141daa8c0));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_141daa8c0));
        }
        if (ok) {
            ConstructDefaultItemsInline(size, newSize - size);
        }
    } else if (newSize < size) {
        FUN_141daa170(this, newSize, size - newSize);
    } else {
        ConstructDefaultItemsInline(size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_141daa8c0

// @f4 0x141daab80
namespace f4m_141daab80 {
struct StreamBlock
{
    uint8_t bytes[256];
    const uint8_t* continuation;
};

struct StreamSource;
struct StreamCursor
{
    const uint8_t* position;
    StreamSource* source;

    StreamCursor(const uint8_t* cursor, StreamSource* owner)
        : position(cursor), source(owner)
    {
    }

    StreamCursor(const StreamCursor& other)
        : position(other.position), source(other.source)
    {
    }
};

struct StreamReader
{
    void* dispatch;
    StreamSource* source;
    StreamBlock* firstBlock;
    StreamBlock* activeBlock;
    StreamBlock* finalBlock;
    const uint8_t* position;
    const uint8_t* limit;

    const uint8_t* GetContinuation() const
    {
        const uint8_t* cursor = position;
        if (activeBlock && cursor >= activeBlock->bytes + sizeof(activeBlock->bytes))
        {
            if (activeBlock->continuation)
                cursor = activeBlock->continuation;
        }
        return cursor;
    }

    StreamCursor FUN_141daab80() const;
};

StreamCursor StreamReader::FUN_141daab80() const
{
    return limit == position
        ? StreamCursor(GetContinuation(), 0)
        : StreamCursor(source ? limit : 0, source);
}
}   // namespace f4m_141daab80

// @f4 0x141daace0
namespace f4m_141daace0 {
extern uint8_t DAT_14382a4d0;
void FUN_1414d7200(void*, void*, int) throw();
void FUN_1414b0180(void*, const void*) throw();

struct hkStringPtr {
    void* m_stringAndFlag;

    hkStringPtr(const hkStringPtr& other) throw() {
        FUN_1414b0180(this, &other);
    }
};

struct hkReferencedObject {
    void* vtbl;
    union {
        volatile long m_combined;
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

struct hkRefVariant {
    hkReferencedObject* m_pntr;

    hkRefVariant(const hkRefVariant& other) throw() {
        hkReferencedObject* p = other.m_pntr;
        if (p) {
            if (p->m_memSizeAndFlags != 0) {
                long oldVal;
                long newVal;
                do {
                    oldVal = p->m_combined;
                    newVal = (oldVal & 0xffff0000u) | ((oldVal + 1) & 0xffffu);
                } while (_InterlockedCompareExchange(&p->m_combined, newVal, oldVal) != oldVal);
            }
        }
        m_pntr = other.m_pntr;
    }
};

struct NamedVariant {
    hkStringPtr m_name;
    hkStringPtr m_className;
    hkRefVariant m_variant;

    __forceinline NamedVariant(const NamedVariant& other) throw()
        : m_name(other.m_name)
        , m_className(other.m_className)
        , m_variant(other.m_variant)
    {
    }
};

class hkArray {
public:
    NamedVariant* m_data;
    int m_size;
    int m_capacityAndFlags;

    void FUN_141daace0(const NamedVariant& e);
};

void hkArray::FUN_141daace0(const NamedVariant& e)
{
    if (m_size == (m_capacityAndFlags & 0x3fffffff)) {
        FUN_1414d7200(&DAT_14382a4d0, this, 0x18);
    }
    new (&m_data[m_size]) NamedVariant(e);
    m_size++;
}
}   // namespace f4m_141daace0

// @f4 0x141daae30
namespace f4m_141daae30 {
extern __declspec(thread) int32_t DAT_146a8c9c0; // current allocation context of this thread

extern BSFixedString DAT_146544208; // cloth extra-data name

class NiObject {
public:
    NiObject* Clone();
};

class NiExtraData : public NiObject {};

class NiTransform;

class NiAVObject;

class BSClothExtraData : public NiExtraData {
public:
    bool CreateInstance(NiAVObject& arCloth3d, const NiTransform& arRootTransf, NiAVObject* apModelRoot);
};

class NiObjectNET : public NiObject {
public:
    NiExtraData* GetExtraData(const BSFixedString& arKey) const;
    bool RemoveExtraData(const BSFixedString& arKey);
    bool AddExtraData(NiExtraData* apExtra);
};

class NiAVObject : public NiObjectNET {};

// Visitor state handed to the cloth bone-update walk.
struct ClothUpdateFunctor {
    bool bFound;
};

void FUN_141db0b00(NiAVObject* apObject, ClothUpdateFunctor* apFunctor);

// Remembers the thread's allocation context while another one is active.
struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = DAT_146a8c9c0;
        DAT_146a8c9c0 = context;
    }
    void Leave() { DAT_146a8c9c0 = previous; }
};

namespace BSClothUtils {

// src: PC_PDB_2019 0x141daae30
BSClothExtraData* CreateClothFor3d(NiAVObject& arCloth3d, const char* apModelPath, const NiTransform& arRootTransf, NiAVObject* apModelRoot) {
    AllocationContextScope scope;
    scope.Enter(50);
    BSClothExtraData* pClothData = static_cast<BSClothExtraData*>(arCloth3d.GetExtraData(DAT_146544208));
    if (pClothData) {
        pClothData = static_cast<BSClothExtraData*>(pClothData->Clone());
        arCloth3d.RemoveExtraData(DAT_146544208);
        arCloth3d.AddExtraData(pClothData);
        pClothData->CreateInstance(arCloth3d, arRootTransf, apModelRoot);
        ClothUpdateFunctor functor = {};
        FUN_141db0b00(&arCloth3d, &functor);
    }
    scope.Leave();
    return pClothData;
}

}
}   // namespace f4m_141daae30

// @f4 0x141daaf00
namespace f4m_141daaf00 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
extern char DAT_146544230[];
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_141baa0d0(unsigned __int64, void*);
void FUN_141b966c0(unsigned __int64, void*);
void FUN_141b978c0(Object*, unsigned __int64);

void FUN_141daaf00(Object* apThis)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x20, 0, false);
	unsigned __int64 v0;
	if (r1)
	{
	unsigned __int64 r2 = FUN_141baa0d0(r1, &apThis->k10);
	v0 = r2;
	}
	else
	{
	v0 = 0;
	}
	FUN_141b966c0(v0, DAT_146544230);
	FUN_141b978c0(apThis, v0);
}
}   // namespace f4m_141daaf00

// @f4 0x141daaf90
namespace f4m_141daaf90 {
void FUN_141db0980(void* apThis, bool** appResult);

bool FUN_141daaf90(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	FUN_141db0980(apThis, &pResult);
	return bResult;
}
}   // namespace f4m_141daaf90

// @f4 0x141daafc0
namespace f4m_141daafc0 {
__declspec(align(16)) struct Bounds {
    uint8_t data[0x30];
};

struct Child;

struct Node {
    uint8_t pad0[0x40];
    Child** children;
    int32_t count;
};

void FUN_141dde560(Node* node, void* a, void* b, Bounds* out, uint8_t flag);
void FUN_141dad380(Child* child, Bounds* bounds, void* arg);

void FUN_141daafc0(Node* node, void* a, void* b, void* arg, Bounds* result)
{
    Bounds bounds;
    FUN_141dde560(node, a, b, &bounds, 1);
    Child** it = node->children;
    Child** end = it + node->count;
    for (; it != end; ++it) {
        FUN_141dad380(*it, &bounds, arg);
    }
    if (result) {
        *result = bounds;
    }
}
}   // namespace f4m_141daafc0
