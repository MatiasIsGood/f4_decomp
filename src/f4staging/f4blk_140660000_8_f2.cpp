// src/f4staging/f4blk_140660000_8_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <stdint.h>
#include <string.h>

// @f4 0x1406683c0
namespace f4m_1406683c0 {
extern const float DAT_1437333e0;
extern const unsigned int DAT_1437333f8;
extern const unsigned int DAT_143733410;

template<class T> inline T Smaller(const T& a, const T& b) { return a < b ? a : b; }
template<class T> inline T Larger(const T& a, const T& b) { return a > b ? a : b; }

class BSFaceGenAnimationData
{
protected:
    void BlinkEyes(float afAmount);
private:
    unsigned char unk00[0x18];
    float CurrentMorphData[54];
    float CurrentSpeechMorphData[54];
    float CurrentEmotionalStateData[54];
    float fCurrentSpeechTime;
    unsigned int EmotionalIdleHandle;
    int eBlinkState;
    float fBlinkTime;
    float fLidsFollowingEyes;

    void SetMorph(unsigned int index, float value)
    {
        CurrentMorphData[index] = 0.0f > value ? 0.0f : value;
    }
};

// src: PC_PDB_2019 0x1406683c0
void BSFaceGenAnimationData::BlinkEyes(float afAmount)
{
    const float maximum = DAT_1437333e0;
    const float interpolated = fLidsFollowingEyes + (maximum - fLidsFollowingEyes) * afAmount;
    const float blink = Larger(Smaller(maximum, interpolated), 0.0f);
    SetMorph(DAT_1437333f8, blink);
    SetMorph(DAT_143733410, blink);
}
}   // namespace f4m_1406683c0

// @f4 0x140668780
namespace f4m_140668780 {
extern "C" void FUN_1400244d0(BSSpinLock* self, uint32_t flag);
extern "C" void FUN_142936d38(void* dst, int val, size_t size);

struct SpinLock_140668780 {
    uint32_t owningThread;
    volatile long lockCount;
};

struct Cls_140668780 {
    uint8_t unk00[0xf0];
    uint8_t unk_f0[0x1c4];
    SpinLock_140668780 lock_2b4;
};

extern "C" void FUN_140668780(Cls_140668780* self, float arg)
{
    SpinLock_140668780* lock = &self->lock_2b4;
    FUN_1400244d0(reinterpret_cast<BSSpinLock*>(lock), 0);
    if (arg == 0.0f) {
        FUN_142936d38(&self->unk_f0, 0, 0xd8);
    }
    long count = lock->lockCount;
    long next = count - 1;
    if (next == 0) {
        lock->owningThread = static_cast<uint32_t>(next);
        _mm_mfence();
        _InterlockedCompareExchange(&lock->lockCount, next, count);
    } else {
        _InterlockedDecrement(&lock->lockCount);
    }
}
}   // namespace f4m_140668780

// @f4 0x1406689a0
namespace f4m_1406689a0 {
extern float DAT_1437333c8;

void FUN_1406689a0(uint64_t arg1, float arg2)
{
    const float value1 = *reinterpret_cast<const float*>(arg1 + 0x2b0);
    if (!(arg2 == value1)) {
        const float value91 = DAT_1437333c8;
        *reinterpret_cast<uint8_t*>(arg1 + 0x2d9) = 1;
        *reinterpret_cast<float*>(arg1 + 0x2b0) = (value91 * arg2);
    }
}
}   // namespace f4m_1406689a0

// @f4 0x1406689d0
namespace f4m_1406689d0 {
struct BSFaceGenAnimationData {
  void *controller, *animator, *model;
  float morphs[54], procedural[54], animation[54];
  unsigned channelFlags, sequence;
  unsigned blinkState;
  float blinkTimer, openValue;
  BSSpinLock lock;
  unsigned settings;
  void *dialogue, *expression, *queued;
  bool dirty, active, paused, forceClosed;
  void setMorph(unsigned i, float weight) {
    morphs[i] = !(0.0f <= weight) ? 0.0f : weight;
  }
};
extern unsigned DAT_1437333f8, DAT_143733410;
extern float DAT_1437333e0;
extern void FUN_1400244d0(BSSpinLock *, const char *);
extern void FUN_140668170(BSFaceGenAnimationData *, float);
extern void FUN_140668780(BSFaceGenAnimationData *, float);
extern void FUN_1409c15c0(float *, unsigned *, float);
extern bool FUN_140667e50(BSFaceGenAnimationData *, float);
extern void FUN_140668040(BSFaceGenAnimationData *);
bool FUN_1406689d0(BSFaceGenAnimationData *face, float delta,
                   bool updateBlink) {
  BSSpinLock &lock = face->lock;
  FUN_1400244d0(&lock, 0);
  face->dirty = false;
  if (updateBlink)
    FUN_140668170(face, delta);
  if (face->forceClosed &&
      (face->morphs[DAT_1437333f8] < DAT_1437333e0 ||
       face->morphs[DAT_143733410] < DAT_1437333e0) &&
      face->blinkState != 4) {
    FUN_140668780(face, 0);
    float limit = DAT_1437333e0;
    float value = face->openValue + (limit - face->openValue);
    float capped = limit < value ? limit : value;
    float weight = capped > 0 ? capped : 0;
    face->setMorph(DAT_1437333f8, weight);
    face->setMorph(DAT_143733410, weight);
    face->dirty = true;
    face->blinkState = 4;
    face->blinkTimer = 0;
  }
  float left = face->morphs[DAT_1437333f8];
  float right = face->morphs[DAT_143733410];
  if (delta > 0) {
    FUN_1409c15c0(face->animation, &face->sequence, delta);
    if (!face->forceClosed) {
      bool changed = FUN_140667e50(face, delta);
      if (changed) {
        for (unsigned i = 0; i < 54; ++i) {
          float a = face->animation[i], p = face->procedural[i];
          float x = p > a ? p : a;
          face->morphs[i] = x > 1 ? 1 : x > 0 ? x : 0;
        }
      } else {
        for (unsigned i = 0; i < 54; ++i) {
          if (face->morphs[i] != face->animation[i]) {
            changed = true;
            i = 54;
          }
        }
        if (changed)
          memcpy_s(face->morphs, sizeof(face->morphs), face->animation,
                   sizeof(face->animation));
      }
      left += face->animation[DAT_1437333f8];
      face->morphs[DAT_1437333f8] = DAT_1437333e0 < left ? DAT_1437333e0 : left;
      right += face->animation[DAT_143733410];
      face->morphs[DAT_143733410] =
          DAT_1437333e0 < right ? DAT_1437333e0 : right;
      face->dirty = face->dirty || changed || face->blinkState != 0;
    }
    FUN_140668040(face);
  }
  long count = lock.lockCount;
  long leftCount = count - 1;
  if (!leftCount) {
    lock.owningThread = 0;
    _mm_mfence();
    _InterlockedCompareExchange((long *)&lock.lockCount, leftCount, count);
  } else
    _InterlockedDecrement((long *)&lock.lockCount);
  return face->dirty;
}
}   // namespace f4m_1406689d0
