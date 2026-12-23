// src/f4staging/f4blk_140fa0000_1_f5_mbsintrusiverefcounted-nipoint3a.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "NiMatrix3.h"
#include <math.h>
#include <immintrin.h>
#include "NiPointer.h"
#include "Actor.h"
#include "BSPointerHandle.h"

// @f4 0x140fa1100
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
namespace f4m_140fa1100 {
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;
struct HandleEntry {
  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
};
extern HandleEntry DAT_1438cd030[];
// @f4-second-body 0x14000ac90
bool FUN_14000ac90(const ObjectRefHandle &aHandle, NiPointer<TESObjectREFR> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut =
        static_cast<TESObjectREFR *>(static_cast<BSHandleRefObject *>(rEntry.spPointer));
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut != 0;
}

// Local vector copies use the full aligned value, including the fourth lane.
class __declspec(align(16)) AlignedPoint : public NiPoint3A {
public:
  AlignedPoint(const NiPoint3 &p) : NiPoint3A(p) {}
  AlignedPoint(const NiPoint3A &p) { _mm_store_ps(&x, _mm_load_ps(&p.x)); }
  AlignedPoint(const AlignedPoint &p) { _mm_store_ps(&x, _mm_load_ps(&p.x)); }
  AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
  AlignedPoint &operator=(const AlignedPoint &p) {
    _mm_store_ps(&x, _mm_load_ps(&p.x));
    return *this;
  }
  operator __m128() const { return _mm_load_ps(&x); }
  AlignedPoint operator+(const NiPoint3A &o) const {
    return _mm_add_ps(_mm_load_ps(&x), _mm_load_ps(&o.x));
  }
  AlignedPoint operator-(const NiPoint3A &o) const {
    return _mm_sub_ps(_mm_load_ps(&x), _mm_load_ps(&o.x));
  }
  AlignedPoint operator*(float f) const { return _mm_mul_ps(_mm_load_ps(&x), _mm_set1_ps(f)); }
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  void FromRotation(const NiMatrix3 &);
  NiQuaternion &operator*=(const NiQuaternion &);
  void ToRotation(NiMatrix3 &) const;
};
class BSAnimationGraphManager : public BSTEventSink<BSAnimationGraphEvent>,
                                public BSIntrusiveRefCounted {
public:
  virtual ~BSAnimationGraphManager();
};
template <> class BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> {
public:
  BSAnimationGraphManager *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    BSAnimationGraphManager *p = pPtr;
    if (p && p->DecRef() == 0)
      delete p;
  }
};
typedef BSTSmartPointer<BSAnimationGraphManager, BSTSmartPointerIntrusiveRefCount> ManagerPtr;
// The fourth slot after the destructor receives an output pointer and returns a boolean.
struct GraphHolderMethods {
  void (*earlier[4])();
  bool (*GetAnimationGraphManagerImpl)(IAnimationGraphManagerHolder *, ManagerPtr &);
};
static __forceinline bool GetAnimationGraphManager(IAnimationGraphManagerHolder &holder,
                                                   ManagerPtr &manager) {
  const GraphHolderMethods *methods = *reinterpret_cast<const GraphHolderMethods **>(&holder);
  return methods->GetAnimationGraphManagerImpl(&holder, manager);
}
struct hknpCharacterState {
  enum hknpCharacterStateType : int;
};
class hknpCharacterContext {
public:
  char state[0x60];
  hknpCharacterState::hknpCharacterStateType getState() const;
};
class bhkCharacterController {
public:
  char collisionAndMotion[0x2a0];
  hknpCharacterContext Context;
  unsigned iFlags;
  char movement[0x334 - 0x304];
  float fPitchAngle, fRollAngle;
  char supportAndRotation[0x43f - 0x33c];
  bool bCalculatePitch;
  void GetPredictedPosition(NiPoint3 &) const;
};
class VATS {
public:
  char eventData[0x40];
  int eMode;
  char playback[0x90 - 0x44];
  NiPointer<TESObjectREFR> spVATSTarget;
  float GetUpdateMult(const TESObjectREFR *) const;
};
class BGSFootIkRaycastInterfaceDB {
public:
  bool GetCastResults(TESObjectREFR &, bool &) const;
};
extern bhkCharacterController *FUN_140d73a00(const Actor *);
// The handle result goes through a hidden buffer after the object pointer.
extern ObjectRefHandle *FUN_140411410(TESObjectREFR *, ObjectRefHandle *);
extern void FUN_14040c060(TESObjectREFR *, const NiPoint3 &);
extern BGSFootIkRaycastInterfaceDB *DAT_1459d7600;
extern const NiPoint3 DAT_145c08da0;
extern const __m128 DAT_143828650, DAT_142c4a520, DAT_142d51e80;
extern float DAT_145b5b6d0;
extern bool DAT_1437b2900, DAT_1458d08b0;
extern Actor *DAT_1459d6fd0;
extern VATS *DAT_1458e2a30;

