// src/f4staging/f4blk_140d70000_8_f4_mnipoint3ops.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x140d78420
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
namespace f4m_140d78420 {
#define NIPOINT3OPS_SPECIAL_MEMBERS

class Actor;
class AIProcess;
class NiAVObject;
class BGSKeyword;
class hknpBSWorld;
class TESObjectCELL;
class bhkWorld {
public:
  char wrapperData[0x60];
  hknpBSWorld *world;
};
extern __declspec(thread) bool DAT_146a8d539;
extern const NiPoint3 DAT_145c08da0, DAT_1438487b0;
extern SettingT<GameSettingCollection> fDeathForceForceMin;
class BSAnimationGraphManager {
public:
  virtual ~BSAnimationGraphManager();
  volatile long uiRefCount;
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->uiRefCount))
      delete old;
  }
};
struct IAnimationGraphManagerHolder {
  virtual ~IAnimationGraphManagerHolder();
  virtual void NotifyAnimationGraphImpl();
  virtual void ModifyInitialAnimationStateImpl();
  virtual void GetAnimationGraphProjectName();
  virtual bool GetAnimationGraphManagerImpl(
      BSTSmartPointer<BSAnimationGraphManager> &) const;
};
struct IKeywordFormBase {
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *, void *) const;
};
class TESRace {
public:
  char raceData[0x1a0];
  unsigned iFlags;
  bool TestFlag(unsigned bit) const { return (iFlags >> bit) & 1; }
};
struct ActorMethods {
  void *referenceMethods[199];
  float (*GetHeading)(const Actor *);
};
class TESObjectREFR : public TESForm {
public:
  char referenceBase[0x48 - sizeof(TESForm)];
  IAnimationGraphManagerHolder animHolder;
  IKeywordFormBase keywords;
  char cellData[0xb8 - 0x58];
  TESObjectCELL *pParentCell;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x130 - 0xc0];
  unsigned nMoveMode : 14, nFlyState : 3, nLifeState : 4, nKnockState : 4;
  unsigned stateFlags : 18, nInteractingState : 2;
  char processData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  char raceData[0x418 - 0x308];
  TESRace *pRace;
  virtual void KillDying();
};
extern class BGSKeyword const *FUN_14019bf60();
extern class NiAVObject *FUN_140405e50(TESObjectREFR const *self);
extern void FUN_1401e4420(void *self, void *arFunctor);
extern bool FUN_14063bbe0(class TESObjectREFR const &arRefr, bool aEnable);
extern class bhkWorld *FUN_1403b49a0(TESObjectCELL const *self);
extern void FUN_141d6d890(hknpBSWorld const *self);
extern bool FUN_141d70e90(class NiAVObject *apObject, int aeType,
                          bool abRecurse, bool abForce, bool abAllowActivate);
extern void FUN_14018a1b0(float *pSin, float *pCos, float Value);
extern void FUN_141d8cee0(class NiAVObject *apObject,
                          class NiPoint3 const &aVelocity, bool abReset);
extern void FUN_141d6d8f0(hknpBSWorld const *self);
extern void FUN_141d6d8b0(hknpBSWorld const *self);
struct WorldLock {
  enum Mode { Read, Write, None };
  hknpBSWorld *world;
  Mode mode;
  WorldLock(bhkWorld *owner) : mode(Write) {
    if (!DAT_146a8d539) {
      world = owner ? owner->world : 0;
      if (world)
        FUN_141d6d890(world);
    } else {
      mode = None;
      world = 0;
    }
  }
  ~WorldLock() {
    if (world) {
      if (mode == Read)
        FUN_141d6d8f0(world);
      else
        FUN_141d6d8b0(world);
    }
  }
};
class NiPoint4 {
public:
  struct NiPoint4Struct {
    float x, y, z, w;
  };
  union {
    NiPoint4Struct v;
    float pt[4];
  };
};
class __declspec(align(16)) NiMatrix3 {
public:
  NiPoint4 entry[3];
  NiPoint3 Rotate(const NiPoint3 &p) const {
    NiPoint3 v;
    v.x = p.x * entry[0].pt[0] + p.y * entry[1].pt[0] + p.z * entry[2].pt[0];
    v.y = p.x * entry[0].pt[1] + p.y * entry[1].pt[1] + p.z * entry[2].pt[1];
    v.z = p.x * entry[0].pt[2] + p.y * entry[1].pt[2] + p.z * entry[2].pt[2];
    return v;
  }
};

