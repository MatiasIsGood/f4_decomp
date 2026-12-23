// src/f4staging/f4blk_141ef0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x141efde50
namespace f4m_141efde50 {
struct hkcdPlanarCsgOperand;
struct Object2;
struct Object3;
struct Object4;
struct Object5;

struct hkcdPlanarCsgOperand
{
    uint8_t pad0[0x28];
    void* m28;
    void FUN_141efde50(int geomSourceId, void* geomRes, int maxPlaneIdValue, void* polyIds, Object4* remapTable);
};

struct Object2
{
    Object3* m0;
    int m8;
    uint8_t padc[0x4];
    int m10;
};

struct Object3
{
    uint8_t pad0[0x18];
    void* m18;
};

struct Object4
{
    void* m0;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

struct StackObj40
{
    void* m0;
    int m8;
    unsigned int mc;
};

extern unsigned char DAT_14382a4d0[];
void* FUN_141efbb10(void*);
void* FUN_141f06980(void*, void*, void*);
void* FUN_141f0dc60(void*, void*, void*, int, void*, void*, unsigned char, int);
void* FUN_141f0eeb0(void*, void*, void*, bool, void*, int);
void* FUN_141f248c0(void*, void*, void*);

void hkcdPlanarCsgOperand::FUN_141efde50(int geomSourceId, void* geomRes, int maxPlaneIdValue, void* polyIds, Object4* remapTable)
{
    StackObj40 tmp;
    tmp.m0 = 0;
    tmp.m8 = 0;
    void* value = this->m28;
    tmp.mc = 2147483648;
    Object2* sub = (Object2*)((uint8_t*)value + (__int64)geomSourceId * 24);
    FUN_141f06980(sub->m0, &tmp, geomRes);
    void* value4 = sub->m0;
    void* value5;
    value5 = sub->m0->m18;
    if ((void*)value5 != (void*)(FUN_141efbb10(this)))
    {
        void* result3 = FUN_141efbb10(this);
        FUN_141f248c0(value5, result3, remapTable);
        FUN_141f0dc60(geomRes, sub->m0, remapTable->m0, maxPlaneIdValue, &tmp, polyIds, (sub->m10 != 0), sub->m8);
    }
    else
    {
        FUN_141f0eeb0(geomRes, value4, &tmp, (sub->m10 != 0), polyIds, (sub->m8));
    }
    tmp.m8 = 0;
    if ((int)tmp.mc >= 0)
    {
        Object5* obj = (Object5*)&DAT_14382a4d0;
        obj->vf4(tmp.m0, (tmp.mc & 0x3fffffff) * 4);
    }
}
}   // namespace f4m_141efde50
