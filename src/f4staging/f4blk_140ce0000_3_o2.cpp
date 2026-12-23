// src/f4staging/f4blk_140ce0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"

// @f4 0x140ce3000
namespace f4m_140ce3000 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140ce3000(bool enable);
};

void NiCamera::FUN_140ce3000(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140ce3000

// @f4 0x140ce3030
namespace f4m_140ce3030 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void FUN_141b114b0(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void FUN_140ce3030(bool enable);
};

void NiCamera::FUN_140ce3030(bool enable)
{
    if (unk08) {
        if (enable) {
            FUN_141b114b0(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_140ce3030

// @f4 0x140ce3060
namespace f4m_140ce3060 {
extern void FUN_140ce0ac0(void* self, void* a2, uint32_t* a3, bool flag);
extern void FUN_141b138c0(void* self, void* node);

void FUN_140ce3060(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    FUN_140ce0ac0(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x40);
            FUN_141b138c0(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace f4m_140ce3060

// @f4 0x140ce30e0
namespace f4m_140ce30e0 {
struct Object;
struct BGSLoadFormData;

struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
};

struct BGSLoadFormData
{
    Object* CreateDataCopy();

    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint64_t unknown020;
};

extern uint8_t DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
Object* FUN_141b0efd0(uint8_t*, uint64_t, uint32_t, bool);  // MemoryManager::Allocate (src: f4decomp symbol map)
void FUN_141b0f450(uint8_t*, uint32_t*);

// src: PDB 1.10.155 (function name, class names)
Object* BGSLoadFormData::CreateDataCopy()
{
    Object* object;

    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    object = FUN_141b0efd0(DAT_1438cc980, 0x28, 0, false);
    if (object != NULL)
    {
        object->unknown000 = this->unknown000;
        object->unknown008 = this->unknown008;
        object->unknown010 = this->unknown010;
        object->unknown018 = this->unknown018;
        object->unknown020 = this->unknown020;
        return object;
    }
    return NULL;
}
}   // namespace f4m_140ce30e0

// @f4 0x140ce3160
namespace f4m_140ce3160 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void FUN_141b0f450(MemoryManager* manager, uint32_t* initState);
extern void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

void FUN_140ce3160(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);

    FUN_141b0f2e0(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140ce3160

// @f4 0x140ce31a0
namespace f4m_140ce31a0 {
struct Item_142840eb0 {
    char pad00[0x40];
    Item_142840eb0* next;  // 40
    char pad48[0x20];
    uint32_t state;        // 68
};
struct Pool_142840eb0 {
    char pad00[0xc];
    int32_t used;              // 0C
    char pad10[8];
    Item_142840eb0* free;      // 18
};
void FUN_141b138c0(Pool_142840eb0* pool, Item_142840eb0* item);

// Returns the item: released through FUN_141b138c0 when discarding, else pushed on the free list.
void FUN_140ce31a0(Pool_142840eb0* pool, Item_142840eb0* item, bool discard)
{
    if (discard) {
        FUN_141b138c0(pool, item);
        pool->used -= 4;
        return;
    }
    Item_142840eb0* head = pool->free;
    item->state = 0;
    item->next = head;
    pool->free = item;
}
}   // namespace f4m_140ce31a0

// @f4 0x140ce3380
namespace f4m_140ce3380 {
struct Entry_140ce3380
{
	__int64 key;
	int value;
};

struct Node_140ce3380
{
	Entry_140ce3380 entries[4];
	Node_140ce3380* children[5];
	unsigned int count;
};

struct ExtractValueFunctor_140ce3380
{
	int* pValue;

	void operator()(const Entry_140ce3380& e) { *pValue = e.value; }
};

// src: PC_PDB_2019 0x140ce3380
class ExpiredCellTree_140ce3380
{
public:
	static bool Search(const Node_140ce3380* apNode, const __int64& arKey, ExtractValueFunctor_140ce3380& arFunctor)
	{
		bool bFound = false;
		do
		{
			unsigned int count = apNode->count;
			unsigned int lo = 0;
			unsigned int hi = count;
			if (count != 0)
			{
				__int64 key = arKey;
				do
				{
					unsigned int mid = (lo + hi) >> 1;
					if (key <= apNode->entries[mid].key)
						hi = mid;
					else
						lo = mid + 1;
				} while (lo < hi);
				if (hi < count && apNode->entries[hi].key == key)
				{
					bFound = true;
					arFunctor(apNode->entries[hi]);
					break;
				}
			}
			apNode = apNode->children[hi];
		} while (apNode);
		return bFound;
	}

	bool FUN_140ce3380(const __int64& arKey, int& arValue) const;

	void* unk00;
	unsigned int unk08;
	unsigned int unk0C;
	Node_140ce3380* root;
};

bool ExpiredCellTree_140ce3380::FUN_140ce3380(const __int64& arKey, int& arValue) const
{
	ExtractValueFunctor_140ce3380 functor = { &arValue };
	bool bFound = false;
	if (root)
		bFound = Search(root, arKey, functor);
	return bFound;
}
}   // namespace f4m_140ce3380

// @f4 0x140ce35d0
namespace f4m_140ce35d0 {
struct HashEntry_140ce35d0
{
    uint64_t value;     // 00
    HashEntry_140ce35d0* next;    // 08
};

struct HashTable_140ce35d0
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140ce35d0* FUN_140ce35d0(HashTable_140ce35d0* table, HashEntry_140ce35d0* entries)
{
    HashEntry_140ce35d0* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140ce35d0* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140ce35d0

// @f4 0x140ce3620
namespace f4m_140ce3620 {
// A 32-byte element; +0x18 is an optional pointer.  src: reasoned name
struct Element {
    uint8_t m_pad00[0x18];
    void* m_field18;  // +0x18
};

// Returns the first element in [begin, end) whose +0x18 pointer is null, or
// end when none is.  src: reasoned name
Element* FindEmptyElement(Element* begin, Element* end)
{
    for (;;) {
        bool stop = begin >= end || begin->m_field18 != NULL;
        if (stop)
            break;
        ++begin;
    }
    return begin;
}
}   // namespace f4m_140ce3620

// @f4 0x140ce3640
namespace f4m_140ce3640 {
// Identity accessor: hands the object pointer back unchanged.
void* FUN_140ce3640(void* object)
{
    return object;
}
}   // namespace f4m_140ce3640

// @f4 0x140ce3650
namespace f4m_140ce3650 {
struct Record_140ce3650
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    bool flag : 1;
};
bool FUN_140ce3650(const Record_140ce3650* record)
{
    return record->flag;
}
}   // namespace f4m_140ce3650

// @f4 0x140ce3660
namespace f4m_140ce3660 {
// FUN_140ce3660: entry a_index of the pointer array at +0x18, or null when a_index is not below the count at +0x28.
// src: reasoned (name unknown)
struct Object_140ce3660 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    void**   data;  // 18
    uint32_t capacity;  // 20
    uint32_t unk24;  // 24
    uint32_t count;  // 28

    void* FUN_140ce3660(uint32_t a_index);
};

void* Object_140ce3660::FUN_140ce3660(uint32_t a_index)
{
    return a_index < count ? data[a_index] : 0;
}
}   // namespace f4m_140ce3660

// @f4 0x140ce3680
namespace f4m_140ce3680 {
// The record an entry points to: its second byte is read.
struct EntryData
{
	unsigned char m_kind;   // 00
	unsigned char m_value;  // 01
};

// An entry holding a pointer to its data at +0.
struct DataEntry
{
	EntryData* m_data;  // 00

	unsigned char FUN_140ce3680() const;
};

// Returns the second byte of the entry's data.
unsigned char DataEntry::FUN_140ce3680() const
{
	return m_data->m_value;
}
}   // namespace f4m_140ce3680

// @f4 0x140ce3690
namespace f4m_140ce3690 {
extern "C" uint64_t FUN_140ce3690(void* rcx, uint64_t rdx, uint32_t r8)
{
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);
    uint64_t result = static_cast<uint64_t>(val - 1);
    result &= r8;
    result <<= 4;
    result += rdx;

    return result;
}
}   // namespace f4m_140ce3690

// @f4 0x140ce36b0
namespace f4m_140ce36b0 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int FUN_140ce36b0(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace f4m_140ce36b0

// @f4 0x140ce36c0
namespace f4m_140ce36c0 {
void FUN_140ce5130(int, int);

void FUN_140ce36c0()
{
    FUN_140ce5130(0, 0xc);
}
}   // namespace f4m_140ce36c0

// @f4 0x140ce36d0
namespace f4m_140ce36d0 {
void FUN_140ce5130(uint32_t, uint32_t);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_140ce36d0()
{
    uint32_t value1 = 0x76 - 0x12;
    FUN_140ce5130(value1, 0x76);
}
}   // namespace f4m_140ce36d0

// @f4 0x140ce36e0
namespace f4m_140ce36e0 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140ce36e0 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140ce36e0(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140ce36e0::FUN_140ce36e0(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140ce36e0

// @f4 0x140ce3720
namespace f4m_140ce3720 {
// Reserve the first block through the allocator functor.
bool FUN_141b10d50(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray140ce3720 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool FUN_140ce3720(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray140ce3720::FUN_140ce3720(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return FUN_141b10d50(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_140ce3720

// @f4 0x140ce3780
namespace f4m_140ce3780 {
// FUN_140ce3780: copies a run of entries from another set into this one: the 16-byte parts (from +0) and the 8-byte
// parts (from +0x48) of the given count, starting at the given positions on each side. The set and its parts are
// private stand-ins in own words (four entries per part array, as the offsets give).

struct WidePart
{
    uint8_t unknown000[0x10];
};

struct NarrowPart
{
    uint8_t unknown000[0x8];
};

struct EntrySet
{
    void FUN_140ce3780(uint32_t index, const EntrySet& source, uint32_t sourceIndex, uint32_t count);

    WidePart wide[4];
    uint8_t unknown040[0x8];
    NarrowPart narrow[4];
};

void EntrySet::FUN_140ce3780(uint32_t index, const EntrySet& source, uint32_t sourceIndex, uint32_t count)
{
    if (count)
    {
        memcpy_s(&wide[index], count * sizeof(WidePart), &source.wide[sourceIndex], count * sizeof(WidePart));
        memcpy_s(&narrow[index], count * sizeof(NarrowPart), &source.narrow[sourceIndex], count * sizeof(NarrowPart));
    }
}
}   // namespace f4m_140ce3780

// @f4 0x140ce3820
namespace f4m_140ce3820 {
extern void* FUN_141b138a0(void* pool, uint32_t size);

void* FUN_140ce3820(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x40);
    } else {
        node = static_cast<uint8_t*>(FUN_141b138a0(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 4;
    }
    *reinterpret_cast<void**>(node + 0x40) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace f4m_140ce3820

// @f4 0x140ce3870
namespace f4m_140ce3870 {
// Does nothing (an empty override or callback).
void FUN_140ce3870()
{
}
}   // namespace f4m_140ce3870

// @f4 0x140ce3880
namespace f4m_140ce3880 {
// Identity accessor: hands the object pointer back unchanged.
void* FUN_140ce3880(void* object)
{
    return object;
}
}   // namespace f4m_140ce3880

// @f4 0x140ce3890
namespace f4m_140ce3890 {
struct UnkObject_140ce3890;

// Returns the object it was given (identity accessor).
UnkObject_140ce3890* FUN_140ce3890(UnkObject_140ce3890* self)
{
    return self;
}
}   // namespace f4m_140ce3890

// @f4 0x140ce38a0
namespace f4m_140ce38a0 {
struct UnkObject_140ce38a0
{
    void* unk00;
};

// Returns the first stored pointer.
void* FUN_140ce38a0(UnkObject_140ce38a0* self)
{
    return self->unk00;
}
}   // namespace f4m_140ce38a0

// @f4 0x140ce38b0
namespace f4m_140ce38b0 {
struct Object_140ce38b0
{
    void* FUN_140ce38b0(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object_140ce38b0::FUN_140ce38b0(uint32_t index) const
{
    return items[index];
}
}   // namespace f4m_140ce38b0

// @f4 0x140ce38c0
namespace f4m_140ce38c0 {
struct Object_140ce38c0
{
    void* FUN_140ce38c0(uint32_t index) const;

    uint8_t unk00[0x40];
    void* items[1]; // 0x40
};

// Returns the item at the index.
void* Object_140ce38c0::FUN_140ce38c0(uint32_t index) const
{
    return items[index + 1];
}
}   // namespace f4m_140ce38c0

// @f4 0x140ce38d0
namespace f4m_140ce38d0 {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int FUN_140ce38d0(Obj* self) { return self->m_a - self->m_b; }
}   // namespace f4m_140ce38d0

// @f4 0x140ce38e0
namespace f4m_140ce38e0 {
struct Record_140ce38e0
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int FUN_140ce38e0(const Record_140ce38e0* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace f4m_140ce38e0

// @f4 0x140ce38f0
namespace f4m_140ce38f0 {
extern char DAT_1437898b0;

class BGSProcedureRangeExecState
{
public:
    const void* FUN_140ce38f0() const;
};

const void* BGSProcedureRangeExecState::FUN_140ce38f0() const
{
    return &DAT_1437898b0;
}
}   // namespace f4m_140ce38f0

// @f4 0x140ce3900
namespace f4m_140ce3900 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_140ce3900(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140ce3900

// @f4 0x140ce3910
namespace f4m_140ce3910 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* FUN_140ce3910(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140ce3910

// @f4 0x140ce3920
namespace f4m_140ce3920 {
struct UnkObject_140ce3920
{
    __int64 unk00;
    int unk08;
};

// Returns the 32-bit value stored at offset 8.
int FUN_140ce3920(UnkObject_140ce3920* self)
{
    return self->unk08;
}
}   // namespace f4m_140ce3920

// @f4 0x140ce3930
namespace f4m_140ce3930 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);
void FUN_141b107a0(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140ce3930
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140ce3930* next;
};

struct Table_FUN_140ce3930
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140ce3930* entries;
};

void FUN_140ce3dd0(Table_FUN_140ce3930* table, Entry_FUN_140ce3930* entries, unsigned int hash, Entry_FUN_140ce3930* source);

void FUN_140ce3930(Table_FUN_140ce3930* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140ce3930* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140ce3930* entries = (Entry_FUN_140ce3930*)FUN_141b0efd0(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140ce3930), 0, false);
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
        Entry_FUN_140ce3930* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                FUN_141b107a0(&hash, e->key, 0);
                FUN_140ce3dd0(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140ce3930

// @f4 0x140ce3a40
namespace f4m_140ce3a40 {
struct UnkMap_140ce3a40
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140ce3a40
{
    uint64_t unk00;
    UnkMap_140ce3a40 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140ce0ba0(UnkMap_140ce3a40* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140ce3a40(UnkOwner_140ce3a40* a_this, const uint32_t* a_key)
{
    UnkMap_140ce3a40* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140ce0ba0(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140ce3a40

// @f4 0x140ce3a90
namespace f4m_140ce3a90 {
struct UnkMap_140ce3a90
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner_140ce3a90
{
    uint64_t unk00;
    UnkMap_140ce3a90 map;  // 08
};

void FUN_141b107a0(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool FUN_140ce0c60(UnkMap_140ce3a90* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool FUN_140ce3a90(UnkOwner_140ce3a90* a_this, const uint32_t* a_key)
{
    UnkMap_140ce3a90* map = &a_this->map;
    bool result;
    uint32_t hash;
    FUN_141b107a0(&hash, *a_key, 0);
    return FUN_140ce0c60(map, map->entries, hash, a_key, &result);
}
}   // namespace f4m_140ce3a90

// @f4 0x140ce3ae0
namespace f4m_140ce3ae0 {
struct ScatterTable64;
struct ScatterTableEntry64;

// The removed entry's copy.  src: reasoned name
struct RemovedEntry {
    uint64_t key;
    uint64_t value;
};

bool FUN_140ce0ba0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key, RemovedEntry* removed);

// Removes the key, discarding the removed entry.
bool FUN_140ce3ae0(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t count, const uint64_t* key)
{
    RemovedEntry removed;
    return FUN_140ce0ba0(table, entries, count, key, &removed);
}
}   // namespace f4m_140ce3ae0

// @f4 0x140ce3b00
namespace f4m_140ce3b00 {
// src: PDB 1.10.155 - BSTScatterTableKernel<...>::AlwaysMatchFunctor: stateless
// predicate that matches any key.
struct AlwaysMatchFunctor  // src: PDB 1.10.155
{
};

// src: PDB 1.10.155 - BSTScatterTableKernel<...>::ConditionalRemoveAt, invoked with the
// always-matching predicate.
bool FUN_140ce0c60(void *apThis, void *apTable, unsigned int auiHashValue,
    const unsigned int *aKey, const AlwaysMatchFunctor *apFunctor);

// src: PDB 1.10.155 - BSTScatterTableKernel<...>::Remove: erases the entry for aKey.
bool FUN_140ce3b00(void *apThis, void *apTable, unsigned int auiHashValue,
    const unsigned int *aKey)
{
    AlwaysMatchFunctor matcher;
    return FUN_140ce0c60(apThis, apTable, auiHashValue, aKey, &matcher);
}
}   // namespace f4m_140ce3b00

// @f4 0x140ce3b20
namespace f4m_140ce3b20 {
struct UnkMap_140ce3b20
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140ce0ba0(UnkMap_140ce3b20* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140ce3b20(UnkMap_140ce3b20* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140ce0ba0(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140ce3b20

// @f4 0x140ce3b70
namespace f4m_140ce3b70 {
struct UnkMap_140ce3b70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void FUN_141b107a0(uint32_t* out, uint32_t key, uint32_t seed);
void* FUN_140ce0c60(UnkMap_140ce3b70* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* FUN_140ce3b70(UnkMap_140ce3b70* map, const uint32_t* key)
{
    uint32_t hash;
    FUN_141b107a0(&hash, *key, 0);
    bool found;
    return FUN_140ce0c60(map, map->entries, hash, key, &found);
}
}   // namespace f4m_140ce3b70

// @f4 0x140ce3cb0
namespace f4m_140ce3cb0 {
struct LockGuard {
    explicit LockGuard(BSSpinLock* l) : target(l) {
        target->Lock();
    }
    ~LockGuard() {
        if (target) {
            target->Unlock();
        }
    }
    BSSpinLock* target;
};

struct Obj_140ce3cb0 {
    uint8_t unk00[0x30];
    uint8_t sub30[0x60];
    BSSpinLock lock;
};

extern "C" void FUN_140cfcb90(void* sub, uint32_t a, uint32_t b);

void FUN_140ce3cb0(Obj_140ce3cb0* self, uint32_t a, uint32_t b) {
    LockGuard guard(&self->lock);
    FUN_140cfcb90(self->sub30, a, b);
}
}   // namespace f4m_140ce3cb0

// @f4 0x140ce3d60
namespace f4m_140ce3d60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140ce3d60(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140ce3d60(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140ce3d60

// @f4 0x140ce3dd0
namespace f4m_140ce3dd0 {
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
bool FUN_140ce3dd0(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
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
}   // namespace f4m_140ce3dd0

// @f4 0x140ce3f60
namespace f4m_140ce3f60 {
// BSTBTreePolicy<__int64,int,ExpiredCellMapEntry,BSTObjectArenaScrapAlloc,128,0>::SetAtImpl  // src: PDB 1.10.155
struct ExpiredCellMapEntry
{
    __int64 iKey;
    int iValue;
    int pad;
};

struct TreeNode
{
    ExpiredCellMapEntry Entries[4];
    TreeNode* pNodes[5];
    unsigned int uiUsedEntries;
};

struct TreePolicy
{
    char allocatorBase[8];
    unsigned int uiActiveEntry;
    unsigned int uiAllocatedSize;
    TreeNode* pRoot;
    TreeNode* pAvailNodes;
};

struct NoOpFunctor
{
};

struct EntryAccum
{
    ExpiredCellMapEntry Entry;
    TreeNode* pNode;
};

struct PreviousValueDetect
{
    NoOpFunctor* rHandler;
    unsigned int uiUniqueKey;
};

TreeNode* FUN_141b138a0(TreePolicy* allocator, unsigned int size);
bool FUN_140ce12b0(TreePolicy* p, TreeNode* pRoot, unsigned int* uiHeightModified,
                   EntryAccum* pAccum, const __int64* arKey, const int* arValue,
                   PreviousValueDetect* pPreviousValue, bool bAllowReplace);

bool FUN_140ce3f60(TreePolicy* p, const __int64* arKey, const int* arValue)
{
    TreeNode* pAvailNodes;
    TreeNode* pRoot;
    NoOpFunctor functor;
    PreviousValueDetect previousValue;
    EntryAccum accum;
    unsigned int uiHeightModified;
    bool bResult;

    if (p->pRoot == nullptr)
    {
        pAvailNodes = p->pAvailNodes;
        if (pAvailNodes != nullptr)
        {
            p->pAvailNodes = pAvailNodes->pNodes[0];
        }
        else
        {
            pAvailNodes = FUN_141b138a0(p, 0x80);
            p->uiAllocatedSize += 4;
        }
        pAvailNodes->uiUsedEntries = 0;
        p->pRoot = pAvailNodes;
        pAvailNodes->pNodes[0] = nullptr;
    }

    pRoot = p->pRoot;
    previousValue.rHandler = &functor;
    accum.Entry.iKey = 0;
    accum.Entry.iValue = 0;
    accum.pNode = nullptr;
    uiHeightModified = 0;
    previousValue.uiUniqueKey = 1;

    bResult = FUN_140ce12b0(p, pRoot, &uiHeightModified, &accum, arKey, arValue,
                            &previousValue, false);

    if (uiHeightModified != 0)
    {
        TreeNode* pNewRoot = p->pAvailNodes;
        if (pNewRoot != nullptr)
        {
            p->pAvailNodes = pNewRoot->pNodes[0];
        }
        else
        {
            pNewRoot = FUN_141b138a0(p, 0x80);
            p->uiAllocatedSize += 4;
        }
        pNewRoot->uiUsedEntries = 1;
        pNewRoot->pNodes[0] = pRoot;
        pNewRoot->Entries[0].iKey = accum.Entry.iKey;
        pNewRoot->Entries[0].iValue = accum.Entry.iValue;
        pNewRoot->pNodes[1] = accum.pNode;
        p->pRoot = pNewRoot;
    }

    p->uiActiveEntry += previousValue.uiUniqueKey;
    return bResult;
}
}   // namespace f4m_140ce3f60
