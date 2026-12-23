// src/f4staging/f4blk_140e40000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <float.h>
#include <math.h>

// @f4 0x140e47140
namespace f4m_140e47140 {
class ActorValueInfo;

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

class ActorValue : public BSTSingletonImplicit<ActorValue> {
public:
    // Only the type value this function tests is named; the rest are not needed here.
    enum AVType : int32_t {
        AVTYPE_CONDITION = 5
    };

    void* vtbl;                        // +0x00
    ActorValueInfo* ActionPoints;      // +0x08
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
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    ActorValueInfo* Health;            // +0xd8
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    ActorValueInfo* Rads;              // +0x1d0
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    ActorValueInfo* Stamina;           // +0x240
};

class ActorValueInfo {
public:
    uint64_t unk0;
    uint64_t unk8;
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
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    ActorValue::AVType eAVType;        // +0x170
};

class HighProcessData {
public:
    uint64_t unk0;
    uint64_t unk8;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
    float fHealthRegenDelay;           // +0x5c
    float fConditionRegenDelay;        // +0x60
    float fStaminaRegenDelay;          // +0x64
    float fActionPointsRegenDelay;     // +0x68
    float fRadsRegenDelay;             // +0x6c
};

class AIProcess {
public:
    void* pMiddleLow;                  // +0x00
    void* pMiddleHigh;                 // +0x08
    HighProcessData* pHigh;            // +0x10

    void SetRegenDelay(const ActorValueInfo& arInfo, float afValue);
};

extern SettingT<GameSettingCollection> fConditionRegenDelayMax;
extern SettingT<GameSettingCollection> fHealthRegenDelayMax;
extern SettingT<GameSettingCollection> fStaminaRegenDelayMax;
extern SettingT<GameSettingCollection> fActionPointsRegenDelayMax;
extern SettingT<GameSettingCollection> fRadsRegenDelayMax;

// src: PC_PDB_2019 0x140e47140
void AIProcess::SetRegenDelay(const ActorValueInfo& arInfo, float afValue)
{
    if (!pHigh) {
        return;
    }
    if (arInfo.eAVType == ActorValue::AVTYPE_CONDITION) {
        if (afValue == 0.0f || afValue > pHigh->fConditionRegenDelay) {
            float fMax = fConditionRegenDelayMax.uValue.f;
            pHigh->fConditionRegenDelay = afValue < fMax ? afValue : fMax;
        }
    } else if (&arInfo == ActorValue::QInstance().Health) {
        if (afValue == 0.0f || afValue > pHigh->fHealthRegenDelay) {
            float fMax = fHealthRegenDelayMax.uValue.f;
            pHigh->fHealthRegenDelay = afValue < fMax ? afValue : fMax;
        }
    } else if (&arInfo == ActorValue::QInstance().Stamina) {
        if (afValue == 0.0f || afValue > pHigh->fStaminaRegenDelay) {
            float fMax = fStaminaRegenDelayMax.uValue.f;
            pHigh->fStaminaRegenDelay = afValue < fMax ? afValue : fMax;
        }
    } else if (&arInfo == ActorValue::QInstance().ActionPoints) {
        if (afValue == 0.0f || afValue > pHigh->fActionPointsRegenDelay) {
            float fMax = fActionPointsRegenDelayMax.uValue.f;
            pHigh->fActionPointsRegenDelay = afValue < fMax ? afValue : fMax;
        }
    } else if (&arInfo == ActorValue::QInstance().Rads) {
        if (afValue == 0.0f || afValue > pHigh->fRadsRegenDelay) {
            float fMax = fRadsRegenDelayMax.uValue.f;
            pHigh->fRadsRegenDelay = afValue < fMax ? afValue : fMax;
        }
    }
}
}   // namespace f4m_140e47140

