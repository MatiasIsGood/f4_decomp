// src/f4staging/f4blk_142300000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x142307080
namespace f4m_142307080 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* DAT_146577eb0;
void FUN_14210ec90(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_142307080(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            FUN_14210ec90(*entry);
        --entry;
        --count;
    }
    DAT_146577eb0->functions[12](DAT_146577eb0, array->data);
}
}   // namespace f4m_142307080

// @f4 0x142307140
namespace f4m_142307140 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* DAT_146577eb0;
void FUN_14210ec90(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_142307140(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            FUN_14210ec90(*entry);
        --entry;
        --count;
    }
    DAT_146577eb0->functions[12](DAT_146577eb0, array->data);
}
}   // namespace f4m_142307140

// @f4 0x1423071c0
namespace f4m_1423071c0 {
struct HeapInterface {
    void (**functions)(HeapInterface* heap, void* block);
};

struct RefPointerArray
{
    void** data;
    size_t count;
};

extern HeapInterface* DAT_146577eb0;
void FUN_14210ec90(void* object);

// src: reasoned name (releases every element back to front, then frees the storage)
void ReleaseRefPointerArray_1423071c0(RefPointerArray* array)
{
    size_t count = array->count;
    void** entry = &array->data[count - 1];
    while (count) {
        if (*entry)
            FUN_14210ec90(*entry);
        --entry;
        --count;
    }
    DAT_146577eb0->functions[12](DAT_146577eb0, array->data);
}
}   // namespace f4m_1423071c0

// @f4 0x142307300
namespace f4m_142307300 {
struct Allocator_142307300
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0A();
    virtual void unk0B();
    virtual void Free(void* block); // slot 12
};

extern Allocator_142307300* DAT_146577eb0;

struct Object_142307300;

void FUN_14210eae0(Object_142307300* object); // base class destructor

struct Object_142307300
{
    void FUN_142307300();

    uint8_t unk00[0x28];
    void*   buffer; // 0x28
};

// Destructor: frees the buffer, then runs the base destructor.
void Object_142307300::FUN_142307300()
{
    if (buffer)
    {
        DAT_146577eb0->Free(buffer);
    }
    FUN_14210eae0(this);
}
}   // namespace f4m_142307300

// @f4 0x142307330
namespace f4m_142307330 {
uint64_t FUN_14210eae0(uint64_t);
class DispatchInterface142307330_1c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t DAT_146577eb0;

uint64_t FUN_142307330(uint64_t arg1)
{
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value61 == 0)) {
        const uint64_t value181 = DAT_146577eb0;
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(value181);
        reinterpret_cast<DispatchInterface142307330_1c*>(value181)->Invoke(value61);
    }
    return FUN_14210eae0(arg1);
}
}   // namespace f4m_142307330

// @f4 0x142307360
namespace f4m_142307360 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142307360(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142307360

// @f4 0x1423073c0
namespace f4m_1423073c0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_1423073c0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_1423073c0* data;
};

