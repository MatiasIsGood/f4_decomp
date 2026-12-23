// src/f4staging/f4blk_1424f0000_5_f2_mnipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "Setting.h"
#include "NiPoint3.h"
#include <emmintrin.h>
#include <float.h>
#include <math.h>

// @f4 0x1424f5380
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424f5380 {
extern const float DAT_142c4b1b8;
extern const float DAT_142c52e94;
extern SettingT<INISettingCollection> fTweeningMaxPercentSpeedDeltaSC;
extern const float DAT_142c48d68;
#define NIPOINT3_SPECIAL_MEMBERS
struct __declspec(align(16)) NiPoint3A : NiPoint3 {
  __m128 vector() const { return _mm_load_ps(&x); }
  void set(__m128 value) { _mm_store_ps(&x, value); }
};
extern const __m128 DAT_142c4a520;
struct IdleMovementData {
  NiPoint3A Translation, Rotation, StartVelocity, EndVelocity, StartRotSpeed,
      EndRotSpeed, AverageRotSpeed;
  NiPoint3A TranslationUntilAllowRotation, VelocityAtAllowRotation,
      RotSpeedAtAllowRotation;
  float fDuration;
  char tweenData[0x2c];
};
struct IdleResultMovementData {
  IdleMovementData MovementData;
  void *pIdle;
};
template <unsigned Align> struct BSTObjectArenaScrapAlignAlloc;
template <class T, class Allocator, unsigned Count> class BSTObjectArena {
public:
  struct Page {
    char items[Count * sizeof(T)];
    Page *pNext;
    T *Begin() { return reinterpret_cast<T *>(items); }
    T *End() { return reinterpret_cast<T *>(items) + Count; }
  };
  struct iterator {
    T *pItem;
    Page *pPage;
    iterator(const iterator &rhs) : pItem(rhs.pItem), pPage(rhs.pPage) {}
    iterator(T *p) : pItem(p), pPage(0) {}
    iterator(Page *pg, T *p) {
      pPage = pg;
      pItem = 0;
      if (pg)
        pItem = p;
    }
  };
  struct const_iterator : iterator {
    const_iterator(const iterator &r) : iterator(r) {}
    const T &operator*() const { return *pItem; }
    bool operator!=(const const_iterator &r) const { return pItem != r.pItem; }
    const_iterator &operator++() {
      ++pItem;
      if (pItem >= pPage->End()) {
        pPage = pPage->pNext;
        if (pPage)
          pItem = pPage->Begin();
      }
      return *this;
    }
  };
  iterator end() const {
    T *p = pEnd;
    Page *pg = pTail;
    if (pg && p >= pg->End()) {
      pg = pg->pNext;
      if (pg)
        p = pg->Begin();
    }
    return iterator(p);
  }
  iterator begin() const {
    return pBegin == pEnd ? end() : iterator(pHead, pBegin);
  }
  void *pHeap;
  Page *pHead;
  Page **ppNext;
  Page *pTail;
  Page *pFree;
  T *pEnd;
  T *pBegin;
  unsigned int uiSize;
};
static inline __m128 Length3(__m128 v) {
  __m128 sq = _mm_mul_ps(v, v);
  __m128 rest = _mm_shuffle_ps(sq, sq, 0x66);
  sq = _mm_add_ss(sq, rest);
  rest = _mm_shuffle_ps(rest, rest, 0x55);
  sq = _mm_add_ss(sq, rest);
  sq = _mm_shuffle_ps(sq, sq, 0);
  __m128 len = _mm_sqrt_ps(sq);
  __m128 finite = _mm_cmpneq_ps(len, DAT_142c4a520);
  return _mm_and_ps(finite, len);
}

class IMovementQueryPathFollowing {
public:
  virtual void vf00();
  virtual void vf08();
  virtual void vf10();
  virtual void vf18();
  virtual void vf20();
  virtual void vf28();
  virtual void vf30();
  virtual void vf38();
  virtual void vf40();
  virtual void vf48();
  virtual void vf50();
  virtual void vf58();
  virtual void vf60();
  virtual void vf68();
  virtual bool GetPathPointAtDistance(float afDistance, NiPoint3 &arPoint,
                                      NiPoint3 &arTangent,
                                      const float &afStartHeading) const;
  virtual void vf78();
  virtual bool GetClosestPathPoint(const NiPoint3 &, float &, NiPoint3 &,
                                   NiPoint3 &) const;
  virtual bool GetPathLength(float, float &) const;
};

class NiTransform {
public:
  __m128 m_Rotate[3];
  NiPoint3 m_Translate;
  float m_fScale;
  NiTransform() : m_fScale(1.0f) {}
  __m128 TransformPoint(__m128 v) const {
    __m128 rotated =
        _mm_add_ps(_mm_mul_ps(_mm_shuffle_ps(v, v, 0), m_Rotate[0]),
                   _mm_mul_ps(_mm_shuffle_ps(v, v, 0x55), m_Rotate[1]));
    rotated = _mm_add_ps(rotated,
                         _mm_mul_ps(_mm_shuffle_ps(v, v, 0xaa), m_Rotate[2]));
    __m128 translation = _mm_load_ps(&m_Translate.x);
    return _mm_add_ps(
        _mm_mul_ps(rotated, _mm_shuffle_ps(translation, translation, 0xff)),
        translation);
  }
};
class IMovementState {
public:
  virtual ~IMovementState();
  virtual void vf08();
  virtual void vf10();
  virtual void DoGetLocation(NiPoint3 &) const;
  virtual void DoGetRotation(NiPoint3 &) const;
  void GetTransform(NiTransform &) const;
};
extern float FUN_141b8f780(const NiPoint3 *);
extern bool SolveAcceleratedMove(float, float, float, float *, float *);
extern SettingT<INISettingCollection> DAT_1438a4910, DAT_1438a48f8;
extern float DAT_146594704;
inline float WrapAngle(float delta) {
  extern const float DAT_142c49dd8;
  const float pi = DAT_142c49dd8;
  if (delta > pi)
    delta = fmodf(delta - (-3.14159265359f), 6.28318530718f) - pi;
  else if (delta < -3.14159265359f)
    delta = fmodf(delta - (-3.14159265359f), 6.28318530718f) + pi;
  return delta;
}
inline float LengthSquared3(__m128 v) {
  __m128 squared = _mm_mul_ps(v, v);
  __m128 rest = _mm_shuffle_ps(squared, squared, 0x99);
  squared = _mm_add_ss(squared, rest);
  rest = _mm_shuffle_ps(rest, rest, 0x55);
  squared = _mm_add_ss(squared, rest);
  return _mm_cvtss_f32(_mm_shuffle_ps(squared, squared, 0));
}
typedef BSTObjectArena<IdleResultMovementData,
                       BSTObjectArenaScrapAlignAlloc<16>, 32>
    IdleArena;
namespace MovementSelectIdleUtils {
class SelectClosestIdleToPath {
public:
  virtual const IdleResultMovementData *
  operator()(const IdleArena &arPotentialIdleA);
  const IMovementState &rState;
  const IMovementQueryPathFollowing &rPathFollowingInterface;
  float fDeceleration, fDistanceToGoal, fSpeedAtGoal;
  bool bIdleRequired, bTweenabilityRequired;
};
// src: PC_PDB_2019 0x1424f5380
const IdleResultMovementData *
SelectClosestIdleToPath::operator()(const IdleArena &arPotentialIdleA) {
  const IdleResultMovementData *best = 0;
  float bestDistance = DAT_142c48d68, bestAngle = DAT_142c48d68;
  const float fullSpeed = 1.0f;
  NiTransform actorXForm;
  rState.GetTransform(actorXForm);
  NiPoint3 actorEuler;
  rState.DoGetRotation(actorEuler);
  IdleArena::const_iterator it = arPotentialIdleA.begin(),
                            end = arPotentialIdleA.end();
  for (; it != end; ++it) {
    const IdleMovementData &movement = (*it).MovementData;
    float fclosestPointParameter = 0.0f;
    NiPoint3A tangentAtPoint, closestPointOnPath, idleEndLoc;
    idleEndLoc.set(actorXForm.TransformPoint(movement.Translation.vector()));
    if (!rPathFollowingInterface.GetClosestPathPoint(
            idleEndLoc, fclosestPointParameter, closestPointOnPath,
            tangentAtPoint))
      continue;
    NiPoint3A position, actorToPathVector;
    position.x = actorXForm.m_Translate.x;
    position.y = actorXForm.m_Translate.y;
    position.z = actorXForm.m_Translate.z;
    actorToPathVector.set(
        _mm_sub_ps(closestPointOnPath.vector(), position.vector()));
    bool hasHeading = true;
    float angle = 0;
    if ((actorToPathVector.x || actorToPathVector.y) &&
        actorToPathVector.x * actorToPathVector.x +
                actorToPathVector.y * actorToPathVector.y >
            DAT_1438a4910.uValue.f)
      angle = FUN_141b8f780(&actorToPathVector) - actorEuler.z;
    else if (tangentAtPoint.x || tangentAtPoint.y)
      angle = FUN_141b8f780(&tangentAtPoint) - actorEuler.z;
    else
      hasHeading = false;
    if (hasHeading)
      angle = WrapAngle(angle);
    if (movement.AverageRotSpeed.z * angle < 0.0f &&
        fabsf(movement.AverageRotSpeed.z * movement.fDuration - angle) >=
            DAT_146594704)
      continue;
    __m128 magnitude = Length3(movement.Translation.vector());
    float length = _mm_cvtss_f32(magnitude);
    float endSpeedSquared = LengthSquared3(movement.EndVelocity.vector());
    float fignore = 0.0f, fmaxSpeed = FLT_MAX;
    SolveAcceleratedMove(fDeceleration, fDistanceToGoal - length, fSpeedAtGoal,
                         &fignore, &fmaxSpeed);
    float ratio = fullSpeed - fTweeningMaxPercentSpeedDeltaSC.uValue.f;
    if (endSpeedSquared >= DAT_142c4b1b8 &&
        fmaxSpeed * fmaxSpeed <= endSpeedSquared * ratio * ratio)
      continue;
    float fpathLength = 0.0f;
    rPathFollowingInterface.GetPathLength(fclosestPointParameter, fpathLength);
    if (length >= DAT_142c52e94 &&
        fpathLength >= _mm_cvtss_f32(_mm_mul_ss(
                           _mm_load_ss(&DAT_1438a48f8.uValue.f), magnitude)))
      continue;

    NiPoint3A error;
    error.set(_mm_sub_ps(closestPointOnPath.vector(), idleEndLoc.vector()));
    float distance = error.y * error.y + error.x * error.x;
    float headingError = fabsf(angle - movement.Rotation.z);
    if (distance < bestDistance ||
        (distance == bestDistance && headingError < bestAngle)) {
      bestDistance = distance;
      bestAngle = headingError;
      best = &*it;
    }
  }
  if (bIdleRequired && !best && arPotentialIdleA.uiSize > 0)
    best = arPotentialIdleA.begin().pItem;
  return best;
}
} // namespace MovementSelectIdleUtils
}   // namespace f4m_1424f5380
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
