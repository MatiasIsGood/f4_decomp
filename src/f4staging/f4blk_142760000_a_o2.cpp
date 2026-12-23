// src/f4staging/f4blk_142760000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14276a0f0
namespace f4m_14276a0f0 {
// FUN_14276a0f0: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void FUN_141b10830(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_14276a0f0
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void FUN_14274f010(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void FUN_14276a0f0(void* const& a_key, void* a_value);
};

void Table_14276a0f0::FUN_14276a0f0(void* const& a_key, void* a_value)
{
	Table_14276a0f0* t = this;
	uint32_t hash;
	FUN_141b10830(&hash, a_key, 0);
	void* value = a_value;
	t->FUN_14274f010(t->entries, hash, a_key, value);
}
}   // namespace f4m_14276a0f0

// @f4 0x14276a150
namespace f4m_14276a150 {
void FUN_14276a150(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace f4m_14276a150

// @f4 0x14276a1b0
namespace f4m_14276a1b0 {
struct Entry {
    void* key;
    void* value;
};

struct Iterator {
    Iterator(Entry* p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    Entry* ptr;
};

struct EntryArray {
    Iterator FUN_14276a1b0(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void FUN_14276a220(uint32_t index, uint32_t count);

    Entry* Data() { return static_cast<Entry*>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator EntryArray::FUN_14276a1b0(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    FUN_14276a220(index, 1);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace f4m_14276a1b0

// @f4 0x14276a220
namespace f4m_14276a220 {
extern void FUN_142764080(void* self, uint32_t index, uint32_t count);

void FUN_14276a220(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_142764080(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x10);
    base->size -= count;
}
}   // namespace f4m_14276a220

// @f4 0x14276a2a0
namespace f4m_14276a2a0 {
extern void FUN_142764120(void* self, uint32_t index, uint32_t count);

void FUN_14276a2a0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_142764120(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_14276a2a0

// @f4 0x14276a320
namespace f4m_14276a320 {
struct _14276a320_Ref {
    void* vtbl;
    volatile long refCount;
    void Delete(int d) {
        typedef void (__fastcall *Fn)(void*, int);
        (*(Fn**)this)[0](this, d);
    }
};

struct _14276a320_Ptr {
    _14276a320_Ref* p;
    ~_14276a320_Ptr() {
        _14276a320_Ref* r = p;
        if (r && _InterlockedDecrement(&r->refCount) == 0) {
            r->Delete(1);
        }
    }
};

struct _14276a320_Arr {
    _14276a320_Ptr* data;
    uint32_t pad08;
    uint32_t cap;
    uint32_t size;

    // src: reasoned name
    void __fastcall RemoveRange(uint32_t idx, uint32_t count);
};

void __fastcall _14276a320_Arr::RemoveRange(uint32_t idx, uint32_t count) {
    uint32_t tail = size - idx - count;
    uint32_t moveCnt = count;
    if (tail < count) {
        moveCnt = tail;
    }
    _14276a320_Ptr* p = &data[idx];
    if (count) {
        uint64_t i = count;
        do {
            p->~_14276a320_Ptr();
            ++p;
            --i;
        } while (i);
    }
    ((BSTArrayBase*)&size)->MoveItems(data, idx, size - moveCnt, moveCnt, 8);
    size -= count;
}
}   // namespace f4m_14276a320

// @f4 0x14276a3e0
namespace f4m_14276a3e0 {
extern void FUN_142764230(void* self, uint32_t index, uint32_t count);

void FUN_14276a3e0(void* self, uint32_t index, uint32_t count)
{
    uint8_t* raw = static_cast<uint8_t*>(self);
    BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(raw + 0x10);
    uint32_t tail = base->size - index - count;
    uint32_t moveCount = (tail < count) ? tail : count;
    FUN_142764230(self, index, count);
    base->MoveItems(*reinterpret_cast<void**>(raw), index, base->size - moveCount, moveCount, 0x8);
    base->size -= count;
}
}   // namespace f4m_14276a3e0

// @f4 0x14276a460
namespace f4m_14276a460 {
// MemoryManager singleton state.  // src: PDB 1.10.155
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

// MemoryManager::Allocate  // src: PDB 1.10.155
void* FUN_141b0efd0(void* apBuffer, size_t auiSize, unsigned int auiAlignment, bool abZeroed);
// MemoryManager::Deallocate  // src: PDB 1.10.155
void FUN_141b0f2e0(void* apBuffer, const void* apBlock, bool abAligned);
// MemoryManager::UpdateInitState  // src: PDB 1.10.155
void FUN_141b0f450(void* apBuffer, unsigned int* apInitFence);
// BSScript::Internal::AttachedScript::`scalar deleting destructor'  // src: PDB 1.10.155
void FUN_142761180(void* apScript, int aFlags);

// BSTSmallSharedArray<BSScript::Internal::AttachedScript>  // src: PDB 1.10.155
struct SmallSharedArray
{
    unsigned int uiSize;         // +0x00
    void** pExternalStorage;      // +0x08: inline element (uiSize <= 1) or external block
};

// BSTSmallSharedArray<BSScript::Internal::AttachedScript>::RemoveFast  // src: PDB 1.10.155
void FUN_14276a460(SmallSharedArray* this_, unsigned int auiIndex)
{
    unsigned int uiSize = this_->uiSize;
    if (uiSize == 1)
    {
        FUN_142761180(&this_->pExternalStorage, 0);
        this_->uiSize = 0;
        return;
    }

    if (uiSize == 2)
    {
        void** pExternal = (void**)this_->pExternalStorage;
        long long shift = 8LL * auiIndex;
        FUN_142761180(&pExternal[auiIndex], 0);
        memmove_s(&this_->pExternalStorage, 8, (char*)pExternal - shift + 8, 8);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(DAT_1438cc980, pExternal, false);
        this_->uiSize = 1;
        return;
    }

    void** pExternal = (void**)this_->pExternalStorage;
    this_->uiSize = uiSize - 1;
    void** pRemoved = &pExternal[auiIndex];
    FUN_142761180(pRemoved, 0);
    memmove_s(pRemoved, 8, &pExternal[this_->uiSize], 8);
    long long byteCount = 8LL * this_->uiSize;
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    void** pNew = (void**)FUN_141b0efd0(DAT_1438cc980, byteCount, 0, false);
    memcpy_s(pNew, (size_t)this_->uiSize * 8, pExternal, (size_t)this_->uiSize * 8);
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(DAT_1438cc980, pExternal, false);
    this_->pExternalStorage = pNew;
}
}   // namespace f4m_14276a460

// @f4 0x14276a5e0
namespace f4m_14276a5e0 {
struct Node
{
    uint8_t unknown000[0x300];
    Node* unknown300;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* head;
    Node** headLink;
    Node* tail;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_14276a5e0(Object* object, bool removeNow)
{
    Node* node = object->head;
    Node* next = node->unknown300;
    if (node == object->tail)
    {
        object->headLink = &object->head;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->tail = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (removeNow)
    {
        FUN_141b138c0(object, node);
        object->head = next;
    }
    else
    {
        node->unknown300 = object->unknown020;
        Node* previousHead = object->head;
        object->head = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_14276a5e0

// @f4 0x14276a660
namespace f4m_14276a660 {
struct UnkMap_14276a660
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_14274f120(UnkMap_14276a660* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_14276a660(UnkMap_14276a660* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_14274f120(map, map->entries, hash, key, &found);
}
}   // namespace f4m_14276a660

// @f4 0x14276a6b0
namespace f4m_14276a6b0 {
struct HashMap_14276a6b0
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_14274f210(HashMap_14276a6b0* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14276a6b0(HashMap_14276a6b0* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_14274f210(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14276a6b0

// @f4 0x14276a700
namespace f4m_14276a700 {
struct HashMap_14276a700
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void FUN_141b10830(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool FUN_14274f310(HashMap_14276a700* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool FUN_14276a700(HashMap_14276a700* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	FUN_141b10830(&hash, *a_key, 0);
	return FUN_14274f310(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_14276a700

// @f4 0x14276a750
namespace f4m_14276a750 {
struct Object_14276a750 {
    char pad00[0x10];
    uint32_t count;  // 10
};
void FUN_142763ea0(Object_14276a750* object, uint32_t index, uint32_t count);

// Removes the last element.
void FUN_14276a750(Object_14276a750* object)
{
    FUN_142763ea0(object, object->count - 1, 1);
    --object->count;
}
}   // namespace f4m_14276a750

// @f4 0x14276a780
namespace f4m_14276a780 {
extern "C" void FUN_142703a20(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool a);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14276a780 {
    uint8_t* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct RefCounted_14276a780 {
    volatile long refCount;
};

struct RefCounted2_14276a780 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_14276a780(Cls_14276a780* self)
{
    uint32_t idx = self->count - 1;
    uint8_t* slot = self->data + (static_cast<uint64_t>(idx) << 4);
    RefCounted2_14276a780* rc2 = *reinterpret_cast<RefCounted2_14276a780**>(slot + 8);
    if (rc2 != nullptr) {
        if (_InterlockedDecrement(&rc2->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc2);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(rc2, 1);
        }
    }
    RefCounted_14276a780* rc = *reinterpret_cast<RefCounted_14276a780**>(slot);
    if (rc != nullptr) {
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            FUN_142703a20(rc);
            if (DAT_1438cce00 != 2U) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, rc, false);
        }
    }
    --self->count;
}
}   // namespace f4m_14276a780

// @f4 0x14276a810
namespace f4m_14276a810 {
extern "C" void FUN_1426f0960(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_14276a810 {
    void** data;
    uint8_t unk08[8];
    uint32_t count;
};

extern "C" void FUN_14276a810(Cls_14276a810* self)
{
    uint32_t idx = self->count - 1;
    void* ptr = self->data[idx];
    if (ptr != nullptr) {
        FUN_1426f0960(static_cast<uint8_t*>(ptr) + 8);
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, ptr, false);
    }
    --self->count;
}
}   // namespace f4m_14276a810

// @f4 0x14276a8b0
namespace f4m_14276a8b0 {
// One page of a BSTObjectArena holds 32 entries of 24 bytes followed by the
// link to the next page. // src: PDB 1.10.155
struct FunctionMessagePage {
	char items[0x300];
	FunctionMessagePage* pNext;
};

// BSTObjectArena<BSScript::Internal::FunctionMessage, BSTObjectArenaScrapAlloc, 32>.
// Offsets from the disassembly; field names from the PDB. // src: PDB 1.10.155
struct FunctionMessageArena {
	char base[0x10];               // BSTObjectArenaScrapAlloc base
	FunctionMessagePage** ppTail;  // +0x10
	FunctionMessagePage* pCurr;    // +0x18
	FunctionMessagePage* pAvail;   // +0x20
	char* pCurrAddPos;             // +0x28
	char* pCurrHeadPos;            // +0x30
	unsigned int Size;             // +0x38
};

void* FUN_141b138a0(FunctionMessageArena* arena, unsigned int sizeBytes);

// Returns the slot for one more FunctionMessage, moving to a fresh page when
// the current one is used up. // src: PDB 1.10.155 (BSTObjectArena<...>::Reserve)
char* FUN_14276a8b0(FunctionMessageArena* arena)
{
	FunctionMessagePage* pCurr = arena->pCurr;
	if (pCurr == nullptr || arena->pCurrAddPos == reinterpret_cast<char*>(&pCurr->pNext)) {
		FunctionMessagePage* pAvail = arena->pAvail;
		if (pAvail != nullptr)
			arena->pAvail = pAvail->pNext;
		else
			pAvail = static_cast<FunctionMessagePage*>(FUN_141b138a0(arena, 0x308));
		if (pAvail != nullptr) {
			pAvail->pNext = nullptr;
			*arena->ppTail = pAvail;
			arena->ppTail = &pAvail->pNext;
		}
		bool wasEmpty = arena->pCurrHeadPos == nullptr;
		arena->pCurr = pAvail;
		arena->pCurrAddPos = reinterpret_cast<char*>(pAvail);
		if (wasEmpty)
			arena->pCurrHeadPos = reinterpret_cast<char*>(pAvail);
	}
	char* result = arena->pCurrAddPos;
	++arena->Size;
	arena->pCurrAddPos = result + 24;
	return result;
}
}   // namespace f4m_14276a8b0

// @f4 0x14276a940
namespace f4m_14276a940 {
// FUN_14276a940: gives an empty scatter table its first entry block: room for the requested count rounded up to a power
// of two (at most 31 doublings), taken from the table's allocator, with every entry marked free. Does nothing for a
// zero count or a table that already has entries. The table is a private stand-in of BSTScatterTable (field names
// after CommonLibF4 BSTHashMap.h) until include/ has the type.

class TableAllocator;

void* FUN_141b13f70(TableAllocator* allocator, uint64_t size, uint32_t alignment);   // allocates a block

class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    void FUN_14276a940(uint32_t count);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    Entry* sentinel;  // ends every chain
    TableAllocator* allocator;
    Entry* entries;
};

void ScatterTable::FUN_14276a940(uint32_t count)
{
    if (count && !entries && !capacity)
    {
        uint32_t newCapacity = 1;
        uint32_t doublings = 31;
        while (newCapacity < count && doublings--)
            newCapacity *= 2;
        entries = static_cast<Entry*>(FUN_141b13f70(allocator, newCapacity * sizeof(Entry), 0x10));
        if (entries)
        {
            capacity = newCapacity;
            freeCount = newCapacity;
            freeIndex = newCapacity;
            Entry* entry = entries;
            for (uint32_t left = newCapacity; left; --left)
            {
                entry->next = 0;
                ++entry;
            }
        }
    }
}
}   // namespace f4m_14276a940

// @f4 0x14276a9e0
namespace f4m_14276a9e0 {
struct HashAllocator;

void* FUN_141b13f70(HashAllocator* allocator, size_t size, size_t alignment);

// One hash bucket; an empty bucket has no chain link.
struct HashBucket
{
    uint64_t key;
    uint64_t value;
    HashBucket* next;  // 0x10
};

// Hash table that allocates its buckets lazily.
struct HashTable
{
    uint32_t pad00;
    uint32_t capacity;   // 0x04
    uint32_t freeCount;  // 0x08
    uint32_t freeOffset; // 0x0c
    uint8_t pad10[0x8];
    HashAllocator* allocator;  // 0x18
    HashBucket* buckets;       // 0x20

    void FUN_14276a9e0(uint32_t minimumCount);
};

// Allocates the buckets (a power of two at least minimumCount) if the table has none yet.
void HashTable::FUN_14276a9e0(uint32_t minimumCount)
{
    if (!minimumCount || buckets || capacity)
        return;

    uint32_t count = 1;
    for (int shifts = 31; count < minimumCount && shifts-- != 0;)
        count += count;

    buckets = static_cast<HashBucket*>(FUN_141b13f70(allocator, count * sizeof(HashBucket), 16));
    if (buckets)
    {
        capacity = count;
        freeCount = count;
        freeOffset = count;
        HashBucket* bucket = buckets;
        for (uint32_t i = count; i != 0; --i, ++bucket)
            bucket->next = 0;
    }
}
}   // namespace f4m_14276a9e0

// @f4 0x14276aa80
namespace f4m_14276aa80 {
char* FUN_14270ff30(void* object);
void FUN_14276a940(void* member, uint32_t value);

// Calls FUN_14276a940 on the member at +8 of what FUN_14270ff30 returns.
void FUN_14276aa80(void* object, uint32_t value)
{
    FUN_14276a940(FUN_14270ff30(object) + 8, value);
}
}   // namespace f4m_14276aa80

// @f4 0x14276aaa0
namespace f4m_14276aaa0 {
char* FUN_14270ffd0(void* object);
void FUN_14276a9e0(void* member, uint32_t value);

// Calls FUN_14276a9e0 on the member at +8 of what FUN_14270ffd0 returns.
void FUN_14276aaa0(void* object, uint32_t value)
{
    FUN_14276a9e0(FUN_14270ffd0(object) + 8, value);
}
}   // namespace f4m_14276aaa0

// @f4 0x14276ac20
namespace f4m_14276ac20 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void FUN_14276ac20(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14276ac20(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14276ac20

// @f4 0x14276ad20
namespace f4m_14276ad20 {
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

extern ScatterEntry* FUN_142766e70(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14276ad20(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_142766e70(table, entries);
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
}   // namespace f4m_14276ad20

// @f4 0x14276ae70
namespace f4m_14276ae70 {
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

extern ScatterEntry* FUN_142766ed0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14276ae70(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_142766ed0(table, entries);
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
}   // namespace f4m_14276ae70

// @f4 0x14276afc0
namespace f4m_14276afc0 {
struct ScatterEntry
{
    uint64_t key;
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

extern ScatterEntry* FUN_142766f30(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b10830(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14276afc0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_142766f30(table, entries);
            uint32_t residentHash;
            FUN_141b10830(&residentHash, bucket->key, 0);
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
}   // namespace f4m_14276afc0
