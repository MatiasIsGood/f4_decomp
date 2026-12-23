// src/f4staging/f4blk_142420000_1_gs.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424210b0
namespace f4m_1424210b0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x8b];
    unsigned char m94; // +0x94
    uint8_t pad95[0x103];
    void* m198; // +0x198
    unsigned char m1a0; // +0x1a0
};

struct Object2
{
    virtual void vf0();
    virtual void* vf1();
    virtual unsigned char vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual int vf10(void*, int);
};

extern unsigned char DAT_142f1aa90[];
void* FUN_14210ebf0(void*);
void* FUN_142422300(void*);
int FUN_142458a60(void*, int, int);
void* FUN_142936d0e(void*, int, void*);
void* FUN_142936d38(void*, int, int);

void* FUN_1424210b0(Object* apArg1, Object2* apArg2)
{
    // /GS: the game's function checks a stack cookie at [rsp + 0x28]: a local array sits below it
    unsigned char tmp[8];
    apArg1->m0 = DAT_142f1aa90;
    if (apArg2 != 0)
    {
        FUN_14210ebf0(apArg2);
    }
    apArg1->m198 = apArg2;
    apArg1->m1a0 = 0;
    if (apArg2 != 0)
    {
        unsigned char result2 = apArg2->vf2();
        if (result2 != 0)
        {
            FUN_142936d38(&apArg1->m8, 0, 0x190);
            void* result4 = apArg2->vf1();
            FUN_142936d0e(&apArg1->m94, 0x100, result4);
            int result6 = apArg2->vf10(tmp, 8);
            if (result6 == 8)
            {
                int result7 = FUN_142458a60(tmp, 0, result6);
                if (result7 == 0)
                {
                    FUN_142422300(apArg1);
                }
            }
        }
    }
    return apArg1;
}
}   // namespace f4m_1424210b0