void FUN_1423073c0(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_1423073c0

// @f4 0x142307420
namespace f4m_142307420 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142307420(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142307420

// @f4 0x142307480
namespace f4m_142307480 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142307480(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142307480

// @f4 0x1423074e0
namespace f4m_1423074e0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_1423074e0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_1423074e0* data;
};

void FUN_1423074e0(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_1423074e0

// @f4 0x142307540
namespace f4m_142307540 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142307540(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142307540

// @f4 0x1423075a0
namespace f4m_1423075a0 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_1423075a0
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_1423075a0* data;
};

void FUN_1423075a0(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_1423075a0

// @f4 0x142307600
namespace f4m_142307600 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_142307600(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_142307600

// @f4 0x142307660
namespace f4m_142307660 {
class HeapAllocator
{
public:
    virtual void Func00();
    virtual void Func01();
    virtual void Func02();
    virtual void Func03();
    virtual void Func04();
    virtual void Func05();
    virtual void Func06();
    virtual void Func07();
    virtual void Func08();
    virtual void Func09();
    virtual void Func10();
    virtual void Func11();
    virtual void Deallocate(void* block);
};

extern HeapAllocator* DAT_146577eb0;

struct TableEntry
{
    unsigned long long key;
    void* value;
    void* next;
};

struct TableData_142307660
{
    void* reserved;
    unsigned long long lastIndex;
    TableEntry entries[1];
};

struct TableOwner
{
    TableData_142307660* data;
};

void FUN_142307660(TableOwner* owner)
{
    if (owner->data != 0)
    {
        unsigned long long lastIndex = owner->data->lastIndex;
        for (unsigned long long i = 0; i <= lastIndex; ++i)
        {
            if (owner->data->entries[i].key != 0xfffffffffffffffeULL)
            {
                owner->data->entries[i].key = 0xfffffffffffffffeULL;
            }
        }
        DAT_146577eb0->Deallocate(owner->data);
        owner->data = 0;
    }
}
}   // namespace f4m_142307660

// @f4 0x1423076c0
namespace f4m_1423076c0 {
struct Element
{
    int64_t unknown000;
    uint8_t unknown008[8];
};

struct Buffer
{
    uint8_t unknown000[8];
    uint64_t count;
    Element elements[1];
};

struct Object
{
    Buffer* buffer;
};

struct Allocator
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
    virtual void unknown018() = 0;
    virtual void unknown020() = 0;
    virtual void unknown028() = 0;
    virtual void unknown030() = 0;
    virtual void unknown038() = 0;
    virtual void unknown040() = 0;
    virtual void unknown048() = 0;
    virtual void unknown050() = 0;
    virtual void unknown058() = 0;
    virtual void unknown060(Buffer* buffer) = 0;
};

extern Allocator* DAT_146577eb0;

void FUN_1423076c0(Object* object)
{
    if (object->buffer != NULL)
    {
        uint64_t count = object->buffer->count;
        for (uint64_t i = 0; i <= count; ++i)
        {
            if (object->buffer->elements[i].unknown000 != -2)
                object->buffer->elements[i].unknown000 = -2;
        }
        Buffer* buffer = object->buffer;
        DAT_146577eb0->unknown060(buffer);
        object->buffer = NULL;
    }
}
}   // namespace f4m_1423076c0

// @f4 0x1423077a0
namespace f4m_1423077a0 {
struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
extern void* DAT_142ee9950[];
void FUN_142423d50(void* apThis);
void FUN_14210ead0(Object* apThis);

void FUN_1423077a0(Object* apThis)
{
	apThis->pVtable = DAT_142ee9950;
	FUN_142423d50(&apThis->k28);
	FUN_14210ead0(apThis);
}
}   // namespace f4m_1423077a0

// @f4 0x1423077e0
namespace f4m_1423077e0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct Object
{
    void* m0;
    uint8_t pad8[0x20];
    unsigned char m28;
    uint8_t pad29[0xf];
    void* m38;
    void* m40;
    void* m48;
    unsigned __int64 m50;
    uint8_t pad58[0x8];
    Object4* m60;
    void* m68;
    uint8_t pad70[0x10];
    Object3* m80;
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned __int64 m8;
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned __int64 m8;
};

struct Object5
{
    void* m0;
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142ee9950[];
extern unsigned char DAT_142ee9a30[];
void FUN_14210ead0(Object*);
void* FUN_14210ec90(void*);
void* FUN_14210ecb0(void*);
void* FUN_142310b50(void*, void*, int);
void* FUN_142423d50(void*);

static inline void FreeMem(void* p)
{
    DAT_146577eb0->vf12(p);
}

void FUN_1423077e0(Object* apArg1)
{
    apArg1->m0 = DAT_142ee9a30;
    FUN_142310b50(&apArg1->m48, &apArg1->m48, 0);
    if (apArg1->m38 != 0)
    {
        FreeMem(apArg1->m38);
        (&apArg1->m38)[0] = 0;
    }
    if (apArg1->m80 != 0)
    {
        unsigned __int64 n = apArg1->m80->m8;
        for (unsigned __int64 i = 0; i <= n; i++)
        {
            if (*(__int64*)((uint8_t*)apArg1->m80 + i * 0x18 + 0x10) != -2)
            {
                *(__int64*)((uint8_t*)apArg1->m80 + i * 0x18 + 0x10) = -2;
            }
        }
        FreeMem(apArg1->m80);
        apArg1->m80 = 0;
    }
    FreeMem(apArg1->m68);
    if (apArg1->m60)
    {
        unsigned __int64 n = apArg1->m60->m8;
        for (unsigned __int64 i = 0; i <= n; i++)
        {
            if (*(__int64*)((uint8_t*)apArg1->m60 + i * 0x10 + 0x10) != -2)
            {
                *(__int64*)((uint8_t*)apArg1->m60 + i * 0x10 + 0x10) = -2;
            }
        }
        FreeMem(apArg1->m60);
        apArg1->m60 = 0;
    }
    void* value14 = (uint8_t*)apArg1->m48 + (apArg1->m50 - 1) * 8;
    unsigned __int64 value15 = apArg1->m50;
    unsigned __int64 cur6 = value15;
    Object5* cur5 = (Object5*)value14;
    while ((cur6) != 0)
    {
        if (cur5->m0 != 0)
        {
            FUN_14210ec90(cur5->m0);
        }
        cur5 = (Object5*)((uint8_t*)cur5 - 0x8);
        cur6 = cur6 - 1;
    }
    FreeMem(apArg1->m48);
    if (apArg1->m40 != 0)
    {
        FUN_14210ecb0(apArg1->m40);
    }
    apArg1->m0 = DAT_142ee9950;
    FUN_142423d50(&apArg1->m28);
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1423077e0

// @f4 0x142307960
namespace f4m_142307960 {
struct Object;

struct Member28_Object
{
	char data[0x10];
};

struct Object
{
	char* p0;
	char pad08[0x20];
	Member28_Object k28;
	unsigned __int64 u38;
	unsigned __int64 u40;
};

extern char DAT_142ee9950[];
void FUN_14210ecb0(unsigned __int64);
void FUN_14210ec90(unsigned __int64);
void FUN_142423d50(void*);
void FUN_14210ead0(Object*);

void FUN_142307960(Object* apThis)
{
	unsigned __int64 v0 = apThis->u40;
	if (v0)
	{
	FUN_14210ecb0(v0);
	}
	unsigned __int64 v1 = apThis->u38;
	if (v1)
	{
	FUN_14210ec90(v1);
	}
	apThis->p0 = DAT_142ee9950;
	FUN_142423d50(&apThis->k28);
	FUN_14210ead0(apThis);
}
}   // namespace f4m_142307960

// @f4 0x1423079b0
namespace f4m_1423079b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    void* __restrict m38; // +0x38
    uint8_t pad40[0x10];
    unsigned char m50; // +0x50
    uint8_t pad51[0x27];
    void* m78; // +0x78
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern bool DAT_142ee9950[];
extern unsigned char DAT_142ee9be0[];
void FUN_14210ead0(void*);
void FUN_14210eae0(void*);
void FUN_142423d50(void*);

void FUN_1423079b0(Object* apArg1)
{
    unsigned char* compacted = &apArg1->m50;
    apArg1->m0 = DAT_142ee9be0;
    if ((&apArg1->m78)[0])
    {
        DAT_146577eb0->vf12((apArg1->m78));
    }
    FUN_14210eae0(compacted);
    DAT_146577eb0->vf12((apArg1->m38));
    apArg1->m0 = DAT_142ee9950;
    FUN_142423d50(&apArg1->m28);
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_1423079b0

// @f4 0x142307a20
namespace f4m_142307a20 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    unsigned char m28; // +0x28
    uint8_t pad29[0xf];
    unsigned char m38; // +0x38
    uint8_t pad39[0x27];
    unsigned char m60; // +0x60
    uint8_t pad61[0x27];
    void* m88; // +0x88
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

extern Object2* DAT_146577eb0;
extern unsigned char DAT_142ee9950[];
extern unsigned char DAT_142ee9b00[];
void FUN_14210ead0(void*);
void FUN_14210eae0(void*);
void FUN_1423098c0(void*);
void FUN_142423d50(void*);

void FUN_142307a20(Object* apArg1)
{
    unsigned char* compacted = &apArg1->m60;
    apArg1->m0 = DAT_142ee9b00;
    if ((&apArg1->m88)[0] != 0)
    {
        DAT_146577eb0->vf12(apArg1->m88);
    }
    FUN_14210eae0(compacted);
    FUN_1423098c0(&apArg1->m38);
    apArg1->m0 = DAT_142ee9950;
    FUN_142423d50(&apArg1->m28);
    FUN_14210ead0(apArg1);
}
}   // namespace f4m_142307a20

// @f4 0x142307a90
namespace f4m_142307a90 {
uint64_t FUN_14210ec90(uint64_t);
class DispatchInterface142307a90_23 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_142ee9d58[];
extern unsigned char DAT_142eafc20[];

uint64_t FUN_142307a90(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142ee9d58);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (value2 == 0) {
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
        if (value3 == 0) {
            *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eafc20);
            return reinterpret_cast<uintptr_t>(DAT_142eafc20);
        }
        const uint64_t callResult1 = FUN_14210ec90(value3);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eafc20);
        return reinterpret_cast<uintptr_t>(DAT_142eafc20);
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface142307a90_23*>(value2)->Invoke(value4);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eafc20);
        return reinterpret_cast<uintptr_t>(DAT_142eafc20);
    }
    FUN_14210ec90(value6);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142eafc20);
    return reinterpret_cast<uintptr_t>(DAT_142eafc20);
}
}   // namespace f4m_142307a90

// @f4 0x142307ae0
namespace f4m_142307ae0 {
class MemoryHeap {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* memory);
};

extern MemoryHeap* DAT_146577eb0;

struct StringData {
    uint64_t unk00;
    volatile long refCount;
};

struct RefCountBase;
void FUN_14210ec90(RefCountBase* object);

struct ScaleformNode {
    void FUN_14210ead0();
    void FUN_142307ae0();

    uint8_t unk00[0x10];
    RefCountBase* object;
    uintptr_t name;
};

// Releases the name and object, then destroys the base.
void ScaleformNode::FUN_142307ae0() {
    StringData* data = reinterpret_cast<StringData*>(name & ~static_cast<uintptr_t>(3));
    if (!_InterlockedDecrement(&data->refCount)) {
        DAT_146577eb0->Free(data);
    }
    if (object) {
        FUN_14210ec90(object);
    }
    FUN_14210ead0();
}
}   // namespace f4m_142307ae0

