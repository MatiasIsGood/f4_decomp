// src/f4staging/f4blk_140ea0000_b_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140eabf20
namespace f4m_140eabf20 {
class ActorValueInfo;

// The set of standard actor values; the one at +0xD0 is experience.
struct ActorValueList {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    ActorValueInfo* experience;
};

ActorValueList* FUN_14006b1f0() throw();
// The experience needed to reach a level.
float FUN_140664b30(uint32_t level) throw();

// The interface an actor's values are read and changed through.
class ActorValueOwner {
public:
    virtual void Slot00() throw();
    virtual float GetValue(ActorValueInfo* info) throw();
    virtual void Slot02() throw();
    virtual void Slot03() throw();
    virtual void Slot04() throw();
    virtual void ModValue(ActorValueInfo* info, float amount) throw();
};

struct Actor;
uint16_t FUN_140d79e90(Actor* actor) throw();

struct Actor {
    void FUN_140eabf20() throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    ActorValueOwner valueOwner;
};

// Keeps the actor's experience inside the range of its level: raised to just past the level's threshold when it
// is below, and bumped by one when it has reached the next level's.
void Actor::FUN_140eabf20() throw()
{
    uint16_t level = FUN_140d79e90(this);
    float needed = FUN_140664b30(level);
    float next = FUN_140664b30(level + 1);
    ActorValueInfo* experienceInfo = FUN_14006b1f0()->experience;
    float experience = valueOwner.GetValue(experienceInfo);
    if (!(experience >= needed)) {
        ActorValueInfo* info = FUN_14006b1f0()->experience;
        valueOwner.ModValue(info, needed - experience + 1.0f);
    } else if (experience >= next) {
        ActorValueInfo* info = FUN_14006b1f0()->experience;
        valueOwner.ModValue(info, 1.0f);
    }
}
}   // namespace f4m_140eabf20
