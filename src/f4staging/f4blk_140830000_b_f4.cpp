// src/f4staging/f4blk_140830000_b_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x14083bbb0
namespace f4m_14083bbb0 {
class __declspec(align(16)) NiPoint4 {
public:
  float x, y, z, w;
  NiPoint4 &operator=(const NiPoint4 &r) {
    x = r.x;
    y = r.y;
    z = r.z;
    w = r.w;
    return *this;
  }
  void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
};
class NiMatrix3 {
public:
  NiPoint4 m_pEntry[3];
  void SetCol(unsigned index, float x, float y, float z) {
    m_pEntry[index].Set(x, y, z, 0.0f);
  }
};
class NiQuaternion {
public:
  float m_fW, m_fX, m_fY, m_fZ;
  void ToRotation(NiMatrix3 &rot) const throw();
};

template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *operator->() const { return m_pObject; }
};
class NiUpdateData {
public:
  NiUpdateData() throw()
      : fTime(0), pCamera(0), uiFlags(0), uiRenderObjects(0),
        uiFadeNodeDepth(0) {}
  float fTime;
  void *pCamera;
  unsigned uiFlags, uiRenderObjects, uiFadeNodeDepth;
};
struct NiTransform {
  NiMatrix3 m_Rotate;
  NiPoint3 m_Translate;
  float m_fScale;
};
class NiAVObject : public NiRefObject {
public:
  char sceneData[0x20];
  NiTransform m_kLocal, m_kWorld;
  void SetTranslate(const NiPoint3 &pt) {
    m_kLocal.m_Translate.x = pt.x;
    m_kLocal.m_Translate.y = pt.y;
    m_kLocal.m_Translate.z = pt.z;
  }
  void SetRotate(const NiMatrix3 &rot) { m_kLocal.m_Rotate = rot; }
  void Update(NiUpdateData &arData) throw();
};
class NiNode : public NiAVObject {};
class TESCamera {
public:
  bool GetCameraRoot(NiPointer<NiNode> &aspRoot) throw();
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class R> class BSTSmartPointer;
class TESCameraState {
public:
  virtual ~TESCameraState();
  virtual void Slot01();
  virtual void Slot02();
  virtual void Slot03();
  virtual void Slot04();
  virtual void Slot05();
  virtual void Slot06();
  virtual void Slot07();
  virtual void Slot08();
  virtual void Begin();
  virtual void End();
  virtual void
  Update(BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount> &);
  virtual void GetRotation(NiQuaternion &aRotation) const throw();
  virtual void GetTranslation(NiPoint3 &arTranslation) const throw();
  char inputUser[8];
  unsigned uiRefCount;
  TESCamera *pCamera;
  unsigned uiId;
};

class TESObjectREFR : public TESForm {
public:
  char refData[0xd0 - sizeof(TESForm)];
  NiPoint3 location;
  static TESObjectREFR *FindReferenceFor3D(NiAVObject *) throw();
};
class Actor : public TESObjectREFR {
public:
  float GetEyeLevel() const throw();
};
class PlayerCamera : public TESCamera {
public:
  bool ApplyCameraCaster(const NiPoint3 &, NiPoint3 &, Actor *&,
                         NiPoint3 *) throw();
  void CollideAndFadeOutActor(NiPoint3 &, Actor *&, bool) throw();
  NiQuaternion ApplyCameraShake(const NiQuaternion &) throw();
};
class BGSCameraShot;
extern NiAVObject *FUN_1404a5480(const BGSCameraShot *) throw();
class DialogueCameraState : public TESCameraState {
  char thirdPersonData[0x148 - sizeof(TESCameraState)];
  BGSCameraShot *pCamera;
  char dialogueParticipants[0x1a0 - 0x150];
  TESObjectREFR *spDialogueEventCamRef;
  char dialogueSettings[0x200 - 0x1a8];
  NiPoint3 CamTranslation;

protected:
  void UpdateCamera();
};
inline void CopyPoint(NiPoint3 &dest, const NiPoint3 &src) {
  dest.x = src.x;
  dest.y = src.y;
  dest.z = src.z;
}
// src: PC_PDB_2019 0x14083bbb0
void DialogueCameraState::UpdateCamera() {
  if (!pCamera)
    return;
  NiPoint3 translation;
  GetTranslation(translation);
  NiPointer<NiNode> spcameraRoot;
  NiQuaternion newRotation;
  if (TESCameraState::pCamera->GetCameraRoot(spcameraRoot)) {
    if (!spDialogueEventCamRef) {
      NiPoint3 casterOrigin;
      CopyPoint(casterOrigin, translation);
      if (pCamera) {
        NiAVObject *target = FUN_1404a5480(pCamera);
        if (target) {
          TESObjectREFR *ref = TESObjectREFR::FindReferenceFor3D(target);
          if (ref) {
            Actor *actor = ref->cFormType == 65 ? static_cast<Actor *>(ref) : 0;
            if (actor) {
              CopyPoint(casterOrigin, ref->location);
              casterOrigin.z += actor->GetEyeLevel();
            } else {
              CopyPoint(casterOrigin, target->m_kWorld.m_Translate);
            }
            Actor *pcollideActor;
            if (static_cast<PlayerCamera *>(TESCameraState::pCamera)
                    ->ApplyCameraCaster(casterOrigin, translation,
                                        pcollideActor, 0))
              CopyPoint(CamTranslation, translation);
            static_cast<PlayerCamera *>(TESCameraState::pCamera)
                ->CollideAndFadeOutActor(translation, pcollideActor, false);
          }
        }
      }
    }
    GetRotation(newRotation);
    newRotation = static_cast<PlayerCamera *>(TESCameraState::pCamera)
                      ->ApplyCameraShake(newRotation);
    NiMatrix3 rot;
    newRotation.ToRotation(rot);
    spcameraRoot->SetRotate(rot);
  } else {
    GetRotation(newRotation);
  }
  spcameraRoot->SetTranslate(translation);
  NiUpdateData update;
  spcameraRoot->Update(update);
}

// @f4-second-body 0x1401a27b0
void NiQuaternion::ToRotation(NiMatrix3 &rot) const throw() {
  float tx = 2.0f * m_fX;
  float ty = 2.0f * m_fY;
  float tz = 2.0f * m_fZ;
  float twx = tx * m_fW;
  float twy = ty * m_fW;
  float twz = tz * m_fW;
  float txx = tx * m_fX;
  float txy = ty * m_fX;
  float txz = tz * m_fX;
  float tyy = ty * m_fY;
  float tyz = tz * m_fY;
  float tzz = tz * m_fZ;

  rot.SetCol(0, 1.0f - (tyy + tzz), txy + twz, txz - twy);
  rot.SetCol(1, txy - twz, 1.0f - (txx + tzz), tyz + twx);
  rot.SetCol(2, txz + twy, tyz - twx, 1.0f - (txx + tyy));
}
}   // namespace f4m_14083bbb0
