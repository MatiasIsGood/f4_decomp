// src/f4staging/f4blk_1407f0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>
#include <float.h>

// @f4 0x1407fff40
namespace f4m_1407fff40 {
class BSFixedString;

class ClipGeneratorData {
public:
  char pad00[0xc];
  float fOffset;
  bool GetClipGeneratorEvent(const BSFixedString &arEventNameC, float aDurationC,
                             float &arOutTime) const;
};

class BoundAnimationData {
public:
  char pad00[0x30];
  float fDuration;
  bool GetBoundAnimationEvent(const BSFixedString &arEventNameC,
                              float &arOutTime) const;
};

template <class T> class BSScrapArray {
public:
  void *pHeap;
  T *pData;
  unsigned __int64 uiCapacity;
  unsigned int uiSize;
  const T &operator[](unsigned int auiIndex) const { return pData[auiIndex]; }
  unsigned int size() const { return uiSize; }
};

extern const float DAT_142c48d68, DAT_142c4b18c, DAT_142d055bc;

namespace AnimationSystemUtils {
struct UtilsClipData {
  ClipGeneratorData *pClip;
  BoundAnimationData *pBound;
  float fSpeed;
  float fWeight;
  float fCurrentTime;
  float fPad1C;
};

bool GetTimesForClipDataFromEvent(const BSScrapArray<UtilsClipData> &arClipData,
                                  const BSFixedString &arEventName,
                                  float &arfTime, float &arfCurrentTime,
                                  bool abRelativeToCurrent);

// src: PC_PDB_2019 0x1407fff40
bool GetTimesForClipDataFromEvent(const BSScrapArray<UtilsClipData> &arClipData,
                                  const BSFixedString &arEventName,
                                  float &arfTime, float &arfCurrentTime,
                                  bool abRelativeToCurrent) {
  float fEventTime = DAT_142c48d68;
  float fCurrentTime = 0.0f;
  for (unsigned int i = 0; i < arClipData.size(); ++i) {
    float timeOfClipGeneratorEvent;
    float timeOfBoundAnimationEvent;
    const BoundAnimationData *pBound;
    if (arClipData[i].pClip && (pBound = arClipData[i].pBound) != 0) {
      timeOfClipGeneratorEvent = FLT_MAX;
      timeOfBoundAnimationEvent = FLT_MAX;
      const UtilsClipData *pClipData = arClipData.pData;
      bool bClipEvent = pClipData[i].pClip->GetClipGeneratorEvent(
          arEventName, pBound->fDuration, timeOfClipGeneratorEvent);
      bool bBoundEvent = arClipData[i].pBound->GetBoundAnimationEvent(
          arEventName, timeOfBoundAnimationEvent);
      if (bClipEvent || bBoundEvent) {
        float fTime = timeOfClipGeneratorEvent < timeOfBoundAnimationEvent
                          ? timeOfClipGeneratorEvent
                          : timeOfBoundAnimationEvent;
        float fSpeed = arClipData[i].fSpeed;
        if (fSpeed > FLT_EPSILON) {
          fTime /= fSpeed;
        } else if (fSpeed < -FLT_EPSILON) {
          fTime = fTime / fSpeed + (arClipData[i].pBound->fDuration -
                                    arClipData[i].pClip->fOffset) /
                                       fabsf(fSpeed);
        }
        if (fTime < fEventTime) {
          fCurrentTime = arClipData[i].fCurrentTime;
          fEventTime = fTime;
        }
      }
    }
  }
  if (fEventTime == DAT_142c48d68)
    return false;
  arfTime = fEventTime - (abRelativeToCurrent ? fCurrentTime : 0.0f);
  arfCurrentTime = fCurrentTime;
  return true;
}
} // namespace AnimationSystemUtils
}   // namespace f4m_1407fff40
