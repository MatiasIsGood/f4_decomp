// src/f4staging/f4blk_140660000_3_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140663c30
namespace f4m_140663c30 {
class ActorValueOwner
{
 public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(void* value) const;
};

class ActorValue
{
 public:
    unsigned char pad00[0x238];
    void* value;
};

ActorValue& FUN_14006b1f0(void);

extern const float DAT_14372c6f0;
extern const float DAT_14372c750;
extern const float DAT_14372c6d8;
extern const float DAT_142c48d60;
extern const float DAT_14372c708;
extern const float DAT_142c4b198;

class GamePlayFormulas
{
 public:
    static float GetActorWalkSpeed(ActorValueOwner* apActor, float afEquippedWeight, bool abSneaking);
};

// src: PC_PDB_2019 0x140663c30
float GamePlayFormulas::GetActorWalkSpeed(ActorValueOwner* apActor, float afEquippedWeight, bool abSneaking)
{
    float maxWeight = DAT_14372c6f0;
    float speed = DAT_14372c750;
    float weight = afEquippedWeight;

    if (weight > maxWeight)
        weight = maxWeight;

    float range = maxWeight - DAT_14372c6d8;
    float ratio = (DAT_14372c6d8 + weight) / range;
    speed *= DAT_142c48d60 - ratio * DAT_14372c708;

    ActorValue& actorValue = FUN_14006b1f0();
    float value = apActor->GetActorValue(actorValue.value);
    value *= DAT_142c4b198;

    if (value > 0.0f)
        speed *= value;

    if (speed < 0.0f)
        return 0.0f;

    return speed;
}
}   // namespace f4m_140663c30

// @f4 0x140663f00
namespace f4m_140663f00 {
extern float DAT_14372b3b8;
extern float DAT_14372b3d0;

float FUN_140663f00(float first, float second, float third)
{
    if (first == 0.0f)
        return 0.0f;
    return DAT_14372b3b8 * second + first + DAT_14372b3d0 * third;
}
}   // namespace f4m_140663f00
