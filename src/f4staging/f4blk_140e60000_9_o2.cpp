// src/f4staging/f4blk_140e60000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140e69030
namespace f4m_140e69030 {
extern "C" void FUN_140023870(void* a, void* b);

struct Cls_140e69030 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    uint8_t unk20;
};

extern "C" Cls_140e69030* FUN_140e69030(Cls_140e69030* self, void* a, void* b, void* c)
{
    self->unk00 = a;
    self->unk08 = b;
    self->unk10 = c;
    uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(b) + 0xC);
    self->unk18 = nullptr;
    FUN_140023870(&v, &self->unk18);
    self->unk20 = 0;
    return self;
}
}   // namespace f4m_140e69030

// @f4 0x140e69090
namespace f4m_140e69090 {
extern void* DAT_142d42430[];
void FUN_140e96e60(void* apThis);

void** FUN_140e69090(void** apThis)
{
	*apThis = DAT_142d42430;
	FUN_140e96e60(apThis);
	return apThis;
}
}   // namespace f4m_140e69090

// @f4 0x140e69a10
namespace f4m_140e69a10 {
uint64_t FUN_14067abf0(uint64_t, uint64_t, uint64_t, uint64_t, uint8_t, uint8_t, uint32_t, uint64_t);

extern unsigned char DAT_142d424a8[];

uint64_t FUN_140e69a10(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    uint32_t outputValue1;
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg3);
    outputValue1 = value1;
    FUN_14067abf0(arg1, arg2, reinterpret_cast<uintptr_t>(&outputValue1), arg4, 1, static_cast<uint8_t>(static_cast<uint32_t>(static_cast<uint8_t>(arg5))), 0, static_cast<uint64_t>(0));
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d424a8);
    *reinterpret_cast<uint16_t*>(arg1 + 0x88) = static_cast<uint16_t>(static_cast<uint32_t>(static_cast<uint16_t>(arg6)));
    return arg1;
}
}   // namespace f4m_140e69a10

// @f4 0x140e69a70
namespace f4m_140e69a70 {
void* FUN_140e69a70(void* value)
{
    return value;
}
}   // namespace f4m_140e69a70

// @f4 0x140e69a80
namespace f4m_140e69a80 {
struct TargetStruct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" TargetStruct* FUN_140e69a80(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    self->unk18 = 0;

    return self;
}
}   // namespace f4m_140e69a80

