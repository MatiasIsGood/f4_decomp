// src/f4staging/f4blk_142560000_7_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x142567960
namespace f4m_142567960 {
extern const float DAT_142c48d68;  // the "to the end" marker

float FUN_14249d410(void* path, float start, float end);

// Measures the path (+0x28) from the position at +0x48 to `end` (FUN_14249d410); the marker DAT_142c48d68 means its
// last point. Returns 0 when the position is already past the end.
float FUN_142567960(char* object, float end)
{
    char* path = *reinterpret_cast<char**>(object + 0x28);
    if (end == DAT_142c48d68) {
        end = static_cast<float>(*reinterpret_cast<uint32_t*>(path + 0xA0) - 1);
    }
    float start = *reinterpret_cast<float*>(object + 0x48);
    if (start < end) {
        return FUN_14249d410(*reinterpret_cast<char**>(object + 0x28), start, end);
    }
    return 0.0f;
}
}   // namespace f4m_142567960

// @f4 0x142567c00
namespace f4m_142567c00 {
class NiMatrix3 {
public:
  __declspec(align(16)) float entry[3][4];
};

extern const float DAT_142c48d60;

class NiTransform {
public:
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(DAT_142c48d60) {}
};

class MovementCorrection {
public:
  bool SetTargetLocation(const NiPoint3 &arTargetLocation);
};

class PathIdleData {
public:
  unsigned int uiRefCount;
  MovementCorrection correction;
  char pad[0x98];
  __declspec(align(16)) float animEndPoint[4];
  char pad2[0xc0];
  char idleInfo[8];
  unsigned int uiIdleID;
};

class IMovementPlayIdleResult;

template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Release(T *apPtr);
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount<T> >
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer &operator=(const BSTSmartPointer &arRHS) {
    T *pNew = arRHS.pPtr;
    T *pOld = pPtr;
    if (pNew != pOld) {
      if (pNew)
        _InterlockedIncrement((long *)&pNew->uiRefCount);
      pPtr = pNew;
      RefCount::Release(pOld);
    }
    return *this;
  }
  void reset() {
    if (pPtr) {
      T *pOld = pPtr;
      pPtr = 0;
      RefCount::Release(pOld);
    }
  }
};

class IMovementState {
public:
  void GetCCTransform(NiTransform &arRetTransform) const;
};

class IMovementPlayIdle {
public:
  virtual void vf0();
  virtual void vf1();
  virtual void vf2();
  virtual void PlayIdle(unsigned int auiIdleID, const void *apIdleInfo, MovementCorrection *apCorrection,
                        const BSTSmartPointer<IMovementPlayIdleResult> &aspIdleResult);
  virtual void vf4();
  virtual void StartIdle();
};

class IMovementInterfaceProvider {
public:
  virtual void vf0();
  virtual void vf1();
  virtual void vf2();
  virtual IMovementPlayIdle *QueryInterface(const void *apType);
};

extern const char DAT_146594690[];

struct MovementRequest {
  char pad[0x83];
  unsigned char ucFlags;
};

struct PathFollowerStateUpdateData {
  char pad[0x20];
  MovementRequest *pRequest;
  void *pPath;
  IMovementState *pState;
  IMovementInterfaceProvider *pContext;
};

class IPathFollowerState {
public:
  virtual ~IPathFollowerState();
};

class PathFollowerStatePlayIdle : public IPathFollowerState {
public:
  enum STATE { STATE_0, STATE_PLAYING, STATE_DONE, STATE_3, STATE_STARTING };
  BSTSmartPointer<PathIdleData> spIdleData;
  STATE eState;
  void Init(const PathFollowerStateUpdateData &arData, const BSTSmartPointer<PathIdleData> &aspIdleData,
            const NiPoint3 &arGoalLocation, float afGoalRadius,
            const BSTSmartPointer<IMovementPlayIdleResult> &aspIdleResult);
};

// src: PC_PDB_2019 0x142567c00
void PathFollowerStatePlayIdle::Init(const PathFollowerStateUpdateData &arData,
                                     const BSTSmartPointer<PathIdleData> &aspIdleData,
                                     const NiPoint3 &arGoalLocation, float afGoalRadius,
                                     const BSTSmartPointer<IMovementPlayIdleResult> &aspIdleResult) {
  spIdleData = aspIdleData;
  IMovementPlayIdle *pPlayIdle = arData.pContext ? arData.pContext->QueryInterface(DAT_146594690) : 0;
  if (pPlayIdle && spIdleData.pPtr) {
    if ((arData.pRequest->ucFlags & 3) == 1 && afGoalRadius > 0.0f) {
      NiTransform actorXForm;
      arData.pState->GetCCTransform(actorXForm);
      __m128 point = _mm_load_ps(spIdleData.pPtr->animEndPoint);
      __m128 translate = _mm_load_ps(&actorXForm.m_Translate.x);
      __m128 rotated = _mm_add_ps(
          _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(point, point, 0x55), _mm_load_ps(actorXForm.m_Rotate.entry[1])),
                     _mm_mul_ps(_mm_shuffle_ps(point, point, 0), _mm_load_ps(actorXForm.m_Rotate.entry[0]))),
          _mm_mul_ps(_mm_shuffle_ps(point, point, 0xaa), _mm_load_ps(actorXForm.m_Rotate.entry[2])));
      __m128 world = _mm_add_ps(_mm_mul_ps(rotated, _mm_shuffle_ps(translate, translate, 0xff)), translate);
      NiPoint3 untweenedAnimEndPoint;
      untweenedAnimEndPoint.x = _mm_cvtss_f32(world);
      untweenedAnimEndPoint.y = _mm_cvtss_f32(_mm_shuffle_ps(world, world, 0x55));
      untweenedAnimEndPoint.z = _mm_cvtss_f32(_mm_shuffle_ps(world, world, 0xaa));
      float fDX = untweenedAnimEndPoint.x - arGoalLocation.x;
      float fDY = untweenedAnimEndPoint.y - arGoalLocation.y;
      if (fDX * fDX + fDY * fDY < afGoalRadius * afGoalRadius)
        spIdleData.pPtr->correction.SetTargetLocation(untweenedAnimEndPoint);
    }
    eState = STATE_STARTING;
    pPlayIdle->StartIdle();
    PathIdleData *pIdle = spIdleData.pPtr;
    pPlayIdle->PlayIdle(pIdle->uiIdleID, pIdle->idleInfo, &pIdle->correction, aspIdleResult);
    if (eState == STATE_STARTING)
      eState = STATE_PLAYING;
  } else {
    spIdleData.reset();
    eState = STATE_DONE;
  }
}
}   // namespace f4m_142567c00
