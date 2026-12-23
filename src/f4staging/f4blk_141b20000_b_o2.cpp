// src/f4staging/f4blk_141b20000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include <type_traits>

// @f4 0x141b2b020
namespace f4m_141b2b020 {
void FUN_141b41e60(void* item);
void FUN_141b10fc0(void* p);
void FUN_141b11250(void* p);

struct Array141b2b020 : BSTArrayHeapAllocator {
    uint32_t size;
};

void FUN_141b2b020(Array141b2b020* self) {
    char* data = (char*)self->data;
    if (data) {
        uint32_t count = self->size;
        char* p = data;
        for (uint32_t i = 0; i < count; ++i) {
            FUN_141b41e60(p);
            p += 0x18;
        }
        self->Deallocate();
        self->size = 0;
    }
    FUN_141b10fc0(&self->size);
    FUN_141b11250(self);
}
}   // namespace f4m_141b2b020

// @f4 0x141b2b090
namespace f4m_141b2b090 {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_141b2b090();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void UserEvents_INPUT_CONTEXT_IDArray::FUN_141b2b090()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_141b2b090

// @f4 0x141b2b140
namespace f4m_141b2b140 {
struct BSFixedString {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
};

struct UserEventMapping {
    BSFixedString name;
};

extern "C" void FUN_141b41e60(BSFixedString* str);
extern "C" void FUN_141b111f0(BSTArrayHeapAllocator* allocator);
extern "C" void FUN_141b10fc0(BSTArrayBase* base);
extern "C" void FUN_141b11250(BSTArrayHeapAllocator* allocator);

namespace ControlMap {

struct InputContext {
    char pad00[0x18];
    BSTArrayHeapAllocator DeviceMappings[3];

    ~InputContext();
};

// src: PC_PDB_2019 0x141b2b140
InputContext::~InputContext()
{
    uint8_t* array = (uint8_t*)&DeviceMappings[3];
    for (int i = 2; i >= 0; --i) {
        array -= 0x18;
        UserEventMapping* data = *(UserEventMapping**)array;
        if (data) {
            uint32_t count = *(uint32_t*)(array + 0x10);
            if (count) {
                UserEventMapping* item = data;
                for (uint32_t j = 0; j < count; ++j) {
                    FUN_141b41e60(&item->name);
                    ++item;
                }
            }
            FUN_141b111f0((BSTArrayHeapAllocator*)array);
            *(uint32_t*)(array + 0x10) = 0;
        }
        FUN_141b10fc0((BSTArrayBase*)(array + 0x10));
        FUN_141b11250((BSTArrayHeapAllocator*)array);
    }
}

}
}   // namespace f4m_141b2b140

// @f4 0x141b2b1e0
namespace f4m_141b2b1e0 {
void FUN_141b41e60(void* object);

// src: reasoned layout: a member at +0x18 torn down first
struct Object_141b2b1e0 {
    char unk00[0x18];
    char member[8];  // 18
};

// src: reasoned; FUN_141b41e60 on the +0x18 member, then on the object (a destructor-like teardown). Name unknown.
void FUN_141b2b1e0(Object_141b2b1e0* object)
{
    FUN_141b41e60(object->member);
    FUN_141b41e60(object);
}
}   // namespace f4m_141b2b1e0

// @f4 0x141b2b210
namespace f4m_141b2b210 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned char ue;
	char pad0f[0x1];
	unsigned int u10;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned char uc;
	unsigned char ud;
	unsigned char ue;
	char pad0f[0x1];
	unsigned int u10;
};

void FUN_141b41ed0();

Object* FUN_141b2b210(Object* apThis, Arg1* apArg1)
{
	FUN_141b41ed0();
	apThis->u8 = apArg1->u8;
	apThis->uc = (unsigned char)apArg1->uc;
	apThis->ud = (unsigned char)apArg1->ud;
	apThis->ue = (unsigned char)apArg1->ue;
	apThis->u10 = apArg1->u10;
	return apThis;
}
}   // namespace f4m_141b2b210

// @f4 0x141b2b300
namespace f4m_141b2b300 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b2b140(void*, int);

void* FUN_141b2b300(void* apArg1, int apArg2)
{
    FUN_141b2b140(apArg1, apArg2);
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
}   // namespace f4m_141b2b300

