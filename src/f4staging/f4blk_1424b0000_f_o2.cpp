// src/f4staging/f4blk_1424b0000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>

// @f4 0x1424bf040
namespace f4m_1424bf040 {
struct BSNavmeshEdge;  // BSNavmeshEdge

// BSTArray<BSNavmeshEdge, BSTArrayHeapAllocator>
struct BSNavmeshEdgeArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSNavmeshEdgeArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(BSNavmeshEdge) */);
}
}   // namespace f4m_1424bf040

// @f4 0x1424bf080
namespace f4m_1424bf080 {
struct NameEntry_1424bf080
{
    uint64_t unk00;
    uint64_t value;
};

struct NameTable_1424bf080
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t entries[1];
};

void FUN_1424bf080(NameEntry_1424bf080* output, NameTable_1424bf080* table, uint32_t index)
{
    uint16_t* chars = (uint16_t*)table;
    memcpy_s(output, 2, &chars[index], 2);
    output->value = table->entries[index + 1];
}
}   // namespace f4m_1424bf080

// @f4 0x1424bf0d0
namespace f4m_1424bf0d0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void* FUN_141b0efd0(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* FUN_1424bf0d0(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return FUN_141b0efd0(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_1424bf0d0

// @f4 0x1424bf290
namespace f4m_1424bf290 {
extern "C" void FUN_141b138c0(void* q, void* page);

struct RefObj_1424bf290 {
    virtual void Unused() {}
    virtual void ReleaseThis() = 0;
    long refCount;

    uint32_t DecRef() {
        uint32_t r = _InterlockedDecrement(&refCount);
        if (r == 0) {
            ReleaseThis();
        }
        return r;
    }
};

struct Item_1424bf290 {
    RefObj_1424bf290* ptr;

    ~Item_1424bf290() {
        RefObj_1424bf290* p = ptr;
        if (p) {
            p->DecRef();
        }
    }
};

struct Page_1424bf290 {
    Item_1424bf290 items[128];
    Page_1424bf290* next;
};

struct ChunkQueue_1424bf290 {
    uint64_t unk00;
    Page_1424bf290* head;
    Page_1424bf290** tailNext;
    Page_1424bf290* tail;
    Page_1424bf290* freeList;
    Item_1424bf290* headPtr;
    Item_1424bf290* curItem;
    uint32_t count;

    void PopFrontPage(Page_1424bf290* cur, Page_1424bf290* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            FUN_141b138c0(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Releases remaining smart-pointer items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_1424bf290::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_1424bf290();
        Page_1424bf290* cur = head;
        ++curItem;
        if (curItem >= &cur->items[128]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_1424bf290* next = freeList->next;
            FUN_141b138c0(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_1424bf290

// @f4 0x1424bf3f0
namespace f4m_1424bf3f0 {
// NiRefObject (reasoned name: the engine base of reference-counted objects): the count at +8, deleted through its second virtual when the count reaches zero.
struct NiRefObject
{
	virtual ~NiRefObject();
	virtual void DeleteThis();

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0)
			DeleteThis();
		return count;
	}

	volatile long m_refCount;
};

struct SmartPointerQueue_1424bf3f0;
void FUN_1424c0fa0(SmartPointerQueue_1424bf3f0* a_queue, bool a_flag);

// A queue of smart pointers kept in blocks of 128 entries; the read cursor at +0x30, the count at +0x38.
struct SmartPointerQueue_1424bf3f0
{
	void* m_unk00;
	NiRefObject** m_block;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	NiRefObject** m_cursor;
	int m_count;

	void FUN_1424bf3f0(bool a_flag);
};

// Pops the front entry: releases the object it holds, advances the cursor (moving to the next block when this one is
// used up) and lowers the count.
void SmartPointerQueue_1424bf3f0::FUN_1424bf3f0(bool a_flag)
{
	NiRefObject* object = *m_cursor;
	if (object)
		object->DecRefCount();

	++m_cursor;
	if (m_cursor >= m_block + 128)
		FUN_1424c0fa0(this, a_flag);
	--m_count;
}
}   // namespace f4m_1424bf3f0

// @f4 0x1424bf450
namespace f4m_1424bf450 {
extern void FUN_1424b9cd0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_1424bf450(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_1424b9cd0(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x18);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_1424bf450

// @f4 0x1424bf510
namespace f4m_1424bf510 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_1424bf510(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_1424bf510

// @f4 0x1424bf560
namespace f4m_1424bf560 {
extern "C" void FUN_141b138c0(void* self);

struct Cls_1424bf560 {
    uint8_t unk00[0xc];
    uint32_t count;
    uint8_t unk10[0x8];
    void* list;
};

struct Node_1424bf560 {
    uint8_t unk00[0x18];
    void* next;
    uint8_t unk20[0x50];
    uint32_t field70;
};

extern "C" void FUN_1424bf560(Cls_1424bf560* self, Node_1424bf560* node, bool flag)
{
    if (flag) {
        FUN_141b138c0(self);
        self->count -= 0xa;
        return;
    }
    void* head = self->list;
    node->field70 = 0;
    node->next = head;
    self->list = node;
}
}   // namespace f4m_1424bf560

// @f4 0x1424bf780
namespace f4m_1424bf780 {
extern "C" void FUN_141b107a0(void* out, uint32_t value, uint32_t zero);
extern "C" void FUN_1424baee0(void* self, void* a, uint32_t b, void* c, void* d);

struct Cls_1424bf780 {
    uint8_t unk00[8];
    uint8_t unk08[0x20];
    void* ptr28;
};

extern "C" void FUN_1424bf780(Cls_1424bf780* self, void* arg2, void* arg3)
{
    uint32_t local;
    uint8_t* rsi = reinterpret_cast<uint8_t*>(self) + 8;
    FUN_141b107a0(&local, *reinterpret_cast<uint16_t*>(arg2), 0);
    FUN_1424baee0(rsi, *reinterpret_cast<void**>(rsi + 0x20), local, arg2, arg3);
}
}   // namespace f4m_1424bf780

// @f4 0x1424bf890
namespace f4m_1424bf890 {
// src: PC_PDB_2019 0x1424bf890
// BSTScatterTableKernel<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>::GetAt (BSPathfinding/BSNavmesh.cpp):
// walks the chain starting at the key's home slot and returns the entry holding the key, or null.

class BSNavmeshObstacleData;

// src: PC_PDB_2019 (NiPointer, reduced)
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<unsigned short, NiPointer<BSNavmeshObstacleData>>)
struct NavmeshObstacleTableEntry
{
    unsigned short key;
    NiPointer<BSNavmeshObstacleData> value;
    NavmeshObstacleTableEntry* pNext;
};

// src: PC_PDB_2019 (BSTScatterTableTraits<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>)
struct NavmeshObstacleTableTraits
{
};

// src: PC_PDB_2019 (BSTScatterTableDefaultHashPolicy<unsigned short>)
struct UShortHashPolicy
{
};

// src: PC_PDB_2019 (BSTScatterTableKernel<unsigned short, NiPointer<BSNavmeshObstacleData>, ...>)
class NavmeshObstacleTableKernel : public NavmeshObstacleTableTraits, public UShortHashPolicy
{
public:
    const NavmeshObstacleTableEntry* GetAt(const NavmeshObstacleTableEntry* apTable, unsigned int aHashValue,
                                           const unsigned short& aKey) const;

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    NavmeshObstacleTableEntry* pTerminator;
};

const NavmeshObstacleTableEntry* NavmeshObstacleTableKernel::GetAt(const NavmeshObstacleTableEntry* apTable,
                                                                   unsigned int aHashValue,
                                                                   const unsigned short& aKey) const
{
    const NavmeshObstacleTableEntry* pResult = 0;
    if (apTable)
    {
        const NavmeshObstacleTableEntry* pEntry = &apTable[aHashValue & (uiSize - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->key == aKey)
                {
                    pResult = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pTerminator);
        }
    }
    return pResult;
}
}   // namespace f4m_1424bf890

// @f4 0x1424bf8f0
namespace f4m_1424bf8f0 {
// One entry of the hash map: key, value, chain link.
struct Entry1424bf8f0 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry1424bf8f0* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable1424bf8f0 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry1424bf8f0* sentinel;   // 10 (end of chain)

    Entry1424bf8f0* FUN_1424bf8f0(Entry1424bf8f0* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry1424bf8f0* ScatterTable1424bf8f0::FUN_1424bf8f0(Entry1424bf8f0* entries, uint32_t hash, const uint32_t& key)
{
    Entry1424bf8f0* result = NULL;
    if (entries != NULL)
    {
        Entry1424bf8f0* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_1424bf8f0

// @f4 0x1424bf970
namespace f4m_1424bf970 {
// One bucket of the table: a 16-bit key, a 16-bit value, and the next entry of
// the bucket's collision chain.  src: reasoned from the target listing
struct HashEntry
{
    uint16_t key;
    uint16_t value;
    uint32_t unk04;
    HashEntry* next;
};

// The lookup side of the table.  src: reasoned from the target listing
struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

extern void FUN_141b107a0(uint32_t* hash, uint16_t key, uint32_t seed);

bool FUN_1424bf970(HashTable* table, uint16_t* key, uint16_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    HashEntry* result = 0;
    HashEntry* entry = 0;
    if (table->entries != 0)
        entry = &table->entries[hash & (table->capacity - 1)];

    if (entry != 0 && entry->next != 0) {
        do {
            if (entry->key == *key) {
                result = entry;
                break;
            }
            entry = entry->next;
        } while (entry != 0 && entry != table->sentinel);
    }

    bool found = result != 0;
    if (found)
        *out = result->value;
    return found;
}
}   // namespace f4m_1424bf970

// @f4 0x1424bfa20
namespace f4m_1424bfa20 {
struct Uint16Bucket_1424bfa20
{
    uint16_t key;       
    uint16_t unk02;     
    uint32_t unk04;     
    Uint16Bucket_1424bfa20* next; 
};

struct Uint16HashTable_1424bfa20
{
    uint32_t unk00;        
    uint32_t mask;         
    uint64_t unk08;        
    Uint16Bucket_1424bfa20* end;     
    uint64_t unk18;        
    Uint16Bucket_1424bfa20* buckets; 
};
void FUN_141b107a0(uint32_t*,uint32_t,uint32_t);

bool FUN_1424bfa20(Uint16HashTable_1424bfa20* table, const uint16_t* key, uint32_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    Uint16Bucket_1424bfa20* found = nullptr;
    if (table->buckets != nullptr)
    {
        Uint16Bucket_1424bfa20* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->unk04;
    return any;
}
}   // namespace f4m_1424bfa20

// @f4 0x1424bfab0
namespace f4m_1424bfab0 {
extern "C" void FUN_141b107a0(void* self, uint32_t a, uint32_t b);
extern "C" void FUN_1424baee0(void* self, void* a, uint32_t b, void* c, void* d);

extern "C" void FUN_1424bfab0(void* self, void* a, void* b)
{
    uint32_t local;
    FUN_141b107a0(&local, *reinterpret_cast<uint16_t*>(a), 0);
    FUN_1424baee0(self, *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x20), local, a, b);
}
}   // namespace f4m_1424bfab0

// @f4 0x1424bfb10
namespace f4m_1424bfb10 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool FUN_1424bfb10(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace f4m_1424bfb10

// @f4 0x1424bfd40
namespace f4m_1424bfd40 {
// Reports the handle stored at the address the interface slot is given.
int FUN_1424bfd40(const int* value)
{
    return *value;
}
}   // namespace f4m_1424bfd40

// @f4 0x1424bfd50
namespace f4m_1424bfd50 {
void FUN_1424c0240();

void FUN_1424bfd50(void)
{
    FUN_1424c0240();
    return;
}
}   // namespace f4m_1424bfd50

// @f4 0x1424bfd60
namespace f4m_1424bfd60 {
struct Object;
struct Arg1;
struct Arg2;

struct Object
{
	char pad00[0xc];
	unsigned int uc;
	unsigned int u10;
	unsigned int u14;
	unsigned int u18;
	unsigned int u1c;
	unsigned int u20;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};

struct Arg2
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
};



void FUN_1424bfd60(Object* apThis, Arg1* apArg1, Arg2* apArg2)
{
	apArg1->u0 = apThis->uc;
	apArg1->u4 = apThis->u10;
	apArg1->u8 = apThis->u14;
	apArg2->u0 = apThis->u18;
	apArg2->u4 = apThis->u1c;
	unsigned int v0 = apThis->u20;
	apArg2->u8 = v0;
}
}   // namespace f4m_1424bfd60

// @f4 0x1424bfd90
namespace f4m_1424bfd90 {
struct HashEntry_1424bfd90
{
    uint64_t value;     // 00
    HashEntry_1424bfd90* next;    // 08
};

struct HashTable_1424bfd90
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1424bfd90* FUN_1424bfd90(HashTable_1424bfd90* table, HashEntry_1424bfd90* entries)
{
    HashEntry_1424bfd90* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1424bfd90* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1424bfd90

// @f4 0x1424bfde0
namespace f4m_1424bfde0 {
struct HashEntry_1424bfde0
{
    uint64_t value;     // 00
    HashEntry_1424bfde0* next;    // 08
};

struct HashTable_1424bfde0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_1424bfde0* FUN_1424bfde0(HashTable_1424bfde0* table, HashEntry_1424bfde0* entries)
{
    HashEntry_1424bfde0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_1424bfde0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_1424bfde0

// @f4 0x1424bfe30
namespace f4m_1424bfe30 {
// An object with packed flags at +0x10.  src: reasoned name
struct Flags {
    char unknown000[0x10];
    uint32_t bits;

    uint32_t FUN_1424bfe30() const;
};

// The 3-bit field at bit 13.
uint32_t Flags::FUN_1424bfe30() const
{
    return (bits >> 13) & 7;
}
}   // namespace f4m_1424bfe30

// @f4 0x1424bfe40
namespace f4m_1424bfe40 {
// FUN_1424bfe40: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1424bfe40 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1424bfe40(const Entry_1424bfe40* a_it, const Entry_1424bfe40* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1424bfe40* FUN_1424bfe40(Entry_1424bfe40* a_begin, Entry_1424bfe40* a_end)
{
    while (IsEmpty_1424bfe40(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1424bfe40

// @f4 0x1424bfe60
namespace f4m_1424bfe60 {
// FUN_1424bfe60: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry_1424bfe60 {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty_1424bfe60(const Entry_1424bfe60* a_it, const Entry_1424bfe60* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry_1424bfe60* FUN_1424bfe60(Entry_1424bfe60* a_begin, Entry_1424bfe60* a_end)
{
    while (IsEmpty_1424bfe60(a_begin, a_end)) {
        ++a_begin;
    }
    return a_begin;
}
}   // namespace f4m_1424bfe60

// @f4 0x1424bfe80
namespace f4m_1424bfe80 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
};

extern unsigned int DAT_1438a3a80;

unsigned int FUN_1424bfe80(Object* apThis)
{

	return (apThis->u10 >> 0x14) & (DAT_1438a3a80 >> 0x14);
}
}   // namespace f4m_1424bfe80

// @f4 0x1424bfea0
namespace f4m_1424bfea0 {
struct Array2D_1424bfea0 {
    uint32_t rowSize;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    void** data;
};

void* FUN_1424bfea0(Array2D_1424bfea0* self, uint32_t col, uint32_t row) {
    uint64_t index = (uint64_t)(self->rowSize * row + col) * 3;
    return &self->data[index];
}
}   // namespace f4m_1424bfea0

// @f4 0x1424bfec0
namespace f4m_1424bfec0 {
struct FUN_1424bfec0_Cell
{
    uint8_t data[0x18];
};

// Reasoned: a square grid (side at 0x00, cells at 0x28); the cell at a flat index, or NULL.
struct FUN_1424bfec0_Grid
{
    FUN_1424bfec0_Cell* FUN_1424bfec0(uint32_t index);

    uint32_t            side;  // 0x00
    uint8_t             unk04[0x24];
    FUN_1424bfec0_Cell* cells; // 0x28
};

FUN_1424bfec0_Cell* FUN_1424bfec0_Grid::FUN_1424bfec0(uint32_t index)
{
    if (index >= side * side)
        return NULL;
    return &cells[index];
}
}   // namespace f4m_1424bfec0

// @f4 0x1424bfee0
namespace f4m_1424bfee0 {
struct Array2D {
    uint32_t rowSize;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    void** data;
};

void* FUN_1424bfee0(Array2D* self, uint32_t col, uint32_t row) {
    uint64_t index = (uint64_t)(self->rowSize * row + col) * 3;
    return &self->data[index];
}
}   // namespace f4m_1424bfee0

// @f4 0x1424bff00
namespace f4m_1424bff00 {
struct Record_1424bff00
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
};
int FUN_1424bff00(const Record_1424bff00* record)
{
    return record->unk10;
}
}   // namespace f4m_1424bff00

// @f4 0x1424bff10
namespace f4m_1424bff10 {
extern "C" uint64_t FUN_1424bff10(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424bff10

// @f4 0x1424bff30
namespace f4m_1424bff30 {
extern "C" uint64_t FUN_1424bff30(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424bff30

// @f4 0x1424bff50
namespace f4m_1424bff50 {
extern "C" uint64_t FUN_1424bff50(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424bff50

// @f4 0x1424bff70
namespace f4m_1424bff70 {
extern "C" uint64_t FUN_1424bff70(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_1424bff70

// @f4 0x1424bff90
namespace f4m_1424bff90 {
extern "C" uint64_t FUN_1424bff90(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1424bff90

// @f4 0x1424bffb0
namespace f4m_1424bffb0 {
extern "C" uint64_t FUN_1424bffb0(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    
    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;
    
    uint64_t offset = intermediate + (intermediate * 2);
    
    return rdx + (offset * 8);
}
}   // namespace f4m_1424bffb0

// @f4 0x1424bffd0
namespace f4m_1424bffd0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1424bffd0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1424bffd0

// @f4 0x1424bffe0
namespace f4m_1424bffe0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_1424bffe0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_1424bffe0

// @f4 0x1424bfff0
namespace f4m_1424bfff0 {
// One 0x10-byte slot of a BSTScatterTable: the stored value, then the chain link (null marks a free slot).
struct ScatterTableSlot16
{
    void* value;
    ScatterTableSlot16* next;
};

struct ScatterTableHeader
{
    unsigned int pad00;
    unsigned int capacity;
};

// src: reasoned name (marks every slot of a scatter table's entry block free)
void ScatterTable_ClearSlots_1424bfff0(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_1424bfff0
