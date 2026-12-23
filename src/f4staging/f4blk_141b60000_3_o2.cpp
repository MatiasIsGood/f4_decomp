// src/f4staging/f4blk_141b60000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include <windows.h>
#include "MemoryManager.h"
#include <string.h>
#include <stdlib.h>

// @f4 0x141b63040
namespace f4m_141b63040 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);
extern "C" void* DAT_142c17138;

struct Container_141b63040 {
    void* unk00;
    void** items;
};

struct Inner_141b63040 {
    void** handles;
    uint32_t count;
};

extern "C" void FUN_141b63040(Container_141b63040* self, uint32_t index)
{
    Inner_141b63040* inner = static_cast<Inner_141b63040*>(self->items[index]);
    if (inner != nullptr) {
        for (uint32_t i = 0; i < inner->count; ++i) {
            ResetEvent(inner->handles[i]);
        }
    }
}
}   // namespace f4m_141b63040

// @f4 0x141b63090
namespace f4m_141b63090 {
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObject(void* handle, uint32_t milliseconds);

struct FUN_141b63090_Inner {
    void** handles;
};

struct FUN_141b63090_Outer {
    uint64_t unk00;
    FUN_141b63090_Inner** items;
};

extern "C" bool FUN_141b63090(FUN_141b63090_Outer* self, uint32_t index, uint32_t handleIndex)
{
    FUN_141b63090_Inner* inner = self->items[index];
    if (inner != nullptr) {
        void* handle = inner->handles[handleIndex];
        return WaitForSingleObject(handle, 0) == 0;
    }
    return true;
}
}   // namespace f4m_141b63090

// @f4 0x141b63100
namespace f4m_141b63100 {
struct Object;
struct Object2;

struct Object
{
    int8_t pad0[0x8];
    void* __restrict m8; // +0x8
};

struct Object2
{
    void* __restrict m0; // +0x0
    unsigned int m8; // +0x8
};

extern Object* DAT_145a6bda0;
extern __declspec(thread) unsigned int DAT_146a8c9cc;
extern "C" __declspec(dllimport) void __stdcall ResetEvent(void*);

void FUN_141b63100()
{
    Object2* __restrict value7;
    auto t1 = (void**)DAT_145a6bda0->m8;
    value7 = (Object2*)(((t1))[(uint32_t)DAT_146a8c9cc]);
    if (0 != (((void**)DAT_145a6bda0->m8)[(unsigned int)DAT_146a8c9cc]))
    {
        auto t3 = (void**)DAT_145a6bda0->m8;
        Object2* sub;
        sub = (Object2*)(((t3))[(unsigned int)DAT_146a8c9cc]);
        for (uint32_t cur = 0; cur < sub->m8; ++cur)
        {
            auto t2 = (void**)sub->m0;
            ResetEvent((t2)[cur]);
        }
    }
}
}   // namespace f4m_141b63100

// @f4 0x141b63170
namespace f4m_141b63170 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
};

extern Object* DAT_145a6bda0;
extern __declspec(thread) int DAT_146a8c9cc;
extern "C" __declspec(dllimport) void __stdcall SetEvent(void*);

void FUN_141b63170(int auiStage)
{
    Object2* sub = (Object2*)(((void**)DAT_145a6bda0->m8)[(unsigned int)DAT_146a8c9cc]);
    SetEvent(((void**)sub->m0)[(unsigned int)auiStage]);
}
}   // namespace f4m_141b63170

// @f4 0x141b631c0
namespace f4m_141b631c0 {
extern uint64_t DAT_145a6bda0;

bool FUN_141b631c0(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = DAT_145a6bda0;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x8);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg1)) * 8));
    if (!(value3 == 0)) {
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        const uint32_t callResult1 = static_cast<uint32_t>(WaitForSingleObject(reinterpret_cast<void*>(value5), static_cast<DWORD>(0)));
        return callResult1 == 0;
    }
    return static_cast<bool>(1);
}
}   // namespace f4m_141b631c0

// @f4 0x141b63210
namespace f4m_141b63210 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Events_145a6bda0 {
    void** handles;  // 00
};

struct Pools_145a6bda0 {
    void* unk00;                // 00
    Events_145a6bda0** groups;  // 08
};

extern Pools_145a6bda0* DAT_145a6bda0;

// src: Windows import (WaitForSingleObject, INFINITE); waits for event j of group i of the global pool. Name unknown.
void FUN_141b63210(unsigned int group, unsigned int index)
{
    Events_145a6bda0* events = DAT_145a6bda0->groups[group];
    if (events) {
        WaitForSingleObject(events->handles[index], 0xffffffff);
    }
}
}   // namespace f4m_141b63210

// @f4 0x141b63250
namespace f4m_141b63250 {
extern __declspec(thread) unsigned int DAT_146a8c9cc;

// src: reasoned; stores the thread-local value. Name unknown.
void FUN_141b63250(unsigned int value)
{
    DAT_146a8c9cc = value;
}
}   // namespace f4m_141b63250

// @f4 0x141b63280
namespace f4m_141b63280 {
extern __declspec(thread) unsigned int DAT_146a8c9cc;

// src: reasoned; the thread-local value. Name unknown.
unsigned int FUN_141b63280()
{
    return DAT_146a8c9cc;
}
}   // namespace f4m_141b63280

// @f4 0x141b632b0
namespace f4m_141b632b0 {
void FUN_141b636e0(__int64, __int64);

void FUN_141b632b0(__int64 a0)
{
    __int64 v1001;
    {
      __int64 v_lh1;
      v1001 = (__int64)((__int64)&v_lh1);
    }
    FUN_141b636e0((__int64)((__int64)(a0)), (__int64)(v1001));
    return;
}
}   // namespace f4m_141b632b0

// @f4 0x141b632c0
namespace f4m_141b632c0 {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void* event);

// src: reasoned; a group of event handles
struct Group_141b632c0 {
    void** events;  // 00
};

struct Pool_141b632c0 {
    void* unk00;               // 00
    Group_141b632c0** groups;  // 08
};

// src: Windows import (SetEvent); signals event j of group i. Name unknown.
int FUN_141b632c0(const Pool_141b632c0* pool, unsigned int group, unsigned int index)
{
    return SetEvent(pool->groups[group]->events[index]);
}
}   // namespace f4m_141b632c0

// @f4 0x141b632f0
namespace f4m_141b632f0 {
// Does nothing (an empty override or callback).
void FUN_141b632f0()
{
}
}   // namespace f4m_141b632f0

// @f4 0x141b63300
namespace f4m_141b63300 {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* security, int manualReset, int initialState, const char* name);

struct Event_141b63300 {
    void* handle;  // 00
};

// src: Windows import (CreateEventA); creates an unnamed manual-reset event, initially clear. Name unknown.
void FUN_141b63300(Event_141b63300* event)
{
    event->handle = CreateEventA(0, 1, 0, 0);
}
}   // namespace f4m_141b63300

// @f4 0x141b63380
namespace f4m_141b63380 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b63a70(unsigned __int64);
void FUN_141b0f450(void*, void*);

void FUN_141b63380(void*, Arg1* apArg1)
{
	unsigned __int64 v0 = apArg1->u0;
	if (v0)
	{
	FUN_141b63a70(v0);
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	DAT_1438cc980.Deallocate((void*)v0, false);
	apArg1->u0 = 0;
	return;
	}
	apArg1->u0 = 0;
}
}   // namespace f4m_141b63380

// @f4 0x141b63400
namespace f4m_141b63400 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void FUN_141b0f450(void* manager, int* state);
void FUN_141b0f2e0(void* manager, void* memory, bool aligned);

struct Object_141b63400
{
};

void FUN_141b63a70(Object_141b63400* object);

void FUN_141b63400(Object_141b63400** slot)
{
    Object_141b63400* object = *slot;
    if (object)
    {
        FUN_141b63a70(object);
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, object, false);
        *slot = 0;
    }
    else
    {
        *slot = 0;
    }
}
}   // namespace f4m_141b63400

// @f4 0x141b634a0
namespace f4m_141b634a0 {
struct Object;
struct Arg1;

struct Object
{
	unsigned int u0;
};

struct Arg1
{
	unsigned __int64 u0;
};

extern unsigned int DAT_1438cce00;
extern MemoryManager DAT_1438cc980;
void FUN_141b0f450(void*, void*);
unsigned __int64 FUN_141b63910(unsigned __int64, unsigned int);

void FUN_141b634a0(Object* apThis, Arg1* apArg1)
{
	if (DAT_1438cce00 != 2)
	{
	FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	}
	unsigned __int64 r1 = (unsigned __int64)DAT_1438cc980.Allocate(0x10, 0, false);
	if (r1)
	{
	unsigned __int64 r2 = FUN_141b63910(r1, apThis->u0);
	apArg1->u0 = r2;
	return;
	}
	apArg1->u0 = 0;
}
}   // namespace f4m_141b634a0

// @f4 0x141b63520
namespace f4m_141b63520 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);

struct FUN_141b63520_Array {
    void** data;
    uint32_t size;
    uint32_t pad0c;
};

extern "C" void FUN_141b63520(void* self, FUN_141b63520_Array** arrayPtr)
{
    FUN_141b63520_Array* arr = *arrayPtr;
    if (arr == nullptr) {
        return;
    }
    for (uint32_t i = 0; i < arr->size; ++i) {
        ResetEvent(arr->data[i]);
    }
}
}   // namespace f4m_141b63520

// @f4 0x141b63570
namespace f4m_141b63570 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* event);

struct Events_141b63570 {
    void** handles;      // 00
    unsigned int count;  // 08
};

struct Owner_141b63570 {
    Events_141b63570* events;  // 00
};

// src: Windows import (ResetEvent); clears every event of the owned set. Name unknown.
void FUN_141b63570(const Owner_141b63570* owner)
{
    Events_141b63570* events = owner->events;
    if (events) {
        for (unsigned int i = 0; i < events->count; ++i) {
            ResetEvent(events->handles[i]);
        }
    }
}
}   // namespace f4m_141b63570