// @f4 0x141b2b360
namespace f4m_141b2b360 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void FUN_141b41e60(void* ptr);
void FUN_141b41e60(void* ptr);
void FUN_141b0f450(void* heap, uint32_t* initState);
void FUN_141b0f2e0(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, ptr, 0);
}

void* FUN_141b2b360(uint8_t* self, uint32_t flags) {
    FUN_141b41e60(self + 24);
    FUN_141b41e60(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141b2b360

// @f4 0x141b2b3d0
namespace f4m_141b2b3d0 {
struct HeapManager;

extern HeapManager DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(HeapManager* manager, int* state);
void FUN_141b0f2e0(HeapManager* manager, void* memory, bool aligned);

struct BSFixedString
{
    const char* data;  // 00

    void FUN_141b41e60();
};

// Object whose only owned member is a pooled string at the start.
struct NamedEntry
{
    BSFixedString name;  // 00

    NamedEntry* FUN_141b2b3d0(uint32_t flags);
};

// Deleting destructor: releases the name, then frees the block when bit 0 of flags is set.
NamedEntry* NamedEntry::FUN_141b2b3d0(uint32_t flags)
{
    name.FUN_141b41e60();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_141b2b3d0

// @f4 0x141b2b430
namespace f4m_141b2b430 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t FUN_141b10d80(void* pArrayBase, void* pFunctor, uint32_t uiCapacity, uint32_t uiElemSize);
extern void FUN_141b41d70(void* pDst, const void* pSrc);

struct BSTArrayAllocatorFunctor_Heap_141b2b430 {
    void* m_o00;
    void* m_o08;
};

struct Elem_141b2b430 {
    uint64_t m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint32_t m_o10;
    uint32_t m_o14;
    uint64_t m_o18;
};

struct Array_141b2b430 {
    Elem_141b2b430* m_o00;
    uint32_t m_o08;
    uint32_t m_o0c;
    uint8_t m_o10[8];
};

uint32_t FUN_141b2b430(Array_141b2b430* pThis, const Elem_141b2b430* pItem) {
    BSTArrayAllocatorFunctor_Heap_141b2b430 functor;
    functor.m_o00 = &DAT_142c4a948;
    functor.m_o08 = pThis;
    uint32_t idx = FUN_141b10d80(pThis->m_o10, &functor, pThis->m_o08, 0x20);
    functor.m_o00 = &DAT_142c496c8;
    if (idx != (uint32_t)-1) {
        Elem_141b2b430* pElem = &pThis->m_o00[(uint64_t)idx];
        if (pElem) {
            FUN_141b41d70(&pElem->m_o00, &pItem->m_o00);
            pElem->m_o08 = pItem->m_o08;
            pElem->m_o0c = pItem->m_o0c;
            pElem->m_o10 = pItem->m_o10;
            FUN_141b41d70(&pElem->m_o18, &pItem->m_o18);
        }
    }
    return idx;
}
}   // namespace f4m_141b2b430

// @f4 0x141b2b4f0
namespace f4m_141b2b4f0 {
struct UInt32Array
{
	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;

	__forceinline uint32_t PushBack(const uint32_t& item)
	{
		BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
		uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(uint32_t));
		if (index != 0xFFFFFFFF)
			new (&static_cast<uint32_t*>(allocator.data)[index]) uint32_t(item);
		return index;
	}
};

// Appends one value to the array, growing it through the heap allocator when needed; returns the new index.
uint32_t FUN_141b2b4f0(UInt32Array* array, const uint32_t* value)
{
	return array->PushBack(*value);
}
}   // namespace f4m_141b2b4f0

// @f4 0x141b2b550
namespace f4m_141b2b550 {
struct ControlMap_LinkedMapping;  // ControlMap::LinkedMapping

// BSTArray<ControlMap::LinkedMapping, BSTArrayHeapAllocator>
struct ControlMap_LinkedMappingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t ControlMap_LinkedMappingArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(ControlMap::LinkedMapping) */);
}
}   // namespace f4m_141b2b550

// @f4 0x141b2b590
namespace f4m_141b2b590 {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t UserEvents_INPUT_CONTEXT_IDArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 4  /* sizeof(UserEvents::INPUT_CONTEXT_ID) */);
}
}   // namespace f4m_141b2b590