// @f4 0x140e47570
namespace f4m_140e47570 {
extern const float DAT_142c49dd8;

struct MotionStep {
  float x, y, z;
  MotionStep operator-(const MotionStep &rhs) const {
    MotionStep v = {x - rhs.x, y - rhs.y, z - rhs.z};
    return v;
  }
  float planarSquared() const { return x * x + y * y; }
  float length() const { return sqrtf(x * x + y * y + z * z); }
};
struct MotionSample {
  MotionStep previous, current;
  float rotationX, heading, headingOffset;
};
struct MotionOutput {
  float speed, heading;
};
struct MotionHistory {
  char state[0x170];
  float stableTime;
};
struct MotionTracker {
  char state[0x10];
  MotionHistory *history;
};

// Minimum speed change and angle change are motion feedback settings.
extern float DAT_143794cf0, DAT_143794d08, DAT_143794ca0;
extern float DAT_143794d38, DAT_143794d20, DAT_143794c9c;
extern float FUN_141b8f780(const MotionStep &);
extern float FUN_141b8f7d0(const MotionStep &);

bool FUN_140e47570(MotionTracker *tracker, const MotionSample &sample, float dt,
                   MotionOutput &out) {
  bool success;
  if (tracker->history && dt > 0.0f) {
    success = true;
    float invTime = 1.0f / dt;
    float speed = sqrtf(sample.current.x * sample.current.x +
                        sample.current.y * sample.current.y) *
                  invTime;
    if (sample.current.x != 0.0f || sample.current.y != 0.0f) {

      float turn =
          FUN_141b8f780(sample.current) - sample.headingOffset - sample.heading;
      {
        const float pi = DAT_142c49dd8;
        const float lower = -3.14159265358979323846f;
        const float period = -2.0f * lower;
        if (turn > pi)
          turn = fmodf(turn - lower, period) - pi;
        else if (turn < lower)
          turn = fmodf(turn - lower, period) + pi;
      }
      MotionStep difference = sample.current - sample.previous;
      difference.x *= invTime;
      difference.y *= invTime;
      float headingChange = 0.0f;
      if (sample.current.planarSquared() > 0.1f * 0.1f &&
          sample.previous.planarSquared() > 0.1f * 0.1f) {
        float current = FUN_141b8f7d0(sample.current);
        headingChange = current - FUN_141b8f7d0(sample.previous);
        {
          const float pi = DAT_142c49dd8;
          const float lower = -3.14159265358979323846f;
          const float period = -2.0f * lower;
          if (headingChange > pi)
            headingChange = fmodf(headingChange - lower, period) - pi;
          else if (headingChange < lower)
            headingChange = fmodf(headingChange - lower, period) + pi;
        }
      }
      difference.y *= difference.y;
      difference.x *= difference.x;
      float speedDeltaSquared = difference.y + difference.x;
      tracker->history->stableTime += dt;
      const float minimumSpeedDelta = DAT_143794cf0;
      const float minimumSpeedDeltaSquared =
          minimumSpeedDelta * minimumSpeedDelta;
      if (speedDeltaSquared > minimumSpeedDeltaSquared ||
          fabsf(headingChange) > DAT_143794ca0 * DAT_143794d08)
        tracker->history->stableTime = 0.0f;
      if (tracker->history->stableTime < DAT_143794d38) {
        if (speed < DAT_143794d20) {
          speed = 0.0f;
          turn = 0.0f;
        } else {
          float limit = dt * DAT_143794c9c;
          float lower = -limit;
          if (turn > limit)
            turn = limit;
          else if (turn < lower)
            turn = lower;
        }
        out.speed = speed;
        out.heading = turn + sample.heading;
      } else {
        out.speed = sample.previous.length() * invTime;
        if (out.speed > DAT_143794d20) {
          float heading = FUN_141b8f780(sample.previous);
          if (heading != FLT_MAX)
            out.heading = heading - sample.headingOffset;
        } else {
          out.heading = sample.heading;
        }
      }
    }
  } else {
    success = false;
  }
  return success;
}
}   // namespace f4m_140e47570
