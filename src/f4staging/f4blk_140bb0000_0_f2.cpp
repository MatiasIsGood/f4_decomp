// src/f4staging/f4blk_140bb0000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140bb0960
namespace f4m_140bb0960 {
class ValueSource {
public:
    virtual void Unk00();
    virtual float GetValue();
};

struct ValueOwner {
    uint8_t unk00[0x58];
    ValueSource source;
};

struct IdAmount {
    uint32_t id;
    float amount;
};

struct IdAmountArray {
    uint64_t unk00;
    IdAmount* data;
    uint64_t unk10;
    uint32_t size;
};

struct AccumulateContext {
    ValueOwner** owner;
    IdAmountArray* totals;
};

struct Singleton {
    uint8_t unk00[0x188];
    void* first;
    uint8_t unk190[0x170];
    void* third;
    void* second;
};

class TESForm;
Singleton* FUN_14006b1f0();
uint32_t FUN_140af15e0(TESForm* form);

// Adds the owner's current value to form's running total unless form is one of the three excluded singletons.
uint32_t FUN_140bb0960(AccumulateContext* context, TESForm* form) {
    float amount = (*context->owner)->source.GetValue();
    if (form != FUN_14006b1f0()->first && form != FUN_14006b1f0()->second && form != FUN_14006b1f0()->third && amount != 0.0f) {
        uint32_t id = FUN_140af15e0(form);
        IdAmountArray* totals = context->totals;
        uint32_t index = 0xffffffff;
        uint32_t size = totals->size;
        for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
            if (id == totals->data[i].id) {
                index = i;
            }
        }
        if (index != 0xffffffff) {
            totals->data[index].amount += amount;
        }
    }
    return 1;
}
}   // namespace f4m_140bb0960

// @f4 0x140bb0f40
namespace f4m_140bb0f40 {
extern "C" __int64 FUN_14006b1f0();
extern "C" unsigned int FUN_140af15e0(__int64 actorValue);

struct ModSlotEntry
{
    unsigned int id;
    float value;
};

struct RobotModManager
{
    uint8_t pad0[0x848];
    ModSlotEntry* entries;
    uint8_t pad850[0x8];
    unsigned int count;
};

int FUN_140bb0f40(__int64* ctx, __int64 actorValue)
{
    __int64 owner = *ctx;
    __int64 obj = *(__int64*)owner;
    __int64 vt = *(__int64*)(obj + 0x58);
    float x = ((float (*)(__int64))(*(__int64*)(vt + 8)))(obj + 0x58);

    if (actorValue != *(__int64*)(FUN_14006b1f0() + 0x188)
        && actorValue != *(__int64*)(FUN_14006b1f0() + 0x308)
        && actorValue != *(__int64*)(FUN_14006b1f0() + 0x300)
        && x != 0.0f) {
        unsigned int damageType = FUN_140af15e0(actorValue);
        RobotModManager* manager = (RobotModManager*)ctx[1];
        unsigned int i = 0;
        unsigned int count = manager->count;
        unsigned int index = -1;

        if (count != 0) {
            do {
                if (index != -1)
                    break;
                if (damageType == manager->entries[i].id)
                    index = i;
                i++;
            } while (i < count);

            if (index != -1)
                manager->entries[index].value += x;
        }
    }

    return 1;
}
}   // namespace f4m_140bb0f40
