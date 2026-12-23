// src/f4staging/f4blk_140210000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140210480
namespace f4m_140210480 {
struct Object;
struct Object2;
struct Object4;

struct Object
{
    uint8_t pad0[0x30];
    void* m30;
    uint8_t pad38[0x30];
    int m68;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x47];
    uint32_t* m50;
    uint8_t pad58[0x8];
    uint32_t m60;
    uint8_t pad64[0x4];
    float fCapacity;
    float fLoad;

    bool empty() const { return m60 == 0; }
    uint32_t* begin() const { return empty() ? 0 : m50; }
    uint32_t* end() const { return empty() ? 0 : m50 + m60; }
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(bool);
};

extern unsigned char DAT_142c66888[];
void FUN_140065150(void*);
bool FUN_1400674e0(void*, void*, void*);
void* FUN_140152c90(int);
void FUN_140224e50(void*, void*);
void FUN_140229510(void*, void*);
void FUN_1402297d0(void*, void*);
void FUN_140242160(void*, void*);
void FUN_141b13830(void*);
void* FUN_141b138a0(void*, int);

struct SetT
{
    void* m0;
    int m8;
    int mc;
    void* m10;
    void* m18;

    SetT()
    {
        FUN_141b13830(this);
        m8 = 0;
        mc = 6;
        m10 = 0;
        m18 = 0;
        Object* entry = (Object*)FUN_141b138a0(this, 0x80);
        entry->m68 = 0;
        entry->m30 = 0;
        m10 = entry;
    }

    ~SetT()
    {
        FUN_140065150(this);
    }
};

struct FnObj
{
    void* m0;
    void* m8;
    void* m10;
    void* m18;
};

struct Lambda
{
    void* m0;

    int FUN_140210480(Object2* apGrid) const;
};

int Lambda::FUN_140210480(Object2* apGrid) const
{
    if (apGrid != 0)
    {
        SetT poweredBeforeSet;
        FnObj functor;
        void* form;
        void* func;
        for (uint32_t id : *apGrid)
        {
            form = FUN_140152c90(id);
            if (form != 0)
            {
                FUN_1400674e0(&poweredBeforeSet, &form, &form);
            }
        }
        functor.m0 = (void*)DAT_142c66888;
        apGrid->fCapacity = 0.0f;
        apGrid->fLoad = 0.0f;
        functor.m8 = apGrid;
        functor.m18 = &functor;
        form = &functor;
        FUN_140224e50(&apGrid->m8, &form);
        if (functor.m18 != 0)
        {
            ((Object4*)functor.m18)->vf4(functor.m18 != (void*)&functor);
        }
        SetT poweredAfterSet;
        FUN_140242160(apGrid, &poweredAfterSet);
        form = m0;
        void* node = poweredBeforeSet.m10;
        functor.m0 = &poweredAfterSet;
        functor.m8 = &form;
        func = &functor;
        if (node != 0)
        {
            FUN_1402297d0(node, &func);
        }
        node = poweredAfterSet.m10;
        functor.m0 = &poweredBeforeSet;
        functor.m8 = &form;
        func = &functor;
        if (node != 0)
        {
            FUN_140229510(node, &func);
        }
    }
    return 1;
}
}   // namespace f4m_140210480
