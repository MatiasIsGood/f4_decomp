// src/f4staging/f4blk_142440000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14244e0d0
namespace f4m_14244e0d0 {
void FUN_14244df70();

struct Slot {
    void (*handler)(); // 0x00
    uint64_t unk08;
    uint32_t count;    // 0x10
    uint32_t weight;   // 0x14
    uint32_t extra;    // 0x18

    void FUN_14244e0d0();
};

void Slot::FUN_14244e0d0()
{
    weight = 1;
    extra = 0;
    handler = FUN_14244df70;
    memset(&count, 0, 4);
}
}   // namespace f4m_14244e0d0

// @f4 0x14244ead0
namespace f4m_14244ead0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    Object6* m30;
    void* m38;
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    int m68;
    uint8_t pad6c[0x4];
    void* m70;
    void* m78;
    void* m80;
    unsigned char m88;
    uint8_t pad89[0x7];
    void* m90;
    void* m98;
    void* ma0;
    int ma8;
    uint8_t padac[0x4];
    void* mb0;
    void* mb8;
    void* mc0;
    unsigned char mc8;
    uint8_t padc9[0x7];
    void* md0;
    int md8;
    uint8_t paddc[0x4];
    void* me0;
};

struct Object2
{
    Object3* m0;
    void* m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object5
{
    void* m0;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object7
{
    uint8_t pad0[0x8];
    int m8;
};

struct StackObj20
{
    Object4* m0;
    void* m8;
};

extern unsigned char DAT_143029ce0[];
extern unsigned char DAT_143873020[];
Object2* FUN_1423986d0(void*, int);

Object* FUN_14244ead0(Object* apArg1, void* apArg2, int apArg3, Object5* apArg4, void* apArg5)
{
    StackObj20 tmp;
    void* next = apArg5;
    (&apArg1->m8)[0] = next;
    (&apArg1->m0)[0] = (void*)DAT_143029ce0;
    int zero = 0;
    (&apArg1->m10)[0] = zero;
    Object2* result = FUN_1423986d0(&tmp, zero);
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = (Object6*)(&result->m0)[0];
    void* value2b = result->m8;
    apArg1->m38 = value2b;
    ((Object3*)apArg1->m30)->vf1(value2b);
    apArg1->m40 = 0;
    apArg1->m50 = apArg2;
    apArg1->m48 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result4 = FUN_1423986d0(&tmp, zero + 1);
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = (&result4->m0)[0];
    void* value6b = result4->m8;
    apArg1->m78 = value6b;
    ((Object3*)apArg1->m70)->vf1(value6b);
    apArg1->m80 = 0;
    apArg1->m90 = apArg2;
    apArg1->m88 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result7 = FUN_1423986d0(&tmp, zero + 2);
    apArg1->m98 = 0;
    apArg1->ma0 = 0;
    apArg1->ma8 = 0;
    apArg1->mb0 = (&result7->m0)[0];
    void* value10b = result7->m8;
    apArg1->mb8 = value10b;
    ((Object3*)apArg1->mb0)->vf1(value10b);
    apArg1->mc0 = 0;
    apArg1->md0 = apArg2;
    apArg1->mc8 = 0;
    tmp.m0->vf2(tmp.m8);
    apArg1->md8 = apArg3;
    void* matrix = apArg4->m0;
    (&apArg1->me0)[0] = matrix;
    if (matrix != (void*)DAT_143873020)
    {
        ++((Object7*)(*(void**)matrix))->m8;
    }
    return apArg1;
}
}   // namespace f4m_14244ead0

// @f4 0x14244ec50
namespace f4m_14244ec50 {
extern uint8_t* DAT_143029da0;
uint64_t FUN_1423987c0(uint8_t *, uint32_t, uint8_t *);

uint8_t * FUN_14244ec50(uint8_t *self,uint8_t *a1,uint8_t *a2, uint8_t *a3)
{
    int64_t *v1;
    uint64_t v2;
    uint64_t *v3;
    struct { int64_t *f0; uint64_t f1; } m_s18;

    *(uint8_t **)(self + 8) = a3;
    *(uint8_t ***)self = &DAT_143029da0;
    *(uint32_t *)(self + 0x10) = 0;
    v3 = (uint64_t *)FUN_1423987c0((uint8_t *)&m_s18.f0,0xc,*(uint8_t **)(a2 + 8));
    *(uint64_t *)(self + 0x18) = 0;
    *(uint64_t *)(self + 0x20) = 0;
    *(uint32_t *)(self + 0x28) = 0;
    v1 = (int64_t *)*v3;
    *(int64_t **)(self + 0x30) = v1;
    v2 = v3[1];
    *(uint64_t *)(self + 0x38) = v2;
    (*(void (**)(int64_t *, uint64_t))(*v1 + 8))(v1,v2);
    *(uint64_t *)(self + 0x40) = 0;
    *(uint8_t **)(self + 0x50) = a1;
    self[0x48] = (uint8_t)0x0;
    (*(void (**)(int64_t *, uint64_t))(*m_s18.f0 + 0x10))(m_s18.f0,m_s18.f1);
    v3 = (uint64_t *)FUN_1423987c0((uint8_t *)&m_s18.f0,0xd,(uint8_t *)0x0);
    *(uint64_t *)(self + 0x58) = 0;
    *(uint64_t *)(self + 0x60) = 0;
    *(uint32_t *)(self + 0x68) = 0;
    v1 = (int64_t *)*v3;
    *(int64_t **)(self + 0x70) = v1;
    v2 = v3[1];
    *(uint64_t *)(self + 0x78) = v2;
    (*(void (**)(int64_t *, uint64_t))(*v1 + 8))(v1,v2);
    *(uint64_t *)(self + 0x80) = 0;
    *(uint8_t **)(self + 0x90) = a1;
    self[0x88] = (uint8_t)0x0;
    (*(void (**)(int64_t *, uint64_t))(*m_s18.f0 + 0x10))(m_s18.f0,m_s18.f1);
    return self;
}
}   // namespace f4m_14244ec50

// @f4 0x14244ed30
namespace f4m_14244ed30 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    void* m0;
    void* m8;
    int m10;
    uint8_t pad14[0x4];
    void* m18;
    void* m20;
    int m28;
    uint8_t pad2c[0x4];
    Object6* m30;
    void* m38;
    void* m40;
    unsigned char m48;
    uint8_t pad49[0x7];
    void* m50;
    void* m58;
    void* m60;
    int m68;
    uint8_t pad6c[0x4];
    void* m70;
    void* m78;
    void* m80;
    unsigned char m88;
    uint8_t pad89[0x7];
    void* m90;
};

