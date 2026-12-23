// src/f4staging/f4blk_140580000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>

// @f4 0x1405860a0
namespace f4m_1405860a0 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_1405860a0
{
	uintptr_t key;
	void* value;
	Entry_FUN_1405860a0* next;
};

struct Table_FUN_1405860a0
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_1405860a0* entries;

	void FUN_1405873f0(Entry_FUN_1405860a0* a_entries, uintptr_t a_index, Entry_FUN_1405860a0* a_entry);
	void FUN_1405860a0();
};

void Table_FUN_1405860a0::FUN_1405860a0()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_1405860a0* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_1405860a0* block = (Entry_FUN_1405860a0*)FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_1405860a0), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_1405860a0* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				FUN_1405873f0(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_1405860a0

// @f4 0x1405861b0
namespace f4m_1405861b0 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_1405861b0
{
	uintptr_t key;
	void* value;
	Entry_FUN_1405861b0* next;
};

struct Table_FUN_1405861b0
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_1405861b0* entries;

	void FUN_140587540(Entry_FUN_1405861b0* a_entries, uintptr_t a_index, Entry_FUN_1405861b0* a_entry);
	void FUN_1405861b0();
};

void Table_FUN_1405861b0::FUN_1405861b0()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_1405861b0* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_1405861b0* block = (Entry_FUN_1405861b0*)FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_1405861b0), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_1405861b0* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				FUN_140587540(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_1405861b0

// @f4 0x1405862c0
namespace f4m_1405862c0 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_1405862c0
{
	uintptr_t key;
	void* value;
	Entry_FUN_1405862c0* next;
};

struct Table_FUN_1405862c0
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_1405862c0* entries;

	void FUN_140587690(Entry_FUN_1405862c0* a_entries, uintptr_t a_index, Entry_FUN_1405862c0* a_entry);
	void FUN_1405862c0();
};

void Table_FUN_1405862c0::FUN_1405862c0()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_1405862c0* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_1405862c0* block = (Entry_FUN_1405862c0*)FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_1405862c0), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_1405862c0* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				FUN_140587690(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_1405862c0

// @f4 0x1405863d0
namespace f4m_1405863d0 {
// Grows a hash table with pointer keys: doubles the entry count (8 when empty),
// allocates a fresh entry block on the game heap, clears every chain link, then
// re-inserts each used entry of the old block and frees the old block.
void FUN_141b0f450(void* heap, void* initState);
void* FUN_141b0efd0(void* heap, size_t size, unsigned int alignment, bool aligned);
void FUN_141b0f2e0(void* heap, void* memory, bool aligned);

extern int DAT_1438cce00;
extern char DAT_1438cc980;

struct Entry_FUN_1405863d0
{
	uintptr_t key;
	void* value;
	Entry_FUN_1405863d0* next;
};

struct Table_FUN_1405863d0
{
	uint32_t pad00;
	uint32_t capacity;
	uint32_t free;
	uint32_t good;
	void* sentinel;
	void* pad18;
	Entry_FUN_1405863d0* entries;

	void FUN_1405877e0(Entry_FUN_1405863d0* a_entries, uintptr_t a_index, Entry_FUN_1405863d0* a_entry);
	void FUN_1405863d0();
};

void Table_FUN_1405863d0::FUN_1405863d0()
{
	uint32_t oldCapacity = capacity;
	Entry_FUN_1405863d0* oldEntries = entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;

	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	Entry_FUN_1405863d0* block = (Entry_FUN_1405863d0*)FUN_141b0efd0(&DAT_1438cc980, newCapacity * sizeof(Entry_FUN_1405863d0), 0, false);
	capacity = newCapacity;
	free = newCapacity;
	entries = block;
	good = newCapacity;
	if (block) {
		for (uint32_t n = newCapacity; n; --n, ++block)
			block->next = 0;
	}

	if (oldEntries) {
		Entry_FUN_1405863d0* entry = oldEntries;
		for (uint32_t left = oldCapacity; left; ) {
			--left;
			if (entry->next)
				FUN_1405877e0(entries, entry->key >> 3, entry);
			++entry;
		}
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, oldEntries, false);
	}
}
}   // namespace f4m_1405863d0