// @f4 0x140e69aa0
namespace f4m_140e69aa0 {
struct Pointer {
    void* ptr;
};

Pointer* FUN_140e69aa0(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace f4m_140e69aa0

// @f4 0x140e69ab0
namespace f4m_140e69ab0 {
struct Object
{
	void** pVtable;
	unsigned char u8;
};
extern void* DAT_142d42460[];

Object* FUN_140e69ab0(Object* apThis)
{
	apThis->u8 = 0;
	apThis->pVtable = DAT_142d42460;
	return apThis;
}
}   // namespace f4m_140e69ab0

// @f4 0x140e69ad0
namespace f4m_140e69ad0 {
// Samples the process-wide value at DAT_1438cce04 into the object's first field, gives the
// pointer-width field that follows it the value zero, and hands the object back. Nothing here reads
// the object, checks a bound, or calls anything: the field records a reading of the global taken at
// this moment, not a copy of anything the caller supplied. The two writes happen in that order and
// only those two fields are touched, which is why they are two writes rather than one wide store.

// The process-wide value being sampled. Declared rather than defined: a definition here would create
// a separate object of ours, and the reference would stop reaching the game's value. The read is a
// dword, which fixes the width; nothing shifts, masks or compares the value, so the bytes carry no
// evidence about its signedness and none is claimed.
extern unsigned int DAT_1438cce04;

// The object, as far as this reaches: the two fields written here and nothing else. The four bytes
// between them are left alone, and whatever precedes and follows this pair is not seen from here.
struct Sampled
{
    unsigned int sample;             // +0x00 takes the reading of the global
    unsigned long long clearedField; // +0x08 is given the value zero
};

// Records the current reading of the global and gives the field that follows it the value zero.
//
// The reading is written through a name bound to the field. That is load-bearing, not decoration:
// written as two plain member assignments - in either statement order, and the same through a member
// of this class - this compiler schedules the wide zero first and the reading second, which is the
// opposite of the order the two stores happen in here. Reaching either field through a bound name is
// enough to keep the order as written, and the bytes do not say which of the two was bound, so only
// one is bound rather than claiming both.
Sampled* FUN_140e69ad0(Sampled* object)
{
    unsigned int& sample = object->sample;
    sample = DAT_1438cce04;
    object->clearedField = 0;
    return object;
}
}   // namespace f4m_140e69ad0

// @f4 0x140e69af0
namespace f4m_140e69af0 {
extern uint8_t DAT_145c08e70[];
extern void* const DAT_142c4cc38[];
extern void* const DAT_142d423e8[];

// src: RTTI
struct NiRefObject {
    void* vfptr;
    long refCount;
};

struct StandardDetectionListener : NiRefObject {
    int unk10;
};

StandardDetectionListener* FUN_140e69af0(StandardDetectionListener* self)
{
    self->refCount = 0;
    self->vfptr = (void*)DAT_142c4cc38;
    _InterlockedIncrement((long*)&DAT_145c08e70);
    self->vfptr = (void*)DAT_142d423e8;
    return self;
}
}   // namespace f4m_140e69af0

// @f4 0x140e69b20
namespace f4m_140e69b20 {
// A 32-bit value at +0x0 and an 8-bit value at +0x4.
struct IntAndByte_140e69b20
{
	int m_value;          // 00
	unsigned char m_tag;  // 04

	IntAndByte_140e69b20* FUN_140e69b20(int a_value, unsigned char a_tag);
};

// Sets both and returns the object.
IntAndByte_140e69b20* IntAndByte_140e69b20::FUN_140e69b20(int a_value, unsigned char a_tag)
{
	m_value = a_value;
	m_tag = a_tag;
	return this;
}
}   // namespace f4m_140e69b20

// @f4 0x140e69b30
namespace f4m_140e69b30 {
struct FUN_140e69b30_Object {
    void** vtable;
    volatile long count;
};

void FUN_14077b5a0(FUN_140e69b30_Object* object);

extern void* DAT_142d42548[];

// Destructor: installs the vtable, drops the live-instance count and runs the base destructor.
void FUN_140e69b30(FUN_140e69b30_Object* object)
{
    object->vtable = DAT_142d42548;
    _InterlockedDecrement(&object->count);
    FUN_14077b5a0(object);
}
}   // namespace f4m_140e69b30

// @f4 0x140e69b50
namespace f4m_140e69b50 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140e69b50();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140e69b50()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140e69b50

// @f4 0x140e69b80
namespace f4m_140e69b80 {
struct Entry
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x60];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_140e69b80(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                entry->unknown000(0);
                ++entry;
            } while (--remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_140e69b80

// @f4 0x140e69be0
namespace f4m_140e69be0 {
struct QueuedDialogueType;  // QueuedDialogueType
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<QueuedDialogueType*, BSTArrayHeapAllocator>
struct QueuedDialogueTypePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_140e69be0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void QueuedDialogueTypePtrArray::FUN_140e69be0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_140e69be0

// @f4 0x140e69c20
namespace f4m_140e69c20 {
// The base of the engine's reference-counted objects.  src: PC_PDB_2019 (class name)
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(&refCount);
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A counted reference to an object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

// src: PC_PDB_2019 (class name)
class ActorKnowledge : public NiRefObject
{
};

// A pair of values.  src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x140e69c20
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}

template BSTArray<BSTTuple<uint32_t, NiPointer<ActorKnowledge> >, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace f4m_140e69c20

// @f4 0x140e69ca0
namespace f4m_140e69ca0 {
extern void FUN_141b41e60(void* elem);
extern void FUN_141b10fc0(void* base);
extern void FUN_141b11250(void* alloc);

void FUN_140e69ca0(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                FUN_141b41e60(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    FUN_141b10fc0(reinterpret_cast<uint8_t*>(self) + 0x10);
    FUN_141b11250(self);
}
}   // namespace f4m_140e69ca0

// @f4 0x140e69d10
namespace f4m_140e69d10 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_140e69d10();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_140e69d10()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_140e69d10

// @f4 0x140e69d40
namespace f4m_140e69d40 {
// FUN_140e69d40: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140e69d40 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140e69d40 {
    void FUN_140e69d40();

    SmallArrayAllocator_140e69d40 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140e69d40::FUN_140e69d40()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140e69d40

// @f4 0x140e69d80
namespace f4m_140e69d80 {
struct Entry
{
    virtual void unknown000(int value);
    uint8_t unknown008[0x60];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void FUN_141b114b0(Object* object);
void FUN_141b10fc0(uint32_t* count);

void FUN_140e69d80(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                entry->unknown000(0);
                ++entry;
            } while (--remaining != 0);
        }
        FUN_141b114b0(object);
        object->count = 0;
    }
    FUN_141b10fc0(&object->count);
}
}   // namespace f4m_140e69d80

// @f4 0x140e69de0
namespace f4m_140e69de0 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void FUN_140e69de0();
};

void FUN_141b11be0(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void FUN_141b10fc0(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::FUN_140e69de0()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        FUN_141b11be0(this);
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140e69de0

// @f4 0x140e69ee0
namespace f4m_140e69ee0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void FUN_140e6cdf0(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_140e69ee0(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_140e6cdf0(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140e69ee0

// @f4 0x140e69fd0
namespace f4m_140e69fd0 {
// FUN_140e69fd0: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (FUN_141b10fc0).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_140e69fd0 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  FUN_141b11be0();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
};

void FUN_141b10fc0(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_140e69fd0 {
    void FUN_140e69fd0();

    SmallArrayAllocator_140e69fd0 allocator;  // 00
    BSTArrayBase              base;       // 18
};

void SmallArray_140e69fd0::FUN_140e69fd0()
{
    if (allocator.Data()) {
        allocator.FUN_141b11be0();
        base.size = 0;
    }
    FUN_141b10fc0(&base);
}
}   // namespace f4m_140e69fd0
