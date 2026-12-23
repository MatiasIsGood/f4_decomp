// src/f4staging/f4blk_141630000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x14163a2f0
namespace f4m_14163a2f0 {
// FUN_14163a2f0: returns the element at an index of a small array whose elements sit in place while the high bit of
// its first word is set, and in a heap block otherwise. A private stand-in (the layout of BSTSmallArray after CommonLibF4
// BSTArray.h, with an 8-byte element) until include/ has it.

struct SmallArray
{
    void*& FUN_14163a2f0(uint32_t index);

    void** GetData() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;   // high bit: the elements are stored in place
    uint8_t unknown004[4];
    union
    {
        void** heap;
        void* local[1];
    };
};

void*& SmallArray::FUN_14163a2f0(uint32_t index)
{
    return GetData()[index];
}
}   // namespace f4m_14163a2f0

// @f4 0x14163a310
namespace f4m_14163a310 {
// src: reasoned; a 24-byte element
struct Element_14163a310 {
    void* unk[3];
};

// src: reasoned layout: a small array with inline storage (bit 31 of the header says inline)
struct SmallArray_14163a310 {
    unsigned int header;         // 00
    unsigned int unk04;          // 04
    Element_14163a310* heap;     // 08 (or the first inline element)
};

// src: reasoned; address of element i, inline or on the heap. Name unknown.
Element_14163a310* FUN_14163a310(SmallArray_14163a310* array, unsigned int i)
{
    Element_14163a310* data = (array->header & 0x80000000) ? (Element_14163a310*)&array->heap : array->heap;
    return &data[i];
}
}   // namespace f4m_14163a310

// @f4 0x14163a330
namespace f4m_14163a330 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt8Stride48(const uint64_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 9;
}
}   // namespace f4m_14163a330

// @f4 0x14163a340
namespace f4m_14163a340 {
// src: REASONED returns the address of the indexed entry in the referenced array.
const uint64_t* GetQwordArrayEntryAt8Stride18_14163a340(const uint64_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 3;
}
}   // namespace f4m_14163a340

// @f4 0x14163a350
namespace f4m_14163a350 {
// src: REASONED returns the address of the indexed entry using the observed byte stride.
const uint8_t* GetArrayEntryAt8StrideFC(const uint8_t* const* fields, uint32_t index) {
    return fields[1] + static_cast<size_t>(index) * 0xfc;
}
}   // namespace f4m_14163a350

// @f4 0x14163a360
namespace f4m_14163a360 {
// FUN_14163a360: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_14163a360 {
    uint64_t* data;  // 00

    uint64_t* FUN_14163a360(uint32_t a_index);
};