// @f4 0x141b2b5d0
namespace f4m_141b2b5d0 {
struct StringPoolEntry;

struct FixedString
{
    StringPoolEntry* entry;
};

void FUN_141b41e60(FixedString* string);

struct StringRecord
{
    FixedString name;
    std::aligned_storage<0x10, 8>::type value;
    FixedString label;
};

struct ArrayStorage
{
    StringRecord* entries;
    uint32_t capacity;
};

struct StringRecordArray : ArrayStorage
{
    uint32_t count;
};

void FUN_141b111f0(ArrayStorage* storage);

void FUN_141b2b5d0(StringRecordArray* array, bool releaseStorage)
{
    StringRecord* entry = array->entries;
    if (entry)
    {
        const uint32_t count = array->count;
        if (count)
        {
            size_t remaining = count;
            do
            {
                FUN_141b41e60(&entry->label);
                FUN_141b41e60(&entry->name);
                ++entry;
            } while (--remaining);
        }
        if (releaseStorage)
        {
            FUN_141b111f0(array);
        }
        array->count = 0;
    }
}
}   // namespace f4m_141b2b5d0

// @f4 0x141b2b650
namespace f4m_141b2b650 {
extern "C" void FUN_141b41e60(void*);
extern "C" void FUN_141b111f0(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void FUN_141b2b650(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                FUN_141b41e60(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            FUN_141b111f0(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_141b2b650

// @f4 0x141b2b6c0
namespace f4m_141b2b6c0 {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void UserEvents_INPUT_CONTEXT_IDArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141b2b6c0

// @f4 0x141b2b6f0
namespace f4m_141b2b6f0 {
struct Handle;
void FUN_141b41e60(Handle* handle) throw();

// A reference that releases what it holds when destroyed.
struct Handle {
    ~Handle() { FUN_141b41e60(this); }

    void* value;
};

struct Element {
    Handle first;
    uint64_t unk08;
    uint64_t unk10;
    Handle second;
};

struct ElementArray {
    void FUN_141b2b6f0(uint32_t start, uint32_t count);

    Element* data;
};

// Destroys `count` elements starting at index `start`.
void ElementArray::FUN_141b2b6f0(uint32_t start, uint32_t count)
{
    Element* elements = &data[start];
    for (uint32_t i = 0; i < count; ++i) {
        elements[i].~Element();
    }
}
}   // namespace f4m_141b2b6f0

// @f4 0x141b2b740
namespace f4m_141b2b740 {
void FUN_141b41e60(void* element);

struct Element24
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct ElementTable
{
    Element24* items;
};

void FUN_141b2b740(ElementTable* table, uint32_t index, uint32_t count)
{
    Element24* item = &table->items[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        FUN_141b41e60(item);
        ++item;
    }
}
}   // namespace f4m_141b2b740

// @f4 0x141b2b7b0
namespace f4m_141b2b7b0 {
// Rehashes an existing entry: the intrusive reference count is kept in a
// separate count object, so copying the handle needs an interlocked update.
extern "C" void* FUN_141b41d70(void* dest, const void* src);

// Grows or shifts an array so that an element can be inserted at index.
// Returns false when the backing block could not be resized.
extern "C" bool FUN_141b10e10(uint32_t* capacity, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t size, uint32_t index, uint32_t itemSize);

// An element with a string handle followed by plain scalar fields.
struct Entry {
    void* name;
    uint32_t field08;
    uint8_t field0C;
    uint8_t field0D;
    uint8_t field0E;
    uint32_t field10;
};

// The array header: data pointer, element count, spare word, capacity word.
struct EntryArray {
    void* data;
    uint32_t size;
    uint32_t reserved0C;
    uint32_t capacity;
};

bool FUN_141b2b7b0(EntryArray* self, uint32_t index, const Entry* value, int unused)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    bool ok = FUN_141b10e10(&self->capacity, functor, self->data, self->size, index, sizeof(Entry));
    if (ok) {
        Entry* dest = reinterpret_cast<Entry*>(self->data) + index;
        if (dest) {
            FUN_141b41d70(dest, value);
            dest->field08 = value->field08;
            dest->field0C = value->field0C;
            dest->field0D = value->field0D;
            dest->field0E = value->field0E;
            dest->field10 = value->field10;
        }
    }
    return ok;
}
}   // namespace f4m_141b2b7b0

// @f4 0x141b2b870
namespace f4m_141b2b870 {
// src: PDB 1.10.155
enum class INPUT_CONTEXT_ID : uint32_t {};

// BSTArray<INPUT_CONTEXT_ID, BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct InputContextArray
{
    INPUT_CONTEXT_ID* pBuffer; // +0x00
    uint32_t iAllocSize;       // +0x08
    uint32_t pad;              // +0x0c
    BSTArrayBase base;         // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct InputContextFunctor
{
    const void* vftable;
    InputContextArray* owner;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArrayBase::InsertUninitialized  // src: PDB 1.10.155
bool FUN_141b10e10(BSTArrayBase* pBase, InputContextFunctor* pFunctor, void* pBuffer, uint32_t uiAllocSize, uint32_t uiIndex, uint32_t uiItemSize);

// BSTArray<INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::Insert  // src: PDB 1.10.155
bool FUN_141b2b870(InputContextArray* pArray, uint32_t uiIndex, const INPUT_CONTEXT_ID* pValue)
{
    uint32_t uiAllocSize = pArray->iAllocSize;
    void* pBuffer = pArray->pBuffer;
    InputContextFunctor functor;
    functor.vftable = (const void*)DAT_142c4a948;
    functor.owner = pArray;
    bool result = FUN_141b10e10(&pArray->base, &functor, pBuffer, uiAllocSize, uiIndex, 4u);
    if (result)
    {
        INPUT_CONTEXT_ID* pDest = &((INPUT_CONTEXT_ID*)pArray->pBuffer)[uiIndex];
        if (pDest != nullptr)
        {
            *pDest = *pValue;
        }
    }
    return result;
}
}   // namespace f4m_141b2b870

// @f4 0x141b2b8e0
namespace f4m_141b2b8e0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141b2b8e0(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_141b2b8e0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 24);
}
}   // namespace f4m_141b2b8e0

// @f4 0x141b2b920
namespace f4m_141b2b920 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141b2b920(uint32_t count);
};

void FUN_141b10e10(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::FUN_141b2b920(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10e10(this, functor, oldData, oldCapacity, count, 4);
}
}   // namespace f4m_141b2b920

// @f4 0x141b2b960
namespace f4m_141b2b960 {
struct UserEvents_INPUT_CONTEXT_ID;  // UserEvents::INPUT_CONTEXT_ID

// BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>
struct UserEvents_INPUT_CONTEXT_IDArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void UserEvents_INPUT_CONTEXT_IDArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 4  /* sizeof(UserEvents::INPUT_CONTEXT_ID) */);
}
}   // namespace f4m_141b2b960

// @f4 0x141b2b9e0
namespace f4m_141b2b9e0 {
struct BSTArrayContext : BSTArrayHeapAllocator, BSTArrayBase {};

// BSTArray<enum UserEvents::INPUT_CONTEXT_ID,BSTArrayHeapAllocator>::Remove  // src: PDB 1.10.155
void FUN_141b2b9e0(BSTArrayContext* a_this, uint32_t aiIndex, uint32_t aiHowMany)
{
    uint32_t iSize = a_this->size;
    BSTArrayBase* base = a_this;
    if (aiHowMany == iSize) {
        if (a_this->data != nullptr) {
            base->size = 0;
        }
    } else {
        base->MoveItems(a_this->data, aiIndex, aiIndex + aiHowMany, iSize - aiIndex - aiHowMany, sizeof(uint32_t));
        base->size -= aiHowMany;
    }
}
}   // namespace f4m_141b2b9e0

// @f4 0x141b2ba40
namespace f4m_141b2ba40 {
namespace UserEvents {
// Stand-in: its values are not used here.
enum INPUT_CONTEXT_ID {
};
}

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // Destroys count elements from index and closes the gap.
    void Remove(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data);
        if (count == size) {
            if (items) {
                for (uint32_t i = 0; i < size; ++i) {
                    items[i].~T();
                }
                size = 0;
            }
        } else {
            for (uint32_t i = 0; i < count; ++i) {
                items[index + i].~T();
            }
            MoveItems(items, index, index + count, size - index - count, sizeof(T));
            size -= count;
        }
    }

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->data)); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x141b2ba40
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + index);
}

template BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID> BSTArray<UserEvents::INPUT_CONTEXT_ID, BSTArrayHeapAllocator>::RemoveAt(BSTArrayIterator<UserEvents::INPUT_CONTEXT_ID>);
}   // namespace f4m_141b2ba40

// @f4 0x141b2bae0
namespace f4m_141b2bae0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void FUN_141b2bae0(uint32_t count);
};

void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::FUN_141b2bae0(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    FUN_141b10f40(this, functor, oldCapacity, count, 4);
}
}   // namespace f4m_141b2bae0

// @f4 0x141b2bb30
namespace f4m_141b2bb30 {
struct Entry
{
    uint8_t unknown000[0x18];
};

struct Container
{
    Entry* entries;
};

void FUN_141b11260(const Entry* first, const Entry* second, uint8_t* result, uint32_t size);

void FUN_141b2bb30(Container* object, uint32_t firstIndex, uint32_t secondIndex)
{
    uint8_t result[0x18];
    FUN_141b11260(&object->entries[firstIndex], &object->entries[secondIndex], result, 0x18);
}
}   // namespace f4m_141b2bb30

// @f4 0x141b2bb70
namespace f4m_141b2bb70 {
void FUN_141b11260(void* apA, void* apB, void* apBuffer, unsigned int auiSize);

void FUN_141b2bb70(void* apA, void* apB)
{
	char acBuffer[24];
	FUN_141b11260(apA, apB, acBuffer, 24);
}
}   // namespace f4m_141b2bb70

