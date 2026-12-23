// src/f4staging/f4blk_142180000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x142189130
namespace f4m_142189130 {
// src: PC_PDB_2019 0x142189130
extern int DAT_14657d8f8;
extern void (*DAT_14657d8f0)(void*, double*);
double FUN_1421ae900(void*, void*, void*, void*);

struct Obj
{
    char m_pad[0x10];
    char* m_table;
};

struct Result
{
    int m_flags;
    char m_pad[0xc];
    double m_value;
    double m_bits;
};

struct Frame
{
    void* m_vm;
    void* m_result;
    double m_value;
};

void FUN_142188560(void* info, void* vm, void* obj, void* result, void* args)
{
    Frame f;
    f.m_vm = vm;
    f.m_result = result;
    char* table = ((Obj*)obj)->m_table;
    f.m_value = FUN_1421ae900(info, vm, obj, result);
    DAT_14657d8f0(table + DAT_14657d8f8, &f.m_value);
    if (*(bool*)((char*)f.m_vm + 0xa8))
        return;
    Result* r = (Result*)f.m_result;
    r->m_value = f.m_value;
    int flags = r->m_flags;
    flags = (flags & 0xffffffe4) | 4;
    r->m_flags = flags;
    r->m_bits = *(double*)&f.m_result;
}
}   // namespace f4m_142189130

// @f4 0x142189e90
namespace f4m_142189e90 {
struct Object
{
    uint8_t unknown000[0x10];
    uint64_t unknown010;
};

extern int32_t DAT_14657de38;
extern void (*DAT_14657de30)(uint64_t, void*, Object*, void*);

void FUN_142189e90(int32_t first, void* second, Object* object, void* value)
{
    DAT_14657de30(DAT_14657de38 + object->unknown010, value, object, value);
}
}   // namespace f4m_142189e90