uint64_t* Object_14163a360::FUN_14163a360(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_14163a360

// @f4 0x14163a370
namespace f4m_14163a370 {
// FUN_14163a370: returns the address of entry a_index of the 8-byte array whose data is at +0x00.
// src: reasoned (name unknown)
struct Object_14163a370 {
    uint64_t* data;  // 00

    uint64_t* FUN_14163a370(uint32_t a_index);
};

uint64_t* Object_14163a370::FUN_14163a370(uint32_t a_index)
{
    return &data[a_index];
}
}   // namespace f4m_14163a370

// @f4 0x14163a380
namespace f4m_14163a380 {
struct Item_14163a380
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_14163a380
{
    Item_14163a380* FUN_14163a380(uint32_t index) const;

    Item_14163a380* items; // 0x00
};

// The address of the item at the index.
Item_14163a380* Object_14163a380::FUN_14163a380(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_14163a380

// @f4 0x14163a390
namespace f4m_14163a390 {
struct Item_14163a390
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object_14163a390
{
    Item_14163a390* FUN_14163a390(uint32_t index) const;

    Item_14163a390* items; // 0x00
};

// The address of the item at the index.
Item_14163a390* Object_14163a390::FUN_14163a390(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_14163a390

// @f4 0x14163a3a0
namespace f4m_14163a3a0 {
// A run of 16-bit values that starts at the pointer at +0x0, indexed by a signed slot number.
struct ShortRun_14163a3a0
{
	unsigned short* m_values;  // 00

	unsigned short* FUN_14163a3a0(int a_index);
};

// Address of value a_index.
unsigned short* ShortRun_14163a3a0::FUN_14163a3a0(int a_index)
{
	return &m_values[a_index];
}
}   // namespace f4m_14163a3a0

// @f4 0x14163a3b0
namespace f4m_14163a3b0 {
struct Object_14163a3b0
{
    uint64_t* FUN_14163a3b0(int32_t index) const;

    uint64_t* items; // 0x00
};

// The address of the item at the index.
uint64_t* Object_14163a3b0::FUN_14163a3b0(int32_t index) const
{
    return &items[index];
}
}   // namespace f4m_14163a3b0

// @f4 0x14163a3c0
namespace f4m_14163a3c0 {
// src: reasoned; an 80-byte element
struct Element_14163a3c0 {
    char data[0x50];
};

struct Array_14163a3c0 {
    Element_14163a3c0* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element_14163a3c0* FUN_14163a3c0(const Array_14163a3c0* array, int i)
{
    return &array->elements[i];
}
}   // namespace f4m_14163a3c0

// @f4 0x14163a3d0
namespace f4m_14163a3d0 {
// One 0x40-byte entry of the run below (its contents are not known here).
struct Entry_14163a3d0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
};

// A run of 0x40-byte entries that starts at the pointer at +0x0, indexed by a signed entry number.
struct EntryRun_14163a3d0
{
	Entry_14163a3d0* m_entries;  // 00

	Entry_14163a3d0* FUN_14163a3d0(int a_index);
};

// Address of entry a_index.
Entry_14163a3d0* EntryRun_14163a3d0::FUN_14163a3d0(int a_index)
{
	return &m_entries[a_index];
}
}   // namespace f4m_14163a3d0

// @f4 0x14163a3e0
namespace f4m_14163a3e0 {
struct Object_14163a3e0
{
    uint64_t* FUN_14163a3e0(int32_t index) const;

    uint64_t* items; // 0x00
};

// The address of the item at the index.
uint64_t* Object_14163a3e0::FUN_14163a3e0(int32_t index) const
{
    return &items[index];
}
}   // namespace f4m_14163a3e0

// @f4 0x14163a3f0
namespace f4m_14163a3f0 {
// src: reasoned; a 48-byte element
struct Element_14163a3f0 {
    char data[0x30];
};

struct Array_14163a3f0 {
    Element_14163a3f0* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element_14163a3f0* FUN_14163a3f0(const Array_14163a3f0* array, int i)
{
    return &array->elements[i];
}
}   // namespace f4m_14163a3f0

// @f4 0x14163a400
namespace f4m_14163a400 {
struct Object_14163a400
{
    uint64_t* FUN_14163a400(int32_t index) const;

    uint64_t* items; // 0x00
};

// The address of the item at the index.
uint64_t* Object_14163a400::FUN_14163a400(int32_t index) const
{
    return &items[index];
}
}   // namespace f4m_14163a400

// @f4 0x14163a410
namespace f4m_14163a410 {
// One 0x10-byte item of the run below (its contents are not known here).
struct Item_14163a410
{
	void* unk00;
	void* unk08;
};

// A run of 0x10-byte items that starts at the pointer at +0x0, indexed by a signed item number.
struct ItemRun_14163a410
{
	Item_14163a410* m_items;  // 00

	Item_14163a410* FUN_14163a410(int a_index);
	const Item_14163a410* FUN_14163a420(int a_index) const;
};

// Address of item a_index.
Item_14163a410* ItemRun_14163a410::FUN_14163a410(int a_index)
{
	return &m_items[a_index];
}
}   // namespace f4m_14163a410

// @f4 0x14163a420
namespace f4m_14163a420 {
// One 0x10-byte item of the run below (its contents are not known here).
struct Item_14163a410
{
	void* unk00;
	void* unk08;
};

// A run of 0x10-byte items that starts at the pointer at +0x0, indexed by a signed item number.
struct ItemRun_14163a410
{
	Item_14163a410* m_items;  // 00

	Item_14163a410* FUN_14163a410(int a_index);
	const Item_14163a410* FUN_14163a420(int a_index) const;
};

// Address of item a_index (const overload).
const Item_14163a410* ItemRun_14163a410::FUN_14163a420(int a_index) const
{
	return &m_items[a_index];
}
}   // namespace f4m_14163a420

// @f4 0x14163a430
namespace f4m_14163a430 {
struct Object_14163a430
{
    uint32_t* FUN_14163a430(int32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object_14163a430::FUN_14163a430(int32_t index) const
{
    return &items[index];
}
}   // namespace f4m_14163a430

// @f4 0x14163a440
namespace f4m_14163a440 {
struct Object_14163a440
{
    uint32_t* FUN_14163a440(int32_t index) const;

    uint32_t* items; // 0x00
};

// The address of the item at the index.
uint32_t* Object_14163a440::FUN_14163a440(int32_t index) const
{
    return &items[index];
}
}   // namespace f4m_14163a440

// @f4 0x14163a450
namespace f4m_14163a450 {
// src: reasoned; a 96-byte element
struct Element_14163a450 {
    char data[0x60];
};

struct Array_14163a450 {
    Element_14163a450* elements;  // 00
};

// src: reasoned; address of element i. Name unknown.
Element_14163a450* FUN_14163a450(const Array_14163a450* array, int i)
{
    return &array->elements[i];
}
}   // namespace f4m_14163a450

// @f4 0x14163a460
namespace f4m_14163a460 {
__int64 FUN_14163a460(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a460

// @f4 0x14163a470
namespace f4m_14163a470 {
__int64 FUN_14163a470(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a470

// @f4 0x14163a480
namespace f4m_14163a480 {
__int64 FUN_14163a480(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a480

// @f4 0x14163a490
namespace f4m_14163a490 {
__int64 FUN_14163a490(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a490

// @f4 0x14163a4a0
namespace f4m_14163a4a0 {
__int64 FUN_14163a4a0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4a0

// @f4 0x14163a4b0
namespace f4m_14163a4b0 {
__int64 FUN_14163a4b0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4b0

// @f4 0x14163a4c0
namespace f4m_14163a4c0 {
__int64 FUN_14163a4c0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4c0

// @f4 0x14163a4d0
namespace f4m_14163a4d0 {
__int64 FUN_14163a4d0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4d0

// @f4 0x14163a4e0
namespace f4m_14163a4e0 {
__int64 FUN_14163a4e0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4e0

// @f4 0x14163a4f0
namespace f4m_14163a4f0 {
__int64 FUN_14163a4f0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a4f0

// @f4 0x14163a500
namespace f4m_14163a500 {
__int64 FUN_14163a500(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a500

// @f4 0x14163a510
namespace f4m_14163a510 {
__int64 FUN_14163a510(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a510

// @f4 0x14163a520
namespace f4m_14163a520 {
__int64 FUN_14163a520(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a520

// @f4 0x14163a530
namespace f4m_14163a530 {
__int64 FUN_14163a530(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a530

// @f4 0x14163a540
namespace f4m_14163a540 {
__int64 FUN_14163a540(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a540

// @f4 0x14163a550
namespace f4m_14163a550 {
__int64 FUN_14163a550(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a550

// @f4 0x14163a560
namespace f4m_14163a560 {
__int64 FUN_14163a560(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a560

// @f4 0x14163a570
namespace f4m_14163a570 {
__int64 FUN_14163a570(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a570

// @f4 0x14163a580
namespace f4m_14163a580 {
__int64 FUN_14163a580(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a580

// @f4 0x14163a590
namespace f4m_14163a590 {
__int64 FUN_14163a590(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a590

// @f4 0x14163a5a0
namespace f4m_14163a5a0 {
__int64 FUN_14163a5a0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5a0

// @f4 0x14163a5b0
namespace f4m_14163a5b0 {
__int64 FUN_14163a5b0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5b0

// @f4 0x14163a5c0
namespace f4m_14163a5c0 {
__int64 FUN_14163a5c0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5c0

// @f4 0x14163a5d0
namespace f4m_14163a5d0 {
__int64 FUN_14163a5d0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5d0

// @f4 0x14163a5e0
namespace f4m_14163a5e0 {
__int64 FUN_14163a5e0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5e0

// @f4 0x14163a5f0
namespace f4m_14163a5f0 {
__int64 FUN_14163a5f0(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a5f0

// @f4 0x14163a600
namespace f4m_14163a600 {
__int64 FUN_14163a600(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a600

// @f4 0x14163a610
namespace f4m_14163a610 {
__int64 FUN_14163a610(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a610

// @f4 0x14163a620
namespace f4m_14163a620 {
__int64 FUN_14163a620(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a620

// @f4 0x14163a630
namespace f4m_14163a630 {
__int64 FUN_14163a630(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a630

// @f4 0x14163a640
namespace f4m_14163a640 {
__int64 FUN_14163a640(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a640

// @f4 0x14163a650
namespace f4m_14163a650 {
__int64 FUN_14163a650(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a650

// @f4 0x14163a660
namespace f4m_14163a660 {
__int64 FUN_14163a660(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a660

// @f4 0x14163a670
namespace f4m_14163a670 {
__int64 FUN_14163a670(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a670

// @f4 0x14163a680
namespace f4m_14163a680 {
__int64 FUN_14163a680(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a680

// @f4 0x14163a690
namespace f4m_14163a690 {
__int64 FUN_14163a690(const __int64* value)
{
    return *value;
}
}   // namespace f4m_14163a690

// @f4 0x14163a6a0
namespace f4m_14163a6a0 {
struct Object_14163a6a0
{
    Object_14163a6a0& FUN_14163a6a0();

    uint64_t value; // 0x00
};

// Advances the value by 0xfc and returns the object.
Object_14163a6a0& Object_14163a6a0::FUN_14163a6a0()
{
    value += 0xfc;
    return *this;
}
}   // namespace f4m_14163a6a0

// @f4 0x14163a6b0
namespace f4m_14163a6b0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_14163a6b0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14163a6b0

// @f4 0x14163a6c0
namespace f4m_14163a6c0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_14163a6c0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14163a6c0

// @f4 0x14163a6d0
namespace f4m_14163a6d0 {
struct Object {
    uintptr_t value;
};

uintptr_t FUN_14163a6d0(Object* obj)
{
    obj->value += 8;
    return reinterpret_cast<uintptr_t>(obj);
}
}   // namespace f4m_14163a6d0

// @f4 0x14163a6e0
namespace f4m_14163a6e0 {
struct Obj {
    unsigned __int64 m_value;
};
Obj* FUN_14163a6e0(Obj* self) { self->m_value += 0x18; return self; }
}   // namespace f4m_14163a6e0

// @f4 0x14163a6f0
namespace f4m_14163a6f0 {
struct Entry
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

struct Iterator
{
    uint8_t* current;
    uint8_t* end;
};

Iterator* FUN_14163a6f0(Iterator* object)
{
    uint8_t* end = object->end;
    do
    {
        object->current += 0x18;
    } while (object->current < end && ((Entry*)object->current)->unknown010 == 0);
    return object;
}
}   // namespace f4m_14163a6f0

// @f4 0x14163a710
namespace f4m_14163a710 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy10ToBoundary200_14163a710(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x10;
    const uintptr_t end = chunk + 0x200;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a710

// @f4 0x14163a740
namespace f4m_14163a740 {
// FUN_14163a740: advances a chunked-list iterator by one 24-byte entry, moving to the next
// chunk (32 entries each, link at the end) when the current one is used up.

struct EntryChunk
{
    char entries[0x300];
    EntryChunk* next;
};

struct ChunkIterator
{
    ChunkIterator* FUN_14163a740();

    char* current;
    EntryChunk* chunk;
};

ChunkIterator* ChunkIterator::FUN_14163a740()
{
    current += 0x18;
    EntryChunk** link = &chunk->next;
    if (current >= reinterpret_cast<char*>(link)) {
        chunk = *link;
        if (chunk) {
            current = chunk->entries;
        }
    }
    return this;
}
}   // namespace f4m_14163a740

// @f4 0x14163a770
namespace f4m_14163a770 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy90ToBoundary1200(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x90;
    const uintptr_t end = chunk + 0x1200;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a770

// @f4 0x14163a7a0
namespace f4m_14163a7a0 {
struct FUN_14163a7a0_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" FUN_14163a7a0_Struct* FUN_14163a7a0(FUN_14163a7a0_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    
    
    
    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);

    
    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    
    
    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }

    
    void* loaded_val = *reinterpret_cast<void**>(search_addr);

    
    self->unk08 = loaded_val;

    
    
    if (loaded_val == nullptr)
    {
        return self;
    }

    
    self->unk00 = loaded_val;

    
    
    return self;
}
}   // namespace f4m_14163a7a0

// @f4 0x14163a7d0
namespace f4m_14163a7d0 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy58ToBoundaryB00(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x58;
    const uintptr_t end = chunk + 0xb00;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a7d0

// @f4 0x14163a800
namespace f4m_14163a800 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy18ToBoundary300(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x18;
    const uintptr_t end = chunk + 0x300;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a800

// @f4 0x14163a830
namespace f4m_14163a830 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy20ToBoundary400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x20;
    const uintptr_t end = chunk + 0x400;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a830

// @f4 0x14163a860
namespace f4m_14163a860 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy28ToBoundary500(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x28;
    const uintptr_t end = chunk + 0x500;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a860

// @f4 0x14163a890
namespace f4m_14163a890 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorByA0ToBoundary1400(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0xa0;
    const uintptr_t end = chunk + 0x1400;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a890

// @f4 0x14163a8c0
namespace f4m_14163a8c0 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy70ToBoundaryE00(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x70;
    const uintptr_t end = chunk + 0xe00;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a8c0

// @f4 0x14163a8f0
namespace f4m_14163a8f0 {
struct FUN_14163a7a0_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" FUN_14163a7a0_Struct* FUN_14163a8f0(FUN_14163a7a0_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    
    
    
    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);

    
    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    
    
    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }

    
    void* loaded_val = *reinterpret_cast<void**>(search_addr);

    
    self->unk08 = loaded_val;

    
    
    if (loaded_val == nullptr)
    {
        return self;
    }

    
    self->unk00 = loaded_val;

    
    
    return self;
}
}   // namespace f4m_14163a8f0

// @f4 0x14163a920
namespace f4m_14163a920 {
struct FUN_14163a7a0_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" FUN_14163a7a0_Struct* FUN_14163a920(FUN_14163a7a0_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    
    
    
    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);

    
    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    
    
    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }

    
    void* loaded_val = *reinterpret_cast<void**>(search_addr);

    
    self->unk08 = loaded_val;

    
    
    if (loaded_val == nullptr)
    {
        return self;
    }

    
    self->unk00 = loaded_val;

    
    
    return self;
}
}   // namespace f4m_14163a920

// @f4 0x14163a950
namespace f4m_14163a950 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy8ToBoundary100(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x8;
    const uintptr_t end = chunk + 0x100;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a950

// @f4 0x14163a980
namespace f4m_14163a980 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy48ToBoundary900(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x48;
    const uintptr_t end = chunk + 0x900;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a980

// @f4 0x14163a9b0
namespace f4m_14163a9b0 {
// src: REASONED advances the iterator and follows the next chunk when the current one ends.
uintptr_t* AdvanceChunkIteratorBy18ToBoundary300_14163a9b0(uintptr_t* fields) {
    const uintptr_t chunk = fields[1];
    fields[0] += 0x18;
    const uintptr_t end = chunk + 0x300;
    if (fields[0] >= end) {
        fields[1] = *reinterpret_cast<const uintptr_t*>(end);
        if (fields[1]) {
            fields[0] = fields[1];
        }
    }
    return fields;
}
}   // namespace f4m_14163a9b0

// @f4 0x14163a9e0
namespace f4m_14163a9e0 {
struct FUN_14163a7a0_Struct
{
    void* unk00;
    void* unk08;
};

extern "C" FUN_14163a7a0_Struct* FUN_14163a9e0(FUN_14163a7a0_Struct* self)
{
    void* current_ptr = self->unk00;
    void* next_ptr_source = self->unk08;

    
    
    
    self->unk00 = (void*)((uintptr_t)self->unk00 + 0x10);

    
    uintptr_t search_addr = (uintptr_t)next_ptr_source + 0x200;

    
    
    if ((uintptr_t)self->unk00 < search_addr)
    {
        return self;
    }

    
    void* loaded_val = *reinterpret_cast<void**>(search_addr);

    
    self->unk08 = loaded_val;

    
    
    if (loaded_val == nullptr)
    {
        return self;
    }

    
    self->unk00 = loaded_val;

    
    
    return self;
}
}   // namespace f4m_14163a9e0

// @f4 0x14163aa10
namespace f4m_14163aa10 {
// src: reasoned; a two-word key
struct Key_14163aa10 {
    void* first;   // 00
    void* second;  // 08
};

// src: reasoned; true when both words of the two keys are equal (an equality functor). Name unknown.
bool FUN_14163aa10(void* unused, const Key_14163aa10* a, const Key_14163aa10* b)
{
    return a->first == b->first && a->second == b->second;
}
}   // namespace f4m_14163aa10

// @f4 0x14163aa30
namespace f4m_14163aa30 {
bool FUN_14163aa30(void* apThis, void** appLeft, void** appRight)
{
	return *appLeft == *appRight;
}
}   // namespace f4m_14163aa30

// @f4 0x14163aa40
namespace f4m_14163aa40 {
// src: reasoned - constant getter
int FUN_14163aa40()
{
    return 1;
}
}   // namespace f4m_14163aa40

// @f4 0x14163aa50
namespace f4m_14163aa50 {
class Visitor_14163aa50 {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02(void* value);
};

// src: reasoned; passes the held value to slot 2 of the visitor when there is one; returns 1. Name unknown.
int FUN_14163aa50(void* const* value, Visitor_14163aa50* visitor)
{
    if (visitor) {
        visitor->Slot02(*value);
    }
    return 1;
}
}   // namespace f4m_14163aa50

// @f4 0x14163aa80
namespace f4m_14163aa80 {
namespace BSContainer
{
    enum ForEachResult
    {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class hkStringPtr
{
public:
    const char* m_stringAndFlag;
};

class hkaSkeleton
{
public:
    char pad00[0x58];
    hkStringPtr* m_floatSlots;          // 0x58 (hkArray<hkStringPtr> data)
};

template <class T>
class hkRefPtr
{
public:
    T* operator->() const { return m_pntr; }
    T* m_pntr;
};

class NiAVObject;

class BShkNonTransformController
{
public:
    class ConstructionInfo
    {
    public:
        explicit ConstructionInfo(const hkStringPtr& arName) : pName(&arName)
        {
            ParseName();
        }

        const hkStringPtr* pName;       // 0x00
        NiAVObject* pRoot;              // 0x08
        char pad10[0x44];
        char Params[0x4c];              // 0x54

    protected:
        void ParseName();
    };

    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void Init(char* apParams, NiAVObject* apRoot);

    unsigned int uiSource;              // 0x08
    void* spTarget;                     // 0x10
};

class NonTransControllerTargetFinder
{
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController);

    hkRefPtr<const hkaSkeleton> pSkeleton;  // 0x00
    NiAVObject* pRoot;                      // 0x08
    unsigned int uiFloatSlots;              // 0x10
};

// src: PC_PDB_2019 0x14163aa80
BSContainer::ForEachResult NonTransControllerTargetFinder::operator()(BShkNonTransformController* apController)
{
    if (apController && (unsigned int)(int)apController->uiSource < uiFloatSlots)
    {
        BShkNonTransformController::ConstructionInfo cinfo(pSkeleton->m_floatSlots[(int)apController->uiSource]);
        cinfo.pRoot = pRoot;
        apController->Init(cinfo.Params, cinfo.pRoot);
    }
    return BSContainer::FER_CONTINUE;
}
}   // namespace f4m_14163aa80

// @f4 0x14163aaf0
namespace f4m_14163aaf0 {
uint64_t FUN_140036a00(uint64_t);
uint64_t FUN_141b41d70(uint64_t, uint64_t);

uint32_t FUN_14163aaf0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint64_t callResult1 = FUN_140036a00(value1);
    if (callResult1 == 0) {
        return 1;
    }
    FUN_141b41d70(callResult1, arg2);
    return 1;
}
}   // namespace f4m_14163aaf0

// @f4 0x14163ace0
namespace f4m_14163ace0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int* state);
void FUN_141b0f2e0(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (BSAnimationGraphLoadScrapper, vtable slot 0 is its scalar deleting destructor)
class BSAnimationGraphLoadScrapper
{
public:
	virtual ~BSAnimationGraphLoadScrapper() {}

	void* FUN_14163ace0(unsigned int flags);
};

void* BSAnimationGraphLoadScrapper::FUN_14163ace0(unsigned int flags)
{
	this->BSAnimationGraphLoadScrapper::~BSAnimationGraphLoadScrapper();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
		FUN_141b0f2e0(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14163ace0

// @f4 0x14163ad30
namespace f4m_14163ad30 {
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

void* FUN_14163ad30(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_14163ad30

// @f4 0x14163ad80
namespace f4m_14163ad80 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14163ad80(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14163ad80

// @f4 0x14163ade0
namespace f4m_14163ade0 {
// Stand-in for the class this method belongs to; field10 sits at offset 0x10.
struct SomeClass {
    uint64_t unk00;    // 0x00
    uint64_t unk08;    // 0x08
    uint64_t field10;  // 0x10

    SomeClass* FUN_14163ade0(int arg2);
};

extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;

void FUN_141b41e60(SomeClass* self);
void FUN_141b0f450(uint32_t* a, uint32_t* b);
void FUN_141b0f2e0(uint32_t* a, SomeClass* self, int c);

// Resets field10, runs a base init, then - when arg2 is odd - refreshes the global
// state and notifies the global object, returning this.
SomeClass* SomeClass::FUN_14163ade0(int arg2) {
    this->field10 = 0;
    FUN_141b41e60(this);
    if (arg2 & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, this, 0);
    }
    return this;
}
}   // namespace f4m_14163ade0

// @f4 0x14163ae40
namespace f4m_14163ae40 {
struct MemoryManager;

extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void FUN_141b41e60(void* str);  // BSFixedString::~BSFixedString
void FUN_141b0f450(void* mgr, unsigned int* pFence);  // MemoryManager::UpdateInitState
void FUN_141b0f2e0(void* mgr, void* ptr, int zero);  // MemoryManager::Deallocate

void* FUN_14163ae40(void* entry, int flags)  // src: PDB 1.10.155
{
    *(void**)((uintptr_t)entry + 0x18) = nullptr;
    FUN_141b41e60((void*)((uintptr_t)entry + 8));
    FUN_141b41e60(entry);

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, entry, 0);
    }
    return entry;
}
}   // namespace f4m_14163ae40

// @f4 0x14163aeb0
namespace f4m_14163aeb0 {
extern "C" void FUN_141b41e60(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" char DAT_1438cc980;

struct Cls_14163aeb0 {
    uint8_t unk00[0x90];
    void* ptr90;
};

extern "C" Cls_14163aeb0* FUN_14163aeb0(Cls_14163aeb0* self, uint32_t flags)
{
    self->ptr90 = nullptr;
    FUN_141b41e60(self);
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14163aeb0

// @f4 0x14163af10
namespace f4m_14163af10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b41e60(void*, int);

void* FUN_14163af10(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    FUN_141b41e60(apArg1, apArg2);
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
}   // namespace f4m_14163af10

// @f4 0x14163af70
namespace f4m_14163af70 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141637550(void*, int);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void* FUN_14163af70(void* apArg1, int apArg2)
{
    FUN_141637550(apArg1, apArg2);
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
}   // namespace f4m_14163af70

// @f4 0x14163afd0
namespace f4m_14163afd0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
    uint8_t pad9[0xf];
    void* m18; // +0x18
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* FUN_141b0f2e0(void*, void*, int);
void* FUN_141b0f450(void*, void*);
void* FUN_141b41e60(void*);

void* FUN_14163afd0(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    FUN_141b41e60(&apArg1->m8);
    FUN_141b41e60(apArg1);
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
}   // namespace f4m_14163afd0