extern const __m128 DAT_142c5af30;
extern const __m128 DAT_142c5aed0;
struct XMMATRIX {
  __m128 r[4];
};
static inline void XMStoreFloat3x4A(NiMatrix3 *pDestination,
                                    const XMMATRIX &M) {
  _mm_store_ps(&pDestination->entry[0].v.x, M.r[0]);
  _mm_store_ps(&pDestination->entry[1].v.x, M.r[1]);
  _mm_store_ps(&pDestination->entry[2].v.x, M.r[2]);
}
static inline XMMATRIX XMMatrixRotationZ(float Angle) {
  float fSinAngle, fCosAngle;
  FUN_14018a1b0(&fSinAngle, &fCosAngle, Angle);
  __m128 vSin = _mm_set_ss(fSinAngle);
  __m128 vCos = _mm_set_ss(fCosAngle);
  XMMATRIX M;
  __m128 vTemp = _mm_unpacklo_ps(vCos, vSin);
  M.r[0] = vTemp;
  vTemp = _mm_shuffle_ps(vTemp, vTemp, _MM_SHUFFLE(3, 2, 0, 1));
  M.r[1] = _mm_mul_ps(vTemp, DAT_142c5af30);
  M.r[2] = DAT_142c5aed0;
  M.r[3] = _mm_set_ps(1, 0, 0, 0);
  return M;
}

namespace RagdollSystemUtils {
struct HasRagdollFunctor {
  bool bHasRagdoll;
};
} // namespace RagdollSystemUtils

// src: PC_PDB_2019 0x140d78420
void Actor::KillDying() {
  if (!pCurrentProcess || nLifeState != 1 ||
      (pRace ? pRace->TestFlag(9) : false))
    return;
  if (nInteractingState == 2 &&
      static_cast<IKeywordFormBase *>(&keywords)->HasKeyword(FUN_14019bf60(),
                                                             0))
    return;
  NiAVObject *model = FUN_140405e50(this);
  if (model) {
    RagdollSystemUtils::HasRagdollFunctor hasRagdollFunct = {false};
    {
      BSTSmartPointer<BSAnimationGraphManager> manager;
      if (static_cast<IAnimationGraphManagerHolder *>(&animHolder)
              ->GetAnimationGraphManagerImpl(manager))
        FUN_1401e4420(manager.ptr, &hasRagdollFunct);
    }
    if (!hasRagdollFunct.bHasRagdoll)
      FUN_14063bbe0(*this, true);
    bhkWorld *world = pParentCell ? FUN_1403b49a0(pParentCell) : 0;
    if (world) {
      WorldLock lock(world);
      FUN_141d70e90(model, 1, true, true, true);
      NiPoint3 direction = DAT_145c08da0;
      NiMatrix3 rotation;
      XMStoreFloat3x4A(
          &rotation,
          XMMatrixRotationZ(-(*reinterpret_cast<ActorMethods *const *>(this))
                                 ->GetHeading(this)));
      NiPoint3 aligned = rotation.Rotate(DAT_1438487b0);
      const float scale = fDeathForceForceMin.uValue.f;
      direction.x = aligned.x * scale;
      direction.y = aligned.y * scale;
      direction.z = aligned.z * scale;
      FUN_141d8cee0(model, direction, false);
    }
    AddChange(4);
  }
}
}   // namespace f4m_140d78420
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
