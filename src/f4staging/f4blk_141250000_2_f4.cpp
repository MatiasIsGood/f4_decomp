// src/f4staging/f4blk_141250000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x141252fd0
namespace f4m_141252fd0 {
class NiMatrix3 {
public:
  float entry[3][4];
};
class NiAVObject {
public:
  char sceneObject[0x70];
  NiMatrix3 worldRotation;
};
class NiQuaternion {
public:
  float w, x, y, z;
  void FromRotation(const NiMatrix3 &);
  void FromEulerAnglesXYZ(float, float, float);
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if ((count & 0x3ff) == 0)
      DeleteThis();
  }
};
class BGSKeyword;
class TBO_InstanceData;
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(BGSKeyword *, const TBO_InstanceData *) const;
};
class ExtraDataList {
public:
  TBO_InstanceData *GetInstanceData() const;
};
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class AIProcess;

class Actor;
struct ActorMethods {
  void *formMethods[139];
  NiAVObject *(*Get3D)(Actor *, bool);
  void *referenceMethods[59];
  float (*GetHeading)(Actor *);
  void *actorMethods[77];
  bool (*ShouldPivotToFaceCamera)(Actor *);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char eventSinks[0x20];
  IKeywordFormBase keywords;
  char referenceData[0xa8];
  ExtraDataList *spExtraList;
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x1f8];
  AIProcess *currentProcess;
  AIProcess *GetCurrentProcess() const { return currentProcess; }
  bool UseScreenSpaceMovement() const;
  float GetLooking() const;
  void SetLooking(float);
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
class PlayerCamera {
public:
  bool GetCameraTarget(NiPointer<Actor> &) const;
};
extern __declspec(noalias) bool FUN_14000ac90(const RefHandle *,
                                              NiPointer<TESObjectREFR> &);
extern RefHandle *FUN_140e75370(const AIProcess *, unsigned *);
extern BGSKeyword *DAT_145a01530;
extern Actor *DAT_1459d6fd0;

extern void BSWrap(float &, float, float);
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
class NiNode;
class TESCameraState {
public:
  virtual ~TESCameraState();
  virtual bool ShouldHandleEvent(const class InputEvent *);
  virtual void HandleEvent(const class ButtonEvent *);
  virtual void HandleEvent(const class CharacterEvent *);
  virtual void HandleEvent(const class MouseMoveEvent *);
  virtual void HandleEvent(const class CursorMoveEvent *);
  virtual void HandleEvent(const class ThumbstickEvent *);
  virtual void HandleEvent(const class DeviceConnectEvent *);
  virtual void HandleEvent(const class KinectEvent *);
  virtual void Begin();
  virtual void End();
  virtual void
  Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
  virtual void GetRotation(NiQuaternion &) const;
  virtual void GetTranslation(NiPoint3 &) const;
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void LoadGame(class BGSLoadFormBuffer *);
  virtual void Revert();
  char cameraState[0x10];
  PlayerCamera *camera;
  unsigned eID;
};
struct NiPoint2 {
  float x, y;
};
class ThirdPersonState : public TESCameraState {
public:
  virtual void ProcessWeaponDrawnChange(bool);
  virtual bool GetFreeRotationMode() const;
  virtual void SetFreeRotationMode(bool, bool);
  NiQuaternion Rotation, AnimationRotation;
  NiPoint3 Translation, PreCollisionTranslation, TargetShoulderOffset,
      CurrentShoulderOffset;
  NiPoint3 AnimationTranslation, LastTranslation, RootOffset,
      SideOffsetCollisionBlend, NearestHit, NearestHitDir;
  NiPoint2 FreeRotation;
  BSFixedString AnimatedBoneName;
  NiAVObject *p3rdPersonCameraObj;
  NiNode *p3rdPersonFOVControl;
  NiAVObject *spAnimatedBone;
  float fTargetZoomOffset, fCurrentZoomOffset, fTargetYaw, fCurrentYaw;
  float fCameraHeightAdjust, fSavedZoomOffset, fPitchZoomOffset, fZoomChange;
  NiPoint2 _StartTogglePOVFreeRot;
  float fCollisionRecoveryFactor, fSavedCollisionPercent, fAnimationBlend,
      fAnimationBlendDirection;
  float fSearchDistanceBlend, fSearchLastCameraYaw;
  bool bFreeRotationEnabled, bZoomingInto1st, bShow3rdPersonModel,
      bPreserveRotation, bAnimatorMode;
  bool bApplyOffsets;

protected:
  virtual void UpdateRotation();
  void UpdateOffsets();
};
// src: PC_PDB_2019 0x141252fd0
void ThirdPersonState::UpdateRotation() {
  NiPointer<Actor> sptarget;
  if (camera->GetCameraTarget(sptarget)) {
    if (eID == 7) {
      NiAVObject *root = (*reinterpret_cast<ActorMethods **>(sptarget.ptr))
                             ->Get3D(sptarget.ptr, false);
      if (root)
        Rotation.FromRotation(root->worldRotation);
      sptarget.ptr->SetLooking(0.0f);
    } else {
      float pitch = 0.0f;
      fTargetYaw =
          (*reinterpret_cast<ActorMethods **>(sptarget.ptr))
                  ->ShouldPivotToFaceCamera(sptarget.ptr)
              ? fCurrentYaw
              : (sptarget.ptr->UseScreenSpaceMovement() && eID != 5
                     ? 0.0f
                     : (*reinterpret_cast<ActorMethods **>(sptarget.ptr))
                           ->GetHeading(sptarget.ptr));
      UpdateOffsets();
      unsigned furnitureHandle;
      const RefHandle *furniture =
          FUN_140e75370(sptarget.ptr->GetCurrentProcess(), &furnitureHandle);
      NiPointer<TESObjectREFR> spfurniture;
      FUN_14000ac90(furniture, spfurniture);
      TESObjectREFR *ref = spfurniture.ptr;
      bool specialFurniture = false;
      if (ref && DAT_145a01530) {
        IKeywordFormBase &keywords = ref->keywords;
        TBO_InstanceData *instance = ref->spExtraList->GetInstanceData();
        specialFurniture = keywords.HasKeyword(DAT_145a01530, instance);
      }
      if (!specialFurniture && bApplyOffsets) {
        pitch = sptarget.ptr == DAT_1459d6fd0 ? sptarget.ptr->GetLooking()
                                              : FreeRotation.y;
        if (GetFreeRotationMode() && bApplyOffsets) {
          fTargetYaw += FreeRotation.x;
          fCurrentYaw = fTargetYaw;
          BSWrap(fCurrentYaw, 0, 6.28318548f);
        }
      }
      Rotation.FromEulerAnglesXYZ(pitch, 0.0f, fCurrentYaw);
    }
  }
}
}   // namespace f4m_141252fd0
