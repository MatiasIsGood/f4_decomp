// src/f4staging/f4blk_140ba0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ba7f10
namespace f4m_140ba7f10 {
struct Object;
struct Object2;

struct Object
{
    virtual void vf0() throw();
    virtual void vf1() throw();
    virtual void vf2() throw();
    virtual void vf3() throw();
    virtual void vf4() throw();
    virtual void vf5() throw();
    virtual void vf6() throw();
    virtual void vf7() throw();
    virtual void vf8() throw();
    virtual void vf9() throw();
    virtual Object2* vf10(size_t, uint32_t) throw();
};

struct Object2
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    uint8_t pad18[0x7f8];
    uint8_t m810;
    uint8_t pad811[0x37];
    uint8_t m848;
};

extern Object* DAT_146577eb0;
extern __declspec(thread) int DAT_146a8c9c0;
extern char DAT_142d241f8[];
extern char DAT_142d24438[];
void FUN_140b178e0(Object2*, int) throw();
void FUN_140beba10(void*, void*, void*, uint8_t) throw();

struct ContextGuard {
    int saved;
    ContextGuard(int value) { saved = DAT_146a8c9c0; DAT_146a8c9c0 = value; }
    ~ContextGuard() { DAT_146a8c9c0 = saved; }
};

Object2* FUN_140ba7f10()
{
    ContextGuard guard(0x42);
    Object2* result = DAT_146577eb0->vf10(0x850, 0);
    if (result)
    {
        FUN_140b178e0(result, 2);
        result->m0 = DAT_142d241f8;
        result->m10 = DAT_142d24438;
        FUN_140beba10(&result->m810, 0, 0, 0);
        result->m848 = 0;
        return result;
    }
    return result;
}
}   // namespace f4m_140ba7f10