static __forceinline float Clamp(const float &v, const float &lo, const float &hi) {
  return _mm_cvtss_f32(_mm_min_ss(_mm_max_ss(_mm_load_ss(&v), _mm_load_ss(&lo)), _mm_load_ss(&hi)));
}
namespace FootIKUtils {
extern const float DAT_142c4b1a0;
// The shared flags field stores one aligned 32-bit word as bytes.
static __forceinline bool IsActorFlagSet(const Actor &actor, unsigned bit) {
  return ((*reinterpret_cast<const unsigned *>(actor.m_uFlags) >> bit) & 1) != 0;
}
struct FootIKUtilFunctor {
  NiPoint3A FootIKError;
  __m128 FootIKAlignment;
  bool bTranslError, bRotError, bHitSomething, bOnStairs, bHumanGraph, bIsPlayer;
};
// The graph visitor passes a single functor reference through the template wrapper.
struct VisithkbGraphFunctor {
  FootIKUtilFunctor &rFunctor;
};
extern void FUN_140fa1980(BSAnimationGraphManager *, const VisithkbGraphFunctor &);
static __forceinline __m128 SquaredLength3(__m128 v) {
  __m128 sq = _mm_mul_ps(v, v);
  __m128 yz = _mm_shuffle_ps(sq, sq, 0x99);
  sq = _mm_add_ss(sq, yz);
  yz = _mm_shuffle_ps(yz, yz, 0x55);
  return _mm_add_ss(sq, yz);
}
// src: PC_PDB_2019 0x140fa1100
bool ApplyFootIKErrorFeedback(Actor &arActor) {
  bool success = false;
  bool bcastHit = false;
  if (DAT_1437b2900 && !DAT_1458d08b0 && DAT_1459d7600->GetCastResults(arActor, bcastHit)) {
    bhkCharacterController *pCharCon = FUN_140d73a00(&arActor);
    ManagerPtr spmanager;
    if (pCharCon && arActor.pParentCell && GetAnimationGraphManager(arActor, spmanager)) {
      bool bOnGround = pCharCon->Context.getState() == 0;
      AlignedPoint charConLoc(DAT_145c08da0);
      pCharCon->GetPredictedPosition(charConLoc);
      FootIKUtilFunctor footIKFunc;
      footIKFunc.FootIKError.x = DAT_145c08da0.x;
      footIKFunc.FootIKError.y = DAT_145c08da0.y;
      footIKFunc.FootIKError.z = DAT_145c08da0.z;
      footIKFunc.FootIKAlignment = DAT_143828650;
      footIKFunc.bTranslError = false;
      footIKFunc.bRotError = false;
      footIKFunc.bHitSomething = false;
      footIKFunc.bOnStairs = (pCharCon->iFlags & 0x1000000) != 0;
      footIKFunc.bHumanGraph = false;
      footIKFunc.bIsPlayer = &arActor == DAT_1459d6fd0;
      VisithkbGraphFunctor visithkbGraphFunctor = {footIKFunc};
      FUN_140fa1980(spmanager.pPtr, visithkbGraphFunctor);
      const __m128 predicted = charConLoc;
      AlignedPoint newLoc = predicted;
      bool bSuppressFeedback = (pCharCon->iFlags >> 17) & 1;
      if (footIKFunc.bTranslError && bOnGround && !bSuppressFeedback) {
        bool bUseFootIK = bcastHit && footIKFunc.bHitSomething && !IsActorFlagSet(arActor, 18);
        float fRate = DAT_145b5b6d0;
        ObjectRefHandle handle;
        const ObjectRefHandle &h = *FUN_140411410(&arActor, &handle);
        NiPointer<TESObjectREFR> hactor;
        FUN_14000ac90(h, hactor);
        VATS *vats = DAT_1458e2a30;
        if (vats->eMode == 1 && hactor == vats->spVATSTarget)
          fRate *= vats->GetUpdateMult(hactor);
        float fScale;
        if (bUseFootIK) {
          fScale = 1.0f;
        } else {
          fScale = Clamp(fRate * 0.5f * 30.0f, 0.0f, 1.0f);
        }
        AlignedPoint curLocC = arActor.data.Location;
        AlignedPoint diffC =
            (bUseFootIK ? curLocC + footIKFunc.FootIKError : AlignedPoint(predicted)) - curLocC;
        newLoc = curLocC + diffC * fScale;
        if (footIKFunc.bHumanGraph) {
          AlignedPoint charConRefrDiff = _mm_sub_ps(newLoc, predicted);
          const NiPoint3A &offset = charConRefrDiff;
          if (_mm_cvtss_f32(SquaredLength3(offset)) > 1024.0f) {
            __m128 sum = SquaredLength3(charConRefrDiff);
            __m128 length = _mm_sqrt_ps(_mm_shuffle_ps(sum, sum, 0));
            __m128 unit = _mm_div_ps(charConRefrDiff, length);
            __m128 nonzero = _mm_cmpneq_ps(length, _mm_setzero_ps());
            __m128 finite = _mm_cmpneq_ps(length, DAT_142c4a520);
            unit = _mm_and_ps(_mm_and_ps(unit, nonzero), finite);
            AlignedPoint sepDir = _mm_mul_ps(unit, DAT_142d51e80);
            newLoc = AlignedPoint(_mm_add_ps(sepDir, predicted));
          }
        }
      }
      FUN_14040c060(&arActor, newLoc);
      bool bApplyRotation = footIKFunc.bRotError && bcastHit && bOnGround;
      bool calculatePitch = !bApplyRotation && !bSuppressFeedback;
      pCharCon->bCalculatePitch = calculatePitch;
      if (bApplyRotation && !bSuppressFeedback) {
        NiMatrix3 tempM;
        tempM.FromEulerAnglesZXY(arActor.data.Angle.z, pCharCon->fPitchAngle, pCharCon->fRollAngle);
        NiQuaternion cur3dRotQ;
        cur3dRotQ.FromRotation(tempM);
        NiQuaternion new3DRotQ;
        new3DRotQ.m_fX = footIKFunc.FootIKAlignment.m128_f32[0];
        new3DRotQ.m_fY = footIKFunc.FootIKAlignment.m128_f32[1];
        new3DRotQ.m_fZ = footIKFunc.FootIKAlignment.m128_f32[2];
        new3DRotQ.m_fW = footIKFunc.FootIKAlignment.m128_f32[3];
        new3DRotQ *= cur3dRotQ;
        new3DRotQ.ToRotation(tempM);
        NiPoint3 new3DRotE;
        tempM.ToEulerAnglesZXY(new3DRotE.z, new3DRotE.x, new3DRotE.y);
        float fx = pCharCon->fPitchAngle;
        float blend = DAT_142c4b1a0;
        float fy = pCharCon->fRollAngle;
        if (fabsf(fy - new3DRotE.y) > 0.005f)
          pCharCon->fRollAngle = (new3DRotE.y - fy) * blend + fy;
        if (fabsf(fx - new3DRotE.x) > 0.005f)
          pCharCon->fPitchAngle = (new3DRotE.x - fx) * blend + fx;
      }
    }
    success = true;
  }
  return success;
}
} // namespace FootIKUtils
}   // namespace f4m_140fa1100
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
