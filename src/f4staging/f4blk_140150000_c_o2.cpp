// src/f4staging/f4blk_140150000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>

// @f4 0x14015c850
namespace f4m_14015c850 {
class MemoryManager  // src: RTTI
{
public:
	void FUN_141b0f450(int32_t* a_state);  // initialize
	void* Allocate(size_t a_size, uint32_t a_alignment, bool a_aligned);
	void Deallocate(void* a_memory, bool a_aligned);
};

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
	if (DAT_1438cce00 != 2)
		DAT_1438cc980.FUN_141b0f450(&DAT_1438cce00);
	return DAT_1438cc980;
}

struct ListItem
{
	static void* operator new[](size_t a_size) { return GetMemoryManager().Allocate(a_size, 0, false); }
	static void operator delete[](void* a_memory) { GetMemoryManager().Deallocate(a_memory, false); }

	void* item;
};

class ItemList
{
public:
	void FUN_14015c850(void* a_item);

	uint8_t   unk00[0x20];
	ListItem* items;  // 20
	uint8_t   count;  // 28
};

void ItemList::FUN_14015c850(void* a_item)
{
	ListItem* old = items;
	ListItem* grown = new ListItem[count + 1];
	if (old) {
		uint32_t oldSize = count * static_cast<uint32_t>(sizeof(ListItem));
		memcpy_s(grown, oldSize + sizeof(ListItem), old, oldSize);
	}
	grown[count].item = a_item;
	++count;
	items = grown;
	delete[] old;
}
}   // namespace f4m_14015c850

// @f4 0x14015cbd0
namespace f4m_14015cbd0 {
struct Entry_14015cbd0
{
	uint64_t a;          // 0x00
	uint64_t b;          // 0x08
	uint32_t c;          // 0x10
	char pad14[4];
	char d[0x18];        // 0x18
	char e[0x28];        // 0x30
};

struct Array_14015cbd0
{
	uint64_t header;           // 0x00
	Entry_14015cbd0* data;     // 0x08
	uint32_t capacity;         // 0x10
	char pad14[4];
	uint32_t size;             // 0x18
};

struct Owner_14015cbd0
{
	void FUN_14015c940(uint64_t a, uint32_t c, void* d, void* e, uint64_t b);
	void FUN_14015cbd0(Array_14015cbd0* arr);
};

void Owner_14015cbd0::FUN_14015cbd0(Array_14015cbd0* arr)
{
	for (uint32_t i = 0; i < arr->size; ++i)
	{
		Entry_14015cbd0* e = &arr->data[i];
		FUN_14015c940(e->a, e->c, e->d, e->e, e->b);
	}
}
}   // namespace f4m_14015cbd0