// @f4 0x141b2bd10
namespace f4m_141b2bd10 {
struct Dev_141b2bd10 {
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual bool Check();
};
#pragma pack(push,1)
struct Obj_141b2bd10 {
    char pad0[8];
    uint64_t f8, f10;
    Dev_141b2bd10* dev;
    uint64_t f20, f28;
    char pad30[3];
    uint8_t b33;
    uint8_t b34;
    uint8_t b35;
};
#pragma pack(pop)
struct Flags_141b2bd10 {
    char pad[0x141];
    uint8_t flag;
};

extern Obj_141b2bd10* DAT_145a5f668;
extern void* DAT_145a5fa60;
extern char DAT_145b5be80;
extern Flags_141b2bd10* DAT_1459da210;
void* FUN_141b2c360(void* p);
void FUN_141b2c180(Obj_141b2bd10* self);

Obj_141b2bd10* FUN_141b2bd10(Obj_141b2bd10* self) {
    DAT_145a5f668 = self;
    self->b33 = 1;
    self->b34 = 0;
    self->b35 = 1;
    if (!DAT_145a5fa60)
        DAT_145a5fa60 = FUN_141b2c360(&DAT_145b5be80);
    self->f8 = 0;
    self->f10 = 0;
    self->dev = 0;
    self->f20 = 0;
    self->f28 = 0;
    FUN_141b2c180(self);
    if (self->dev && self->dev->Check())
        DAT_1459da210->flag = 1;
    else
        DAT_1459da210->flag = 0;
    return self;
}
}   // namespace f4m_141b2bd10

// @f4 0x141b2bdb0
namespace f4m_141b2bdb0 {
extern "C" void FUN_141b2c9f0(void* ptr);
extern "C" void* DAT_145a5fa60;
extern "C" void* DAT_145a5f668;

struct Cls_141b2bdb0 {
    uint8_t unk00[8];
    void* slots[5];
};

extern "C" void FUN_141b2bdb0(Cls_141b2bdb0* self)
{
    void* p = DAT_145a5fa60;
    if (p != nullptr) {
        FUN_141b2c9f0(p);
        DAT_145a5fa60 = nullptr;
    }
    void** slot = &self->slots[0];
    uint64_t count = 5;
    do {
        void* obj = *slot;
        if (obj != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(obj);
            reinterpret_cast<void(*)(void*)>(vtbl[2])(obj);
            void* obj2 = *slot;
            if (obj2 != nullptr) {
                void** vtbl2 = *reinterpret_cast<void***>(obj2);
                reinterpret_cast<void(*)(void*, int)>(vtbl2[4])(obj2, 1);
            }
            *slot = nullptr;
        }
        ++slot;
    } while (--count);
    DAT_145a5f668 = nullptr;
}
}   // namespace f4m_141b2bdb0

