// src/f4staging/f4blk_141370000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <emmintrin.h>
#include <intrin.h>
#include <stdint.h>

// @f4 0x14137e050
namespace f4m_14137e050 {
// The same machine code as BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>::~BSTArray<BGSProcedureBase::ParameterArray::Parameter,BSTArrayHeapAllocator>(void) (0x140010ad0); the declarations below are named after that copy's types.

struct BGSProcedureBase_ParameterArray_Parameter;  // BGSProcedureBase::ParameterArray::Parameter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSProcedureBase::ParameterArray::Parameter, BSTArrayHeapAllocator>
struct BGSProcedureBase_ParameterArray_ParameterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14137e050();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSProcedureBase_ParameterArray_ParameterArray::FUN_14137e050()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14137e050

// @f4 0x14137e0b0
namespace f4m_14137e0b0 {
extern "C" void* DAT_142d926f8;
extern "C" void* DAT_142d92688;

struct Cls_14137e0b0 {
    void* vtable;
    volatile long lock;
};

struct RefCounted_14137e0b0 {
    void* vtable;
    volatile long refCount;
};

extern "C" void FUN_14137e0b0(Cls_14137e0b0* self)
{
    self->vtable = &DAT_142d926f8;
    void* item = nullptr;
    long one = 1;
    for (;;) {
        long expected = 0;
        bool acquired = (_InterlockedCompareExchange(&self->lock, one, expected) == 0);
        if (acquired) {
            _mm_mfence();
            void** vtbl = *reinterpret_cast<void***>(self);
            bool r = reinterpret_cast<bool(*)(void*, void**)>(vtbl[6])(self, &item);
            _mm_mfence();
            long prev = _InterlockedCompareExchange(&self->lock, 0, one);
            if (r) {
                continue;
            }
        }
        break;
    }
    void* ptr = item;
    if (ptr != nullptr) {
        RefCounted_14137e0b0* rc = static_cast<RefCounted_14137e0b0*>(ptr);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, long)>(vtbl[0])(rc, 1);
        }
    }
    self->vtable = &DAT_142d92688;
}
}   // namespace f4m_14137e0b0

// @f4 0x14137e270
namespace f4m_14137e270 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void FUN_141b10fc0(BSTArrayBase* base);
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void FUN_14137e270(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        FUN_141b10fc0(&array.base);
        FUN_141b11250(&array.allocator);
    }
}
}   // namespace f4m_14137e270

// @f4 0x14137e580
namespace f4m_14137e580 {
void FUN_1413810f0(void*, unsigned char);
void FUN_141b13890(void*);

void FUN_14137e580(void* apArg1)
{
    FUN_1413810f0(apArg1, 1);
    FUN_141b13890(apArg1);
}
}   // namespace f4m_14137e580

// @f4 0x14137e5a0
namespace f4m_14137e5a0 {
struct QueueItem
{
    char bytes[0x1010];
};

struct QueueBlock
{
    QueueItem   items[1];
    QueueBlock* next;
};

struct BlockQueue
{
    void*        unk00;
    QueueBlock*  head;      // 08
    QueueBlock** tailLink;  // 10
    QueueBlock*  tail;      // 18
    QueueBlock*  freeList;  // 20
    QueueItem*   writePos;  // 28
    QueueItem*   readPos;   // 30
    uint32_t     count;     // 38
};

void FUN_141b138c0(BlockQueue* queue, QueueBlock* block);
void FUN_141b13890(BlockQueue* queue);

void FUN_14137e5a0(BlockQueue* queue)
{
    while (queue->count != 0)
    {
        QueueBlock* block = queue->head;
        queue->readPos++;
        if (queue->readPos >= &block->items[1])
        {
            QueueBlock* next = block->next;
            if (block == queue->tail)
            {
                queue->writePos = 0;
                queue->readPos = 0;
                queue->tailLink = &queue->head;
                queue->tail = 0;
            }
            else
            {
                queue->readPos = (QueueItem*)next;
            }
            FUN_141b138c0(queue, block);
            queue->head = next;
        }
        queue->count--;
    }

    while (queue->head != 0)
    {
        QueueBlock* next = queue->head->next;
        if (queue->head == queue->tail)
        {
            queue->writePos = 0;
            queue->readPos = 0;
            queue->tailLink = &queue->head;
            queue->tail = 0;
        }
        else
        {
            queue->readPos = (QueueItem*)next;
        }
        FUN_141b138c0(queue, queue->head);
        queue->head = next;
    }

    queue->tail = 0;
    queue->writePos = 0;
    queue->readPos = 0;
    queue->tailLink = &queue->head;

    while (queue->freeList != 0)
    {
        QueueBlock* next = queue->freeList->next;
        FUN_141b138c0(queue, queue->freeList);
        queue->freeList = next;
    }

    FUN_141b13890(queue);
}
}   // namespace f4m_14137e5a0