// @f4 0x141b636a0
namespace f4m_141b636a0 {
struct Container_141b636a0 {
    void** data;
    uint32_t size;
};

extern "C" void FUN_141b636a0(Container_141b636a0* self, void (*fn)(void*))
{
    uint32_t i = 0;
    if (self->size > 0) {
        do {
            fn(&self->data[i]);
            ++i;
        } while (i < self->size);
    }
}
}   // namespace f4m_141b636a0

// @f4 0x141b636e0
namespace f4m_141b636e0 {
extern "C" void* DAT_142c17508;
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" int DAT_1438cce00;
extern "C" int DAT_1438cc980;

struct Cls_141b636e0 {
    uint8_t unk00[8];
    void** data;
    uint32_t count;
};

struct Inner_141b636e0 {
    void** handles;
    uint32_t count;
};

extern "C" void FUN_141b636e0(Cls_141b636e0* self)
{
    uint32_t i = 0;
    if (self->count <= 0) {
        return;
    }
    do {
        void** slot = &self->data[i];
        Inner_141b636e0* inner = reinterpret_cast<Inner_141b636e0*>(*slot);
        if (inner != nullptr) {
            for (uint32_t j = 0; j < inner->count; ++j) {
                void* handle = inner->handles[j];
                reinterpret_cast<void(*)(void*)>(DAT_142c17508)(handle);
            }
            void** block = inner->handles;
            if (block != nullptr) {
                if (DAT_1438cce00 != 2) {
                    FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
                }
                FUN_141b0f2e0(&DAT_1438cc980, block, false);
                inner->handles = nullptr;
            }
            if (DAT_1438cce00 != 2) {
                FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
            }
            FUN_141b0f2e0(&DAT_1438cc980, inner, false);
        }
        *slot = nullptr;
        ++i;
    } while (i < self->count);
}
}   // namespace f4m_141b636e0

// @f4 0x141b63810
namespace f4m_141b63810 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* event);

struct EventGroup_141b63810
{
    void**   events; // 0x00
    uint32_t count;  // 0x08
};

struct Owner_141b63810
{
    void FUN_141b63810();

    uint64_t               unk00;
    EventGroup_141b63810** groups;     // 0x08
    uint32_t               groupCount; // 0x10
};

// Resets every event of every group.
void Owner_141b63810::FUN_141b63810()
{
    for (uint32_t i = 0; i < groupCount; ++i)
    {
        EventGroup_141b63810* group = groups[i];
        if (group)
        {
            for (uint32_t j = 0; j < group->count; ++j)
            {
                ResetEvent(group->events[j]);
            }
        }
    }
}
}   // namespace f4m_141b63810

// @f4 0x141b63880
namespace f4m_141b63880 {
extern "C" {
    void FUN_141b63b90(void* param1, uint32_t param2);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

TargetObject* FUN_141b63880(TargetObject* self, uint32_t unk_arg1) {
    self->unk_field_0 = 0;
    self->unk_field_1 = unk_arg1;
    FUN_141b63b90(self, unk_arg1);
    return self;
}
}   // namespace f4m_141b63880

// @f4 0x141b638b0
namespace f4m_141b638b0 {
extern "C" {
    void FUN_141b63c00(void* param1, uint32_t param2);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint32_t unk_field_2;
};

TargetObject* FUN_141b638b0(TargetObject* self, uint32_t unk_arg1) {
    self->unk_field_0 = 0;
    self->unk_field_1 = unk_arg1;
    FUN_141b63c00(self, unk_arg1);
    return self;
}
}   // namespace f4m_141b638b0

// @f4 0x141b63910
namespace f4m_141b63910 {
extern "C" void FUN_141b63c00(void* self);
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* attr, int manualReset, int initialState, const char* name);

struct Cls_141b63910 {
    void** data;
    uint32_t count;
};

extern "C" Cls_141b63910* FUN_141b63910(Cls_141b63910* self, uint32_t count)
{
    self->count = count;
    self->data = nullptr;
    FUN_141b63c00(self);
    if (self->count > 0) {
        uint32_t i = 0;
        do {
            void** slot = &self->data[i];
            *slot = CreateEventA(nullptr, 1, 0, nullptr);
            ++i;
        } while (i < self->count);
    }
    return self;
}
}   // namespace f4m_141b63910

// @f4 0x141b63980
namespace f4m_141b63980 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141b63980(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_141b63980

// @f4 0x141b639e0
namespace f4m_141b639e0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void FUN_141b0f450(MemoryManager* manager, int32_t* state);
void FUN_141b0f2e0(MemoryManager* manager, void* memory, bool aligned);

struct OwnedBuffer
{
    void* data;

    void FUN_141b639e0();
};

void OwnedBuffer::FUN_141b639e0()
{
    void* buffer = data;
    if (buffer)
    {
        if (DAT_1438cce00 != 2)
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        FUN_141b0f2e0(&DAT_1438cc980, buffer, false);
        data = 0;
    }
}
}   // namespace f4m_141b639e0

// @f4 0x141b63a70
namespace f4m_141b63a70 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void FUN_141b0f2e0(void* self, void* ptr, bool flag);
extern "C" void* DAT_142c17508;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_141b63a70 {
    void** data;
    uint32_t count;
};

extern "C" void FUN_141b63a70(Cls_141b63a70* self)
{
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* handle = self->data[i];
            reinterpret_cast<void(*)(void*)>(DAT_142c17508)(handle);
            ++i;
        } while (i < self->count);
    }
    void** block = self->data;
    if (block != nullptr) {
        if (DAT_1438cce00 != 2U) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(&DAT_1438cc980, block, false);
        self->data = nullptr;
    }
}
}   // namespace f4m_141b63a70

// @f4 0x141b63b30
namespace f4m_141b63b30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);
void FUN_141b63a70(void*, int);

void* FUN_141b63b30(void* apArg1, int apArg2)
{
    FUN_141b63a70(apArg1, apArg2);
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
}   // namespace f4m_141b63b30

// @f4 0x141b63b90
namespace f4m_141b63b90 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void FUN_141b0f450(void* manager, int* state);
void* FUN_141b0efd0(void* manager, size_t size, uint32_t alignment, bool aligned);

inline void* Allocate_141b63b90(size_t size)
{
    if (DAT_1438cce00 != 2)
        FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
    return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

struct PointerBlock_141b63b90
{
    void** data;        // 0x00
    uint32_t count;     // 0x08
};

// Allocates room for count pointers (null when count is 0).
void FUN_141b63b90(PointerBlock_141b63b90* block)
{
    if (block->count)
        block->data = (void**)Allocate_141b63b90(block->count * sizeof(void*));
    else
        block->data = 0;
}
}   // namespace f4m_141b63b90

// @f4 0x141b63c00
namespace f4m_141b63c00 {
extern "C" void FUN_141b0f450(void* a, void* b);
extern "C" void* FUN_141b0efd0(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_1401518d0_Struct
{
    void* data;
    uint32_t count;
};

extern "C" void FUN_141b63c00(FUN_1401518d0_Struct* self)
{
    uint32_t count = self->count;
    if (count != 0) {
        uint64_t size = static_cast<uint64_t>(count) << 3;
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
        }
        self->data = FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
    } else {
        self->data = nullptr;
    }
}
}   // namespace f4m_141b63c00

// @f4 0x141b63c90
namespace f4m_141b63c90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141b63c90(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_141b63c90

// @f4 0x141b63cf0
namespace f4m_141b63cf0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void FUN_141b0f2e0(void*, void*, int);
void FUN_141b0f450(void*, void*);

void FUN_141b63cf0(void* apArg1)
{
    void* obj = *(void**)apArg1;
    if (obj != nullptr)
    {
        if (DAT_1438cce00 != 2)
        {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, obj, 0);
        *(void**)apArg1 = nullptr;
    }
}
}   // namespace f4m_141b63cf0

// @f4 0x141b63d90
namespace f4m_141b63d90 {
extern "C" __declspec(dllimport) int __stdcall ResetEvent(void* handle);
extern "C" void* DAT_142c17138;

struct EventList_141b63d90 {
    void** data;
    uint32_t size;
};

extern "C" void FUN_141b63d90(EventList_141b63d90* self)
{
    for (uint32_t i = 0; i < self->size; ++i) {
        ResetEvent(self->data[i]);
    }
}
}   // namespace f4m_141b63d90

// @f4 0x141b63de0
namespace f4m_141b63de0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);

struct Events_141b63de0 {
    void** handles;  // 00
};

// src: Windows import (WaitForSingleObject with a zero timeout); true when event i is signalled. Name unknown.
bool FUN_141b63de0(const Events_141b63de0* events, unsigned int i)
{
    void* const& handle = events->handles[i];
    return WaitForSingleObject(handle, 0) == 0;
}
}   // namespace f4m_141b63de0