// @f4 0x142307b70
namespace f4m_142307b70 {
struct VTableObject
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070(uint64_t source, uint64_t object, uint32_t* code);
};

extern VTableObject* DAT_146577eb0;

void FUN_142307b70(uint64_t object, uint64_t source)
{
    uint32_t code = 0x105;
    DAT_146577eb0->unknown070(source, object, &code);
}
}   // namespace f4m_142307b70

// @f4 0x142307c20
namespace f4m_142307c20 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned int u8;
	char pad0c[0x4];
	unsigned __int64 u10;
};

void FUN_1421281b0(unsigned __int64);
void FUN_142128e20(unsigned __int64);

Object* FUN_142307c20(Object* apThis, Arg1* apArg1)
{
	apThis->u0 = apArg1->u0;
	if (!apArg1->u8)
	{
	unsigned __int64 v0 = apArg1->u10;
	if (v0)
	{
	FUN_1421281b0(v0);
	}
	}
	if (!apThis->u8)
	{
	unsigned __int64 v1 = apThis->u10;
	if (v1)
	{
	FUN_142128e20(v1);
	}
	}
	apThis->u8 = apArg1->u8;
	apThis->u10 = apArg1->u10;
	return apThis;
}
}   // namespace f4m_142307c20

// @f4 0x142307c80
namespace f4m_142307c80 {
struct SharedResource;
extern "C" void FUN_1421281b0(SharedResource*);
extern "C" void FUN_142128e20(SharedResource*);

struct ResourceHandle {
    uint32_t storageKind;
    SharedResource* resource;

