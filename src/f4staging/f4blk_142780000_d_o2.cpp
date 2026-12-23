// src/f4staging/f4blk_142780000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14278dc00
namespace f4m_14278dc00 {
struct FixedString
{
    void* data;
};

struct ScrapArray
{
    void* allocator;
    FixedString* data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

struct Object
{
    FixedString sReturnType;
    FixedString sDocString;
    uint8_t bNative;
    uint8_t bStatic;
    uint16_t pad12;
    uint32_t eFunctionType;
    uint32_t uiUserFlags;
    uint32_t pad1c;
    ScrapArray ArgumentNamesA;
    ScrapArray ArgumentTypesA;
    ScrapArray LocalNamesA;
    ScrapArray LocalTypesA;
    uint8_t FunctionCode;
};

struct Functor
{
    void* vftable;
    void* stringTable;
};

extern unsigned char DAT_143082188[];
void FUN_141b41ca0(void*);
void FUN_141b41e60(void*);
void FUN_141b41ed0(void*, void*);
extern "C" void FUN_14270e710(void* a, void* b);
void FUN_14278bed0(void*, void*);

void FUN_14278dc00(Object* apArg1, void* arStringTable)
{
    FixedString stype;
    FixedString sname;

    FUN_14270e710(arStringTable, apArg1);
    FUN_14270e710(arStringTable, &apArg1->sDocString);

    for (uint32_t i = 0; i < apArg1->ArgumentNamesA.size; i++)
    {
        FUN_141b41ca0(&stype);
        FUN_141b41ca0(&sname);
        FUN_141b41ed0(&stype, &apArg1->ArgumentNamesA.data[i]);
        FUN_141b41ed0(&sname, &apArg1->ArgumentTypesA.data[i]);
        FUN_14270e710(arStringTable, &stype);
        FUN_14270e710(arStringTable, &sname);
        FUN_141b41e60(&sname);
        FUN_141b41e60(&stype);
    }

    if (apArg1->bNative == 0)
    {
        for (uint32_t i = 0; i < apArg1->LocalNamesA.size; i++)
        {
            FUN_141b41ca0(&stype);
            FUN_141b41ca0(&sname);
            FUN_141b41ed0(&stype, &apArg1->LocalNamesA.data[i]);
            FUN_141b41ed0(&sname, &apArg1->LocalTypesA.data[i]);
            FUN_14270e710(arStringTable, &stype);
            FUN_14270e710(arStringTable, &sname);
            FUN_141b41e60(&sname);
            FUN_141b41e60(&stype);
        }
        Functor functor;
        functor.vftable = DAT_143082188;
        functor.stringTable = arStringTable;
        FUN_14278bed0(&apArg1->FunctionCode, &functor);
    }
}
}   // namespace f4m_14278dc00