// @f4 0x141b63e30
#pragma push_macro("Assert")
#pragma push_macro("BL_CODES")
#pragma push_macro("BUSY_STATE")
#pragma push_macro("Buf_size")
#pragma push_macro("Bytef")
#pragma push_macro("CLEAR_HASH")
#pragma push_macro("COMMENT_STATE")
#pragma push_macro("Code")
#pragma push_macro("DEFLATE_H")
#pragma push_macro("DEF_MEM_LEVEL")
#pragma push_macro("DEF_WBITS")
#pragma push_macro("DYN_TREES")
#pragma push_macro("D_CODES")
#pragma push_macro("Dad")
#pragma push_macro("EQUAL")
#pragma push_macro("ERR_MSG")
#pragma push_macro("ERR_RETURN")
#pragma push_macro("EXTRA_STATE")
#pragma push_macro("FAR")
#pragma push_macro("FINISH_STATE")
#pragma push_macro("FLUSH_BLOCK")
#pragma push_macro("FLUSH_BLOCK_CALL")
#pragma push_macro("FLUSH_BLOCK_ONLY")
#pragma push_macro("FLUSH_BLOCK_ONLY_CALL")
#pragma push_macro("F_OPEN")
#pragma push_macro("Freq")
#pragma push_macro("GZIP")
#pragma push_macro("HAVE_MEMCPY")
#pragma push_macro("HCRC_STATE")
#pragma push_macro("HEAP_SIZE")
#pragma push_macro("INIT_STATE")
#pragma push_macro("INSERT_STRING")
#pragma push_macro("LENGTH_CODES")
#pragma push_macro("LITERALS")
#pragma push_macro("L_CODES")
#pragma push_macro("Len")
#pragma push_macro("MAXSEG_64K")
#pragma push_macro("MAX_BITS")
#pragma push_macro("MAX_DIST")
#pragma push_macro("MAX_MATCH")
#pragma push_macro("MAX_MEM_LEVEL")
#pragma push_macro("MAX_WBITS")
#pragma push_macro("MIN_LOOKAHEAD")
#pragma push_macro("MIN_MATCH")
#pragma push_macro("MSDOS")
#pragma push_macro("NAME_STATE")
#pragma push_macro("NIL")
#pragma push_macro("NO_DUMMY_DECL")
#pragma push_macro("NO_MEMCPY")
#pragma push_macro("OS2")
#pragma push_macro("OS_CODE")
#pragma push_macro("PRESET_DICT")
#pragma push_macro("RANK")
#pragma push_macro("SEEK_CUR")
#pragma push_macro("SEEK_END")
#pragma push_macro("SEEK_SET")
#pragma push_macro("SMALL_MEDIUM")
#pragma push_macro("STATIC_TREES")
#pragma push_macro("STDC")
#pragma push_macro("STDC99")
#pragma push_macro("STORED_BLOCK")
#pragma push_macro("SYS16BIT")
#pragma push_macro("TOO_FAR")
#pragma push_macro("TRY_FREE")
#pragma push_macro("Trace")
#pragma push_macro("Tracec")
#pragma push_macro("Tracecv")
#pragma push_macro("Tracev")
#pragma push_macro("Tracevv")
#pragma push_macro("UNALIGNED_OK")
#pragma push_macro("UPDATE_HASH")
#pragma push_macro("WIN32")
#pragma push_macro("WINDOWS")
#pragma push_macro("WIN_INIT")
#pragma push_macro("ZALLOC")
#pragma push_macro("ZCONF_H")
#pragma push_macro("ZEXPORT")
#pragma push_macro("ZEXPORTVA")
#pragma push_macro("ZEXTERN")
#pragma push_macro("ZFREE")
#pragma push_macro("ZLIB_H")
#pragma push_macro("ZLIB_INTERNAL")
#pragma push_macro("ZLIB_VERNUM")
#pragma push_macro("ZLIB_VERSION")
#pragma push_macro("ZLIB_VER_MAJOR")
#pragma push_macro("ZLIB_VER_MINOR")
#pragma push_macro("ZLIB_VER_REVISION")
#pragma push_macro("ZLIB_VER_SUBREVISION")
#pragma push_macro("ZSWAP32")
#pragma push_macro("ZUTIL_H")
#pragma push_macro("Z_ARG")
#pragma push_macro("Z_ASCII")
#pragma push_macro("Z_BEST_COMPRESSION")
#pragma push_macro("Z_BEST_SPEED")
#pragma push_macro("Z_BINARY")
#pragma push_macro("Z_BLOCK")
#pragma push_macro("Z_BUF_ERROR")
#pragma push_macro("Z_DATA_ERROR")
#pragma push_macro("Z_DEFAULT_COMPRESSION")
#pragma push_macro("Z_DEFAULT_STRATEGY")
#pragma push_macro("Z_DEFLATED")
#pragma push_macro("Z_ERRNO")
#pragma push_macro("Z_FILTERED")
#pragma push_macro("Z_FINISH")
#pragma push_macro("Z_FIXED")
#pragma push_macro("Z_FULL_FLUSH")
#pragma push_macro("Z_HAVE_STDARG_H")
#pragma push_macro("Z_HAVE_UNISTD_H")
#pragma push_macro("Z_HUFFMAN_ONLY")
#pragma push_macro("Z_LARGE64")
#pragma push_macro("Z_LFS64")
#pragma push_macro("Z_MEM_ERROR")
#pragma push_macro("Z_NEED_DICT")
#pragma push_macro("Z_NO_COMPRESSION")
#pragma push_macro("Z_NO_FLUSH")
#pragma push_macro("Z_NULL")
#pragma push_macro("Z_OK")
#pragma push_macro("Z_PARTIAL_FLUSH")
#pragma push_macro("Z_RLE")
#pragma push_macro("Z_STREAM_END")
#pragma push_macro("Z_STREAM_ERROR")
#pragma push_macro("Z_SYNC_FLUSH")
#pragma push_macro("Z_TEXT")
#pragma push_macro("Z_TREES")
#pragma push_macro("Z_U4")
#pragma push_macro("Z_UNKNOWN")
#pragma push_macro("Z_VERSION_ERROR")
#pragma push_macro("Z_WANT64")
#pragma push_macro("_PTRDIFF_T_DEFINED")
#pragma push_macro("_tr_tally_dist")
#pragma push_macro("_tr_tally_lit")
#pragma push_macro("adler32_combine")
#pragma push_macro("check_match")
#pragma push_macro("const")
#pragma push_macro("crc32_combine")
#pragma push_macro("d_code")
#pragma push_macro("deflateInit")
#pragma push_macro("deflateInit2")
#pragma push_macro("fdopen")
#pragma push_macro("gzgetc")
#pragma push_macro("gzoffset")
#pragma push_macro("gzopen")
#pragma push_macro("gzseek")
#pragma push_macro("gztell")
#pragma push_macro("inflateBackInit")
#pragma push_macro("inflateInit")
#pragma push_macro("inflateInit2")
#pragma push_macro("local")
#pragma push_macro("max_insert_length")
#pragma push_macro("put_byte")
#pragma push_macro("z_adler32_combine")
#pragma push_macro("z_const")
#pragma push_macro("z_crc32_combine")
#pragma push_macro("z_gzgetc")
#pragma push_macro("z_gzoffset")
#pragma push_macro("z_gzopen")
#pragma push_macro("z_gzseek")
#pragma push_macro("z_gztell")
#pragma push_macro("z_off64_t")
#pragma push_macro("z_off_t")
#pragma push_macro("zlib_version")
#pragma push_macro("zmemcmp")
#pragma push_macro("zmemcpy")
#pragma push_macro("zmemzero")
namespace f4m_141b63e30 {
// deflate_stored  // src: zlib 1.2.7 deflate.c (version string "1.2.7" in the executable)
 

#ifndef DEFLATE_H
#define DEFLATE_H

#ifndef ZUTIL_H
#define ZUTIL_H

#ifdef HAVE_HIDDEN
#  define ZLIB_INTERNAL __attribute__((visibility ("hidden")))
#else
#  define ZLIB_INTERNAL
#endif

#ifndef ZLIB_H
#define ZLIB_H

#ifndef ZCONF_H
#define ZCONF_H

#if defined(__MSDOS__) && !defined(MSDOS)
#  define MSDOS
#endif
#if (defined(OS_2) || defined(__OS2__)) && !defined(OS2)
#  define OS2
#endif
#if defined(_WINDOWS) && !defined(WINDOWS)
#  define WINDOWS
#endif
#if defined(_WIN32) || defined(_WIN32_WCE) || defined(__WIN32__)
#  ifndef WIN32
#    define WIN32
#  endif
#endif
#if (defined(MSDOS) || defined(OS2) || defined(WINDOWS)) && !defined(WIN32)
#  if !defined(__GNUC__) && !defined(__FLAT__) && !defined(__386__)
#    ifndef SYS16BIT
#      define SYS16BIT
#    endif
#  endif
#endif

#ifdef SYS16BIT
#  define MAXSEG_64K
#endif
#ifdef MSDOS
#  define UNALIGNED_OK
#endif

#ifdef __STDC_VERSION__
#  ifndef STDC
#    define STDC
#  endif
#  if __STDC_VERSION__ >= 199901L
#    ifndef STDC99
#      define STDC99
#    endif
#  endif
#endif
#if !defined(STDC) && (defined(__STDC__) || defined(__cplusplus))
#  define STDC
#endif
#if !defined(STDC) && (defined(__GNUC__) || defined(__BORLANDC__))
#  define STDC
#endif
#if !defined(STDC) && (defined(MSDOS) || defined(WINDOWS) || defined(WIN32))
#  define STDC
#endif
#if !defined(STDC) && (defined(OS2) || defined(__HOS_AIX__))
#  define STDC
#endif

#if defined(__OS400__) && !defined(STDC)     
#  define STDC
#endif

#ifndef STDC
#  ifndef const  
#    define const        
#  endif
#endif

#if defined(ZLIB_CONST) && !defined(z_const)
#  define z_const const
#else
#  define z_const
#endif

#if defined(__MWERKS__)||defined(applec)||defined(THINK_C)||defined(__SC__)
#  define NO_DUMMY_DECL
#endif

#ifndef MAX_MEM_LEVEL
#  ifdef MAXSEG_64K
#    define MAX_MEM_LEVEL 8
#  else
#    define MAX_MEM_LEVEL 9
#  endif
#endif

#ifndef MAX_WBITS
#  define MAX_WBITS   15  
#endif

#ifndef OF  
#  ifdef STDC

#  else

#  endif
#endif

#ifndef Z_ARG  
#  if defined(STDC) || defined(Z_HAVE_STDARG_H)
#    define Z_ARG(args)  args
#  else
#    define Z_ARG(args)  ()
#  endif
#endif

#ifdef SYS16BIT
#  if defined(M_I86SM) || defined(M_I86MM)
      
#    define SMALL_MEDIUM
#    ifdef _MSC_VER
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#  if (defined(__SMALL__) || defined(__MEDIUM__))
      
#    define SMALL_MEDIUM
#    ifdef __BORLANDC__
#      define FAR _far
#    else
#      define FAR far
#    endif
#  endif
#endif

#if defined(WINDOWS) || defined(WIN32)
    
#  ifdef ZLIB_DLL
#    if defined(WIN32) && (!defined(__BORLANDC__) || (__BORLANDC__ >= 0x500))
#      ifdef ZLIB_INTERNAL
#        define ZEXTERN extern __declspec(dllexport)
#      else
#        define ZEXTERN extern __declspec(dllimport)
#      endif
#    endif
#  endif   
    
#  ifdef ZLIB_WINAPI
#    ifdef FAR
#      undef FAR
#    endif

#    define ZEXPORT WINAPI
#    ifdef WIN32
#      define ZEXPORTVA WINAPIV
#    else
#      define ZEXPORTVA FAR CDECL
#    endif
#  endif
#endif

#if defined (__BEOS__)
#  ifdef ZLIB_DLL
#    ifdef ZLIB_INTERNAL
#      define ZEXPORT   __declspec(dllexport)
#      define ZEXPORTVA __declspec(dllexport)
#    else
#      define ZEXPORT   __declspec(dllimport)
#      define ZEXPORTVA __declspec(dllimport)
#    endif
#  endif
#endif

#ifndef ZEXTERN
#  define ZEXTERN extern
#endif
#ifndef ZEXPORT
#  define ZEXPORT
#endif
#ifndef ZEXPORTVA
#  define ZEXPORTVA
#endif

#ifndef FAR
#  define FAR
#endif

#if !defined(__MACTYPES__)
typedef unsigned char  Byte;   
#endif
typedef unsigned int   uInt;   
typedef unsigned long  uLong;  

#ifdef SMALL_MEDIUM
    
#  define Bytef Byte FAR
#else
   typedef Byte  FAR Bytef;
#endif
typedef char  FAR charf;
typedef int   FAR intf;
typedef uInt  FAR uIntf;
typedef uLong FAR uLongf;

#ifdef STDC
   typedef void const *voidpc;
   typedef void FAR   *voidpf;
   typedef void       *voidp;
#else
   typedef Byte const *voidpc;
   typedef Byte FAR   *voidpf;
   typedef Byte       *voidp;
#endif

#if !defined(Z_U4) && !defined(Z_SOLO) && defined(STDC)
#  if (UINT_MAX == 0xffffffffUL)
#    define Z_U4 unsigned
#  else
#    if (ULONG_MAX == 0xffffffffUL)
#      define Z_U4 unsigned long
#    else
#      if (USHRT_MAX == 0xffffffffUL)
#        define Z_U4 unsigned short
#      endif
#    endif
#  endif
#endif

#ifdef Z_U4
   typedef Z_U4 z_crc_t;
#else
   typedef unsigned long z_crc_t;
#endif

#ifdef HAVE_UNISTD_H     
#  define Z_HAVE_UNISTD_H
#endif

#ifdef HAVE_STDARG_H     
#  define Z_HAVE_STDARG_H
#endif

#ifdef STDC
#endif

#ifdef _WIN32
#endif

#if defined(LARGEFILE64_SOURCE) && -_LARGEFILE64_SOURCE - -1 == 1
#  undef _LARGEFILE64_SOURCE
#endif

#if defined(__WATCOMC__) && !defined(Z_HAVE_UNISTD_H)
#  define Z_HAVE_UNISTD_H
#endif
#  if defined(Z_HAVE_UNISTD_H) || defined(LARGEFILE64_SOURCE)
#    ifdef VMS
#    endif
#    ifndef z_off_t
#      define z_off_t off_t
#    endif
#  endif

#if defined(_LFS64_LARGEFILE) && _LFS64_LARGEFILE-0
#  define Z_LFS64
#endif

#if defined(_LARGEFILE64_SOURCE) && defined(Z_LFS64)
#  define Z_LARGE64
#endif

#if defined(_FILE_OFFSET_BITS) && _FILE_OFFSET_BITS-0 == 64 && defined(Z_LFS64)
#  define Z_WANT64
#endif

#if !defined(SEEK_SET) && !defined(Z_SOLO)
#  define SEEK_SET        0        
#  define SEEK_CUR        1        
#  define SEEK_END        2        
#endif

#ifndef z_off_t
#  define z_off_t long
#endif

#if !defined(_WIN32) && defined(Z_LARGE64)
#  define z_off64_t off64_t
#else
#  if defined(_WIN32) && !defined(__GNUC__) && !defined(Z_SOLO)
#    define z_off64_t __int64
#  else
#    define z_off64_t z_off_t
#  endif
#endif

#if defined(__MVS__)
#endif

#endif  

#ifdef __cplusplus
extern "C" {
#endif

#define ZLIB_VERSION "1.2.7"
#define ZLIB_VERNUM 0x1270
#define ZLIB_VER_MAJOR 1
#define ZLIB_VER_MINOR 2
#define ZLIB_VER_REVISION 7
#define ZLIB_VER_SUBREVISION 0

typedef voidpf (*alloc_func) (voidpf opaque, uInt items, uInt size);
typedef void   (*free_func)  (voidpf opaque, voidpf address);

struct internal_state;

typedef struct z_stream_s {
    z_const Bytef *next_in;      
    uInt     avail_in;   
    uLong    total_in;   

    Bytef    *next_out;  
    uInt     avail_out;  
    uLong    total_out;  

    z_const char *msg;   
    struct internal_state FAR *state;  

    alloc_func zalloc;   
    free_func  zfree;    
    voidpf     opaque;   

    int     data_type;   
    uLong   adler;       
    uLong   reserved;    
} z_stream;

typedef z_stream FAR *z_streamp;

typedef struct gz_header_s {
    int     text;        
    uLong   time;        
    int     xflags;      
    int     os;          
    Bytef   *extra;      
    uInt    extra_len;   
    uInt    extra_max;   
    Bytef   *name;       
    uInt    name_max;    
    Bytef   *comment;    
    uInt    comm_max;    
    int     hcrc;        
    int     done;        
} gz_header;

typedef gz_header FAR *gz_headerp;

#define Z_NO_FLUSH      0
#define Z_PARTIAL_FLUSH 1
#define Z_SYNC_FLUSH    2
#define Z_FULL_FLUSH    3
#define Z_FINISH        4
#define Z_BLOCK         5
#define Z_TREES         6

#define Z_OK            0
#define Z_STREAM_END    1
#define Z_NEED_DICT     2
#define Z_ERRNO        (-1)
#define Z_STREAM_ERROR (-2)
#define Z_DATA_ERROR   (-3)
#define Z_MEM_ERROR    (-4)
#define Z_BUF_ERROR    (-5)
#define Z_VERSION_ERROR (-6)

#define Z_NO_COMPRESSION         0
#define Z_BEST_SPEED             1
#define Z_BEST_COMPRESSION       9
#define Z_DEFAULT_COMPRESSION  (-1)

#define Z_FILTERED            1
#define Z_HUFFMAN_ONLY        2
#define Z_RLE                 3
#define Z_FIXED               4
#define Z_DEFAULT_STRATEGY    0

#define Z_BINARY   0
#define Z_TEXT     1
#define Z_ASCII    Z_TEXT    
#define Z_UNKNOWN  2

#define Z_DEFLATED   8

#define Z_NULL  0   

#define zlib_version zlibVersion()

ZEXTERN const char * ZEXPORT zlibVersion (void);

ZEXTERN int ZEXPORT deflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT deflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT inflate (z_streamp strm, int flush);

ZEXTERN int ZEXPORT inflateEnd (z_streamp strm);

ZEXTERN int ZEXPORT deflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT deflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT deflateReset (z_streamp strm);

ZEXTERN int ZEXPORT deflateParams (z_streamp strm,
                                      int level,
                                      int strategy);

ZEXTERN int ZEXPORT deflateTune (z_streamp strm,
                                    int good_length,
                                    int max_lazy,
                                    int nice_length,
                                    int max_chain);

ZEXTERN uLong ZEXPORT deflateBound (z_streamp strm,
                                       uLong sourceLen);

ZEXTERN int ZEXPORT deflatePending (z_streamp strm,
                                       unsigned *pending,
                                       int *bits);

ZEXTERN int ZEXPORT deflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN int ZEXPORT deflateSetHeader (z_streamp strm,
                                         gz_headerp head);

ZEXTERN int ZEXPORT inflateSetDictionary (z_streamp strm,
                                             const Bytef *dictionary,
                                             uInt  dictLength);

ZEXTERN int ZEXPORT inflateSync (z_streamp strm);

ZEXTERN int ZEXPORT inflateCopy (z_streamp dest,
                                    z_streamp source);

ZEXTERN int ZEXPORT inflateReset (z_streamp strm);

ZEXTERN int ZEXPORT inflateReset2 (z_streamp strm,
                                      int windowBits);

ZEXTERN int ZEXPORT inflatePrime (z_streamp strm,
                                     int bits,
                                     int value);

ZEXTERN long ZEXPORT inflateMark (z_streamp strm);

ZEXTERN int ZEXPORT inflateGetHeader (z_streamp strm,
                                         gz_headerp head);

typedef unsigned (*in_func) (void FAR *, unsigned char FAR * FAR *);
typedef int (*out_func) (void FAR *, unsigned char FAR *, unsigned);

ZEXTERN int ZEXPORT inflateBack (z_streamp strm,
                                    in_func in, void FAR *in_desc,
                                    out_func out, void FAR *out_desc);

ZEXTERN int ZEXPORT inflateBackEnd (z_streamp strm);

ZEXTERN uLong ZEXPORT zlibCompileFlags (void);

ZEXTERN int ZEXPORT compress (Bytef *dest,   uLongf *destLen,
                                 const Bytef *source, uLong sourceLen);

ZEXTERN int ZEXPORT compress2 (Bytef *dest,   uLongf *destLen,
                                  const Bytef *source, uLong sourceLen,
                                  int level);

ZEXTERN uLong ZEXPORT compressBound (uLong sourceLen);

ZEXTERN int ZEXPORT uncompress (Bytef *dest,   uLongf *destLen,
                                   const Bytef *source, uLong sourceLen);

typedef struct gzFile_s *gzFile;     

ZEXTERN gzFile ZEXPORT gzdopen (int fd, const char *mode);

ZEXTERN int ZEXPORT gzbuffer (gzFile file, unsigned size);

ZEXTERN int ZEXPORT gzsetparams (gzFile file, int level, int strategy);

ZEXTERN int ZEXPORT gzread (gzFile file, voidp buf, unsigned len);

ZEXTERN int ZEXPORT gzwrite (gzFile file,
                                voidpc buf, unsigned len);

ZEXTERN int ZEXPORTVA gzprintf Z_ARG((gzFile file, const char *format, ...));

ZEXTERN int ZEXPORT gzputs (gzFile file, const char *s);

ZEXTERN char * ZEXPORT gzgets (gzFile file, char *buf, int len);

ZEXTERN int ZEXPORT gzputc (gzFile file, int c);

ZEXTERN int ZEXPORT gzgetc (gzFile file);

ZEXTERN int ZEXPORT gzungetc (int c, gzFile file);

ZEXTERN int ZEXPORT gzflush (gzFile file, int flush);

ZEXTERN int ZEXPORT    gzrewind (gzFile file);

ZEXTERN int ZEXPORT gzeof (gzFile file);

ZEXTERN int ZEXPORT gzdirect (gzFile file);

ZEXTERN int ZEXPORT    gzclose (gzFile file);

ZEXTERN int ZEXPORT gzclose_r (gzFile file);
ZEXTERN int ZEXPORT gzclose_w (gzFile file);

ZEXTERN const char * ZEXPORT gzerror (gzFile file, int *errnum);

ZEXTERN void ZEXPORT gzclearerr (gzFile file);

ZEXTERN uLong ZEXPORT adler32 (uLong adler, const Bytef *buf, uInt len);

ZEXTERN uLong ZEXPORT crc32   (uLong crc, const Bytef *buf, uInt len);

ZEXTERN int ZEXPORT deflateInit_ (z_streamp strm, int level,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateInit_ (z_streamp strm,
                                     const char *version, int stream_size);
ZEXTERN int ZEXPORT deflateInit2_ (z_streamp strm, int  level, int  method,
                                      int windowBits, int memLevel,
                                      int strategy, const char *version,
                                      int stream_size);
ZEXTERN int ZEXPORT inflateInit2_ (z_streamp strm, int  windowBits,
                                      const char *version, int stream_size);
ZEXTERN int ZEXPORT inflateBackInit_ (z_streamp strm, int windowBits,
                                         unsigned char FAR *window,
                                         const char *version,
                                         int stream_size);
#define deflateInit(strm, level) deflateInit_((strm), (level), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit(strm) inflateInit_((strm), ZLIB_VERSION, (int)sizeof(z_stream))
#define deflateInit2(strm, level, method, windowBits, memLevel, strategy) deflateInit2_((strm),(level),(method),(windowBits),(memLevel), (strategy), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateInit2(strm, windowBits) inflateInit2_((strm), (windowBits), ZLIB_VERSION, (int)sizeof(z_stream))
#define inflateBackInit(strm, windowBits, window) inflateBackInit_((strm), (windowBits), (window), ZLIB_VERSION, (int)sizeof(z_stream))

struct gzFile_s {
    unsigned have;
    unsigned char *next;
    z_off64_t pos;
};
ZEXTERN int ZEXPORT gzgetc_ (gzFile file);   
#ifdef Z_PREFIX_SET
#  undef z_gzgetc
#  define z_gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#else
#  define gzgetc(g) ((g)->have ? ((g)->have--, (g)->pos++, *((g)->next)++) : gzgetc(g))
#endif

#ifdef Z_LARGE64
   ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
   ZEXTERN z_off64_t ZEXPORT gzseek64 (gzFile, z_off64_t, int);
   ZEXTERN z_off64_t ZEXPORT gztell64 (gzFile);
   ZEXTERN z_off64_t ZEXPORT gzoffset64 (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off64_t);
   ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off64_t);
#endif

#if !defined(ZLIB_INTERNAL) && defined(Z_WANT64)
#  ifdef Z_PREFIX_SET
#    define z_gzopen z_gzopen64
#    define z_gzseek z_gzseek64
#    define z_gztell z_gztell64
#    define z_gzoffset z_gzoffset64
#    define z_adler32_combine z_adler32_combine64
#    define z_crc32_combine z_crc32_combine64
#  else
#    define gzopen gzopen64
#    define gzseek gzseek64
#    define gztell gztell64
#    define gzoffset gzoffset64
#    define adler32_combine adler32_combine64
#    define crc32_combine crc32_combine64
#  endif
#  ifndef Z_LARGE64
     ZEXTERN gzFile ZEXPORT gzopen64 (const char *, const char *);
     ZEXTERN z_off_t ZEXPORT gzseek64 (gzFile, z_off_t, int);
     ZEXTERN z_off_t ZEXPORT gztell64 (gzFile);
     ZEXTERN z_off_t ZEXPORT gzoffset64 (gzFile);
     ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
     ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#  endif
#else
   ZEXTERN gzFile ZEXPORT gzopen (const char *, const char *);
   ZEXTERN z_off_t ZEXPORT gzseek (gzFile, z_off_t, int);
   ZEXTERN z_off_t ZEXPORT gztell (gzFile);
   ZEXTERN z_off_t ZEXPORT gzoffset (gzFile);
   ZEXTERN uLong ZEXPORT adler32_combine (uLong, uLong, z_off_t);
   ZEXTERN uLong ZEXPORT crc32_combine (uLong, uLong, z_off_t);
#endif

#if !defined(ZUTIL_H) && !defined(NO_DUMMY_DECL)
    struct internal_state {int dummy;};
#endif

ZEXTERN const char   * ZEXPORT zError           (int);
ZEXTERN int            ZEXPORT inflateSyncPoint (z_streamp);
ZEXTERN const z_crc_t FAR * ZEXPORT get_crc_table    (void);
ZEXTERN int            ZEXPORT inflateUndermine (z_streamp, int);
ZEXTERN int            ZEXPORT inflateResetKeep (z_streamp);
ZEXTERN int            ZEXPORT deflateResetKeep (z_streamp);
#if defined(_WIN32) && !defined(Z_SOLO)
ZEXTERN gzFile         ZEXPORT gzopen_w (const wchar_t *path,
                                            const char *mode);
#endif

#ifdef __cplusplus
}
#endif

#endif  

#if defined(STDC) && !defined(Z_SOLO)
#  if !(defined(_WIN32_WCE) && defined(_MSC_VER))
#  endif
#endif

#ifndef local
#  define local static
#endif

typedef unsigned char  uch;
typedef uch FAR uchf;
typedef unsigned short ush;
typedef ush FAR ushf;
typedef unsigned long  ulg;

extern const char * const DAT_142e12650[10];  

#define ERR_MSG(err) DAT_142e12650[Z_NEED_DICT-(err)]

#define ERR_RETURN(strm,err) return (strm->msg = (char*)ERR_MSG(err), (err))

#ifndef DEF_WBITS
#  define DEF_WBITS MAX_WBITS
#endif

#if MAX_MEM_LEVEL >= 8
#  define DEF_MEM_LEVEL 8
#else
#  define DEF_MEM_LEVEL  MAX_MEM_LEVEL
#endif

#define STORED_BLOCK 0
#define STATIC_TREES 1
#define DYN_TREES    2

#define MIN_MATCH  3
#define MAX_MATCH  258

#define PRESET_DICT 0x20  

#if defined(MSDOS) || (defined(WINDOWS) && !defined(WIN32))
#  define OS_CODE  0x00
#    if defined(__TURBOC__) || defined(__BORLANDC__)
#      if (__STDC__ == 1) && (defined(__LARGE__) || defined(__COMPACT__))
          