    ResourceHandle& operator=(const ResourceHandle& source)
    {
        if (source.storageKind == 0 && source.resource)
            FUN_1421281b0(source.resource);
        if (storageKind == 0 && resource)
            FUN_142128e20(resource);
        storageKind = source.storageKind;
        resource = source.resource;
        return *this;
    }
};

struct ResourceEntry {
    uint32_t id;
    ResourceHandle handle;
};

struct ResourceEntryView {
    const uint32_t* id;
    const ResourceHandle* handle;
};

void FUN_142307c80(ResourceEntry* entry, const ResourceEntryView* source)
{
    entry->id = *source->id;
    entry->handle = *source->handle;
}
}   // namespace f4m_142307c80

// @f4 0x142307ce0
namespace f4m_142307ce0 {
struct RefCounted
{
    uint8_t unknown000[8];
    int32_t refCount;
};

struct Holder
{
    RefCounted* object;
};

void FUN_14210ecb0(RefCounted* object);

Holder* FUN_142307ce0(Holder* holder, RefCounted* replacement)
{
    if (replacement != NULL)
        ++replacement->refCount;

    RefCounted* previous = holder->object;
    if (previous != NULL)
        FUN_14210ecb0(previous);

    holder->object = replacement;
    return holder;
}
}   // namespace f4m_142307ce0

