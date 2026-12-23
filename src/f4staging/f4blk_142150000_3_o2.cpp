// src/f4staging/f4blk_142150000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142153740
namespace f4m_142153740 {
struct Object_142153740
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Host_142153740
{
    uint8_t unk00000[0x389c8];
    Object_142153740* entries[0x29];
};

void FUN_142153740(Host_142153740* host)
{
    Object_142153740** slot = host->entries;
    uint64_t remaining = 0x29;
    do
    {
        Object_142153740* entry = *slot;
        if (entry != 0)
            entry->unk10();
        ++slot;
        --remaining;
    } while (remaining != 0);

    memset(host->entries, 0, 0x148);
}
}   // namespace f4m_142153740

// @f4 0x1421537a0
namespace f4m_1421537a0 {
struct Object_1421537a0 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Host_1421537a0 {
    uint8_t unk000[0x38b68];
    Object_1421537a0* objects[8];
};

void FUN_1421537a0(Host_1421537a0* host)
{
    Object_1421537a0** slot = host->objects;
    uint64_t remaining = 8;
    do {
        Object_1421537a0* object = *slot;
        if (object != 0) {
            object->unk10();
        }
        ++slot;
        --remaining;
    } while (remaining != 0);

    Object_1421537a0** base = host->objects;
    base[0] = 0;
    base[1] = 0;
    base[2] = 0;
    base[3] = 0;
    base[4] = 0;
    base[5] = 0;
    base[6] = 0;
    base[7] = 0;
}
}   // namespace f4m_1421537a0

// @f4 0x142153810
namespace f4m_142153810 {
struct Object_142153810
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
};

struct Host_142153810
{
    uint8_t unk00000[0x38b10];
    Object_142153810* objects[8];
};

void FUN_142153810(Host_142153810* host)
{
    Object_142153810** base = host->objects;
    Object_142153810** slot = base;
    uint64_t remaining = 8;
    do
    {
        Object_142153810* object = *slot;
        if (object != 0)
            object->unk10();
        ++slot;
        --remaining;
    } while (remaining != 0);

    base[0] = 0;
    base[1] = 0;
    base[2] = 0;
    base[3] = 0;
    base[4] = 0;
    base[5] = 0;
    base[6] = 0;
    base[7] = 0;
}
}   // namespace f4m_142153810

// @f4 0x142153880
namespace f4m_142153880 {
struct RasterState
{
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual void unknown010() = 0;
};

struct RasterStateArray
{
    RasterState* states[3];
};

struct RasterStateHolder
{
    uint8_t unknown000[0x38b50];
    RasterStateArray rasterStates;
};

void FUN_142153880(RasterStateHolder* object)
{
    RasterStateArray* rasterStates = &object->rasterStates;
    for (uint32_t i = 0; i < 3; ++i)
    {
        RasterState* state = rasterStates->states[i];
        if (state)
            state->unknown010();
    }

    rasterStates->states[0] = 0;
    rasterStates->states[1] = 0;
    rasterStates->states[2] = 0;
}
}   // namespace f4m_142153880

// @f4 0x1421538e0
namespace f4m_1421538e0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x20];
    Object2* m20; // +0x20
};

struct Object2
{
    virtual void vf0(int);
};


void FUN_1421538e0(Object* apArg1)
{
    if (apArg1->m20 != 0)
    {
        apArg1->m20->vf0(1);
        apArg1->m20 = 0;
    }
}
}   // namespace f4m_1421538e0
