// src/f4staging/f4blk_1404d0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1404db9b0
namespace f4m_1404db9b0 {
struct Sub_1404db9b0
{
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual bool Check(uint32_t id);
};

struct Actor_1404db9b0
{
    char pad00[0x1a];
    uint8_t type;                       // 0x1a
    char pad1b[0x1e0 - 0x1b];
    Sub_1404db9b0 sub;                  // 0x1e0
};

struct Ref_1404db9b0
{
    Actor_1404db9b0* actor;
};

struct Values_1404db9b0
{
    uint32_t* id;
    float* value;
};

extern const float DAT_142c48d60;
bool FUN_1401a6c20(Ref_1404db9b0* ref, void* arg) throw();

struct Cond_1404db9b0
{
    Values_1404db9b0* values;

    int FUN_1404db9b0(Ref_1404db9b0* ref);
};

int Cond_1404db9b0::FUN_1404db9b0(Ref_1404db9b0* ref)
{
    if (!FUN_1401a6c20(ref, 0))
        return 1;
    Values_1404db9b0* v = values;
    Actor_1404db9b0* actor = ref->actor;
    if (actor->type == 0x1d)
    {
        if (actor->sub.Check(*v->id))
            *v->value = 1.0f;
    }
    if (DAT_142c48d60 == *v->value)
        return 0;
    return 1;
}
}   // namespace f4m_1404db9b0

// @f4 0x1404dbb50
namespace f4m_1404dbb50 {
// src: PC_PDB_2019 0x1404dbb50 (declaration types; members are read and written at byte offsets)

extern float DAT_142c48d60;
int32_t FUN_1404b07c0(uint8_t*, uint8_t*);

uint32_t FUN_1404dbb50(uint8_t* a0, uint8_t* a1)
{
    float v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint64_t t3;
    uint64_t t4;
    int32_t r5;
    t0 = *(uint64_t*)(a1);
    if ((*(uint8_t*)((uint8_t*)(uint8_t*)t0 + 0x1a) == (uint8_t)*(uint8_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a0)))) {
        t1 = *(uint64_t*)(a0 + 0x8);
        t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1);
        t3 = *(uint64_t*)((uint8_t*)(uint8_t*)t2 + 0x8);
        t4 = *(uint64_t*)((uint8_t*)(uint8_t*)t3);
        r5 = FUN_1404b07c0((uint8_t*)t4, (uint8_t*)t0);
        if (((int32_t)r5 >= 0)) {
            v0 = DAT_142c48d60;
        } else {
            v0 = 0.0f;
        }
        *(float*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)t2)) = v0;
        return (uint32_t)(v0 <= 0.0f);
    } else {
        return 1;
    }
}
}   // namespace f4m_1404dbb50