// @f4 0x141b2be30
namespace f4m_141b2be30 {
// src: RTTI
class BSInputDevice
{
public:
    virtual ~BSInputDevice();
    virtual void Poll(float timeDelta); // slot 1
};

void FUN_141b264a0(float timeDelta); // polls the remaining input sources

// src: RTTI
class BSInputDeviceManager
{
public:
    void FUN_141b2be30(float timeDelta);

    uint64_t       unk00;
    BSInputDevice* devices[5]; // 0x08
    uint8_t        unk30[5];
    bool           enabled;    // 0x35
};

// Polls every device, then the other input sources, while enabled.
void BSInputDeviceManager::FUN_141b2be30(float timeDelta)
{
    if (enabled)
    {
        for (int i = 0; i < 5; ++i)
        {
            if (devices[i])
            {
                devices[i]->Poll(timeDelta);
            }
        }
        FUN_141b264a0(timeDelta);
    }
}
}   // namespace f4m_141b2be30

// @f4 0x141b2bea0
namespace f4m_141b2bea0 {
extern "C" bool FUN_141b2f9b0(void* self, uint32_t index, void* arg);

extern "C" bool FUN_141b2bea0(void* self, int32_t index, uint32_t arg, void* ptr)
{
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + (static_cast<int64_t>(index) * 8) + 8);
    if (entry != nullptr) {
        if (FUN_141b2f9b0(entry, arg, ptr)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141b2bea0

// @f4 0x141b2bee0
namespace f4m_141b2bee0 {
int FUN_141b2fa50(void* slot, void* value);

// src: reasoned layout: slots from +8
struct Table_141b2bee0 {
    void* unk00;     // 00
    void* slots[1];  // 08
};

// src: reasoned; FUN_141b2fa50 on slot i with the value, or -1 for an empty slot. Name unknown.
int FUN_141b2bee0(const Table_141b2bee0* table, int i, void* value)
{
    void* slot = table->slots[i];
    if (slot) {
        return FUN_141b2fa50(slot, value);
    }
    return -1;
}
}   // namespace f4m_141b2bee0

// @f4 0x141b2bf00
namespace f4m_141b2bf00 {
extern "C" bool FUN_141b2fae0(void* self, uint32_t index, void* arg);

extern "C" bool FUN_141b2bf00(void* self, int32_t index, uint32_t arg, void* ptr)
{
    void* entry = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + (static_cast<int64_t>(index) * 8) + 8);
    if (entry != nullptr) {
        if (FUN_141b2fae0(entry, arg, ptr)) {
            return true;
        }
    }
    return false;
}
}   // namespace f4m_141b2bf00

// @f4 0x141b2bf40
namespace f4m_141b2bf40 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    bool FUN_141b2bf40() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_141b2bf40() const
{
    return part && part->Check();
}
}   // namespace f4m_141b2bf40

// @f4 0x141b2bf70
namespace f4m_141b2bf70 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x18.  src: reasoned name
struct Owner {
    char unknown000[0x18];
    Part* part;

    bool FUN_141b2bf70() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_141b2bf70() const
{
    return part && part->Check();
}
}   // namespace f4m_141b2bf70

// @f4 0x141b2bfa0
namespace f4m_141b2bfa0 {
// Answers a yes/no question.  src: reasoned name
struct Part {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual bool Check() = 0;  // vtable +0x18
};

// An object with an optional part at +0x20.  src: reasoned name
struct Owner {
    char unknown000[0x20];
    Part* part;

    bool FUN_141b2bfa0() const;
};

// True when there is a part and it says yes.
bool Owner::FUN_141b2bfa0() const
{
    return part && part->Check();
}
}   // namespace f4m_141b2bfa0

// @f4 0x141b2bfd0
namespace f4m_141b2bfd0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* FUN_141b2bfd0(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_141b2bfd0

// @f4 0x141b2bfe0
namespace f4m_141b2bfe0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* FUN_141b2bfe0(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_141b2bfe0

// @f4 0x141b2bff0
namespace f4m_141b2bff0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* FUN_141b2bff0(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_141b2bff0
