// src/f4staging/f4blk_140e60000_a_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140e6a010
namespace f4m_140e6a010 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_140e6a010();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_140e6a010()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140e6a010

// @f4 0x140e6a7b0
namespace f4m_140e6a7b0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* FUN_140e6a7b0(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::FUN_140e6a7b0(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_140e6a7b0

// @f4 0x140e6a7f0
namespace f4m_140e6a7f0 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140e6a7f0(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140e6a7f0

// @f4 0x140e6a830
namespace f4m_140e6a830 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* FUN_140e6a830(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140e6a830

// @f4 0x140e6a930
namespace f4m_140e6a930 {
// addr: 0x140e6a930
// src: reasoned name -- memberwise copy of movement type data

struct BSFixedString_140e6a930 {
    const char* data;
};

extern "C" {
BSFixedString_140e6a930* FUN_141b41ed0(BSFixedString_140e6a930* self, const BSFixedString_140e6a930* other);
}

struct Row_140e6a930 {
    float f[4];
};

struct MaxSpeeds_140e6a930 {
    Row_140e6a930 r[7];

    MaxSpeeds_140e6a930& operator=(const MaxSpeeds_140e6a930& o)
    {
        for (int i = 0; i < 7; ++i)
            for (int j = 0; j < 4; ++j)
                r[i].f[j] = o.r[i].f[j];
        return *this;
    }
};

struct TypeData_140e6a930 {
    BSFixedString_140e6a930 TypeName;
    MaxSpeeds_140e6a930 DefaultData;
    float fFloatHeight;
    float fFlightAngleGain;

    TypeData_140e6a930& FUN_140e6a930(const TypeData_140e6a930& that);
};

TypeData_140e6a930& TypeData_140e6a930::FUN_140e6a930(const TypeData_140e6a930& that)
{
    FUN_141b41ed0(&TypeName, &that.TypeName);
    DefaultData = that.DefaultData;
    fFloatHeight = that.fFloatHeight;
    fFlightAngleGain = that.fFlightAngleGain;
    return *this;
}
}   // namespace f4m_140e6a930

// @f4 0x140e6aaf0
namespace f4m_140e6aaf0 {
// FUN_140e6aaf0: returns the element at an index of a small array whose elements sit in place while the high bit of
// its first word is set, and in a heap block otherwise. A private stand-in (the layout of BSTSmallArray after CommonLibF4
// BSTArray.h, with an 8-byte element) until include/ has it.

struct SmallArray
{
    void*& FUN_140e6aaf0(uint32_t index);

    void** GetData() { return (capacity & 0x80000000) ? local : heap; }

    uint32_t capacity;   // high bit: the elements are stored in place
    uint8_t unknown004[4];
    union
    {
        void** heap;
        void* local[1];
    };
};

void*& SmallArray::FUN_140e6aaf0(uint32_t index)
{
    return GetData()[index];
}
}   // namespace f4m_140e6aaf0

// @f4 0x140e6ab10
namespace f4m_140e6ab10 {
// One 0x68-byte entry of the table below (its contents are not known here).
struct TableEntry_140e6ab10
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
};

// A table whose entries start at the pointer at +0x8.
struct EntryTable_140e6ab10
{
	void* unk00;
	TableEntry_140e6ab10* m_entries;  // 08

	TableEntry_140e6ab10* FUN_140e6ab10(unsigned int a_index);
};

// Address of entry a_index.
TableEntry_140e6ab10* EntryTable_140e6ab10::FUN_140e6ab10(unsigned int a_index)
{
	return &m_entries[a_index];
}
}   // namespace f4m_140e6ab10

// @f4 0x140e6ab20
namespace f4m_140e6ab20 {
// name: inline/heap storage flag 0x80000000

struct BSSimpleArray {
    uint32_t flags;
    uint32_t size;
    void* data;
};

// src: reasoned name (returns a pointer to element `index`, inline or heap storage)
void* SmallArray_GetElementPtr_140e6ab20(BSSimpleArray* array, uint32_t index)
{
    char* base;
    if (array->flags & 0x80000000) {
        base = reinterpret_cast<char*>(array) + 8;
    } else {
        base = static_cast<char*>(array->data);
    }
    return base + static_cast<size_t>(index) * 4;
}
}   // namespace f4m_140e6ab20

// @f4 0x140e6ab40
namespace f4m_140e6ab40 {
__int64 FUN_140e6ab40(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140e6ab40

// @f4 0x140e6ab50
namespace f4m_140e6ab50 {
__int64 FUN_140e6ab50(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140e6ab50

// @f4 0x140e6ab60
namespace f4m_140e6ab60 {
__int64 FUN_140e6ab60(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140e6ab60

// @f4 0x140e6ab70
namespace f4m_140e6ab70 {
__int64 FUN_140e6ab70(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140e6ab70

// @f4 0x140e6ab80
namespace f4m_140e6ab80 {
__int64 FUN_140e6ab80(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140e6ab80

// @f4 0x140e6ab90
namespace f4m_140e6ab90 {
// Returns the pointer stored in the first slot of the object it is given.
void* FUN_140e6ab90(void** object)
{
    return *object;
}
}   // namespace f4m_140e6ab90

// @f4 0x140e6aba0
namespace f4m_140e6aba0 {
// Returns the pointer stored in the first slot of the object it is given.
void* FUN_140e6aba0(void** object)
{
    return *object;
}
}   // namespace f4m_140e6aba0

// @f4 0x140e6abb0
namespace f4m_140e6abb0 {
// Returns the pointer stored in the first slot of the object it is given.
void* FUN_140e6abb0(void** object)
{
    return *object;
}
}   // namespace f4m_140e6abb0

// @f4 0x140e6abc0
namespace f4m_140e6abc0 {
struct Self140e6abc0 { long long value; };

Self140e6abc0* FUN_140e6abc0(Self140e6abc0* self)
{
    self->value += 16;
    return self;
}
}   // namespace f4m_140e6abc0

// @f4 0x140e6abd0
namespace f4m_140e6abd0 {
struct Self140e6abd0 { long long value; };

Self140e6abd0* FUN_140e6abd0(Self140e6abd0* self)
{
    self->value += 8;
    return self;
}
}   // namespace f4m_140e6abd0

// @f4 0x140e6abe0
namespace f4m_140e6abe0 {
struct Self140e6abe0 { long long value; };

Self140e6abe0* FUN_140e6abe0(Self140e6abe0* self)
{
    self->value += 8;
    return self;
}
}   // namespace f4m_140e6abe0

// @f4 0x140e6abf0
namespace f4m_140e6abf0 {
struct Self140e6abf0 { long long value; };

Self140e6abf0* FUN_140e6abf0(Self140e6abf0* self)
{
    self->value += 16;
    return self;
}
}   // namespace f4m_140e6abf0

// @f4 0x140e6ac00
namespace f4m_140e6ac00 {
struct Self140e6ac00 { long long value; };

Self140e6ac00* FUN_140e6ac00(Self140e6ac00* self)
{
    self->value += 32;
    return self;
}
}   // namespace f4m_140e6ac00

// @f4 0x140e6ac10
namespace f4m_140e6ac10 {
struct RefCounted_140e6ac10 {
    long refCount;
};

int FUN_140e6ac10(RefCounted_140e6ac10* object)
{
    return _InterlockedIncrement(&object->refCount);
}
}   // namespace f4m_140e6ac10

// @f4 0x140e6ac20
namespace f4m_140e6ac20 {
// A 16-byte item stored in a block list.
struct BlockItem {
    uint64_t unk00;
    uint64_t unk08;
};

// Sixteen items followed by a link to the next block.
struct ItemBlock {
    BlockItem items[16];
    ItemBlock* next;
};

// Walks every item of a chain of blocks.
struct BlockItemIterator {
    BlockItem* current;
    ItemBlock* block;

    BlockItemIterator* FUN_140e6ac20();
};

// Steps to the next item, moving on to the next block once the current one is used up.
BlockItemIterator* BlockItemIterator::FUN_140e6ac20()
{
    ++current;
    if (current >= block->items + 16) {
        block = block->next;
        if (block)
            current = block->items;
    }
    return this;
}
}   // namespace f4m_140e6ac20

// @f4 0x140e6ac50
namespace f4m_140e6ac50 {
// src: reasoned - atomically decrements a 32-bit counter and returns its new value.
long DecrementCounter(volatile long* counter)
{
    return _InterlockedDecrement(counter);
}
}   // namespace f4m_140e6ac50

// @f4 0x140e6ac60
namespace f4m_140e6ac60 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

int FUN_140e6ac60(void* apArg1, void* apArg2)
{
    if (DAT_1438cce00 != 2)
    {
        FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
    }
    FUN_141b0f2e0(DAT_1438cc980, apArg2, 0);
    return 1;
}
}   // namespace f4m_140e6ac60
