// src/f4staging/f4blk_1405a0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1405a5510
namespace f4m_1405a5510 {
// Object whose refresh request is stored as a single bit in its flag word.
struct Refreshable {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13(int mode);

    char pad0[0x50];
    uint32_t unusedBits : 3;
    uint32_t pending : 1;
    uint32_t otherBits : 28;
    char pad1[0xa0];
    float value;             // +0xfc
};

extern "C" const float DAT_142c48d68;
extern "C" const int DAT_14371bb28;
extern "C" const float DAT_142cb8f90;
extern "C" void* DAT_1458d0ac0;
extern "C" void* DAT_1458cee98;
extern "C" void* DAT_145aa4388;

extern "C" float FUN_140d1db20(void* obj);
extern "C" void FUN_140f0b670(void* a, void* b);
extern "C" void FUN_140da35a0(void* a, bool flag);

bool FUN_1405a5510(Refreshable* self)
{
    const bool pending = self->pending != 0;
    do {
        if (!pending)
            break;

        const float v = self->value;
        if (v != DAT_142c48d68) {
            const float adjusted = static_cast<float>(DAT_14371bb28) + v;
            const float scaled = FUN_140d1db20(DAT_1458d0ac0) * DAT_142cb8f90;
            if (adjusted >= scaled)
                break;
        }

        self->pending = 0;
        self->v13(2);
        FUN_140f0b670(DAT_1458cee98, self);
        FUN_140da35a0(DAT_145aa4388, true);
        return false;
    } while (false);
    return pending;
}
}   // namespace f4m_1405a5510