// @f4 0x142307d30
namespace f4m_142307d30 {
// Reference-count aggregate; its two words are volatile in the game object.
struct SavedWords {
    volatile unsigned long long count;
    volatile unsigned long long stats;
};

namespace Scaleform {
namespace Render {
struct TextureGlyph;
}

template <typename T, int Stat>
class RefCountBase : public SavedWords {
public:
    RefCountBase& operator=(const RefCountBase& other);
};
}  // namespace Scaleform

// src: PC_PDB_2019 0x142307d30 Scaleform::RefCountBase<Scaleform::Render::TextureGlyph,2>::operator=
Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2>&
Scaleform::RefCountBase<Scaleform::Render::TextureGlyph, 2>::operator=(const RefCountBase& other)
{
    SavedWords saved;
    saved = *this;
    saved = *this;
    return *this;
}
}   // namespace f4m_142307d30

// @f4 0x142307d60
namespace f4m_142307d60 {
struct RefCountImpl
{
    volatile uint64_t field0;
    volatile uint64_t field8;
};

struct RefCountBaseStatImpl
{
    RefCountImpl base;
};

RefCountBaseStatImpl& FUN_142307d60(RefCountBaseStatImpl* self, const RefCountBaseStatImpl& other)
{
    RefCountImpl temp;
    temp.field0 = self->base.field0;
    temp.field8 = self->base.field8;
    return *self;
}
}   // namespace f4m_142307d60

// @f4 0x142307d80
namespace f4m_142307d80 {
struct Arg1;
struct Object;

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
};

void FUN_1421281b0(unsigned __int64);
void FUN_142128e20(unsigned __int64);

Object* FUN_142307d80(Object* apThis, Arg1* apArg1)
{
	if (!apArg1->u0)
	{
	unsigned __int64 v0 = apArg1->u8;
	if (v0)
	{
	FUN_1421281b0(v0);
	}
	}
	if (!apThis->u0)
	{
	unsigned __int64 v1 = apThis->u8;
	if (v1)
	{
	FUN_142128e20(v1);
	}
	}
	apThis->u0 = apArg1->u0;
	apThis->u8 = apArg1->u8;
	return apThis;
}
}   // namespace f4m_142307d80