struct Object2
{
    Object3* m0;
    void* m8;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct Object5
{
    uint8_t pad0[0x8];
    void* m8;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*);
};

struct StackObj20
{
    Object4* m0;
    void* m8;
};

extern unsigned char DAT_143029dd0[];
Object2* FUN_142398700(void*, int, void*);

Object* FUN_14244ed30(Object* apArg1, void* apArg2, Object5* apArg3, void* apArg4)
{
    StackObj20 tmp;
    apArg1->m0 = DAT_143029dd0;
    apArg1->m8 = apArg4;
    apArg1->m10 = 0;
    int zero = 0;
    Object2* result = FUN_142398700(&tmp, zero + 14, 0);
    apArg1->m18 = 0;
    apArg1->m20 = 0;
    apArg1->m28 = 0;
    apArg1->m30 = (Object6*)(&result->m0)[0];
    void* value2b = result->m8;
    apArg1->m38 = value2b;
    ((Object3*)apArg1->m30)->vf1(value2b);
    apArg1->m40 = 0;
    apArg1->m50 = apArg2;
    apArg1->m48 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result4 = FUN_142398700(&tmp, zero + 15, 0);
    apArg1->m58 = 0;
    apArg1->m60 = 0;
    apArg1->m68 = 0;
    apArg1->m70 = (&result4->m0)[0];
    void* value6b = result4->m8;
    apArg1->m78 = value6b;
    ((Object3*)apArg1->m70)->vf1(value6b);
    apArg1->m80 = 0;
    apArg1->m90 = apArg2;
    apArg1->m88 = 0;
    tmp.m0->vf2(tmp.m8);
    Object2* result7 = FUN_142398700(&tmp, zero + 14, apArg3->m8);
    result7->m0->vf1(result7->m8);
    apArg1->m30->vf2(apArg1->m38);
    apArg1->m30 = (Object6*)(&result7->m0)[0];
    apArg1->m38 = (&result7->m8)[0];
    tmp.m0->vf2(tmp.m8);
    return apArg1;
}
}   // namespace f4m_14244ed30
