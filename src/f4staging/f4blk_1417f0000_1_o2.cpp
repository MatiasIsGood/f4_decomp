// src/f4staging/f4blk_1417f0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <cstdint>

// @f4 0x1417f1070
namespace f4m_1417f1070 {
int FUN_1417f1070(int apArg1, int apArg2)
{
    return (apArg1 > apArg2 ? apArg1 : apArg2);
}
}   // namespace f4m_1417f1070

// @f4 0x1417f1c40
namespace f4m_1417f1c40 {
extern char DAT_14382a4d0;

void FUN_1417f3540(void* self, const char* name, uint32_t length);

struct State_1417f1c40
{
    void* unk00;
    uint32_t unk08;
    uint32_t unk0C;
};

State_1417f1c40* FUN_1417f1c40(State_1417f1c40* self, uint32_t length)
{
    self->unk0C = 0xffffffff;
    self->unk00 = 0;
    self->unk08 = 0;

    if (length != 0)
        FUN_1417f3540(self, &DAT_14382a4d0, length);

    return self;
}
}   // namespace f4m_1417f1c40

// @f4 0x1417f1c80
namespace f4m_1417f1c80 {
void FUN_1417f1cc0(void*);

void* FUN_1417f1c80(void* apArg1)
{
    FUN_1417f1cc0(apArg1);
    return apArg1;
}
}   // namespace f4m_1417f1c80

// @f4 0x1417f1cc0
namespace f4m_1417f1cc0 {
void FUN_1417f2f90(void*);

void* FUN_1417f1cc0(void* apArg1)
{
    FUN_1417f2f90(apArg1);
    return apArg1;
}
}   // namespace f4m_1417f1cc0

// @f4 0x1417f1d90
namespace f4m_1417f1d90 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    unsigned char m14; // +0x14
};

struct Object2
{
    unsigned char m0; // +0x0
};

extern unsigned char DAT_14382a4d0[];
void* FUN_1414d7200(void*, Object*, int);

Object* FUN_1417f1d90(Object* apArg1, int apArg2, unsigned char apArg3)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    (&apArg1->m10)[0] = apArg2;
    (&apArg1->m8)[0] = 0;
    apArg1->m14 = apArg3;
    if (apArg1->m8 == ((&apArg1->mc)[0] & 0x3fffffff))
    {
        FUN_1414d7200(DAT_14382a4d0, apArg1, 1);
    }
    auto t1 = apArg1->m8;
    Object2* __restrict sub = (Object2*)((uint8_t*)apArg1->m0 + (__int64)t1);
    sub->m0 = 0;
    return apArg1;
}
}   // namespace f4m_1417f1d90

// @f4 0x1417f1ed0
namespace f4m_1417f1ed0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1417f1ed0)

struct hkMemoryAllocator_1417f1ed0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* DAT_14382a4d0;

struct Elem_1417f1ed0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1417f1ed0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1417f1ed0*>(&DAT_14382a4d0)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1417f1ed0<Elem_1417f1ed0>;
}   // namespace f4m_1417f1ed0

// @f4 0x1417f1f60
namespace f4m_1417f1f60 {
class Object_1417f1f60 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern "C" Object_1417f1f60 DAT_14382a4d0;

void FUN_1417f2020(uint64_t* object);

struct ValueBuffer_1417f1f60 {
    void* data;
    uint32_t unk08;
    int32_t count;
    uint64_t unk10;
    uint64_t unk18;
};

void FUN_1417f1f60(ValueBuffer_1417f1f60* buffer)
{
    FUN_1417f2020(&buffer->unk18);

    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Object_1417f1f60* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f1f60

// @f4 0x1417f1fc0
namespace f4m_1417f1fc0 {
// addr: 0x1416dd8e0
// src: reasoned from disassembly

class Allocator_1416dd8e0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern Allocator_1416dd8e0 DAT_14382a4d0;

struct ByteBuffer_1416dd8e0 {
    void* data;
    uint32_t field08;
    int32_t count;
};

void FUN_1417f1fc0(ByteBuffer_1416dd8e0* buffer)
{
    int32_t count = buffer->count;
    buffer->field08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff);
        Allocator_1416dd8e0* allocator = &DAT_14382a4d0;
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace f4m_1417f1fc0
