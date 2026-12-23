// src/f4staging/f4blk_140800000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140800120
namespace f4m_140800120 {
class MeasureSource;
class MeasureTarget;

// src: reasoned name. Measures between two objects, writing two float results; returns whether it succeeded.
bool FUN_1407fff40(MeasureSource* source, MeasureTarget* target, float* primary, float* secondary, bool flag);

// The same measurement when only the first result is wanted.
bool FUN_140800120(MeasureSource* source, MeasureTarget* target, float* primary, bool flag)
{
    float unused;
    return FUN_1407fff40(source, target, primary, &unused, flag);
}
}   // namespace f4m_140800120

// @f4 0x140800520
namespace f4m_140800520 {
struct MotionPoint {
    float x, y, z;
    MotionPoint() {}
    MotionPoint(float x, float y, float z) : x(x), y(y), z(z) {}
    MotionPoint(const MotionPoint& p) : x(p.x), y(p.y), z(p.z) {}
    MotionPoint& operator=(const MotionPoint& p) {
        x = p.x; y = p.y; z = p.z; return *this;
    }
    MotionPoint operator-(const MotionPoint& p) const {
        return MotionPoint(x - p.x, y - p.y, z - p.z);
    }
    MotionPoint operator*(float weight) const {
        return MotionPoint(x * weight, y * weight, z * weight);
    }
    void operator+=(const MotionPoint& p) { x += p.x; y += p.y; z += p.z; }
};
extern const MotionPoint DAT_145c08da0;
struct MotionSamples {
    unsigned __int64 taggedData;
    unsigned count;
    bool hasTaggedStorage() const { return (static_cast<unsigned char>(taggedData) & 1) != 0; }
    const MotionPoint& last() const;
};
extern const MotionPoint* FUN_141610730(const MotionSamples*);
inline const MotionPoint& MotionSamples::last() const {
    if (count > static_cast<unsigned>(!hasTaggedStorage()))
        return reinterpret_cast<const MotionPoint*>(taggedData & ~1ULL)[count - 1];
    return *FUN_141610730(this);
}
struct MotionTrack {
    void* type;
    MotionSamples samples;
    char trackState[0x18];
    float duration;
};
struct MotionClip {
    char playback[12];
    float offset;
    bool loop, mirror;
};
struct MotionContribution {
    MotionClip* clip;
    MotionTrack* track;
    float rate, weight;
    unsigned __int64 state;
};
struct MotionBlend {
    void* type;
    MotionContribution* entries;
    unsigned capacity, allocatorState, count;
};
extern void FUN_141610600(MotionTrack*, float, MotionPoint&);
bool FUN_140800520(const MotionBlend* blend, MotionPoint& output) {
    output = DAT_145c08da0;
    bool contributed = false;
    for (unsigned i = 0; i < blend->count; ++i) {
        if (!(blend->entries[i].weight <= 0.0f) && blend->entries[i].track && blend->entries[i].clip) {
            MotionPoint endpoint = !(blend->entries[i].rate < 0) ? blend->entries[i].track->samples.last() : DAT_145c08da0;
            MotionPoint sampled = DAT_145c08da0;
            float rate = blend->entries[i].rate;
            float time = rate > 0 ? rate * 0.0f + blend->entries[i].clip->offset
                                  : rate * 0.0f + blend->entries[i].track->duration - blend->entries[i].clip->offset;
            FUN_141610600(blend->entries[i].track, time, sampled);
            MotionPoint delta = (endpoint - sampled) * blend->entries[i].weight;
            if (blend->entries[i].clip->mirror)
                delta.x = -delta.x;
            output += delta;
            contributed = true;
        }
    }
    return contributed;
}
}   // namespace f4m_140800520

// @f4 0x140800dc0
namespace f4m_140800dc0 {
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3() {}
  NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
  NiPoint3(const NiPoint3 &pt) : x(pt.x), y(pt.y), z(pt.z) {}
  NiPoint3 &operator=(const NiPoint3 &pt) {
    x = pt.x;
    y = pt.y;
    z = pt.z;
    return *this;
  }
  NiPoint3 operator-(const NiPoint3 &pt) const {
    return NiPoint3(x - pt.x, y - pt.y, z - pt.z);
  }
  NiPoint3 &operator*=(float fScalar) {
    x *= fScalar;
    y *= fScalar;
    z *= fScalar;
    return *this;
  }
  NiPoint3 &operator-=(const NiPoint3 &pt) {
    x -= pt.x;
    y -= pt.y;
    z -= pt.z;
    return *this;
  }
  NiPoint3 operator*(float fScalar) const {
    return NiPoint3(x * fScalar, y * fScalar, z * fScalar);
  }
};
extern const NiPoint3 DAT_145c08da0;

