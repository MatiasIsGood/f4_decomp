// src/f4staging/f4blk_1410b0000_b_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1410bb020
namespace f4m_1410bb020 {
typedef uint64_t code_t(...);

struct CombatRange
{
    float minRange; // +0x0
    float maxRange; // +0x4
};

struct LambdaClosure
{
    uint64_t field0; // +0x0
    uint64_t field8; // +0x8
    uint64_t field10; // +0x10

    uint64_t FUN_1410bb020(uint64_t apArg2);
};

void FUN_1410b7a30(uint64_t actor, uint64_t item, CombatRange* range, void* form);
extern "C" uint64_t FUN_1410b8170(uint64_t);

uint64_t LambdaClosure::FUN_1410bb020(uint64_t apArg2)
{
    LambdaClosure& self = *this;
    char enabled = (char)FUN_1410b8170(apArg2);
    if (enabled != 0) {
        uint64_t* __restrict actorPtr = ((uint64_t**)self.field8)[0];
        __declspec(align(8)) uint64_t rangeBits = 0;
        FUN_1410b7a30(*(0 + actorPtr), apArg2, (CombatRange*)&rangeBits, 0);
        float value = *(float*)self.field10;
        float limit = *(float*)((uint8_t*)&rangeBits + 4);
        if (value <= limit) {
            value = limit;
        }
        *(float*)self.field10 = value;
    }
    return 1;
}
}   // namespace f4m_1410bb020

// @f4 0x1410bb320
namespace f4m_1410bb320 {
typedef uint64_t code_t(...);

struct CombatRange
{
    float minRange; // +0x0
    float maxRange; // +0x4
};

struct LambdaClosure
{
    uint64_t field0; // +0x0
    uint64_t field8; // +0x8
    uint64_t field10; // +0x10

    uint64_t FUN_1410bb320(uint64_t apArg2);
};

void FUN_1410b7a30(uint64_t actor, uint64_t item, CombatRange* range, void* form);
uint64_t FUN_1410ba610(uint64_t);

uint64_t LambdaClosure::FUN_1410bb320(uint64_t apArg2)
{
    char enabled = (char)FUN_1410ba610(this->field0);
    if (enabled != 0) {
        uint64_t* __restrict actorPtr = ((uint64_t**)this->field8)[0];
        uint64_t rangeBits = 0;
        FUN_1410b7a30(actorPtr[0], apArg2, (CombatRange*)&rangeBits, 0);
        float value = *(float*)this->field10;
        float limit = *(float*)((uint8_t*)&rangeBits + 4);
        if (value <= limit) {
            value = limit;
        }
        *(float*)this->field10 = value;
    }
    return 1;
}
}   // namespace f4m_1410bb320