// @f4 0x14137e7b0
namespace f4m_14137e7b0 {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void FUN_141382ce0(TableEntry* entry, void** value);
void FUN_141b41e60(TableEntry* entry);
void FUN_141b0f450(MemoryPool* pool, int* initState);
void FUN_141b0f2e0(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool DAT_1438cc980;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int DAT_1438cce00;

inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    FUN_141b0f2e0(&DAT_1438cc980, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void FUN_14137e7b0(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                FUN_141382ce0(entry, &entry->value);
                entry->next = NULL;
                FUN_141b41e60(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace f4m_14137e7b0

// @f4 0x14137e880
namespace f4m_14137e880 {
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

void FUN_1412e7d20(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void FUN_141b0f450(void* heap, uint32_t* flags);
void FUN_141b0f2e0(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void FUN_14137e880(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                FUN_1412e7d20(entry, &entry->owner);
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
}   // namespace f4m_14137e880

// @f4 0x14137ebd0
namespace f4m_14137ebd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14137ebd0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14137ebd0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14137ebd0

// @f4 0x14137ebf0
namespace f4m_14137ebf0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14137ebf0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14137ebf0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14137ebf0

// @f4 0x14137ec10
namespace f4m_14137ec10 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14137ec10();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14137ec10()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14137ec10

// @f4 0x14137ec30
namespace f4m_14137ec30 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14137ec30();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14137ec30()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14137ec30

// @f4 0x14137ec50
namespace f4m_14137ec50 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14137ec50();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14137ec50()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14137ec50

// @f4 0x14137ec70
namespace f4m_14137ec70 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14137ec70();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14137ec70()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14137ec70

// @f4 0x14137ec90
namespace f4m_14137ec90 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14137ec90();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14137ec90()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14137ec90

// @f4 0x14137ecb0
namespace f4m_14137ecb0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14137ecb0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14137ecb0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14137ecb0

// @f4 0x14137ecd0
namespace f4m_14137ecd0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void FUN_14137ecd0();
};

void FUN_141b41e60(Member* member);
void FUN_14270a140(Holder* holder);

// Tears down the member, then the object itself.
void Holder::FUN_14137ecd0()
{
    FUN_141b41e60(&member);
    FUN_14270a140(this);
}
}   // namespace f4m_14137ecd0

// @f4 0x14137ed20
namespace f4m_14137ed20 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void FUN_14137e5a0(void*);
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_14137ed20(void* apArg1)
{
    void* arg1 = *(void**)apArg1;
    if (arg1 != 0)
    {
        FUN_14137e5a0(arg1);
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, arg1, 0);
    }
}
}   // namespace f4m_14137ed20

// @f4 0x14137edb0
namespace f4m_14137edb0 {
// FUN_14137edb0: runs FUN_1426f0960 on its part at +0x20, then FUN_142701ac0 on itself.
// src: reasoned (name unknown)
struct Inner_14137edb0 {
    uint64_t unk00;  // 00

    void FUN_1426f0960();
};

struct Object_14137edb0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_14137edb0 part;  // 20

    void FUN_142701ac0();
    void FUN_14137edb0();
};

void Object_14137edb0::FUN_14137edb0()
{
    part.FUN_1426f0960();
    FUN_142701ac0();
}
}   // namespace f4m_14137edb0

// @f4 0x14137edd0
namespace f4m_14137edd0 {
extern "C" void FUN_14137f470(void* a, void* b);
extern "C" void FUN_14137e5a0(void* self);
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" uint8_t DAT_142d92398[];
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct Cls_14137edd0 {
    void* vtable;
    uint8_t unk08[8];
    void* unk10;
    void* unk18;
    void* unk20;
};

struct RefCounted_14137edd0 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void FUN_14137edd0(Cls_14137edd0* self)
{
    void* p20 = self->unk20;
    if (p20 != nullptr) {
        FUN_14137f470(&self->unk20, p20);
    }
    void* p18 = self->unk18;
    if (p18 != nullptr) {
        FUN_14137e5a0(p18);
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, p18, false);
    }
    void* p10 = self->unk10;
    if (p10 != nullptr) {
        RefCounted_14137edd0* rc = static_cast<RefCounted_14137edd0*>(p10);
        if (_InterlockedDecrement(&rc->refCount) == 0) {
            void** vtbl = *reinterpret_cast<void***>(p10);
            reinterpret_cast<void(*)(void*, int)>(vtbl[0])(p10, 1);
        }
    }
    self->vtable = DAT_142d92398;
}
}   // namespace f4m_14137edd0

// @f4 0x14137ee70
namespace f4m_14137ee70 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// An object holding a counted pointer at +0x20.  src: reasoned name
struct Holder {
    char unknown000[0x20];
    RefObject* object;

    void FUN_14137ee70();
};

void FUN_141b41e60(Holder* holder);

// Drops the held reference, then finishes the teardown.
void Holder::FUN_14137ee70()
{
    if (RefObject* held = object) {
        if (_InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
    FUN_141b41e60(this);
}
}   // namespace f4m_14137ee70

// @f4 0x14137eea0
namespace f4m_14137eea0 {
void FUN_1426f0960(char*);
void FUN_142701ac0(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void FUN_14137eea0(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x30));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    FUN_1426f0960((arg0 + 0x20));
    FUN_142701ac0(arg0);
}
}   // namespace f4m_14137eea0

// @f4 0x14137eee0
namespace f4m_14137eee0 {
// Destructor body of a TESObjectREFRDef alias functor: releases the counted reference at +0x30, releases the string
// at +0x08, then the base TESObjectREFRDef::IAliasFunctor destructor resets the vtable.  src: RTTI (base vtable)

class RefCounted
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long refCount;  // 08
};

struct BSFixedString
{
	void FUN_141b41e60() throw();

	const char* data;  // 00
};

namespace TESObjectREFRDef
{
	class IAliasFunctor
	{
	public:
		virtual ~IAliasFunctor() {}
	};
}

class AliasFunctor14137eee0 : public TESObjectREFRDef::IAliasFunctor
{
public:
	void FUN_14137eee0();

	BSFixedString name;   // 08
	uint64_t unk10;       // 10
	uint64_t unk18;       // 18
	uint64_t unk20;       // 20
	uint64_t unk28;       // 28
	RefCounted* object;   // 30
};

void AliasFunctor14137eee0::FUN_14137eee0()
{
	RefCounted* held = object;
	if (held && _InterlockedDecrement(&held->refCount) == 0)
		held->DeleteThis(1);
	name.FUN_141b41e60();
	this->TESObjectREFRDef::IAliasFunctor::~IAliasFunctor();
}
}   // namespace f4m_14137eee0

// @f4 0x14137ef30
namespace f4m_14137ef30 {
uint64_t FUN_14137a630(uint64_t, uint64_t, uint8_t);
uint64_t FUN_14137abb0(uint64_t, uint64_t, uint8_t);
uint64_t FUN_14137a860(uint64_t, uint64_t, uint8_t);
uint64_t FUN_14137a750(uint64_t, uint64_t, uint8_t);
uint64_t FUN_14137aaa0(uint64_t, uint64_t, uint8_t);
uint64_t FUN_1412d9cb0(uint64_t, uint64_t, uint8_t);
uint64_t FUN_14137a980(uint64_t, uint64_t, uint8_t);

extern unsigned char DAT_141382c80[];
extern unsigned char DAT_141382cd0[];
extern unsigned char DAT_141382ca0[];
extern unsigned char DAT_141382c90[];
extern unsigned char DAT_141382cc0[];
extern unsigned char DAT_1412df4d0[];
extern unsigned char DAT_141382cb0[];

uint64_t FUN_14137ef30(uint64_t arg1)
{
    FUN_14137a630((arg1 + 0x158), reinterpret_cast<uintptr_t>(DAT_141382c80), 1);
    FUN_14137abb0(arg1 + 0x120, reinterpret_cast<uintptr_t>(DAT_141382cd0), 1);
    FUN_14137a860(arg1 + 0xe8, reinterpret_cast<uintptr_t>(DAT_141382ca0), 1);
    FUN_14137a750(arg1 + 0xb0, reinterpret_cast<uintptr_t>(DAT_141382c90), 1);
    FUN_14137aaa0(arg1 + 0x78, reinterpret_cast<uintptr_t>(DAT_141382cc0), 1);
    FUN_1412d9cb0(arg1 + 0x40, reinterpret_cast<uintptr_t>(DAT_1412df4d0), 1);
    return FUN_14137a980(arg1 + 0x8, reinterpret_cast<uintptr_t>(DAT_141382cb0), 1);
}
}   // namespace f4m_14137ef30

// @f4 0x14137efd0
namespace f4m_14137efd0 {
struct Member18
{
	char data[0x30];
};

struct Member48
{
	char data[0x38];
};

struct Member80
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	Member18 k18;
	Member48 k48;
	Member80 k80;
};
extern void* DAT_142d924a8[];
void FUN_140034fd0(void* apThis);
void FUN_1412e6d20(void* apThis);
void FUN_14137e880(void* apThis);
extern void* DAT_142d92298[];

void FUN_14137efd0(Object* apThis)
{
	apThis->pVtable = DAT_142d924a8;
	FUN_140034fd0(&apThis->k80);
	FUN_1412e6d20(&apThis->k48);
	FUN_14137e880(&apThis->k18);
	apThis->pVtable = DAT_142d92298;
}
}   // namespace f4m_14137efd0