// @f4 0x1405864e0
namespace f4m_1405864e0 {
void FUN_1405864e0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1405864e0

// @f4 0x140586540
namespace f4m_140586540 {
void FUN_140586540(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_140586540

// @f4 0x1405865a0
namespace f4m_1405865a0 {
void FUN_1405865a0(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace f4m_1405865a0

// @f4 0x140586600
namespace f4m_140586600 {
void FUN_14057ec50(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586600(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	FUN_14057ec50(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586600

// @f4 0x140586630
namespace f4m_140586630 {
struct Inner_140586630
{
    char pad[0x20];
    void* table;                // 0x20

    void FUN_14057ed20(void* table, uint32_t index, uint64_t* key, void** out);
};

struct Outer_140586630
{
    uint64_t pad00;
    Inner_140586630 inner;      // 0x08

    void FUN_140586630(uint64_t* key);
};

void Outer_140586630::FUN_140586630(uint64_t* key)
{
    void* out;
    Inner_140586630* p = &inner;
    p->FUN_14057ed20(p->table, (uint32_t)(*key >> 3), key, &out);
}
}   // namespace f4m_140586630

// @f4 0x140586660
namespace f4m_140586660 {
void FUN_14057edf0(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586660(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	FUN_14057edf0(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586660

// @f4 0x140586690
namespace f4m_140586690 {
void FUN_14057eec0(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586690(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	FUN_14057eec0(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586690

// @f4 0x1405866c0
namespace f4m_1405866c0 {
void FUN_14057ef90(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_1405866c0(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	FUN_14057ef90(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405866c0

// @f4 0x1405866f0
namespace f4m_1405866f0 {
// The engine's scatter hash table: bucket heads are entries themselves; a chain ends at the table's sentinel entry.
struct ScatterTableEntry {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable {
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t count;
    uint32_t unknown0C;
    ScatterTableEntry* sentinel;
    void* unknown18;
    ScatterTableEntry* entries;
};

struct TableOwner {
    void* unknown0;
    ScatterTable table;
};

bool FUN_14057f060(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key, uint64_t* value);

// Erases the entry stored under a key and returns its value through `value`.
void FUN_1405866f0(TableOwner* owner, const uint64_t* key)
{
    ScatterTable& table = owner->table;
    uint64_t value;
    FUN_14057f060(&table, table.entries, (uint32_t)(*key >> 3), key, &value);
}
}   // namespace f4m_1405866f0

// @f4 0x140586720
namespace f4m_140586720 {
void FUN_14057f130(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586720(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	FUN_14057f130(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586720

// @f4 0x140586750
namespace f4m_140586750 {
void FUN_14057f200(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586750(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	FUN_14057f200(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586750

// @f4 0x140586780
namespace f4m_140586780 {
void FUN_14057f2d0(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586780(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	FUN_14057f2d0(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586780

// @f4 0x1405867b0
namespace f4m_1405867b0 {
void FUN_14057f3a0(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_1405867b0(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	char* pBase = apThis + 8;
	FUN_14057f3a0(pBase, *reinterpret_cast<void**>(pBase + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405867b0

// @f4 0x1405867e0
namespace f4m_1405867e0 {
uintptr_t FUN_14057ec50(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1405867e0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14057ec50(self, a, b, c, scratch);
}
}   // namespace f4m_1405867e0

// @f4 0x140586800
namespace f4m_140586800 {
uintptr_t FUN_14057ed20(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140586800(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14057ed20(self, a, b, c, scratch);
}
}   // namespace f4m_140586800

// @f4 0x140586820
namespace f4m_140586820 {
uintptr_t FUN_14057edf0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140586820(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14057edf0(self, a, b, c, scratch);
}
}   // namespace f4m_140586820

// @f4 0x140586840
namespace f4m_140586840 {
uintptr_t FUN_14057eec0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140586840(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14057eec0(self, a, b, c, scratch);
}
}   // namespace f4m_140586840

// @f4 0x140586860
namespace f4m_140586860 {
uintptr_t FUN_14057ef90(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140586860(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14057ef90(self, a, b, c, scratch);
}
}   // namespace f4m_140586860

// @f4 0x140586880
namespace f4m_140586880 {
uintptr_t FUN_14057f060(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140586880(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14057f060(self, a, b, c, scratch);
}
}   // namespace f4m_140586880

// @f4 0x1405868a0
namespace f4m_1405868a0 {
uintptr_t FUN_14057f130(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1405868a0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14057f130(self, a, b, c, scratch);
}
}   // namespace f4m_1405868a0

// @f4 0x1405868c0
namespace f4m_1405868c0 {
uintptr_t FUN_14057f200(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1405868c0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14057f200(self, a, b, c, scratch);
}
}   // namespace f4m_1405868c0

// @f4 0x1405868e0
namespace f4m_1405868e0 {
uintptr_t FUN_14057f2d0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_1405868e0(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14057f2d0(self, a, b, c, scratch);
}
}   // namespace f4m_1405868e0

// @f4 0x140586900
namespace f4m_140586900 {
uintptr_t FUN_14057f3a0(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t FUN_140586900(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return FUN_14057f3a0(self, a, b, c, scratch);
}
}   // namespace f4m_140586900

// @f4 0x140586920
namespace f4m_140586920 {
void FUN_14057ec50(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586920(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	FUN_14057ec50(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586920

// @f4 0x140586950
namespace f4m_140586950 {
void FUN_14057ed20(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586950(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	FUN_14057ed20(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586950

// @f4 0x140586980
namespace f4m_140586980 {
void FUN_14057edf0(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586980(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	FUN_14057edf0(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586980

// @f4 0x1405869b0
namespace f4m_1405869b0 {
void FUN_14057eec0(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_1405869b0(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	FUN_14057eec0(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405869b0

// @f4 0x1405869e0
namespace f4m_1405869e0 {
void FUN_14057ef90(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_1405869e0(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	FUN_14057ef90(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_1405869e0

// @f4 0x140586a10
namespace f4m_140586a10 {
void FUN_14057f060(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586a10(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	FUN_14057f060(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586a10

// @f4 0x140586a40
namespace f4m_140586a40 {
void FUN_14057f130(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586a40(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	FUN_14057f130(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586a40

// @f4 0x140586a70
namespace f4m_140586a70 {
void FUN_14057f200(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586a70(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	FUN_14057f200(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586a70

// @f4 0x140586aa0
namespace f4m_140586aa0 {
void FUN_14057f2d0(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586aa0(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	FUN_14057f2d0(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586aa0

// @f4 0x140586ad0
namespace f4m_140586ad0 {
void FUN_14057f3a0(void* apThis, void* apA, unsigned int auiB, unsigned __int64* apC, void** apOut);

void FUN_140586ad0(char* apThis, unsigned __int64* apKey)
{
	void* pOut;
	FUN_14057f3a0(apThis, *reinterpret_cast<void**>(apThis + 0x20), static_cast<unsigned int>(*apKey >> 3), apKey, &pOut);
}
}   // namespace f4m_140586ad0

// @f4 0x140586b00
namespace f4m_140586b00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_140586b00(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_140586b00(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 16);
}
}   // namespace f4m_140586b00

// @f4 0x140586c10
namespace f4m_140586c10 {
struct Item_140586c10 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140586c10 {
    uint64_t key;
    uint64_t val;
    Entry_140586c10* next;
};

extern "C" {
    Entry_140586c10* FUN_140584d50(void* table, Entry_140586c10* entries);
}

struct Table_140586c10 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140586c10* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140586c10(Entry_140586c10* entries, uint32_t hash, const Item_140586c10& item);
};

bool Table_140586c10::Insert_140586c10(Entry_140586c10* entries, uint32_t hash, const Item_140586c10& item) {
    bool inserted = false;
    if (entries) {
        Entry_140586c10* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140586c10), &item, sizeof(Item_140586c10));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140586c10* spare = FUN_140584d50(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140586c10* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140586c10), &item, sizeof(Item_140586c10));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140586c10* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140586c10), slot, sizeof(Entry_140586c10));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140586c10), &item, sizeof(Item_140586c10));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140586c10

// @f4 0x140586d60
namespace f4m_140586d60 {
struct Item_140586d60 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140586d60 {
    uint64_t key;
    uint64_t val;
    Entry_140586d60* next;
};

extern "C" {
    Entry_140586d60* FUN_140584db0(void* table, Entry_140586d60* entries);
}

struct Table_140586d60 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140586d60* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140586d60(Entry_140586d60* entries, uint32_t hash, const Item_140586d60& item);
};

bool Table_140586d60::Insert_140586d60(Entry_140586d60* entries, uint32_t hash, const Item_140586d60& item) {
    bool inserted = false;
    if (entries) {
        Entry_140586d60* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140586d60), &item, sizeof(Item_140586d60));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140586d60* spare = FUN_140584db0(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140586d60* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140586d60), &item, sizeof(Item_140586d60));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140586d60* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140586d60), slot, sizeof(Entry_140586d60));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140586d60), &item, sizeof(Item_140586d60));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140586d60

// @f4 0x140586eb0
namespace f4m_140586eb0 {
struct Item_140586eb0 {
    uint64_t key;
    uint64_t val;
    uint64_t pad10;
};

struct Entry_140586eb0 {
    uint64_t key;
    uint64_t val;
    Entry_140586eb0* next;
};

extern "C" {
    Entry_140586eb0* FUN_140584e10(void* table, Entry_140586eb0* entries);
}

struct Table_140586eb0 {
    uint32_t f00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t f0c;
    Entry_140586eb0* sentinel;

    // Inserts a 24-byte scatter-table entry indexed by shifted pointer key.
    // src: reasoned name
    bool Insert_140586eb0(Entry_140586eb0* entries, uint32_t hash, const Item_140586eb0& item);
};

bool Table_140586eb0::Insert_140586eb0(Entry_140586eb0* entries, uint32_t hash, const Item_140586eb0& item) {
    bool inserted = false;
    if (entries) {
        Entry_140586eb0* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            memcpy_s(slot, sizeof(Entry_140586eb0), &item, sizeof(Item_140586eb0));
            slot->next = sentinel;
            --freeCount;
            inserted = true;
        } else {
            Entry_140586eb0* spare = FUN_140584e10(this, entries);
            uint32_t homeHash = (uint32_t)(slot->key >> 3);
            Entry_140586eb0* home = &entries[homeHash & (capacity - 1)];
            if (slot == home) {
                memcpy_s(spare, sizeof(Entry_140586eb0), &item, sizeof(Item_140586eb0));
                spare->next = slot->next;
                slot->next = spare;
            } else {
                Entry_140586eb0* prev = home;
                while (prev->next != slot) {
                    prev = prev->next;
                }
                memcpy_s(spare, sizeof(Entry_140586eb0), slot, sizeof(Entry_140586eb0));
                prev->next = spare;
                memcpy_s(slot, sizeof(Entry_140586eb0), &item, sizeof(Item_140586eb0));
                slot->next = sentinel;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140586eb0
