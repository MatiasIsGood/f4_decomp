// src/f4staging/f4blk_142350000_7_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>

// @f4 0x142357000
namespace f4m_142357000 {
// src: REASONED initializes selected object fields from the argument and defaults.
void InitializeFieldsFromArgumentAt28And0And8And20And18And10(uint8_t* fields, uint64_t value) {
    *reinterpret_cast<uint64_t*>(fields + 40) = value;
    *reinterpret_cast<uint64_t*>(fields + 0) = 0;
    *reinterpret_cast<uint64_t*>(fields + 8) = 0;
    *reinterpret_cast<uint64_t*>(fields + 32) = 0;
    *reinterpret_cast<uint64_t*>(fields + 24) = 0;
    *reinterpret_cast<uint64_t*>(fields + 16) = 0;
}
}   // namespace f4m_142357000

// @f4 0x142357020
namespace f4m_142357020 {
struct Object;
struct Object2;

struct Object
{
    void* __restrict m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
};


static inline void Help_1(Object*& apArg1)
{
    apArg1->m8 = apArg1->m0;
    apArg1->m0 = 0;
    apArg1->m20 = 0;
}

int FUN_142357020(Object* apArg1)
{
    if (!apArg1->m8)
    {
        {
            Object*& apArg1_in1 = apArg1;
            apArg1_in1->m8 = apArg1_in1->m0;
            apArg1_in1->m0 = 0;
            apArg1_in1->m20 = 0;
        }
        apArg1->m18 = 0;
        apArg1->m10 = 0;
        return 0;
    }
    if (apArg1->m0 != 0)
    {
        
        void* value3;
        void* value4;
        auto t1 = apArg1->m0;
        Object2* cur = (Object2*)((t1));
        do
        {
            value3 = cur->m0;
            cur->m0 = apArg1->m8;
            value4 = (&apArg1->m8)[0];
            apArg1->m8 = cur;
            cur = (Object2*)value3;
        } while (cur);
    }
    apArg1->m0 = 0;
    (&apArg1->m20)[0] = 0;
    (&apArg1->m18)[0] = 0;
    apArg1->m10 = 0;
    return 0;
}
}   // namespace f4m_142357020

// @f4 0x142357080
namespace f4m_142357080 {
struct Cls_142357080 {
    void* head;
    void* unk08;
    uint8_t unk10[0x18];
    void* vtable;
};

extern "C" void FUN_142357080(Cls_142357080* self)
{
    void* node = self->head;
    if (node != nullptr) {
        do {
            void* next = *static_cast<void**>(node);
            void** vt = static_cast<void**>(self->vtable);
            typedef void (*FreeFn)(void*);
            FreeFn fn = reinterpret_cast<FreeFn>(vt[2]);
            fn(node);
            node = next;
        } while (node != nullptr);
    }
    void* node2 = self->unk08;
    if (node2 != nullptr) {
        do {
            void* next = *static_cast<void**>(node2);
            void** vt = static_cast<void**>(self->vtable);
            typedef void (*FreeFn)(void*);
            FreeFn fn = reinterpret_cast<FreeFn>(vt[2]);
            fn(node2);
            node2 = next;
        } while (node2 != nullptr);
    }
}
}   // namespace f4m_142357080

// @f4 0x1423574f0
namespace f4m_1423574f0 {
struct Inner {
    uint8_t pad0[0x150];
    uint32_t offset;
    uint32_t pad154;
    uint32_t count;
};

struct Builder;

extern "C" void FUN_1423573b0(Builder* self, uint32_t zero, void* mem, void** cur, void** extra);

struct Builder {
    uint64_t pad0;
    uint64_t pad8;
    uint64_t pad10;
    void* (*alloc)(int64_t size);
    uint8_t pad18[0x288];
    Inner* inner;
    void* FUN_1423574f0();
};

void* Builder::FUN_1423574f0()
{
    Inner* in = inner;
    void* mem = alloc((int32_t)((in->count << 5) + in->offset));
    if (!mem)
        return nullptr;
    void* endp = (uint8_t*)mem + ((uint64_t)in->count << 5);
    void* cur = (uint8_t*)mem + 0x20;
    FUN_1423573b0(this, 0, mem, &cur, &endp);
    return mem;
}
}   // namespace f4m_1423574f0

// @f4 0x142357b40
namespace f4m_142357b40 {
typedef uint64_t (*HelperCallback142357b40_37)(uint64_t, uint64_t, uint64_t);
uint64_t FUN_142356590(uint64_t, uint64_t);

extern unsigned char DAT_14244c4e0[];
extern unsigned char DAT_14244c2b0[];

uint64_t FUN_142357b40(uint64_t arg1)
{
    const uint8_t value1 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1d0);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1c8);
    const uint64_t callResult1 = reinterpret_cast<HelperCallback142357b40_37>((value1 != 0) ? reinterpret_cast<uintptr_t>(DAT_14244c4e0) : reinterpret_cast<uintptr_t>(DAT_14244c2b0))((arg1 + 0x128), arg1 + 0x120, value2);
    if (!(static_cast<uint32_t>(callResult1) == 0)) {
        return static_cast<uint64_t>(0);
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x1c8);
    return FUN_142356590(arg1, value4);
}
}   // namespace f4m_142357b40