struct InterpolatorSamples {
  unsigned __int64 taggedData;
  unsigned count;
  bool hasTaggedStorage() const {
    return (static_cast<unsigned char>(taggedData) & 1) != 0;
  }
  const NiPoint3 &last() const;
};
extern const NiPoint3 *FUN_141610730(const InterpolatorSamples *);
inline const NiPoint3 &InterpolatorSamples::last() const {
  if (count > static_cast<unsigned>(!hasTaggedStorage()))
    return reinterpret_cast<const NiPoint3 *>(taggedData & ~1ULL)[count - 1];
  return *FUN_141610730(this);
}

class BoundAnimationData {
public:
  void *type;
  InterpolatorSamples Translations;
  char animation[0x18];
  float duration;
  void GetTranslationAtTime(float afDelta, NiPoint3 &arOut) const;
};

struct ClipTiming {
  char playback[12];
  float offset;
  bool loop, mirror;
};

template <class T> class BSScrapArray {
public:
  void *heap;
  T *data;
  unsigned __int64 capacity;
  unsigned size;
};

namespace AnimationSystemUtils {
struct UtilsClipData {
  ClipTiming *clip;
  BoundAnimationData *bound;
  float speed;
  float weight;
  unsigned __int64 state;
  float TimeAt(float afTime) const {
    return speed > 0 ? speed * afTime + clip->offset
                     : speed * afTime + bound->duration - clip->offset;
  }
};

// src: PC_PDB_2019 0x140800dc0
void GetTranslationFromClipData(const BSScrapArray<UtilsClipData> &arClipData,
                                float afTime, NiPoint3 &arOut) {
  arOut = DAT_145c08da0;
  for (unsigned i = 0; i < arClipData.size; ++i) {
    if (arClipData.data[i].bound && arClipData.data[i].clip) {
      NiPoint3 niptempTranslation = DAT_145c08da0;
      arClipData.data[i].bound->GetTranslationAtTime(
          arClipData.data[i].TimeAt(afTime), niptempTranslation);
      if (arClipData.data[i].speed < 0)
        niptempTranslation -= arClipData.data[i].bound->Translations.last();
      niptempTranslation *= arClipData.data[i].weight;
      float fX = niptempTranslation.x;
      if (arClipData.data[i].clip->mirror)
        fX = -fX;
      arOut.x += fX;
      arOut.y += niptempTranslation.y;
      arOut.z += niptempTranslation.z;
    }
  }
}
} // namespace AnimationSystemUtils
}   // namespace f4m_140800dc0

// @f4 0x140800fc0
namespace f4m_140800fc0 {
struct MotionPoint {
    float x, y, z;
    MotionPoint() {}
    MotionPoint(float x, float y, float z) : x(x), y(y), z(z) {}
    MotionPoint(const MotionPoint& p) : x(p.x), y(p.y), z(p.z) {}
    MotionPoint& operator=(const MotionPoint& p) {
        x = p.x; y = p.y; z = p.z; return *this;
    }
    MotionPoint operator-(const MotionPoint& p) const {
        return MotionPoint(x - p.x, y - p.y, z - p.z);
    }
    MotionPoint operator*(float weight) const {
        return MotionPoint(x * weight, y * weight, z * weight);
    }
};
extern const MotionPoint DAT_145c08da0;
struct MotionSamples {
    unsigned __int64 taggedData;
    unsigned count;
};
struct MotionTrack {
    void* type;
    MotionSamples samples;
    char trackState[0x18];
    float duration;
};
struct MotionClip {
    char playback[12];
    float offset;
    bool loop, mirror;
};
struct MotionContribution {
    MotionClip* clip;
    MotionTrack* track;
    float rate, weight;
    unsigned __int64 state;
};
struct MotionBlend {
    void* type;
    MotionContribution* entries;
    unsigned capacity, allocatorState, count;
};
extern void FUN_141610600(MotionTrack*, float, MotionPoint&);
extern float FUN_140800140(const MotionBlend*);
inline float sampleTime(const MotionContribution& entry, float time) {
    return entry.rate > 0 ? entry.rate * time + entry.clip->offset
                          : entry.rate * time + entry.track->duration - entry.clip->offset;
}
void FUN_140800fc0(const MotionBlend* blend, float time, MotionPoint& velocity) {
    velocity = DAT_145c08da0;
    const float sampleInterval = 0.03333f;
    float duration = FUN_140800140(blend);
    if (duration >= sampleInterval) {
        if (time > duration)
            time = duration;
        else if (!(time >= sampleInterval))
            time = sampleInterval;
        float previousTime = time - sampleInterval;
        for (unsigned i = 0; i < blend->count; ++i) {
            if (blend->entries[i].track && blend->entries[i].clip) {
                MotionPoint previous = DAT_145c08da0;
                MotionPoint current = DAT_145c08da0;
                FUN_141610600(blend->entries[i].track, sampleTime(blend->entries[i], previousTime), previous);
                FUN_141610600(blend->entries[i].track, sampleTime(blend->entries[i], time), current);
                velocity = (current - previous) * (1.0f / sampleInterval);
            }
        }
    }
}
}   // namespace f4m_140800fc0
