// src/f4staging/f4blk_141050000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410599e0
namespace f4m_1410599e0 {
extern float DAT_143721d58; // the threshold

struct FUN_1410599e0_Data
{
    uint8_t unk00[0x40];
    float   value; // 0x40
};

// Reasoned: 0 when the data's value (0x10) is below the threshold, else 4.
struct FUN_1410599e0_Owner
{
    int32_t FUN_1410599e0() const;

    uint8_t             unk00[0x10];
    FUN_1410599e0_Data* data; // 0x10
};

int32_t FUN_1410599e0_Owner::FUN_1410599e0() const
{
    int32_t result = 0;
    if (DAT_143721d58 <= data->value)
        result = 4;
    return result;
}
}   // namespace f4m_1410599e0

// @f4 0x141059f10
namespace f4m_141059f10 {
struct Actor;
struct Target;
struct Group;
struct HandleList;

float FUN_1410b6b10(Actor* actor, Target* target);
bool FUN_141054800(Group* group, Actor* actor, void* data);
bool FUN_140c66c50(Target* target, Actor* actor);
uint32_t* FUN_140d89690(Actor* actor, uint32_t* handle);
void FUN_14054d950(HandleList* list, uint32_t* handle);

struct SearchOrigin {
    uint64_t unk00;
    Actor* self;
};

struct NearbyCollector {
    uint32_t FUN_141059f10(Actor* actor);

    SearchOrigin* origin;
    Target* target;
    float* radius;
    Group** group;
    void** data;
    bool* checkDetection;
    HandleList* results;
};

// Collects actors near the target that pass the group and detection checks.
uint32_t NearbyCollector::FUN_141059f10(Actor* actor) {
    if (actor != origin->self) {
        float distance = FUN_1410b6b10(actor, target);
        if (distance < *radius * *radius) {
            if (FUN_141054800(*group, actor, *data)) {
                if (!*checkDetection || FUN_140c66c50(target, actor)) {
                    uint32_t handle;
                    FUN_14054d950(results, FUN_140d89690(actor, &handle));
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_141059f10