         void _Cdecl farfree( void *block );
         void *_Cdecl farmalloc( unsigned long nbytes );
#      else
#      endif
#    else  
#    endif
#endif

#ifdef AMIGA
#  define OS_CODE  0x01
#endif

#if defined(VAXC) || defined(VMS)
#  define OS_CODE  0x02
#  define F_OPEN(name, mode) fopen((name), (mode), "mbc=60", "ctx=stm", "rfm=fix", "mrs=512")
#endif

#if defined(ATARI) || defined(atarist)
#  define OS_CODE  0x05
#endif

#ifdef OS2
#  define OS_CODE  0x06
#  if defined(M_I86) && !defined(Z_SOLO)
#  endif
#endif

#if defined(MACOS) || defined(TARGET_OS_MAC)
#  define OS_CODE  0x07
#    if defined(__MWERKS__) && __dest_os != __be_os && __dest_os != __win32_os
#    else
#      ifndef fdopen
#        define fdopen(fd,mode) NULL  
#      endif
#    endif
#endif

#ifdef TOPS20
#  define OS_CODE  0x0a
#endif

#ifdef WIN32
#  ifndef __CYGWIN__   
#    define OS_CODE  0x0b
#  endif
#endif

#ifdef __50SERIES  
#  define OS_CODE  0x0f
#endif

#if defined(_BEOS_) || defined(RISCOS)
#  define fdopen(fd,mode) NULL  
#endif

#if (defined(_MSC_VER) && (_MSC_VER > 600)) && !defined __INTERIX
#  if defined(_WIN32_WCE)
#    define fdopen(fd,mode) NULL  
#    ifndef _PTRDIFF_T_DEFINED
       typedef int ptrdiff_t;
#      define _PTRDIFF_T_DEFINED
#    endif
#  else
#    define fdopen(fd,type)  _fdopen(fd,type)
#  endif
#endif

#if defined(__BORLANDC__) && !defined(MSDOS)
#endif

#if !defined(_WIN32) && (!defined(_LARGEFILE64_SOURCE) || _LFS64_LARGEFILE-0 == 0)
    ZEXTERN uLong ZEXPORT adler32_combine64 (uLong, uLong, z_off_t);
    ZEXTERN uLong ZEXPORT crc32_combine64 (uLong, uLong, z_off_t);
#endif

#ifndef OS_CODE
#  define OS_CODE  0x03   
#endif

#ifndef F_OPEN
#  define F_OPEN(name, mode) fopen((name), (mode))
#endif

#if defined(pyr) || defined(Z_SOLO)
#  define NO_MEMCPY
#endif
#if defined(SMALL_MEDIUM) && !defined(_MSC_VER) && !defined(__SC__)
  
#  define NO_MEMCPY
#endif
#if defined(STDC) && !defined(HAVE_MEMCPY) && !defined(NO_MEMCPY)
#  define HAVE_MEMCPY
#endif
#ifdef HAVE_MEMCPY
#  ifdef SMALL_MEDIUM  
#    define zmemcpy _fmemcpy
#    define zmemcmp _fmemcmp
#    define zmemzero(dest, len) _fmemset(dest, 0, len)
#  else
#    define zmemcpy memcpy
#    define zmemcmp memcmp
#    define zmemzero(dest, len) memset(dest, 0, len)
#  endif
#else
   void ZLIB_INTERNAL zmemcpy (Bytef* dest, const Bytef* source, uInt len);
   int ZLIB_INTERNAL zmemcmp (const Bytef* s1, const Bytef* s2, uInt len);
   void ZLIB_INTERNAL zmemzero (Bytef* dest, uInt len);
#endif

#  define Assert(cond,msg)
#  define Trace(x)
#  define Tracev(x)
#  define Tracevv(x)
#  define Tracec(c,x)
#  define Tracecv(c,x)

