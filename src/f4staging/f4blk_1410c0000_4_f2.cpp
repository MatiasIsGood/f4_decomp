// src/f4staging/f4blk_1410c0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1410c4df0
namespace f4m_1410c4df0 {
extern "C" const volatile float DAT_142c4b1f4;
extern "C" const volatile float DAT_145ac7a08;

class CombatBehaviorThread
{
public:
    void Ascend();
    void Descend(unsigned int aFailed);
    void SetFailed(bool aFailed);

    char pad[0x148];
    int state;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

struct AITimer
{
    float startTime;
    float duration;
};

// src: PC_PDB_2019 0x1410c4df0
class CombatBehaviorRepeat
{
public:
    void Update();

    unsigned int Flags;
    float fRepeatTime;
    AITimer RepeatTimer;
};

void CombatBehaviorRepeat::Update()
{
    const float invalidTime = DAT_142c4b1f4;
    if (invalidTime < RepeatTimer.duration)
    {
        const float elapsed = DAT_145ac7a08 - RepeatTimer.startTime;
        if (elapsed >= RepeatTimer.duration)
        {
            RepeatTimer.startTime = -3.402823466e38f;
            RepeatTimer.duration = -3.402823466e38f;
            DAT_146a8c8f0->Descend(false);
        }
        return;
    }

    CombatBehaviorThread* const thread = DAT_146a8c8f0;
    bool stateIsOne = (thread->state == 1);
    unsigned int shift = 1u;
    bool bitOne = (Flags >> shift) & 1u;
    bool failed = (stateIsOne && bitOne) || (!stateIsOne && (Flags & 1u));
    if (failed)
    {
        thread->SetFailed(false);
    }
    else
    {
        thread->Ascend();
        return;
    }

    const float repeatTime = fRepeatTime;
    if (repeatTime > 0.0f)
    {
        RepeatTimer.startTime = DAT_145ac7a08;
        RepeatTimer.duration = repeatTime;
    }
    else
    {
        DAT_146a8c8f0->Descend(false);
    }
}
}   // namespace f4m_1410c4df0
