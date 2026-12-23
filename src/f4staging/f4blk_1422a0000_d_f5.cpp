// src/f4staging/f4blk_1422a0000_d_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1422ad810
namespace f4m_1422ad810 {
struct Object;
struct Object2;
struct Vector_uint;
struct Elem;

struct Object
{
    uint8_t pad0[0x18];
    uint32_t* volatile m18;
    uint64_t m20;
    uint64_t m28;
};

struct Object2
{
    uint64_t m0;
};

struct Elem
{
    uint32_t value;
};

extern Object2* DAT_146577eb0;

__declspec(noalias) void FUN_142254070(Vector_uint*, uint32_t);

__forceinline void Help_1(Object2* alloc, uint32_t* data)
{
    uint64_t* vtable = (uint64_t*)alloc->m0;
    ((void(__stdcall*)(Object2*, uint32_t*))vtable[12])(alloc, data);
}

static inline void DestructArray(Elem* p, uint64_t count)
{
    for (; count > 0; count--)
        (p++)->~Elem();
}

void FUN_1422ad810(Object* apArg1, uint64_t apArg2, uint64_t apArg3, Vector_uint* apArg4)
{
    uint64_t i = 0;
    if (apArg3 != 0)
    {
        uint64_t byteOffset = apArg2 * 4;
        do
        {
            if (i + apArg2 >= (&apArg1->m20)[0])
                break;
            uint32_t* data = (&apArg1->m18)[0];
            FUN_142254070(apArg4, *(uint32_t*)((uint8_t*)data + byteOffset));
            i++;
            byteOffset += 4;
        } while (i < apArg3);
    }

    const uint64_t& size = (&apArg1->m20)[0];
    if (size == apArg3)
    {
        if (size != 0 && ((&apArg1->m28)[0] & ~1ULL) > 0)
        {
            uint32_t* data = (&apArg1->m18)[0];
            if (data != 0)
            {
                Help_1(DAT_146577eb0, data);
                (&apArg1->m18)[0] = 0;
            }
            (&apArg1->m28)[0] = 0;
        }
        DestructArray((Elem*)0, size);
        uint64_t n = apArg3;
        do
        {
            (&apArg1->m20)[0] = 0;
            n = 0;
        } while (n != 0);
        return;
    }

    uint64_t tail = size - apArg2;
    uint32_t* data = (&apArg1->m18)[0];
    tail = tail - apArg3;
    memmove(data + apArg2, data + (apArg2 + apArg3), tail * 4);
    (&apArg1->m20)[0] = size - apArg3;
}
}   // namespace f4m_1422ad810

// @f4 0x1422ad9d0
namespace f4m_1422ad9d0 {
struct Object;
struct Object2;
struct Vector_uint;
struct Elem;

struct Object
{
    uint8_t pad0[0x18];
    uint32_t* volatile m18;
    uint64_t m20;
    uint64_t m28;
};

struct Object2
{
    uint64_t m0;
};

struct Elem
{
    uint32_t value;
};

extern Object2* DAT_146577eb0;

__declspec(noalias) void FUN_1422cc5f0(Vector_uint*, uint32_t);

__forceinline void Help_1(Object2* alloc, uint32_t* data)
{
    uint64_t* vtable = (uint64_t*)alloc->m0;
    ((void(__stdcall*)(Object2*, uint32_t*))vtable[12])(alloc, data);
}

static inline void DestructArray(Elem* p, uint64_t count)
{
    for (; count > 0; count--)
        (p++)->~Elem();
}

void FUN_1422ad9d0(Object* apArg1, uint64_t apArg2, uint64_t apArg3, Vector_uint* apArg4)
{
    uint64_t i = 0;
    if (apArg3 != 0)
    {
        uint64_t byteOffset = apArg2 * 4;
        do
        {
            if (i + apArg2 >= (&apArg1->m20)[0])
                break;
            uint32_t* data = (&apArg1->m18)[0];
            FUN_1422cc5f0(apArg4, *(uint32_t*)((uint8_t*)data + byteOffset));
            i++;
            byteOffset += 4;
        } while (i < apArg3);
    }

    const uint64_t& size = (&apArg1->m20)[0];
    if (size == apArg3)
    {
        if (size != 0 && ((&apArg1->m28)[0] & ~1ULL) > 0)
        {
            uint32_t* data = (&apArg1->m18)[0];
            if (data != 0)
            {
                Help_1(DAT_146577eb0, data);
                (&apArg1->m18)[0] = 0;
            }
            (&apArg1->m28)[0] = 0;
        }
        DestructArray((Elem*)0, size);
        uint64_t n = apArg3;
        do
        {
            (&apArg1->m20)[0] = 0;
            n = 0;
        } while (n != 0);
        return;
    }

    uint64_t tail = size - apArg2;
    uint32_t* data = (&apArg1->m18)[0];
    tail = tail - apArg3;
    memmove(data + apArg2, data + (apArg2 + apArg3), tail * 4);
    (&apArg1->m20)[0] = size - apArg3;
}
}   // namespace f4m_1422ad9d0