   voidpf ZLIB_INTERNAL zcalloc (voidpf opaque, unsigned items,
                                    unsigned size);
   void ZLIB_INTERNAL zcfree  (voidpf opaque, voidpf ptr);

#define ZALLOC(strm, items, size) (*((strm)->zalloc))((strm)->opaque, (items), (size))
#define ZFREE(strm, addr)  (*((strm)->zfree))((strm)->opaque, (voidpf)(addr))
#define TRY_FREE(s, p) {if (p) ZFREE(s, p);}

#define ZSWAP32(q) ((((q) >> 24) & 0xff) + (((q) >> 8) & 0xff00) + (((q) & 0xff00) << 8) + (((q) & 0xff) << 24))

#endif  

#  define GZIP

#define LENGTH_CODES 29

#define LITERALS  256

#define L_CODES (LITERALS+1+LENGTH_CODES)

#define D_CODES   30

#define BL_CODES  19

#define HEAP_SIZE (2*L_CODES+1)

#define MAX_BITS 15

#define Buf_size 16

#define INIT_STATE    42
#define EXTRA_STATE   69
#define NAME_STATE    73
#define COMMENT_STATE 91
#define HCRC_STATE   103
#define BUSY_STATE   113
#define FINISH_STATE 666

typedef struct ct_data_s {
    union {
        ush  freq;        
        ush  code;        
    } fc;
    union {
        ush  dad;         
        ush  len;         
    } dl;
} FAR ct_data;

#define Freq fc.freq
#define Code fc.code
#define Dad  dl.dad
#define Len  dl.len

typedef struct static_tree_desc_s  static_tree_desc;

typedef struct tree_desc_s {
    ct_data *dyn_tree;            
    int     max_code;             
    static_tree_desc *stat_desc;  
} FAR tree_desc;

typedef ush Pos;
typedef Pos FAR Posf;
typedef unsigned IPos;

typedef struct internal_state {
    z_streamp strm;       
    int   status;         
    Bytef *pending_buf;   
    ulg   pending_buf_size;  
    Bytef *pending_out;   
    uInt   pending;       
    int   wrap;           
    gz_headerp  gzhead;   
    uInt   gzindex;       
    Byte  method;         
    int   last_flush;     

    uInt  w_size;         
    uInt  w_bits;         
    uInt  w_mask;         

    Bytef *window;

    ulg window_size;

    Posf *prev;

    Posf *head;  

    uInt  ins_h;           
    uInt  hash_size;       
    uInt  hash_bits;       
    uInt  hash_mask;       

    uInt  hash_shift;

    long block_start;

    uInt match_length;            
    IPos prev_match;              
    int match_available;          
    uInt strstart;                
    uInt match_start;             
    uInt lookahead;               

    uInt prev_length;

    uInt max_chain_length;

    uInt max_lazy_match;
     
#   define max_insert_length  max_lazy_match

    int level;     
    int strategy;  

    uInt good_match;

    int nice_match;  

    struct ct_data_s dyn_ltree[HEAP_SIZE];    
    struct ct_data_s dyn_dtree[2*D_CODES+1];  
    struct ct_data_s bl_tree[2*BL_CODES+1];   

    struct tree_desc_s l_desc;                
    struct tree_desc_s d_desc;                
    struct tree_desc_s bl_desc;               

    ush bl_count[MAX_BITS+1];

    int heap[2*L_CODES+1];       
    int heap_len;                
    int heap_max;                

    uch depth[2*L_CODES+1];

    uchf *l_buf;           

    uInt  lit_bufsize;

    uInt last_lit;       

    ushf *d_buf;

    ulg opt_len;         
    ulg static_len;      
    uInt matches;        
    uInt insert;         

    ush bi_buf;
     
    int bi_valid;

    ulg high_water;

} FAR deflate_state;

#define put_byte(s, c) {s->pending_buf[s->pending++] = (c);}

#define MIN_LOOKAHEAD (MAX_MATCH+MIN_MATCH+1)

#define MAX_DIST(s)  ((s)->w_size-MIN_LOOKAHEAD)

#define WIN_INIT MAX_MATCH

void ZLIB_INTERNAL _tr_init (deflate_state *s);
int ZLIB_INTERNAL _tr_tally (deflate_state *s, unsigned dist, unsigned lc);
void ZLIB_INTERNAL FUN_141b69f90 (deflate_state *s, charf *buf,
                        ulg stored_len, int last);
void ZLIB_INTERNAL FUN_141b69f80 (deflate_state *s);
void ZLIB_INTERNAL _tr_align (deflate_state *s);
void ZLIB_INTERNAL _tr_stored_block (deflate_state *s, charf *buf,
                        ulg stored_len, int last);

#define d_code(dist) ((dist) < 256 ? DAT_142e12980[dist] : DAT_142e12980[256+((dist)>>7)])

#if defined(GEN_TREES_H) || !defined(STDC)
  extern uch ZLIB_INTERNAL DAT_142e12880[];
  extern uch ZLIB_INTERNAL DAT_142e12980[];
#else
  extern const uch ZLIB_INTERNAL DAT_142e12880[];
  extern const uch ZLIB_INTERNAL DAT_142e12980[];
#endif

# define _tr_tally_lit(s, c, flush) { uch cc = (c); s->d_buf[s->last_lit] = 0; s->l_buf[s->last_lit++] = cc; s->dyn_ltree[cc].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }
# define _tr_tally_dist(s, distance, length, flush) { uch len = (length); ush dist = (distance); s->d_buf[s->last_lit] = dist; s->l_buf[s->last_lit++] = len; dist--; s->dyn_ltree[DAT_142e12880[len]+LITERALS+1].Freq++; s->dyn_dtree[d_code(dist)].Freq++; flush = (s->last_lit == s->lit_bufsize-1); }

#endif  

const char deflate_copyright[] =
   " deflate 1.2.7 Copyright 1995-2012 Jean-loup Gailly and Mark Adler ";

typedef enum {
    need_more,       
    block_done,      
    finish_started,  
    finish_done      
} block_state;

typedef block_state (*compress_func) (deflate_state *s, int flush);

void FUN_141b66740    (deflate_state *s);
block_state deflate_stored (deflate_state *s, int flush);
local block_state deflate_fast   (deflate_state *s, int flush);
local block_state deflate_slow   (deflate_state *s, int flush);
local block_state deflate_rle    (deflate_state *s, int flush);
local block_state deflate_huff   (deflate_state *s, int flush);
local void lm_init        (deflate_state *s);
local void putShortMSB    (deflate_state *s, uInt b);
local void flush_pending  (z_streamp strm);
local int read_buf        (z_streamp strm, Bytef *buf, unsigned size);
local uInt longest_match  (deflate_state *s, IPos cur_match);

#define NIL 0

#  define TOO_FAR 4096

typedef struct config_s {
   ush good_length;  
   ush max_lazy;     
   ush nice_length;  
   ush max_chain;
   compress_func func;
} config;

extern const config DAT_142e10510[10];  

#define EQUAL 0

#ifndef NO_DUMMY_DECL
struct static_tree_desc_s {int dummy;};  
#endif

#define RANK(f) (((f) << 1) - ((f) > 4 ? 9 : 0))

#define UPDATE_HASH(s,h,c) (h = (((h)<<s->hash_shift) ^ (c)) & s->hash_mask)

#define INSERT_STRING(s, str, match_head) (UPDATE_HASH(s, s->ins_h, s->window[(str) + (MIN_MATCH-1)]), match_head = s->prev[(str) & s->w_mask] = s->head[s->ins_h], s->head[s->ins_h] = (Pos)(str))

#define CLEAR_HASH(s) s->head[s->hash_size-1] = NIL; zmemzero((Bytef *)s->head, (unsigned)(s->hash_size-1)*sizeof(*s->head));

inline void putShortMSB(deflate_state *s, uInt b)
{
    put_byte(s, (Byte)(b >> 8));
    put_byte(s, (Byte)(b & 0xff));
}

void FUN_141b66990(z_streamp strm);

inline void flush_pending(z_streamp strm)
{
    unsigned len;
    deflate_state *s = strm->state;

    FUN_141b69f80(s);
    len = s->pending;
    if (len > strm->avail_out) len = strm->avail_out;
    if (len == 0) return;

    zmemcpy(strm->next_out, s->pending_out, len);
    strm->next_out  += len;
    s->pending_out  += len;
    strm->total_out += len;
    strm->avail_out  -= len;
    s->pending -= len;
    if (s->pending == 0) {
        s->pending_out = s->pending_buf;
    }
}

inline int read_buf(z_streamp strm, Bytef *buf, unsigned size)
{
    unsigned len = strm->avail_in;

    if (len > size) len = size;
    if (len == 0) return 0;

    strm->avail_in  -= len;

    zmemcpy(buf, strm->next_in, len);
    if (strm->state->wrap == 1) {
        strm->adler = adler32(strm->adler, buf, len);
    }
#ifdef GZIP
    else if (strm->state->wrap == 2) {
        strm->adler = crc32(strm->adler, buf, len);
    }
#endif
    strm->next_in  += len;
    strm->total_in += len;

    return (int)len;
}

inline void lm_init(deflate_state *s)
{
    s->window_size = (ulg)2L*s->w_size;

    CLEAR_HASH(s);

    s->max_lazy_match   = DAT_142e10510[s->level].max_lazy;
    s->good_match       = DAT_142e10510[s->level].good_length;
    s->nice_match       = DAT_142e10510[s->level].nice_length;
    s->max_chain_length = DAT_142e10510[s->level].max_chain;

    s->strstart = 0;
    s->block_start = 0L;
    s->lookahead = 0;
    s->insert = 0;
    s->match_length = s->prev_length = MIN_MATCH-1;
    s->match_available = 0;
    s->ins_h = 0;
}

inline uInt longest_match(deflate_state *s, IPos cur_match)
{
    unsigned chain_length = s->max_chain_length; 
    register Bytef *scan = s->window + s->strstart;  
    register Bytef *match;                        
    register int len;                            
    int best_len = s->prev_length;               
    int nice_match = s->nice_match;              
    IPos limit = s->strstart > (IPos)MAX_DIST(s) ?
        s->strstart - (IPos)MAX_DIST(s) : NIL;
     
    Posf *prev = s->prev;
    uInt wmask = s->w_mask;

#ifdef UNALIGNED_OK
     
    register Bytef *strend = s->window + s->strstart + MAX_MATCH - 1;
    register ush scan_start = *(ushf*)scan;
    register ush scan_end   = *(ushf*)(scan+best_len-1);
#else
    register Bytef *strend = s->window + s->strstart + MAX_MATCH;
    register Byte scan_end1  = scan[best_len-1];
    register Byte scan_end   = scan[best_len];
#endif

    Assert(s->hash_bits >= 8 && MAX_MATCH == 258, "Code too clever");

    if (s->prev_length >= s->good_match) {
        chain_length >>= 2;
    }
     
    if ((uInt)nice_match > s->lookahead) nice_match = s->lookahead;

    Assert((ulg)s->strstart <= s->window_size-MIN_LOOKAHEAD, "need lookahead");

    do {
        Assert(cur_match < s->strstart, "no future");
        match = s->window + cur_match;

#if (defined(UNALIGNED_OK) && MAX_MATCH == 258)
         
        if (*(ushf*)(match+best_len-1) != scan_end ||
            *(ushf*)match != scan_start) continue;

        Assert(scan[2] == match[2], "scan[2]?");
        scan++, match++;
        do {
        } while (*(ushf*)(scan+=2) == *(ushf*)(match+=2) &&
                 *(ushf*)(scan+=2) == *(ushf*)(match+=2) &&
                 *(ushf*)(scan+=2) == *(ushf*)(match+=2) &&
                 *(ushf*)(scan+=2) == *(ushf*)(match+=2) &&
                 scan < strend);

        Assert(scan <= s->window+(unsigned)(s->window_size-1), "wild scan");
        if (*scan == *match) scan++;

        len = (MAX_MATCH - 1) - (int)(strend-scan);
        scan = strend - (MAX_MATCH-1);

#else  

        if (match[best_len]   != scan_end  ||
            match[best_len-1] != scan_end1 ||
            *match            != *scan     ||
            *++match          != scan[1])      continue;

        scan += 2, match++;
        Assert(*scan == *match, "match[2]?");

        do {
        } while (*++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 scan < strend);

        Assert(scan <= s->window+(unsigned)(s->window_size-1), "wild scan");

        len = MAX_MATCH - (int)(strend - scan);
        scan = strend - MAX_MATCH;

#endif  

        if (len > best_len) {
            s->match_start = cur_match;
            best_len = len;
            if (len >= nice_match) break;
#ifdef UNALIGNED_OK
            scan_end = *(ushf*)(scan+best_len-1);
#else
            scan_end1  = scan[best_len-1];
            scan_end   = scan[best_len];
#endif
        }
    } while ((cur_match = prev[cur_match & wmask]) > limit
             && --chain_length != 0);

    if ((uInt)best_len <= s->lookahead) return (uInt)best_len;
    return s->lookahead;
}

#  define check_match(s, start, match, length)

#define FLUSH_BLOCK_ONLY(s, last) { FUN_141b69f90(s, (s->block_start >= 0L ? (charf *)&s->window[(unsigned)s->block_start] : (charf *)Z_NULL), (ulg)((long)s->strstart - s->block_start), (last)); s->block_start = s->strstart; flush_pending(s->strm); Tracev((stderr,"[FLUSH]")); }
#define FLUSH_BLOCK_ONLY_CALL(s, last) { FUN_141b69f90(s, (s->block_start >= 0L ? (charf *)&s->window[(unsigned)s->block_start] : (charf *)Z_NULL), (ulg)((long)s->strstart - s->block_start), (last)); s->block_start = s->strstart; FUN_141b66990(s->strm); Tracev((stderr,"[FLUSH]")); }

#define FLUSH_BLOCK(s, last) { FLUSH_BLOCK_ONLY(s, last); if (s->strm->avail_out == 0) return (last) ? finish_started : need_more; }
#define FLUSH_BLOCK_CALL(s, last) { FLUSH_BLOCK_ONLY_CALL(s, last); if (s->strm->avail_out == 0) return (last) ? finish_started : need_more; }

block_state deflate_stored(deflate_state *s, int flush)

{
     
    ulg max_block_size = 0xffff;
    ulg max_start;

    if (max_block_size > s->pending_buf_size - 5) {
        max_block_size = s->pending_buf_size - 5;
    }

    for (;;) {
         
        if (s->lookahead <= 1) {

            Assert(s->strstart < s->w_size+MAX_DIST(s) ||
                   s->block_start >= (long)s->w_size, "slide too late");

            FUN_141b66740(s);
            if (s->lookahead == 0 && flush == Z_NO_FLUSH) return need_more;

            if (s->lookahead == 0) break;  
        }
        Assert(s->block_start >= 0L, "block gone");

        s->strstart += s->lookahead;
        s->lookahead = 0;

        max_start = s->block_start + max_block_size;
        if (s->strstart == 0 || (ulg)s->strstart >= max_start) {
             
            s->lookahead = (uInt)(s->strstart - max_start);
            s->strstart = (uInt)max_start;
            FLUSH_BLOCK(s, 0);
        }
         
        if (s->strstart - (uInt)s->block_start >= MAX_DIST(s)) {
            FLUSH_BLOCK(s, 0);
        }
    }
    s->insert = 0;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK_CALL(s, 1);
        return finish_done;
    }
    if ((long)s->strstart > s->block_start)
        FLUSH_BLOCK_CALL(s, 0);
    return block_done;
}

