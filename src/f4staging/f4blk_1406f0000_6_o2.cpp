// src/f4staging/f4blk_1406f0000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>

// @f4 0x1406f6440
namespace f4m_1406f6440 {
// BGSProcedureSandboxExecState::IsActivityFinished  // src: PDB 1.10.155

struct Calendar;
extern unsigned __int64 DAT_1458d0ac0;
extern const float DAT_142cb8f90;  // 24.0f
extern const float DAT_142cf8590;  // -24.0f

uint32_t FUN_140d1dbd0(Calendar* calendar);
float FUN_140d1dae0(Calendar* calendar);

struct BGSProcedureSandboxExecState
{
    unsigned char pad00[0xc4];
    unsigned int iActivityStartDay;   // 0xc4  // src: PDB 1.10.155
    float fActivityStartHour;         // 0xc8  // src: PDB 1.10.155
    float fActivityDuration;          // 0xcc  // src: PDB 1.10.155
    unsigned char padD0[8];
    int eActivity;                    // 0xd8  // src: PDB 1.10.155
};

bool FUN_1406f6440(BGSProcedureSandboxExecState* state, bool* abJustEndedTodayOut)
{
    unsigned int midnightsPassed = FUN_140d1dbd0(reinterpret_cast<Calendar*>(DAT_1458d0ac0));
    float hour = FUN_140d1dae0(reinterpret_cast<Calendar*>(DAT_1458d0ac0));
    bool justEndedToday = false;

    if (state->eActivity == -1)
        return true;

    unsigned int endDay = state->iActivityStartDay;
    float endTime = state->fActivityDuration + state->fActivityStartHour;
    while (endTime >= DAT_142cb8f90)
    {
        endTime = endTime + DAT_142cf8590;
        ++endDay;
    }

    if (midnightsPassed == endDay)
    {
        if (!(hour >= endTime))
            return false;
        justEndedToday = true;
    }
    else if (midnightsPassed < endDay)
    {
        return false;
    }

    if (abJustEndedTodayOut != nullptr)
        *abJustEndedTodayOut = justEndedToday;
    return true;
}
}   // namespace f4m_1406f6440

// @f4 0x1406f6500
namespace f4m_1406f6500 {
extern const float DAT_142cb8f90;   // 24.0f
extern const float DAT_142cf8590;   // -24.0f
class Calendar {
public:
    uint32_t GetMidnightsPassed() const;
    float FUN_140d1dae0() const;   // Calendar::GetHour
};
extern Calendar* DAT_1458d0ac0;   // Calendar singleton
class BGSProcedureSandboxExecState {
public:
    virtual ~BGSProcedureSandboxExecState();
protected:
    bool IsActivityActive() const;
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
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint32_t unkc0;
    uint32_t uiStartDay;     // c4
    float fStartHour;        // c8
    float fDuration;         // cc
    uint64_t unkd0;
    int32_t iActivity;       // d8
};

// src: PC_PDB_2019 0x1406f6500
bool BGSProcedureSandboxExecState::IsActivityActive() const {
    uint32_t uiDay = DAT_1458d0ac0->GetMidnightsPassed();
    float fHour = DAT_1458d0ac0->FUN_140d1dae0();
    if (iActivity == -1)
        return true;
    float fStart = fStartHour;
    uint32_t uiEndDay = uiStartDay;
    float fEnd = fStart + fDuration;
    while (fEnd >= DAT_142cb8f90) {
        fEnd += DAT_142cf8590;
        ++uiEndDay;
    }
    if (uiDay < uiStartDay || uiDay > uiEndDay)
        return false;
    if (uiDay == uiStartDay && !(fHour >= fStart))
        return false;
    if (uiDay == uiEndDay && fHour >= fEnd)
        return false;
    return true;
}
}   // namespace f4m_1406f6500

// @f4 0x1406f65b0
namespace f4m_1406f65b0 {
class Calendar {
public:
    unsigned GetMidnightsPassed() const;
};

extern Calendar* DAT_1458d0ac0;
extern "C" float FUN_140d1dae0(const Calendar* calendar);

class AiFormulas {
public:
    static void ComputeRandomSandboxActivityStartAndDuration(int activity, float& start, float& duration);
};

class BGSProcedureSandboxExecState {
protected:
    bool IsActivityFinished(bool* endedToday);
    void SetUpNextActivity();

private:
    char previousState[0xc4];
    unsigned activityDay;
    float activityStart;
    float activityDuration;
    char activityData[8];
    int activity;
};

// src: PC_PDB_2019 0x1406f65b0
void BGSProcedureSandboxExecState::SetUpNextActivity() {
    bool endedToday = false;
    if (!IsActivityFinished(&endedToday))
        return;
    const unsigned today = DAT_1458d0ac0->GetMidnightsPassed();
    const float hour = FUN_140d1dae0(DAT_1458d0ac0);
    const bool avoidRepeat = endedToday;
    float start = FLT_MAX;
    float duration = FLT_MAX;
    float bestDelay = FLT_MAX;
    float bestStart = FLT_MAX;
    float bestDuration = FLT_MAX;
    unsigned bestDay = 0;
    int bestActivity = -2;
    bool found = false;

    for (int candidate = 0; candidate < 4; ++candidate) {
        AiFormulas::ComputeRandomSandboxActivityStartAndDuration(candidate, start, duration);
        const bool passed = hour >= start + duration;
        if (avoidRepeat && !passed && candidate == activity)
            continue;

        const float delay = (passed ? start + 24.0f : start) - hour;
        const bool startsNow = !(delay > 0.0f);
        if (startsNow || !(delay >= bestDelay)) {
            bestDelay = delay;
            bestActivity = candidate;
            bestStart = start;
            bestDay = passed ? today + 1 : today;
            bestDuration = duration;
            found = true;
            if (startsNow)
                break;
        }
    }

    if (found) {
        activityStart = bestStart;
        activityDuration = bestDuration;
        activity = bestActivity;
        activityDay = bestDay;
    }
}
}   // namespace f4m_1406f65b0
