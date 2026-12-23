// src/f4staging/f4blk_141ba0000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include <float.h>
#include <math.h>

// @f4 0x141ba6840
namespace f4m_141ba6840 {
// Engine object-model types, declared with only what this translation unit needs.
class NiObjectNET;

class NiObject : public NiRefObject
{
public:
    virtual bool IsEqual(NiObject* pkObject);
};

class NiTimeController : public NiObject
{
public:
    unsigned short m_uFlags;            // NiTFlags<unsigned short, NiTimeController>
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;         // NiPointer<NiTimeController>

    virtual bool IsEqual(NiObject* pkObject);
};

// Compares the object identity, the flags and the key timing range of two
// controllers; the target slot only has to agree on being set or not.
// src: PC_PDB_2019 0x141ba6840
bool NiTimeController::IsEqual(NiObject* pkObject)
{
    NiTimeController* pkOther = (NiTimeController*)pkObject;

    if (!NiObject::IsEqual(pkObject)
        || m_uFlags != pkOther->m_uFlags
        || m_fFrequency != pkOther->m_fFrequency
        || m_fPhase != pkOther->m_fPhase
        || m_fLoKeyTime != pkOther->m_fLoKeyTime
        || m_fHiKeyTime != pkOther->m_fHiKeyTime)
    {
        return false;
    }

    if (m_pkTarget && !pkOther->m_pkTarget)
        return false;
    if (!m_pkTarget && pkOther->m_pkTarget)
        return false;

    return true;
}
}   // namespace f4m_141ba6840

// @f4 0x141ba6d40
namespace f4m_141ba6d40 {
extern __declspec(thread) unsigned DAT_146a8caec;
extern __declspec(thread) float DAT_146a8caf0, DAT_146a8caf4, DAT_146a8caf8,
    DAT_146a8cafc;

struct NiRefObject {
  void *vtable;
  unsigned referenceCount;
};

struct NiTimeController : NiRefObject {
  enum Cycle { Loop, Reverse, Clamp };
  unsigned short flags;
  float frequency, phase, loKeyTime, hiKeyTime;
  float startTime, lastTime, weightedLastTime;
  float ComputeScaledTime(float time);
};

// src: NiTimeController virtual table slot 46 and public class layout.
float NiTimeController::ComputeScaledTime(float time) {
  if (startTime == -FLT_MAX)
    startTime = time;
  float delta;
  if (lastTime == -FLT_MAX) {
    weightedLastTime = 0.0f;
    delta = flags & 1 ? 0.0f : time;
  } else {
    delta = time - lastTime;
  }
  lastTime = time;
  weightedLastTime += delta * frequency;
  float value = weightedLastTime + phase;
  unsigned cycle = (flags >> 1) & 3;
  const unsigned short timeFlags = flags;
  if (hiKeyTime == DAT_146a8caf0 && DAT_146a8caf4 == loKeyTime &&
      value == DAT_146a8caf8 && DAT_146a8caec == cycle)
    return DAT_146a8cafc;
  float high = hiKeyTime;
  float low = loKeyTime;
  DAT_146a8caf0 = high;
  DAT_146a8caf4 = low;
  DAT_146a8caf8 = value;
  DAT_146a8caec = cycle;
  if (high != -FLT_MAX && low != FLT_MAX) {

    switch (cycle) {
    case Loop: {
      float duration = high - low;
      if (duration != 0.0f) {
        value = low + fmodf(value - low, duration);
        if (value < low)
          value += duration;
      } else
        value = low;
      break;
    }
    case Reverse: {
      float duration = high - low;
      if (duration != 0.0f) {
        float period = 2.0f * duration;
        delta = fmodf(value, period);
        if (delta < 0.0f)
          delta += period;
        value = delta > duration ? (period - delta) + low : low + delta;
      } else
        value = low;
      break;
    }
    }
  }
  if (value > high)
    value = high;
  else if (value < low)
    value = low;
  if (static_cast<unsigned char>(timeFlags >> 4) & 1)
    value = high - (value - low);
  DAT_146a8cafc = value;
  return value;
}
}   // namespace f4m_141ba6d40
