// src/f4staging/f4blk_140690000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140695b50
namespace f4m_140695b50 {
// The updater: two enable flags, a pending task, the scale and the time the last update took.
struct U5B50Updater {
    bool unk00;               // 00
    bool enabled;             // 01
    bool active;              // 02
    char unk03[0x35];         // 03
    void* pending;            // 38
    char unk40[0x08];         // 40
    uint32_t pendingCount;    // 48
    char unk4C[0x2C];         // 4C
    float scale;              // 78
    float lastUpdateTime;     // 7C
};

extern float DAT_145b5b6d0;      // the frame time in seconds
extern float DAT_143734380;      // the most time an update may take
extern uint32_t DAT_145aa4258;   // whether updates get no time
extern float DAT_143845850;      // timer ticks per millisecond
extern float DAT_143845854;      // milliseconds per timer tick
extern float DAT_146721bac;      // the update scale factor
extern int64_t DAT_145a012e8;    // when the update started (timer ticks)
extern int64_t DAT_145a012f0;    // the update's time budget (timer ticks)
extern float DAT_1438c4fd0;      // the computed update weight

int64_t FUN_141b158f0();                                    // the timer
float FUN_1406962f0(float value, uint32_t unk);             // the update weight
void FUN_140695c80(U5B50Updater* updater, void* source);    // takes the source in
void FUN_140695f00(U5B50Updater* updater, float frameTime); // runs the update

// src: reasoned name (a time-budgeted update; the real name is not known yet).
// Unless skipped or disabled: gives the update what is left of a 35 ms frame (clamped to the maximum, none when
// updates get no time), runs it and records how long it took.
void FUN_140695b50(U5B50Updater* updater, void* source, bool skip)
{
    if (skip || !updater->enabled || !updater->active) {
        return;
    }
    const float frameTime = DAT_145b5b6d0;
    float budget = 35.0f - (frameTime * 1000.0f - updater->lastUpdateTime);
    if (!(budget > 0.0f)) {
        budget = 0.0f;
    }
    if (!(budget < DAT_143734380)) {
        budget = DAT_143734380;
    }
    if (DAT_145aa4258) {
        budget = 0.0f;
    }
    DAT_145a012e8 = FUN_141b158f0();
    DAT_145a012f0 = static_cast<int64_t>(DAT_143845850 * budget);
    DAT_1438c4fd0 = FUN_1406962f0(DAT_146721bac * updater->scale, 3);
    if (source) {
        FUN_140695c80(updater, source);
    }
    FUN_140695f00(updater, frameTime);
    if (updater->pending) {
        updater->pendingCount = 0;
    }
    updater->lastUpdateTime = static_cast<float>(FUN_141b158f0() - DAT_145a012e8) * DAT_143845854;
}
}   // namespace f4m_140695b50
