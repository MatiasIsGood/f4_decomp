// src/f4staging/f4blk_141700000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>

// @f4 0x14170e000
namespace f4m_14170e000 {
// BSTScatterTableEntry<BSFixedString, int>: one slot of the hash table.
struct BSFixedStringIntEntry {
    void* key;
    uint32_t value;
    BSFixedStringIntEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values int: the counts of a hash table.
struct BSFixedStringIntEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIntEntry* GetNewEntry(BSFixedStringIntEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIntEntry* BSFixedStringIntEntryKernel::GetNewEntry(BSFixedStringIntEntry* entries)
{
    BSFixedStringIntEntry* entry = nullptr;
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
}   // namespace f4m_14170e000

// @f4 0x14170e060
namespace f4m_14170e060 {
// BSTScatterTableEntry<BSFixedString, BSFixedString>: one slot of the hash table.
struct BSFixedStringBSFixedStringEntry {
    void* key;
    void* value;
    BSFixedStringBSFixedStringEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSFixedString: the counts of a hash table.
struct BSFixedStringBSFixedStringEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSFixedStringEntry* FUN_14170e060(BSFixedStringBSFixedStringEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSFixedStringEntry* BSFixedStringBSFixedStringEntryKernel::FUN_14170e060(BSFixedStringBSFixedStringEntry* entries)
{
    BSFixedStringBSFixedStringEntry* entry = nullptr;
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
}   // namespace f4m_14170e060

// @f4 0x14170e1f0
namespace f4m_14170e1f0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14170e1f0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_14170e1f0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14170e1f0::FUN_14170e1f0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14170e1f0

// @f4 0x14170e2a0
namespace f4m_14170e2a0 {
// A node in the B-tree policy.  // src: PDB 1.10.155
struct BTreeNode
{
    void* Entries[6];        // +0x00
    BTreeNode* pNodes[7];    // +0x30
};

// BSTBTreePolicy<...>::MoveToNode  // src: PDB 1.10.155
void FUN_14170e2a0(BTreeNode* apDestNode, unsigned int auiDestIndex, BTreeNode* apSourceNode, unsigned int auiSourceIndex, unsigned int auiCount)
{
    BTreeNode* pSrc = apSourceNode;
    BTreeNode* pDst = apDestNode;
    if (auiCount != 0)
    {
        size_t dstIdx = auiDestIndex;
        size_t byteCount = (size_t)auiCount * 8;
        size_t srcIdx = auiSourceIndex;
        memcpy_s(&pDst->Entries[dstIdx], byteCount, &pSrc->Entries[srcIdx], byteCount);
        memcpy_s(&pDst->pNodes[dstIdx + 1], byteCount, &pSrc->pNodes[srcIdx + 1], byteCount);
    }
}
}   // namespace f4m_14170e2a0

// @f4 0x14170e320
namespace f4m_14170e320 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_14170e320(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_14170e320

// @f4 0x14170e370
namespace f4m_14170e370 {
// Does nothing (an empty override or callback).
void FUN_14170e370()
{
}
}   // namespace f4m_14170e370

// @f4 0x14170e380
namespace f4m_14170e380 {
void* FUN_14170e380(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_14170e380

// @f4 0x14170e390
namespace f4m_14170e390 {
// Returns the address of the object at offset 0x200 from the given base pointer.
char* FUN_14170e390(char* p)
{
    return p + 0x200;
}
}   // namespace f4m_14170e390

// @f4 0x14170e3a0
namespace f4m_14170e3a0 {
void* FUN_14170e3a0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_14170e3a0

// @f4 0x14170e3b0
namespace f4m_14170e3b0 {
void* FUN_14170e3b0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_14170e3b0

// @f4 0x14170e3c0
namespace f4m_14170e3c0 {
void* FUN_14170e3c0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_14170e3c0

// @f4 0x14170e3d0
namespace f4m_14170e3d0 {
void* FUN_14170e3d0(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x200);
}
}   // namespace f4m_14170e3d0

// @f4 0x14170e3e0
namespace f4m_14170e3e0 {
struct Object_14170e3e0
{
    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Returns the 32-bit field at offset 0x8.
uint32_t FUN_14170e3e0(const Object_14170e3e0* object)
{
    return object->value;
}
}   // namespace f4m_14170e3e0

// @f4 0x14170e3f0
namespace f4m_14170e3f0 {
struct Item_14170e3f0
{
    uint8_t unk00[0x10];
};

struct Object_14170e3f0
{
    Item_14170e3f0* FUN_14170e3f0(uint32_t index) const;

    uint8_t unk00[0x18];
    Item_14170e3f0* items; // 0x18
};

// The address of the item at the index.
Item_14170e3f0* Object_14170e3f0::FUN_14170e3f0(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_14170e3f0

// @f4 0x14170e400
namespace f4m_14170e400 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* FUN_14170e400(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_14170e400

// @f4 0x14170e410
namespace f4m_14170e410 {
// src: reasoned; the object whose first word this reports.
struct ValueHolder
{
    int value;              // 0x00
};

int FUN_14170e410(ValueHolder* object)
{
    return object->value;
}
}   // namespace f4m_14170e410

// @f4 0x14170e420
namespace f4m_14170e420 {
// src: reasoned - negated dword field test at 0x38
bool FUN_14170e420(void* self)
{
    return !(*(int*)((char*)self + 0x38));
}
}   // namespace f4m_14170e420

// @f4 0x14170e430
namespace f4m_14170e430 {
// src: reasoned - negated dword field test at 0x38
bool FUN_14170e430(void* self)
{
    return !(*(int*)((char*)self + 0x38));
}
}   // namespace f4m_14170e430

// @f4 0x14170e440
namespace f4m_14170e440 {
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
    uint64_t unk68;
    uint16_t unk70;
    uint8_t unk72;
};

unsigned int FUN_14170e440(UnkObject* self) {
    return self->unk72;
}
}   // namespace f4m_14170e440

// @f4 0x14170e450
namespace f4m_14170e450 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* FUN_14170e450(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_14170e450

// @f4 0x14170e460
namespace f4m_14170e460 {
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
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
};
int FUN_14170e460(const UnknownRecord* record)
{
    return record->unk48;
}
}   // namespace f4m_14170e460

// @f4 0x14170e470
namespace f4m_14170e470 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t FUN_14170e470() const;
};

// The 1-bit field at bit 19.
uint32_t Flags::FUN_14170e470() const
{
    return (bits >> 19) & 1;
}
}   // namespace f4m_14170e470

// @f4 0x14170e480
namespace f4m_14170e480 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t FUN_14170e480() const;
};

// The 1-bit field at bit 16.
uint32_t Flags::FUN_14170e480() const
{
    return (bits >> 16) & 1;
}
}   // namespace f4m_14170e480

// @f4 0x14170e490
namespace f4m_14170e490 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t FUN_14170e490() const;
};

// The 1-bit field at bit 17.
uint32_t Flags::FUN_14170e490() const
{
    return (bits >> 17) & 1;
}
}   // namespace f4m_14170e490

// @f4 0x14170e4a0
namespace f4m_14170e4a0 {
// An object with packed flags at +0x108.  src: reasoned name
struct Flags {
    char unknown000[0x108];
    uint64_t bits;

    uint32_t FUN_14170e4a0() const;
};

// The 1-bit field at bit 18.
uint32_t Flags::FUN_14170e4a0() const
{
    return (bits >> 18) & 1;
}
}   // namespace f4m_14170e4a0

// @f4 0x14170e4b0
namespace f4m_14170e4b0 {
struct Object_14170e4b0
{
    uint8_t unk00[0x28];
    uint32_t value; // 0x28
};

// Returns the 32-bit field at offset 0x28.
uint32_t FUN_14170e4b0(const Object_14170e4b0* object)
{
    return object->value;
}
}   // namespace f4m_14170e4b0

// @f4 0x14170e4c0
namespace f4m_14170e4c0 {
// src: reasoned - indexed pointer at 0x30, index+1
void* FUN_14170e4c0(void* self, unsigned int index)
{
    return ((void**)((char*)self + 0x30))[index + 1];
}
}   // namespace f4m_14170e4c0

// @f4 0x14170e4d0
namespace f4m_14170e4d0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_14170e4d0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_14170e4d0

// @f4 0x14170e4e0
namespace f4m_14170e4e0 {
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
int FUN_14170e4e0(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_14170e4e0

// @f4 0x14170e4f0
namespace f4m_14170e4f0 {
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
int FUN_14170e4f0(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_14170e4f0

// @f4 0x14170e500
namespace f4m_14170e500 {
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
int FUN_14170e500(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_14170e500

// @f4 0x14170e510
namespace f4m_14170e510 {
struct Object_14170e510
{
    uint8_t unk00[0x38];
    uint32_t value; // 0x38
};

// Returns the 32-bit field at offset 0x38.
uint32_t FUN_14170e510(const Object_14170e510* object)
{
    return object->value;
}
}   // namespace f4m_14170e510

// @f4 0x14170e520
namespace f4m_14170e520 {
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
int FUN_14170e520(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_14170e520

// @f4 0x14170e530
namespace f4m_14170e530 {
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
int FUN_14170e530(const UnknownRecord* record)
{
    return record->unk38;
}
}   // namespace f4m_14170e530

// @f4 0x14170e540
namespace f4m_14170e540 {
struct Record_14170e540
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_14170e540(const Record_14170e540* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_14170e540

// @f4 0x14170e550
namespace f4m_14170e550 {
extern char DAT_14609bdd8;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14170e550() const;
};

const void* BGSProcedureRangeExecState::FUN_14170e550() const
{
    return &DAT_14609bdd8;
}
}   // namespace f4m_14170e550

// @f4 0x14170e560
namespace f4m_14170e560 {
extern char DAT_14382e0b0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_14170e560() const;
};

const void* BGSProcedureRangeExecState::FUN_14170e560() const
{
    return &DAT_14382e0b0;
}
}   // namespace f4m_14170e560

// @f4 0x14170e570
namespace f4m_14170e570 {
struct Obj {
    char m_pad_0x0[0x150];
    void* m_value;
};

void* FUN_14170e570(Obj* self) { return self->m_value; }
}   // namespace f4m_14170e570

// @f4 0x14170e580
namespace f4m_14170e580 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void FUN_141b0f450(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void FUN_141b0f2e0(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void FUN_141b107a0(uint32_t* outHash, uint16_t key, uint32_t seed);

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

// BSTScatterTable<uint16_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint16_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void FUN_14170efb0(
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

    // BSTScatterTable<uint16_t, uint64_t>::Grow instantiation; exact owner unverified
    void FUN_14170e580();
};

void BSTScatterTable::FUN_14170e580() {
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
                FUN_141b107a0(&hash, entry->key, 0);
                FUN_14170efb0(this, entries, hash, entry);
            }
            ++entry;
        }
        FUN_141b0f2e0(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14170e580

// @f4 0x14170e690
namespace f4m_14170e690 {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void* FUN_141b0efd0(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);
void FUN_141b10830(uint32_t* hash, void* key, uint32_t seed);
void FUN_14170f100(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void FUN_14170e690(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			FUN_141b10830(&hash, entry->key, 0);
			FUN_14170f100(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
}
}   // namespace f4m_14170e690

// @f4 0x14170e7a0
namespace f4m_14170e7a0 {
// Element of the hashed array (0x18 bytes).
struct Node14170e7a0 {
    void* key;
    void* f08;
    void* f10;
};

// Stand-in (Q5 flagged until include/ has the class).
class Cls14170e7a0 {
public:
    uint32_t unk00;         // +0x00
    uint32_t f04;           // +0x04 count
    uint32_t f08;           // +0x08
    uint32_t f0c;           // +0x0c
    uint32_t unk10;         // +0x10
    uint32_t unk14;         // +0x14
    void* f18;              // +0x18 allocator context
    Node14170e7a0* f20;     // +0x20 data

    void FUN_14170e7a0();
};

extern void* FUN_141b13f70(void*, uint64_t, int);
extern void FUN_141b10830(int*, void*, int);
extern void FUN_14170f250(Cls14170e7a0*, Node14170e7a0*, int, Node14170e7a0*);
extern void FUN_141b14580(void*, void*);

void Cls14170e7a0::FUN_14170e7a0()
{
    uint32_t count = f04;
    Node14170e7a0* old = f20;
    uint32_t cap = count ? count * 2 : 8;
    Node14170e7a0* data = (Node14170e7a0*)FUN_141b13f70(f18, (uint64_t)cap * sizeof(Node14170e7a0), 16);
    f04 = cap;
    f08 = cap;
    f20 = data;
    f0c = cap;
    if (data) {
        Node14170e7a0* q = data;
        for (uint32_t i = cap; i != 0; --i) {
            q->f10 = 0;
            ++q;
        }
    }
    if (old) {
        Node14170e7a0* p = old;
        uint32_t i = count;
        while (i != 0) {
            --i;
            if (p->f10) {
                int h;
                FUN_141b10830(&h, p->key, 0);
                FUN_14170f250(this, f20, h, p);
            }
            ++p;
        }
        FUN_141b14580(f18, old);
    }
}
}   // namespace f4m_14170e7a0

// @f4 0x14170e870
namespace f4m_14170e870 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_14170e870(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_14170e870

// @f4 0x14170e8f0
namespace f4m_14170e8f0 {
struct Node
{
    uint8_t unknown000[0x200];
    Node* unknown200;
};

struct Object
{
    uint8_t unknown000[0x08];
    Node* unknown008;
    Node** unknown010;
    Node* unknown018;
    Node* unknown020;
    void* unknown028;
    Node* unknown030;
};

void FUN_141b138c0(Object* object, Node* node);

void FUN_14170e8f0(Object* object, bool flag)
{
    Node* node = object->unknown008;
    Node* next = node->unknown200;
    if (node == object->unknown018)
    {
        object->unknown010 = &object->unknown008;
        object->unknown028 = NULL;
        object->unknown030 = NULL;
        object->unknown018 = NULL;
    }
    else
    {
        object->unknown030 = next;
    }
    if (flag)
    {
        FUN_141b138c0(object, node);
        object->unknown008 = next;
    }
    else
    {
        node->unknown200 = object->unknown020;
        Node* previousHead = object->unknown008;
        object->unknown008 = next;
        object->unknown020 = previousHead;
    }
}
}   // namespace f4m_14170e8f0

// @f4 0x14170e970
namespace f4m_14170e970 {
// src: PC_PDB_2019 0x14170e970
// `anonymous namespace'::BSResourceAssetLoader::ReplicateLastLoadedHandle (BSAnimation/BShkbUtils.cpp): hands out
// another reference to the animation database entry loaded last, or releases the caller's handle if there is none.

namespace BSResource
{
    struct EntryBase;

    // src: PC_PDB_2019 (BSResource::EntryDBBaseUtil::ReleaseEntryAction)
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };
}

// The animation database entry (BSResource::Entry<BSAnimationDBData*, EntryDBTraits<BShkbHkxDB::DBTraits, ...>::CArgs>).
struct AnimationDBEntry;

// RHandleType<Entry, EntryDB<BShkbHkxDB::DBTraits>>: a counted reference to a database entry.
struct AnimationDBHandle
{
    AnimationDBEntry* pEntry;
};

// EntryQueue<Entry>, one per frame slot of the database.
struct AnimationDBEntryQueue
{
    char data[0x18];
};

// EntryDB<BShkbHkxDB::DBTraits>: the release queues and the current queue index.
struct AnimationDB
{
    char unk0[0x22700];
    AnimationDBEntryQueue kReleaseQueues[32];   // 22700
    uint32_t uiCurrentQueue;                    // 22a00
};

extern AnimationDB* DAT_1438ccfd0;   // the animation database

// BSResource::Replicate<Entry, EntryDB>(RHandleType& arDest, const RHandleType& arSource)
void FUN_14170a550(AnimationDBHandle& arDest, const AnimationDBHandle& arSource);
// BSResource::EntryQueue<Entry>::Push
void FUN_140005280(AnimationDBEntryQueue* apQueue, AnimationDBEntry* apEntry);

// The entry loaded last: an asset record holding its handle at +8.
struct LoadedAnimationAsset
{
    void* pKey;
    AnimationDBHandle kHandle;   // 08
};

namespace
{
    class BSResourceAssetLoader
    {
    public:
        bool ReplicateLastLoadedHandle(AnimationDBHandle& arHandle) const;

        char unk0[0x58];
        LoadedAnimationAsset* pLastLoaded;   // 58
    };

    bool BSResourceAssetLoader::ReplicateLastLoadedHandle(AnimationDBHandle& arHandle) const
    {
        bool bResult = pLastLoaded != 0;
        if (bResult)
        {
            FUN_14170a550(arHandle, pLastLoaded->kHandle);
        }
        else
        {
            AnimationDBEntry* pEntry = arHandle.pEntry;
            if (pEntry)
            {
                arHandle.pEntry = 0;
                AnimationDB* pDB = DAT_1438ccfd0;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(pEntry)))
                {
                    const uint32_t& ruiQueue = pDB->uiCurrentQueue + 31;
                    FUN_140005280(&pDB->kReleaseQueues[ruiQueue & 31], pEntry);
                }
            }
        }
        return bResult;
    }
}
}   // namespace f4m_14170e970

// @f4 0x14170ea10
namespace f4m_14170ea10 {
struct PoolBlock_14170ea10
{
    void* items[32];
    PoolBlock_14170ea10* next;
};

struct BlockPool_14170ea10
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_14170ea10** tailLink;
    PoolBlock_14170ea10* current;
    PoolBlock_14170ea10* freeList;
    void** cursor;
    PoolBlock_14170ea10* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_14170ea10* pool, size_t size);

void** FUN_14170ea10(BlockPool_14170ea10* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_14170ea10* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_14170ea10*)FUN_141b138a0(pool, sizeof(PoolBlock_14170ea10));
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
}   // namespace f4m_14170ea10

// @f4 0x14170eaa0
namespace f4m_14170eaa0 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_14170eaa0(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_14170eaa0

// @f4 0x14170eb30
namespace f4m_14170eb30 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_14170eb30(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_14170eb30

// @f4 0x14170ebc0
namespace f4m_14170ebc0 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x200];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_14170ebc0(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x200) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x208);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x10;
    return slot;
}
}   // namespace f4m_14170ebc0

// @f4 0x14170ec50
namespace f4m_14170ec50 {
struct PoolBlock_14170ec50
{
    void* items[32];
    PoolBlock_14170ec50* next;
};

struct BlockPool_14170ec50
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_14170ec50** tailLink;
    PoolBlock_14170ec50* current;
    PoolBlock_14170ec50* freeList;
    void** cursor;
    PoolBlock_14170ec50* first;
    uint32_t count;
};

void* FUN_141b138a0(BlockPool_14170ec50* pool, size_t size);

void** FUN_14170ec50(BlockPool_14170ec50* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_14170ec50* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_14170ec50*)FUN_141b138a0(pool, sizeof(PoolBlock_14170ec50));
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
}   // namespace f4m_14170ec50

// @f4 0x14170ece0
namespace f4m_14170ece0 {
extern "C" void* FUN_141b138a0(void*, uint32_t sz);
struct Block {
    char data[0x400];
    Block* next;
};
struct Queue {
    uint64_t u0;
    Block* head;
    Block** tailLink;
    Block* tail;
    Block* freeList;
    char* cur;
    char* first;
    uint32_t count;
};
void* FUN_14170ece0(Queue* q) {
    Block* t = q->tail;
    if (!t || q->cur == (char*)t + 0x400) {
        Block* blk = q->freeList;
        if (blk) {
            q->freeList = blk->next;
        } else {
            blk = (Block*)FUN_141b138a0(q, 0x408);
        }
        if (blk) {
            blk->next = 0;
            *q->tailLink = blk;
            q->tailLink = &blk->next;
        }
        q->tail = blk;
        q->cur = (char*)blk;
        if (!q->first) {
            q->first = (char*)blk;
        }
    }
    void* slot = q->cur;
    q->count++;
    q->cur += 0x20;
    return slot;
}
}   // namespace f4m_14170ece0

// @f4 0x14170ed70
namespace f4m_14170ed70 {
// An element of the pool: 48 bytes.
struct PoolItem {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

// A block of 32 items, chained to the next block.
struct PoolBlock {
    PoolItem items[32];
    PoolBlock* next;
};

// The heap the pool takes its blocks from.
struct PoolAllocator {
    void* heap;
};

void* FUN_141b138a0(PoolAllocator* allocator, uint32_t size);

// A growing pool of 48-byte items, allocated 32 at a time; emptied blocks are kept for reuse.
struct ItemPool {
    PoolItem* Allocate();

    PoolAllocator allocator;
    void* unk08;
    PoolBlock** tail;
    PoolBlock* currentBlock;
    PoolBlock* freeBlocks;
    PoolItem* nextItem;
    PoolBlock* firstBlock;
    uint32_t count;
};

// src: reasoned name (hands out the next free item of the arena)
// Returns the next unused item, starting a new block when the current one is full.
PoolItem* ItemPool::Allocate()
{
    if (!currentBlock || nextItem == currentBlock->items + 32) {
        PoolBlock* block;
        if (freeBlocks) {
            block = freeBlocks;
            freeBlocks = block->next;
        } else {
            block = static_cast<PoolBlock*>(FUN_141b138a0(&allocator, sizeof(PoolBlock)));
        }
        if (block) {
            block->next = 0;
            *tail = block;
            tail = &block->next;
        }
        currentBlock = block;
        nextItem = block->items;
        if (!firstBlock) {
            firstBlock = block;
        }
    }
    ++count;
    return nextItem++;
}
}   // namespace f4m_14170ed70

// @f4 0x14170ee40
namespace f4m_14170ee40 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14170ee40(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14170ee40(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14170ee40

// @f4 0x14170ee80
namespace f4m_14170ee80 {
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
    void FUN_14170ee80(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14170ee80(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 24);
}
}   // namespace f4m_14170ee80

// @f4 0x14170eec0
namespace f4m_14170eec0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_14170eec0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_14170eec0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_14170eec0

// @f4 0x14170ef00
namespace f4m_14170ef00 {
struct RefCounted_14170ef00 {
    void** vtable;
    volatile long refCount;
};

struct Entry_14170ef00 {
    RefCounted_14170ef00* ptr;
    uint32_t unk08;
    uint32_t pad0c;
};

struct Container_14170ef00 {
    Entry_14170ef00* data;
};

extern "C" void FUN_14170ef00(Container_14170ef00* self, uint32_t index, Entry_14170ef00* src)
{
    RefCounted_14170ef00* incoming = src->ptr;
    Entry_14170ef00* slot = &self->data[index];
    RefCounted_14170ef00* old = slot->ptr;
    if (old != incoming) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        slot->ptr = incoming;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vt = old->vtable;
                typedef void (*DtorFn)(RefCounted_14170ef00*);
                DtorFn fn = reinterpret_cast<DtorFn>(vt[1]);
                fn(old);
            }
        }
    }
    slot->unk08 = src->unk08;
}
}   // namespace f4m_14170ef00

// @f4 0x14170efb0
namespace f4m_14170efb0 {
struct ScatterEntry
{
    uint16_t key;
    uint16_t pad02[3];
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

extern ScatterEntry* FUN_14170dfa0(ScatterTable* table, ScatterEntry* entries);
extern void FUN_141b107a0(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool FUN_14170efb0(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = FUN_14170dfa0(table, entries);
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
}   // namespace f4m_14170efb0