inline block_state deflate_fast(deflate_state *s, int flush)
{
    IPos hash_head;        
    int bflush;            

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        if (hash_head != NIL && s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = longest_match (s, hash_head);
             
        }
        if (s->match_length >= MIN_MATCH) {
            check_match(s, s->strstart, s->match_start, s->match_length);

            _tr_tally_dist(s, s->strstart - s->match_start,
                           s->match_length - MIN_MATCH, bflush);

            s->lookahead -= s->match_length;

            if (s->match_length <= s->max_insert_length &&
                s->lookahead >= MIN_MATCH) {
                s->match_length--;  
                do {
                    s->strstart++;
                    INSERT_STRING(s, s->strstart, hash_head);
                     
                } while (--s->match_length != 0);
                s->strstart++;
            } else
            {
                s->strstart += s->match_length;
                s->match_length = 0;
                s->ins_h = s->window[s->strstart];
                UPDATE_HASH(s, s->ins_h, s->window[s->strstart+1]);
#if MIN_MATCH != 3
                Call UPDATE_HASH() MIN_MATCH-3 more times
#endif
                 
            }
        } else {
             
            Tracevv((stderr,"%c", s->window[s->strstart]));
            _tr_tally_lit (s, s->window[s->strstart], bflush);
            s->lookahead--;
            s->strstart++;
        }
        if (bflush) FLUSH_BLOCK(s, 0);
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

inline block_state deflate_slow(deflate_state *s, int flush)
{
    IPos hash_head;           
    int bflush;               

    for (;;) {
         
        if (s->lookahead < MIN_LOOKAHEAD) {
            FUN_141b66740(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        hash_head = NIL;
        if (s->lookahead >= MIN_MATCH) {
            INSERT_STRING(s, s->strstart, hash_head);
        }

        s->prev_length = s->match_length, s->prev_match = s->match_start;
        s->match_length = MIN_MATCH-1;

        if (hash_head != NIL && s->prev_length < s->max_lazy_match &&
            s->strstart - hash_head <= MAX_DIST(s)) {
             
            s->match_length = longest_match (s, hash_head);

            if (s->match_length <= 5 && (s->strategy == Z_FILTERED
#if TOO_FAR <= 32767
                || (s->match_length == MIN_MATCH &&
                    s->strstart - s->match_start > TOO_FAR)
#endif
                )) {

                s->match_length = MIN_MATCH-1;
            }
        }
         
        if (s->prev_length >= MIN_MATCH && s->match_length <= s->prev_length) {
            uInt max_insert = s->strstart + s->lookahead - MIN_MATCH;

            check_match(s, s->strstart-1, s->prev_match, s->prev_length);

            _tr_tally_dist(s, s->strstart -1 - s->prev_match,
                           s->prev_length - MIN_MATCH, bflush);

            s->lookahead -= s->prev_length-1;
            s->prev_length -= 2;
            do {
                if (++s->strstart <= max_insert) {
                    INSERT_STRING(s, s->strstart, hash_head);
                }
            } while (--s->prev_length != 0);
            s->match_available = 0;
            s->match_length = MIN_MATCH-1;
            s->strstart++;

            if (bflush) FLUSH_BLOCK(s, 0);

        } else if (s->match_available) {
             
            Tracevv((stderr,"%c", s->window[s->strstart-1]));
            _tr_tally_lit(s, s->window[s->strstart-1], bflush);
            if (bflush) {
                FLUSH_BLOCK_ONLY(s, 0);
            }
            s->strstart++;
            s->lookahead--;
            if (s->strm->avail_out == 0) return need_more;
        } else {
             
            s->match_available = 1;
            s->strstart++;
            s->lookahead--;
        }
    }
    Assert (flush != Z_NO_FLUSH, "no flush?");
    if (s->match_available) {
        Tracevv((stderr,"%c", s->window[s->strstart-1]));
        _tr_tally_lit(s, s->window[s->strstart-1], bflush);
        s->match_available = 0;
    }
    s->insert = s->strstart < MIN_MATCH-1 ? s->strstart : MIN_MATCH-1;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

inline block_state deflate_rle(deflate_state *s, int flush)
{
    int bflush;              
    uInt prev;               
    Bytef *scan, *strend;    

    for (;;) {
         
        if (s->lookahead <= MAX_MATCH) {
            FUN_141b66740(s);
            if (s->lookahead <= MAX_MATCH && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) break;  
        }

        s->match_length = 0;
        if (s->lookahead >= MIN_MATCH && s->strstart > 0) {
            scan = s->window + s->strstart - 1;
            prev = *scan;
            if (prev == *++scan && prev == *++scan && prev == *++scan) {
                strend = s->window + s->strstart + MAX_MATCH;
                do {
                } while (prev == *++scan && prev == *++scan &&
                         prev == *++scan && prev == *++scan &&
                         prev == *++scan && prev == *++scan &&
                         prev == *++scan && prev == *++scan &&
                         scan < strend);
                s->match_length = MAX_MATCH - (int)(strend - scan);
                if (s->match_length > s->lookahead)
                    s->match_length = s->lookahead;
            }
            Assert(scan <= s->window+(uInt)(s->window_size-1), "wild scan");
        }

        if (s->match_length >= MIN_MATCH) {
            check_match(s, s->strstart, s->strstart - 1, s->match_length);

            _tr_tally_dist(s, 1, s->match_length - MIN_MATCH, bflush);

            s->lookahead -= s->match_length;
            s->strstart += s->match_length;
            s->match_length = 0;
        } else {
             
            Tracevv((stderr,"%c", s->window[s->strstart]));
            _tr_tally_lit (s, s->window[s->strstart], bflush);
            s->lookahead--;
            s->strstart++;
        }
        if (bflush) FLUSH_BLOCK(s, 0);
    }
    s->insert = 0;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}

inline block_state deflate_huff(deflate_state *s, int flush)
{
    int bflush;              

    for (;;) {
         
        if (s->lookahead == 0) {
            FUN_141b66740(s);
            if (s->lookahead == 0) {
                if (flush == Z_NO_FLUSH)
                    return need_more;
                break;       
            }
        }

        s->match_length = 0;
        Tracevv((stderr,"%c", s->window[s->strstart]));
        _tr_tally_lit (s, s->window[s->strstart], bflush);
        s->lookahead--;
        s->strstart++;
        if (bflush) FLUSH_BLOCK(s, 0);
    }
    s->insert = 0;
    if (flush == Z_FINISH) {
        FLUSH_BLOCK(s, 1);
        return finish_done;
    }
    if (s->last_lit)
        FLUSH_BLOCK(s, 0);
    return block_done;
}
}   // namespace f4m_141b63e30
#pragma pop_macro("Assert")
#pragma pop_macro("BL_CODES")
#pragma pop_macro("BUSY_STATE")
#pragma pop_macro("Buf_size")
#pragma pop_macro("Bytef")
#pragma pop_macro("CLEAR_HASH")
#pragma pop_macro("COMMENT_STATE")
#pragma pop_macro("Code")
#pragma pop_macro("DEFLATE_H")
#pragma pop_macro("DEF_MEM_LEVEL")
#pragma pop_macro("DEF_WBITS")
#pragma pop_macro("DYN_TREES")
#pragma pop_macro("D_CODES")
#pragma pop_macro("Dad")
#pragma pop_macro("EQUAL")
#pragma pop_macro("ERR_MSG")
#pragma pop_macro("ERR_RETURN")
#pragma pop_macro("EXTRA_STATE")
#pragma pop_macro("FAR")
#pragma pop_macro("FINISH_STATE")
#pragma pop_macro("FLUSH_BLOCK")
#pragma pop_macro("FLUSH_BLOCK_CALL")
#pragma pop_macro("FLUSH_BLOCK_ONLY")
#pragma pop_macro("FLUSH_BLOCK_ONLY_CALL")
#pragma pop_macro("F_OPEN")
#pragma pop_macro("Freq")
#pragma pop_macro("GZIP")
#pragma pop_macro("HAVE_MEMCPY")
#pragma pop_macro("HCRC_STATE")
#pragma pop_macro("HEAP_SIZE")
#pragma pop_macro("INIT_STATE")
#pragma pop_macro("INSERT_STRING")
#pragma pop_macro("LENGTH_CODES")
#pragma pop_macro("LITERALS")
#pragma pop_macro("L_CODES")
#pragma pop_macro("Len")
#pragma pop_macro("MAXSEG_64K")
#pragma pop_macro("MAX_BITS")
#pragma pop_macro("MAX_DIST")
#pragma pop_macro("MAX_MATCH")
#pragma pop_macro("MAX_MEM_LEVEL")
#pragma pop_macro("MAX_WBITS")
#pragma pop_macro("MIN_LOOKAHEAD")
#pragma pop_macro("MIN_MATCH")
#pragma pop_macro("MSDOS")
#pragma pop_macro("NAME_STATE")
#pragma pop_macro("NIL")
#pragma pop_macro("NO_DUMMY_DECL")
#pragma pop_macro("NO_MEMCPY")
#pragma pop_macro("OS2")
#pragma pop_macro("OS_CODE")
#pragma pop_macro("PRESET_DICT")
#pragma pop_macro("RANK")
#pragma pop_macro("SEEK_CUR")
#pragma pop_macro("SEEK_END")
#pragma pop_macro("SEEK_SET")
#pragma pop_macro("SMALL_MEDIUM")
#pragma pop_macro("STATIC_TREES")
#pragma pop_macro("STDC")
#pragma pop_macro("STDC99")
#pragma pop_macro("STORED_BLOCK")
#pragma pop_macro("SYS16BIT")
#pragma pop_macro("TOO_FAR")
#pragma pop_macro("TRY_FREE")
#pragma pop_macro("Trace")
#pragma pop_macro("Tracec")
#pragma pop_macro("Tracecv")
#pragma pop_macro("Tracev")
#pragma pop_macro("Tracevv")
#pragma pop_macro("UNALIGNED_OK")
#pragma pop_macro("UPDATE_HASH")
#pragma pop_macro("WIN32")
#pragma pop_macro("WINDOWS")
#pragma pop_macro("WIN_INIT")
#pragma pop_macro("ZALLOC")
#pragma pop_macro("ZCONF_H")
#pragma pop_macro("ZEXPORT")
#pragma pop_macro("ZEXPORTVA")
#pragma pop_macro("ZEXTERN")
#pragma pop_macro("ZFREE")
#pragma pop_macro("ZLIB_H")
#pragma pop_macro("ZLIB_INTERNAL")
#pragma pop_macro("ZLIB_VERNUM")
#pragma pop_macro("ZLIB_VERSION")
#pragma pop_macro("ZLIB_VER_MAJOR")
#pragma pop_macro("ZLIB_VER_MINOR")
#pragma pop_macro("ZLIB_VER_REVISION")
#pragma pop_macro("ZLIB_VER_SUBREVISION")
#pragma pop_macro("ZSWAP32")
#pragma pop_macro("ZUTIL_H")
#pragma pop_macro("Z_ARG")
#pragma pop_macro("Z_ASCII")
#pragma pop_macro("Z_BEST_COMPRESSION")
#pragma pop_macro("Z_BEST_SPEED")
#pragma pop_macro("Z_BINARY")
#pragma pop_macro("Z_BLOCK")
#pragma pop_macro("Z_BUF_ERROR")
#pragma pop_macro("Z_DATA_ERROR")
#pragma pop_macro("Z_DEFAULT_COMPRESSION")
#pragma pop_macro("Z_DEFAULT_STRATEGY")
#pragma pop_macro("Z_DEFLATED")
#pragma pop_macro("Z_ERRNO")
#pragma pop_macro("Z_FILTERED")
#pragma pop_macro("Z_FINISH")
#pragma pop_macro("Z_FIXED")
#pragma pop_macro("Z_FULL_FLUSH")
#pragma pop_macro("Z_HAVE_STDARG_H")
#pragma pop_macro("Z_HAVE_UNISTD_H")
#pragma pop_macro("Z_HUFFMAN_ONLY")
#pragma pop_macro("Z_LARGE64")
#pragma pop_macro("Z_LFS64")
#pragma pop_macro("Z_MEM_ERROR")
#pragma pop_macro("Z_NEED_DICT")
#pragma pop_macro("Z_NO_COMPRESSION")
#pragma pop_macro("Z_NO_FLUSH")
#pragma pop_macro("Z_NULL")
#pragma pop_macro("Z_OK")
#pragma pop_macro("Z_PARTIAL_FLUSH")
#pragma pop_macro("Z_RLE")
#pragma pop_macro("Z_STREAM_END")
#pragma pop_macro("Z_STREAM_ERROR")
#pragma pop_macro("Z_SYNC_FLUSH")
#pragma pop_macro("Z_TEXT")
#pragma pop_macro("Z_TREES")
#pragma pop_macro("Z_U4")
#pragma pop_macro("Z_UNKNOWN")
#pragma pop_macro("Z_VERSION_ERROR")
#pragma pop_macro("Z_WANT64")
#pragma pop_macro("_PTRDIFF_T_DEFINED")
#pragma pop_macro("_tr_tally_dist")
#pragma pop_macro("_tr_tally_lit")
#pragma pop_macro("adler32_combine")
#pragma pop_macro("check_match")
#pragma pop_macro("const")
#pragma pop_macro("crc32_combine")
#pragma pop_macro("d_code")
#pragma pop_macro("deflateInit")
#pragma pop_macro("deflateInit2")
#pragma pop_macro("fdopen")
#pragma pop_macro("gzgetc")
#pragma pop_macro("gzoffset")
#pragma pop_macro("gzopen")
#pragma pop_macro("gzseek")
#pragma pop_macro("gztell")
#pragma pop_macro("inflateBackInit")
#pragma pop_macro("inflateInit")
#pragma pop_macro("inflateInit2")
#pragma pop_macro("local")
#pragma pop_macro("max_insert_length")
#pragma pop_macro("put_byte")
#pragma pop_macro("z_adler32_combine")
#pragma pop_macro("z_const")
#pragma pop_macro("z_crc32_combine")
#pragma pop_macro("z_gzgetc")
#pragma pop_macro("z_gzoffset")
#pragma pop_macro("z_gzopen")
#pragma pop_macro("z_gzseek")
#pragma pop_macro("z_gztell")
#pragma pop_macro("z_off64_t")
#pragma pop_macro("z_off_t")
#pragma pop_macro("zlib_version")
#pragma pop_macro("zmemcmp")
#pragma pop_macro("zmemcpy")
#pragma pop_macro("zmemzero")
