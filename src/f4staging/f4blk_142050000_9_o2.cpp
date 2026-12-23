// src/f4staging/f4blk_142050000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stddef.h>
#include <stdint.h>

// @f4 0x142059220
namespace f4m_142059220 {
extern "C" {
    void FUN_142080360(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* FUN_142059220(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    FUN_142080360(self, rdx, r8);

    return self;
}
}   // namespace f4m_142059220

// @f4 0x142059290
namespace f4m_142059290 {
void FUN_1420599e0(void* apThis);

void* FUN_142059290(void* apThis)
{
	FUN_1420599e0(apThis);
	return apThis;
}
}   // namespace f4m_142059290

// @f4 0x1420592f0
namespace f4m_1420592f0 {
// A 32-byte script value: kind in the low five bits of flags, then the bonus pointer and the payload.
struct AS3Value {
    uint32_t flags;
    void* bonus;
    void* value;
    void* extra;
};

void FUN_1420868a0(AS3Value* destination, size_t count, const AS3Value* source);

// Capacity of a heap array; a new or copied array starts with none.
struct ArrayCapacityPolicy {
    size_t capacity;

    ArrayCapacityPolicy() : capacity(0) {}
};

// Storage of a heap array of script values: data, size and the capacity policy.
struct AS3ValueArrayBase {
    AS3Value* data;
    size_t size;
    ArrayCapacityPolicy policy;

    AS3ValueArrayBase() : data(0), size(0) {}
    void FUN_1420cc130(const void* heapAddress, size_t newSize);
};

// Heap array of script values.
struct AS3ValueArray : AS3ValueArrayBase {
    AS3ValueArray(const AS3ValueArray& other);

    void Append(const AS3Value* items, size_t count)
    {
        if (count) {
            size_t oldSize = size;
            FUN_1420cc130(this, size + count);
            FUN_1420868a0(data + oldSize, count, items);
        }
    }
};

// Copy constructor: starts empty (the capacity is not copied), then appends copies of the other array's values.
// src: reasoned name (array whose items are 32-byte script values with refcounted kinds above 9)
AS3ValueArray::AS3ValueArray(const AS3ValueArray& other)
{
    Append(other.data, other.size);
}
}   // namespace f4m_1420592f0

// @f4 0x1420593a0
namespace f4m_1420593a0 {
extern "C" {
    void FUN_142080460(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* FUN_1420593a0(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    FUN_142080460(self, rdx, r8);

    return self;
}
}   // namespace f4m_1420593a0

// @f4 0x142059470
namespace f4m_142059470 {
void FUN_14205a1e0(void* apThis);

void* FUN_142059470(void* apThis)
{
	FUN_14205a1e0(apThis);
	return apThis;
}
}   // namespace f4m_142059470

// @f4 0x142059530
namespace f4m_142059530 {
void FUN_14205a1e0(void* apThis);

void* FUN_142059530(void* apThis)
{
	FUN_14205a1e0(apThis);
	return apThis;
}
}   // namespace f4m_142059530

// @f4 0x142059970
namespace f4m_142059970 {
extern "C" {
    void FUN_142080360(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* FUN_142059970(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    FUN_142080360(self, rdx, r8);

    return self;
}
}   // namespace f4m_142059970

// @f4 0x1420599e0
namespace f4m_1420599e0 {
struct Element_1420599e0
{
    uint32_t unk00;             
    uint32_t unk04;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
};

struct Object_1420599e0
{
    Element_1420599e0* data;    
    uint64_t size;              
    uint64_t capacity;          
};

void FUN_1420cbff0(Object_1420599e0* array, Object_1420599e0* source, int64_t count);

Object_1420599e0* FUN_1420599e0(Object_1420599e0* array, int32_t count)
{
    array->size = 0;
    array->data = 0;
    (&array->capacity)[0] = 0;

    uint64_t oldSize = array->size;
    FUN_1420cbff0(array, array, count);

    if ((uint64_t)count > oldSize)
    {
        Element_1420599e0* element = array->data + oldSize;
        uint64_t remaining = (uint64_t)count - oldSize;
        if (remaining != 0)
        {
            do
            {
                if (element != 0)
                {
                    element->unk00 = 0;
                    element->unk08 = 0;
                }
                ++element;
            } while (--remaining != 0);
        }
    }

    return array;
}
}   // namespace f4m_1420599e0

// @f4 0x142059aa0
namespace f4m_142059aa0 {
// A 32-byte Scaleform value (a type word, then its payload); opaque here.
struct Value_142059aa0
{
	unsigned int m_flags;  // 00
	void* m_unk08;         // 08
	void* m_unk10;         // 10
	void* m_unk18;         // 18
};

// Allocator::ConstructArray: copy-constructs a_count values at a_items from a_source.
void FUN_1420868a0(Value_142059aa0* a_items, unsigned __int64 a_count, const Value_142059aa0* a_source);

// A Scaleform array of such values: data, size, capacity (the size policy).
struct ValueArray_142059aa0
{
	Value_142059aa0* m_data;       // 00
	unsigned __int64 m_size;       // 08
	unsigned __int64 m_capacity;   // 10

	// ArrayDataBase::ResizeNoConstruct: the heap is found from the address given.
	void FUN_1420cc130(const void* a_heapAddress, unsigned __int64 a_newSize);

	void Append(const Value_142059aa0* a_values, unsigned __int64 a_count)
	{
		if (a_count) {
			unsigned __int64 oldSize = m_size;
			FUN_1420cc130(this, m_size + a_count);
			FUN_1420868a0(m_data + oldSize, a_count, a_values);
		}
	}

	ValueArray_142059aa0* FUN_142059aa0(const ValueArray_142059aa0& a_other);
};

// Copy constructor: cleared to empty, then appends copies of every value of a_other.
ValueArray_142059aa0* ValueArray_142059aa0::FUN_142059aa0(const ValueArray_142059aa0& a_other)
{
	memset(this, 0, sizeof(*this));
	Append(a_other.m_data, a_other.m_size);
	return this;
}
}   // namespace f4m_142059aa0

// @f4 0x142059b50
namespace f4m_142059b50 {
extern "C" {
    void FUN_142080460(void* param1, void* param2, void* param3);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
};

struct SourceObject {
    void* unk_field_1;
    void* unk_field_2;
};

TargetObject* FUN_142059b50(TargetObject* self, SourceObject* source) {
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    self->unk_field_3 = 0;

    void* r8 = source->unk_field_2;
    void* rdx = source->unk_field_1;

    FUN_142080460(self, rdx, r8);

    return self;
}
}   // namespace f4m_142059b50
