// src/f4staging/f4blk_141b00000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x141b00010
namespace f4m_141b00010 {
// FUN_141b00010: drops the oldest slot of a pool that keeps its slots in linked blocks of 32. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[32];
    SlotBlock* next;
};

struct SlotPool
{
    void FUN_141b00010(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void FUN_141b138c0(SlotPool* pool, SlotBlock* block);

void SlotPool::FUN_141b00010(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 32)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            FUN_141b138c0(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_141b00010

// @f4 0x141b00190
namespace f4m_141b00190 {
extern "C" void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);

struct BSTScatterTableEntry140B00190 {
    uint32_t key;
    float value;
    BSTScatterTableEntry140B00190* next;
};

struct BSTScatterTableBase140B00190 {
    uint8_t pad00[0x4];
    uint32_t bucketCount;
    uint8_t pad08[0x8];
    BSTScatterTableEntry140B00190* sentinel;
    uint8_t pad18[0x8];
    BSTScatterTableEntry140B00190* pTable;

    bool GetAtImpl(const uint32_t& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x141b00190
bool BSTScatterTableBase140B00190::GetAtImpl(const uint32_t& aKey, float& aValue) const
{
    uint32_t hash;
    FUN_141b107a0(&hash, aKey, 0);

    BSTScatterTableEntry140B00190* result = 0;
    BSTScatterTableEntry140B00190* buckets = pTable;
    if (buckets) {
        BSTScatterTableEntry140B00190* entry = buckets + (hash & (bucketCount - 1));
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_141b00190

// @f4 0x141b00220
namespace f4m_141b00220 {
struct HashEntry_141b00220
{
    uint64_t value;     // 00
    HashEntry_141b00220* next;    // 08
};

struct HashTable_141b00220
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_141b00220* FUN_141b00220(HashTable_141b00220* table, HashEntry_141b00220* entries)
{
    HashEntry_141b00220* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_141b00220* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_141b00220

// @f4 0x141b00270
namespace f4m_141b00270 {
struct Object_141b00270
{
    uint64_t value; // 0x00
};

// Returns the 64-bit field at offset 0x0.
uint64_t FUN_141b00270(const Object_141b00270* object)
{
    return object->value;
}
}   // namespace f4m_141b00270

// @f4 0x141b00280
namespace f4m_141b00280 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
};


void FUN_141b00280(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s10();
    return;
}
}   // namespace f4m_141b00280

// @f4 0x141b00290
namespace f4m_141b00290 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
};


void FUN_141b00290(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s3();
    return;
}
}   // namespace f4m_141b00290

// @f4 0x141b002a0
namespace f4m_141b002a0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
};


void FUN_141b002a0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s11();
    return;
}
}   // namespace f4m_141b002a0

// @f4 0x141b002b0
namespace f4m_141b002b0 {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
};


void FUN_141b002b0(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s5();
    return;
}
}   // namespace f4m_141b002b0

// @f4 0x141b002c0
namespace f4m_141b002c0 {
extern "C" uint64_t FUN_141b002c0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_141b002c0

// @f4 0x141b002e0
namespace f4m_141b002e0 {
extern "C" uint64_t FUN_141b002e0(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_141b002e0

// @f4 0x141b00300
namespace f4m_141b00300 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_141b00300(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_141b00300

// @f4 0x141b00310
namespace f4m_141b00310 {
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
void ScatterTable_ClearSlots_141b00310(ScatterTableHeader* table, ScatterTableSlot16* slots)
{
    if (slots)
    {
        for (unsigned int i = table->capacity; i != 0; --i, ++slots)
            slots->next = 0;
    }
}
}   // namespace f4m_141b00310

// @f4 0x141b00330
namespace f4m_141b00330 {
// src: reasoned layout: state flags at +0x94
struct Voice_141b00330 {
    char unk00[0x94];
    unsigned int flags;  // 94
};

// src: reasoned; true when flag bit 13 or bit 12 is set. Name unknown.
bool FUN_141b00330(const Voice_141b00330* voice)
{
    return (voice->flags & 0x2000) != 0 || (voice->flags & 0x1000) != 0;
}
}   // namespace f4m_141b00330

// @f4 0x141b00350
namespace f4m_141b00350 {
struct Obj {
    char m_pad_0x0[0x98];
    unsigned m_value;
};

unsigned FUN_141b00350(Obj* self) { return (self->m_value >> 12) & 1; }
}   // namespace f4m_141b00350

// @f4 0x141b00360
namespace f4m_141b00360 {
// An object with packed flags at +0x94.  src: reasoned name
struct Flags {
    char unknown000[0x94];
    uint32_t bits;

    uint32_t FUN_141b00360() const;
};

// The 1-bit field at bit 5.
uint32_t Flags::FUN_141b00360() const
{
    return (bits >> 5) & 1;
}
}   // namespace f4m_141b00360

// @f4 0x141b00370
namespace f4m_141b00370 {
// Does nothing (an empty override or callback).
void FUN_141b00370()
{
}
}   // namespace f4m_141b00370

// @f4 0x141b00380
namespace f4m_141b00380 {
void* FUN_141b00380(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_141b00380

// @f4 0x141b00390
namespace f4m_141b00390 {
void* FUN_141b00390(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_141b00390

// @f4 0x141b003a0
namespace f4m_141b003a0 {
// src: reasoned; a range (count at +4, start at +8)
struct Range_141b003a0 {
    unsigned int unk00;  // 00
    unsigned int count;  // 04
    unsigned int start;  // 08
};

// src: reasoned; true when the position falls inside the range. Name unknown.
bool FUN_141b003a0(const Range_141b003a0* range, unsigned int position)
{
    return position >= range->start && position < range->start + range->count;
}
}   // namespace f4m_141b003a0

// @f4 0x141b003c0
namespace f4m_141b003c0 {
struct Obj {
    char m_pad_0x0[0xc0];
    void* m_value;
};

void* FUN_141b003c0(Obj* self) { return self->m_value; }
}   // namespace f4m_141b003c0

// @f4 0x141b003d0
namespace f4m_141b003d0 {
struct Obj {
    char m_pad[0x84];
    int m_value;
};

int FUN_141b003d0(Obj* self) { return self->m_value; }
}   // namespace f4m_141b003d0

// @f4 0x141b003e0
namespace f4m_141b003e0 {
extern char DAT_142c4bb83;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b003e0() const;
};

const void* BGSProcedureRangeExecState::FUN_141b003e0() const
{
    return &DAT_142c4bb83;
}
}   // namespace f4m_141b003e0

// @f4 0x141b003f0
namespace f4m_141b003f0 {
struct ResourceState
{
    uint32_t PendingCount() const
    {
        return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(this) + 0x38);
    }
};

uint32_t FUN_141b003f0(const ResourceState* state)
{
    return state->PendingCount() == 0;
}
}   // namespace f4m_141b003f0

// @f4 0x141b00400
namespace f4m_141b00400 {
// src: reasoned; a record whose first 16 bits are its type
struct Record_141b00400 {
    unsigned short type;  // 00
};

struct Handle_141b00400 {
    Record_141b00400* record;  // 00
};

// src: reasoned; true when the record type is 0x161. Name unknown.
bool FUN_141b00400(const Handle_141b00400* handle)
{
    return 0x161 == handle->record->type;
}
}   // namespace f4m_141b00400

// @f4 0x141b00410
namespace f4m_141b00410 {
struct Record_141b00410
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
};
unsigned int FUN_141b00410(const Record_141b00410* record)
{
    return record->unk0c & 0x1u;
}
}   // namespace f4m_141b00410

// @f4 0x141b00420
namespace f4m_141b00420 {
struct Obj {
    char m_pad_0x0[0x88];
    void* m_value;
};

void* FUN_141b00420(Obj* self) { return self->m_value; }
}   // namespace f4m_141b00420

// @f4 0x141b00430
namespace f4m_141b00430 {
// movzx eax, byte ptr [rcx + 0x94]. // src: reasoned name

unsigned char FUN_141b00430(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x94);
}
}   // namespace f4m_141b00430

// @f4 0x141b00440
namespace f4m_141b00440 {
struct Obj {
    char m_pad_0x0[0x94];
    unsigned m_value;
};

unsigned FUN_141b00440(Obj* self) { return (self->m_value >> 15) & 1; }
}   // namespace f4m_141b00440

// @f4 0x141b00450
namespace f4m_141b00450 {
bool FUN_141b00450(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x23c) != 0xffffffffu;
}
}   // namespace f4m_141b00450

// @f4 0x141b00460
namespace f4m_141b00460 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
};
int FUN_141b00460(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_141b00460

// @f4 0x141b00470
namespace f4m_141b00470 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint16_t unk22;
};

unsigned int FUN_141b00470(UnkObject* self) {
    return self->unk22;
}
}   // namespace f4m_141b00470

// @f4 0x141b00480
namespace f4m_141b00480 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void* FUN_141b00480(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_141b00480

// @f4 0x141b00490
namespace f4m_141b00490 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    void* unk68;
};

void* FUN_141b00490(UnkObject* self) {
    return self->unk68;
}
}   // namespace f4m_141b00490

// @f4 0x141b004a0
namespace f4m_141b004a0 {
struct Object;

struct Object
{
	char pad00[0x98];
	unsigned int u98;
	char pad9c[0x18c];
	unsigned __int64 u228;
};



unsigned char FUN_141b004a0(Object* apThis)
{
	if (apThis->u228)
	{
	unsigned int v0 = apThis->u98 >> 0x12;
	if (((unsigned char)(v0) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_141b004a0

// @f4 0x141b004c0
namespace f4m_141b004c0 {
extern char DAT_143842ed8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_141b004c0() const;
};

const void* BGSProcedureRangeExecState::FUN_141b004c0() const
{
    return &DAT_143842ed8;
}
}   // namespace f4m_141b004c0

// @f4 0x141b004d0
namespace f4m_141b004d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* FUN_141b004d0(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_141b004d0

// @f4 0x141b004e0
namespace f4m_141b004e0 {
// An object with a 32-bit counter at offset 0x10; the class holding it is not
// known yet. The counter is shared between threads, so it is incremented
// atomically.
struct S_141b004e0_Counter {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    volatile long unk10;
};

void FUN_141b004e0(S_141b004e0_Counter* counter)
{
    _InterlockedIncrement(&counter->unk10);
}
}   // namespace f4m_141b004e0

// @f4 0x141b004f0
namespace f4m_141b004f0 {
void FUN_141af5f40();

void FUN_141b004f0(void)
{
    FUN_141af5f40();
    return;
}
}   // namespace f4m_141b004f0

// @f4 0x141b00500
namespace f4m_141b00500 {
struct Entry_141b00500
{
    uint32_t key;               // 0x00
    char pad04[4];
    void* next;                 // 0x08: null when the slot is empty
};

struct Table_141b00500
{
    void FUN_141b00500();
    void FUN_141b00790(Entry_141b00500* entries, uint32_t hash, Entry_141b00500* entry) throw();

    char pad00[4];
    uint32_t capacity;          // 0x04
    uint32_t freeCount;         // 0x08
    uint32_t field0c;           // 0x0c
    char pad10[8];
    void* allocator;            // 0x18
    Entry_141b00500* entries;   // 0x20
};

void* FUN_141b13f70(void* allocator, size_t size, uint32_t alignment) throw();
void FUN_141b14580(void* allocator, void* block) throw();
uint32_t* FUN_141b107a0(uint32_t* out, uint32_t id, int flag) throw();

// Doubles the entry array (8 entries when empty) and reinserts the existing entries.
void Table_141b00500::FUN_141b00500()
{
    uint32_t oldCapacity = capacity;
    Entry_141b00500* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    Entry_141b00500* newEntries = (Entry_141b00500*)FUN_141b13f70(allocator, (size_t)newCapacity << 4, 0x10);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    field0c = newCapacity;
    if (newEntries && newCapacity)
    {
        Entry_141b00500* e = newEntries;
        for (uint32_t i = newCapacity; i != 0; --i)
        {
            e->next = 0;
            ++e;
        }
    }
    if (oldEntries)
    {
        Entry_141b00500* e = oldEntries;
        while (oldCapacity != 0)
        {
            --oldCapacity;
            if (e->next)
            {
                uint32_t hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_141b00790(entries, hash, e);
            }
            ++e;
        }
        FUN_141b14580(allocator, oldEntries);
    }
}
}   // namespace f4m_141b00500

// @f4 0x141b005d0
namespace f4m_141b005d0 {
struct MemoryManager;

struct SharedResource
{
    volatile long references;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141af7390(SharedResource* resource);
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* allocation, uint32_t alignment);

inline void FreeResource(SharedResource* resource)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, resource, 0);
}

void FUN_141b005d0(SharedResource* resource)
{
    if (resource && !_InterlockedDecrement(&resource->references))
    {
        FUN_141af7390(resource);
        FreeResource(resource);
    }
}
}   // namespace f4m_141b005d0

// @f4 0x141b00620
namespace f4m_141b00620 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void FUN_141b138c0(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void FUN_141b00620(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		FUN_141b138c0(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_141b00620

// @f4 0x141b006a0
namespace f4m_141b006a0 {
struct PoolBlock_141b006a0
{
    void* items[32];
    PoolBlock_141b006a0* next;
};

struct BlockPool_141b006a0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_141b006a0** tailLink;
    PoolBlock_141b006a0* current;
    PoolBlock_141b006a0* freeList;
    void** cursor;
    PoolBlock_141b006a0* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_141b006a0* pool, size_t size);

void** FUN_141b006a0(BlockPool_141b006a0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_141b006a0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_141b006a0*)FUN_141b138a0(pool, sizeof(PoolBlock_141b006a0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_141b006a0

// @f4 0x141b00790
namespace f4m_141b00790 {
struct SetEntry
{
    uint32_t key;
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

extern void FUN_141b107a0(uint32_t* result, uint32_t key, uint32_t seed);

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
bool FUN_141b00790(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
    FUN_141b107a0(&residentHash, bucket->key, 0);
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
}   // namespace f4m_141b00790

// @f4 0x141b00920
namespace f4m_141b00920 {
// A hash map whose entry table sits at +0x20.
struct HashMap_141b00920
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void FUN_141b107a0(uint32_t* hash, uint32_t key, uint32_t seed);
bool FUN_141aff0e0(HashMap_141b00920* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void FUN_141b00500(HashMap_141b00920* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, key, 0);
    return hash;
}

void FUN_141b00920(HashMap_141b00920* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!FUN_141aff0e0(map, map->entries, hash, key, value, &existed))
    {
        FUN_141b00500(map);
    }
}
}   // namespace f4m_141b00920

// @f4 0x141b00b00
namespace f4m_141b00b00 {
// Returns the current position as a (pointer, node) iterator: when the read and write positions meet it reports the
// write position (moved to the next block when it has run past the current block's end), otherwise the read
// position of the current node.

struct BlockIterator
{
	BlockIterator(uint8_t* a_ptr, void* a_node) : ptr(a_ptr), node(a_node) {}

	uint8_t* ptr;  // 00
	void* node;    // 08
};

struct BlockQueue
{
	BlockIterator FUN_141b00b00() const;

	uint8_t* WritePosition() const
	{
		uint8_t* position = write;
		if (block) {
			uint8_t** next = reinterpret_cast<uint8_t**>(block + 0x100);
			if (position >= reinterpret_cast<uint8_t*>(next) && *next)
				position = *next;
		}
		return position;
	}

	uint64_t unk00;   // 00
	void* node;       // 08
	uint64_t unk10;   // 10
	uint8_t* block;   // 18
	uint64_t unk20;   // 20
	uint8_t* write;   // 28
	uint8_t* read;    // 30
};

BlockIterator BlockQueue::FUN_141b00b00() const
{
	return read == write ? BlockIterator(WritePosition(), 0) : BlockIterator(node ? read : 0, node);
}
}   // namespace f4m_141b00b00

// @f4 0x141b00b70
namespace f4m_141b00b70 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* FUN_141b00b70(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_141b00b70

// @f4 0x141b00f54
namespace f4m_141b00f54 {
struct RegistrationProperties_141b00f54 {
    uint8_t unk00[0x42c];                                    
};

struct Object_141b00f54 {
    void* unk00;                                             
    const RegistrationProperties_141b00f54* properties;      
};

extern "C" void* (*DAT_142c185f0)(uint64_t size);
extern "C" void FUN_142936d44(void* dest, const void* src, uint64_t size);

// src: PC_PDB_2019 0x141b00f54
int32_t FUN_141b00f54(Object_141b00f54* self, RegistrationProperties_141b00f54** result)
{
    RegistrationProperties_141b00f54* copy = (RegistrationProperties_141b00f54*)DAT_142c185f0(0x42c);
    int32_t mask = ~(copy != 0 ? -1 : 0);
    int32_t status = mask & (int32_t)0x8007000E;
    if (status >= 0) {
        FUN_142936d44(copy, self->properties, 0x42c);
        *result = copy;
    }
    return status;
}
}   // namespace f4m_141b00f54

// @f4 0x141b00fe8
namespace f4m_141b00fe8 {
extern "C" float (__stdcall *DAT_142c17d08)(float);

float FUN_141b00fe8(float angle)
{
    return angle - DAT_142c17d08(angle / 360.0f) * 360.0f;
}
}   // namespace f4m_141b00fe8
