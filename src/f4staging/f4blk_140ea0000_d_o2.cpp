// src/f4staging/f4blk_140ea0000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140ead9c0
namespace f4m_140ead9c0 {
// src: reasoned - read qword at offset 0xbd8
long long FUN_140ead9c0(void* self)
{
    return *(long long*)((char*)self + 0xbd8);
}
}   // namespace f4m_140ead9c0

// @f4 0x140ead9d0
namespace f4m_140ead9d0 {
extern "C" float DAT_142d458cc;
extern "C" float DAT_145ac7bb0;

void FUN_140ead9d0()
{
    float val = DAT_142d458cc;
    DAT_145ac7bb0 = val;
}
}   // namespace f4m_140ead9d0

// @f4 0x140ead9f0
namespace f4m_140ead9f0 {
struct FUN_140ead9f0_Param
{
    uint8_t unk00[0xdfd];
    uint8_t unkdfd;
    uint8_t unkdfe;
    uint8_t unkdff;
    uint8_t unkdf0[0x1];
};

extern "C" bool FUN_140ead9f0(FUN_140ead9f0_Param* self)
{
    uint8_t val = self->unkdfe;

    if ((val & 1) != 0 || (self->unkdfd & 0x80) != 0 || (val & 2) != 0)
    {
        return true;
    }

    return false;
}
}   // namespace f4m_140ead9f0

// @f4 0x140eada20
namespace f4m_140eada20 {
struct FlaggedObject_140eada20 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02;
    uint8_t unk03;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
    uint8_t unk07;
    uint8_t unk08;
    uint8_t unk09;
    uint8_t unk0a;
    uint8_t unk0b;
    uint8_t unk0c;
    uint8_t unk0d;
    uint8_t unk0e;
    uint8_t unk0f;
    uint8_t unk10;
    uint8_t unk11;
    uint8_t unk12;
    uint8_t unk13;
    uint8_t unk14;
    uint8_t unk15;
    uint8_t unk16;
    uint8_t unk17;
    uint8_t unk18;
    uint8_t unk19;
    uint8_t unk1a;
    uint8_t unk1b;
    uint8_t unk1c;
    uint8_t unk1d;
    uint8_t unk1e;
    uint8_t unk1f;
    uint8_t unk20;
    uint8_t unk21;
    uint8_t unk22;
    uint8_t unk23;
    uint8_t unk24;
    uint8_t flag; 
};

extern FlaggedObject_140eada20* DAT_145aa4278;

void FUN_140eada20()
{
    DAT_145aa4278->flag = 1;
}
}   // namespace f4m_140eada20

// @f4 0x140eada40
namespace f4m_140eada40 {
extern const float DAT_14372da18;
extern const float DAT_14372d328;

struct Actor
{
    uint8_t unk000[0xcd4];
    float timer;  // 0xcd4

    void FUN_140eada40(float elapsed);
};

void FUN_140560d00(uint32_t entryPoint, Actor* actor, float* value);

// Restarts the timer from its base value adjusted by the perk entry point, or clears it when no time passed.
void Actor::FUN_140eada40(float elapsed)
{
    if (elapsed > 0.0f)
    {
        timer = DAT_14372da18;
        FUN_140560d00(0x17, this, &timer);
        timer = DAT_14372d328 * timer;
    }
    else
    {
        timer = 0.0f;
    }
}
}   // namespace f4m_140eada40

// @f4 0x140eadcb0
namespace f4m_140eadcb0 {
// Reasoned: runs the update only while the count at 0xce8 is nonzero.
struct FUN_140eadcb0_Object
{
    void FUN_140eaff80();
    void FUN_140eadcb0();

    uint8_t  unk000[0xce8];
    uint32_t count; // 0xce8
};

void FUN_140eadcb0_Object::FUN_140eadcb0()
{
    if (count != 0)
        FUN_140eaff80();
}
}   // namespace f4m_140eadcb0
