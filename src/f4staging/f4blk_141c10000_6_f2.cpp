// src/f4staging/f4blk_141c10000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <string.h>
#include <float.h>
#include <math.h>

// @f4 0x141c16020
namespace f4m_141c16020 {
struct KeyString {
  const char *entry;
};
extern const char *FUN_141b41fe0(const KeyString *);
struct TextKey {
  float time;
  KeyString text;
  const char *name() const { return FUN_141b41fe0(&text); }
};
struct TextKeyData {
  char extraData[0x18];
  unsigned count;
  TextKey *keys;
};
struct Sequence {
  char objectData[0x38];
  TextKeyData *textKeys;
  char timingData[8];
  float start, end;
};
extern float FUN_141c16330(Sequence *, float, bool);
extern const char *DAT_14384a408;
extern unsigned DAT_14384a410;

float FUN_141c16020(Sequence *target, Sequence *source, float time) {
  float scaled = FUN_141c16330(source, time, false);
  unsigned count = source->textKeys->count;
  TextKey *keys = source->textKeys->keys;
  TextKey *first = 0, *before = 0, *after = 0, *last = 0;
  for (unsigned i = 0; i < count; ++i) {
    TextKey *key = &keys[i];
    const char *name = key->name();
    if (name && !_strnicmp(name, DAT_14384a408, DAT_14384a410)) {
      if (!first)
        first = key;
      last = key;
      if (scaled > keys[i].time)
        before = key;
      else if (!after)
        after = key;
    }
  }
  float phase = 0.0f;
  bool wrapped = false;
  if (after) {
    if (before) {
      float low = before->time;
      float high = after->time;
      phase = (scaled - low) / (high - low);
    } else {
      before = last;
      float low = (source->start - source->end) + last->time;
      float high = after->time;
      phase = (scaled - low) / (high - low);
    }
  } else if (before) {
    float low = before->time;
    float high = (source->end - source->start) + first->time;
    phase = (scaled - low) / (high - low);
    after = first;
    wrapped = true;
  }
  TextKey *loKey = 0;
  TextKey *hiKey = 0;
  count = target->textKeys->count;
  keys = target->textKeys->keys;
  bool foundLo = before == 0;
  bool foundHi = after == 0;
  for (unsigned i = 0; i < count; ++i) {
    if (foundLo && foundHi)
      break;
    if (!foundLo && !_stricmp(keys[i].name(), before->name())) {
      loKey = &keys[i];
      foundLo = true;
    }
    if (!foundHi && !_stricmp(keys[i].name(), after->name())) {
      hiKey = &keys[i];
      foundHi = true;
    }
  }
  float hi = 0, lo = 0;
  if (loKey == hiKey) {
    lo = loKey->time;
    hi = hiKey->time;
    if (wrapped)
      hi += target->end - target->start;
    else
      lo -= target->end - target->start;
  } else {
    if (hiKey)
      hi = hiKey->time;
    if (loKey)
      lo = loKey->time;
    if (lo > hi)
      hi += target->end - target->start;
  }
  float mapped = lo + (hi - lo) * phase;
  if (mapped < target->start)
    mapped += target->end - target->start;
  else if (mapped > target->end)
    mapped -= target->end - target->start;
  return mapped;
}
}   // namespace f4m_141c16020

// @f4 0x141c16330
namespace f4m_141c16330 {
// src: PC_PDB_2019 0x141c16330 (function name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// src: PDB 1.10.155 (NiFmod and its parameters)
inline float NiFmod(float fNumerator, float fDenominator)
{
    return fmodf(fNumerator, fDenominator);
}

// src: PDB 1.10.155 (the cycle types with their literal values)
class NiTimeController
{
public:
    enum CycleType
    {
        LOOP = 0,
        REVERSE = 1,
        CLAMP = 2,
        MAX_CYCLE_TYPES = 3
    };
};

// src: PDB 1.10.155 (members, ComputeScaledTime and its parameters)
class NiControllerSequence
{
public:
    float ComputeScaledTime(float fTime, bool bStoreLastTime);

private:
    uint8_t unknown000[0x40];
    NiTimeController::CycleType m_eCycleType;
    float m_fFrequency;
    float m_fBeginKeyTime;
    float m_fEndKeyTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fLastScaledTime;
};

// fTime in the sequence's own key time: advanced from the last update at the sequence's frequency, wrapped into the
// span from the first to the last key for a looping sequence, then clamped to that span. With bStoreLastTime the times
// are kept for the next update.
float NiControllerSequence::ComputeScaledTime(float fTime, bool bStoreLastTime)
{
    float weightedTime = m_fWeightedLastTime;
    float elapsed;
    if (m_fLastTime == -FLT_MAX)
    {
        weightedTime = 0.0f;
        elapsed = fTime;
    }
    else
    {
        elapsed = fTime - m_fLastTime;
    }

    weightedTime += elapsed * m_fFrequency;
    float scaledTime = weightedTime;

    switch (m_eCycleType)
    {
        case NiTimeController::LOOP:
        {
            float span = m_fEndKeyTime - m_fBeginKeyTime;
            if (span != 0.0f)
            {
                // into the span, measured from the first key; a time exactly at the last key stays there
                float sinceBegin = scaledTime - m_fBeginKeyTime;
                if (sinceBegin != span)
                {
                    scaledTime = NiFmod(sinceBegin, span) + m_fBeginKeyTime;
                }
                else
                {
                    scaledTime = m_fEndKeyTime;
                }

                if (scaledTime < m_fBeginKeyTime)
                {
                    scaledTime += span;
                }
            }
            else
            {
                scaledTime = m_fBeginKeyTime;
            }
            break;
        }
        case NiTimeController::CLAMP:
            break;
        default:
            break;
    }

    if (scaledTime > m_fEndKeyTime)
    {
        scaledTime = m_fEndKeyTime;
    }
    else if (scaledTime < m_fBeginKeyTime)
    {
        scaledTime = m_fBeginKeyTime;
    }

    if (bStoreLastTime)
    {
        m_fWeightedLastTime = weightedTime;
        m_fLastTime = fTime;
        m_fLastScaledTime = scaledTime;
    }

    return scaledTime;
}
}   // namespace f4m_141c16330