// @f4 0x142307dd0
#pragma push_macro("SF_NOVTABLE")
namespace f4m_142307dd0 {
// Scaleform::Render::TextureGlyph vftable (no symbol-map name)
extern const void* const DAT_142eba348[];

#define SF_NOVTABLE __declspec(novtable)

namespace Scaleform
{
    typedef unsigned __int64 UPInt;

    class RefCountImplCore
    {
    public:
        RefCountImplCore() : RefCount(1) {}
        virtual ~RefCountImplCore();

        void operator=(const RefCountImplCore&) {}

        volatile int RefCount;
    };

    class SF_NOVTABLE RefCountImpl : public RefCountImplCore
    {
    public:
        RefCountImpl() {}
    };

    template <class Base, int StatType>
    class SF_NOVTABLE RefCountBaseStatImpl : public Base
    {
    public:
        RefCountBaseStatImpl() {}
    };

    template <class C, int StatType>
    class SF_NOVTABLE RefCountBase : public RefCountBaseStatImpl<RefCountImpl, StatType>
    {
    public:
        RefCountBase() {}
    };

    template <class C>
    class Ptr
    {
    public:
        Ptr() : pObject(0) {}
        ~Ptr() { if (pObject) pObject->Release(); }
        const Ptr& operator=(const Ptr& src)
        {
            if (src.pObject)
                src.pObject->AddRef();
            if (pObject)
                pObject->Release();
            pObject = src.pObject;
            return *this;
        }

        C* pObject;
    };

    template <class T, int SID>
    class AllocatorLH
    {
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        T* Data;
        UPInt Size;
        SizePolicy Policy;
    };

    template <class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
    };

    template <class T, class Allocator, class SizePolicy>
    class ArrayBase
    {
    public:
        UPInt GetSize() const { return Data.Size; }
        T& operator[](UPInt index) { return Data.Data[index]; }

        ArrayData<T, Allocator, SizePolicy> Data;
    };

    template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
    class ArrayLH : public ArrayBase<T, AllocatorLH<T, SID>, SizePolicy>
    {
    };

    namespace Render
    {
        class Image
        {
        public:
            virtual void vf00();
            virtual void AddRef();
            virtual void Release();
        };

        template <class T>
        class __declspec(align(16)) RectData
        {
        public:
            T x1, y1, x2, y2;
        };

        template <class T>
        class Rect : public RectData<T>
        {
        public:
            Rect(T v) { SetRect(v, v, v, v); }
            void SetRect(T l, T t, T r, T b) { this->x1 = l; this->y1 = t; this->x2 = r; this->y2 = b; }
            const Rect& operator=(const Rect& r) { this->SetRect(r.x1, r.y1, r.x2, r.y2); return *this; }
        };

        template <class T>
        class Point
        {
        public:
            Point() {}
            const Point& operator=(const Point& p) { SetPoint(p.x, p.y); return *this; }
            void SetPoint(T x0, T y0) { x = x0; y = y0; }

            T x, y;
        };

        // The game's TextureGlyph vftable (DAT_142eba348) has no symbol-map name, so the ctor stores it by hand.
        struct SF_NOVTABLE TextureGlyph : public RefCountBase<TextureGlyph, 2>
        {
        public:
            TextureGlyph() : UvBounds(0.0f), BindIndex(~0u) { *reinterpret_cast<const void* const**>(this) = DAT_142eba348; }

            Ptr<Image> pImage;
            Rect<float> UvBounds;
            Point<float> UvOrigin;
            unsigned BindIndex;
            TextureGlyph& operator=(const TextureGlyph& __that);
        };
    }

    // src: PC_PDB_2019 0x142307dd0
    Render::TextureGlyph& Render::TextureGlyph::operator=(const TextureGlyph& __that)
    {
        RefCountBase<TextureGlyph, 2>::operator=(__that);
        pImage = __that.pImage;
        UvBounds = __that.UvBounds;
        UvOrigin = __that.UvOrigin;
        BindIndex = __that.BindIndex;
        return *this;
    }
}
}   // namespace f4m_142307dd0
#pragma pop_macro("SF_NOVTABLE")
