// src/f4staging/f4blk_140ff0000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x140ff51d0
namespace f4m_140ff51d0 {
class BGSSaveGameBuffer;
class TESForm;
extern void FUN_140d0a110(BGSSaveGameBuffer *self, unsigned auiMinSize);
extern void FUN_140d09aa0(BGSSaveGameBuffer *self, const TESForm *apForm,
                          unsigned aiUnusedMetaDataArg);
extern void FUN_140d09c70(BGSSaveGameBuffer *self, unsigned aiVariableValue);
extern void FUN_140d09eb0(BGSSaveGameBuffer *self, const void *apData,
                          unsigned auiSize, unsigned auiElementSize,
                          unsigned aiUnusedMetaDataArg);

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
  template <class T> void SaveData(const T *apData, unsigned auiSize) {
    if (auiSize == sizeof(T))
      Write(*apData);
  }
  template <class T> void Write(T aValue) {
    unsigned uiEnd = uiBufferPosition + sizeof(T);
    if (uiEnd > uiBufferSize)
      FUN_140d0a110(this, uiEnd);
    *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = aValue;
    uiBufferPosition = uiEnd;
  }
};

class NiPoint2 {
public:
  float x, y;
};
class NiPoint3 {
public:
  float x, y, z;
  NiPoint3(const NiPoint3 &aPoint) : x(aPoint.x), y(aPoint.y), z(aPoint.z) {}
  NiPoint3 &operator=(const NiPoint3 &aPoint) {
    x = aPoint.x;
    y = aPoint.y;
    z = aPoint.z;
    return *this;
  }
};

struct BSHandleRefObject {
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (((unsigned)_InterlockedDecrement(&uiRefCount) & 0x3ff) == 0)
      DeleteThis();
  }
  long uiRefCount;
};
class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned uiFormFlags;
  unsigned uiFormID;
  char formData[8];
  unsigned GetFormID() const { return uiFormID; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  NiPointer(T *apObject) {
    if (apObject)
      apObject->IncRefCount();
    m_pObject = apObject;
  }
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    T *pOld = m_pObject;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >
    ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(HandleType &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    HandleType &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
class RefSmartPointer : public NiPointer<TESObjectREFR> {
public:
  RefSmartPointer(const ObjectRefHandle &aHandle) {
    ObjectRefHandle hCopy(aHandle);
    RefManager::GetSmartPointer(hCopy, *this);
  }
};

class AITimeStamp {
public:
  float fTime;
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
};
class AITimer {
public:
  float fStart;
  float fDuration;
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T *GetData() const { return static_cast<T *>(data); }
};
template <class T> inline unsigned GetArraySize(const BSTArray<T> *apArray) {
  return apArray ? apArray->size : 0;
}

class CombatObject {
public:
  virtual ~CombatObject();
  unsigned uiRefCount;
  void FUN_14108be50(BGSSaveGameBuffer *apSaveGameBuffer) const;
};

class CombatProjectileDebugData : public CombatObject {
public:
  struct ProjectilePoint {
    NiPoint3 Location;
    NiPoint3 Velocity;
  };
  struct ProjectileData {
    BSTArray<ProjectilePoint> PointArray;
    TESObjectREFR *pProjectile;
    unsigned uiFlags;
    AITimer Timer;
  };
  virtual void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  BSTArray<ProjectileData *> ProjectileArray;
  NiPoint3 AttackerLocation;
  NiPoint3 AnticipatedAttackerLocation;
  NiPoint3 AnticipatedFireLocation;
  NiPoint3 ActualAttackerLocation;
  NiPoint3 ActualFireLocation;
  NiPoint3 TargetLocation;
  NiPoint3 AnticipatedTargetLocation;
  NiPoint3 ActualTargetLocation;
  NiPoint3 AimLocation;
  NiPoint3 ImpactLocation;
  NiPoint3 AttackerRotation;
  NiPoint3 AnticipatedAttackerRotation;
  NiPoint3 ActualAttackerRotation;
  NiPoint2 AttackerAimAngles;
  NiPoint2 AnticipatedAttackerAimAngles;
  NiPoint2 ActualAttackerAimAngles;
  float fAnticipatedFireTime;
  float fAnticipatedImpactTime;
  float fActualFireTime;
  float fActualImpactTime;
  ObjectRefHandle hTarget;
  AITimeStamp fTimeStamp;
};

// src: PC_PDB_2019 0x140ff51d0
void CombatProjectileDebugData::SaveGame(
    BGSSaveGameBuffer *apSaveGameBuffer) const {
  FUN_14108be50(apSaveGameBuffer);
  apSaveGameBuffer->SaveData(&AttackerLocation, sizeof(AttackerLocation));
  apSaveGameBuffer->SaveData(&AnticipatedAttackerLocation, sizeof(AnticipatedAttackerLocation));
  apSaveGameBuffer->SaveData(&AnticipatedFireLocation, sizeof(AnticipatedFireLocation));
  apSaveGameBuffer->SaveData(&ActualAttackerLocation, sizeof(ActualAttackerLocation));
  apSaveGameBuffer->SaveData(&ActualFireLocation, sizeof(ActualFireLocation));
  apSaveGameBuffer->SaveData(&TargetLocation, sizeof(TargetLocation));
  apSaveGameBuffer->SaveData(&AnticipatedTargetLocation, sizeof(AnticipatedTargetLocation));
  apSaveGameBuffer->SaveData(&ActualTargetLocation, sizeof(ActualTargetLocation));
  apSaveGameBuffer->SaveData(&AimLocation, sizeof(AimLocation));
  apSaveGameBuffer->SaveData(&ImpactLocation, sizeof(ImpactLocation));
  apSaveGameBuffer->SaveData(&AttackerRotation, sizeof(AttackerRotation));
  apSaveGameBuffer->SaveData(&AnticipatedAttackerRotation, sizeof(AnticipatedAttackerRotation));
  apSaveGameBuffer->SaveData(&ActualAttackerRotation, sizeof(ActualAttackerRotation));
  apSaveGameBuffer->SaveData(&AttackerAimAngles, sizeof(AttackerAimAngles));
  apSaveGameBuffer->SaveData(&AnticipatedAttackerAimAngles, sizeof(AnticipatedAttackerAimAngles));
  apSaveGameBuffer->SaveData(&ActualAttackerAimAngles, sizeof(ActualAttackerAimAngles));
  apSaveGameBuffer->SaveData(&fAnticipatedFireTime, sizeof(fAnticipatedFireTime));
  apSaveGameBuffer->SaveData(&fAnticipatedImpactTime, sizeof(fAnticipatedImpactTime));
  apSaveGameBuffer->SaveData(&fActualFireTime, sizeof(fActualFireTime));
  apSaveGameBuffer->SaveData(&fActualImpactTime, sizeof(fActualImpactTime));
  FUN_140d09aa0(apSaveGameBuffer, RefSmartPointer(hTarget), 0);
  fTimeStamp.SaveGame(apSaveGameBuffer);
  const BSTArray<ProjectileData *> *pArray = &ProjectileArray;
  unsigned uiCount = &ProjectileArray ? ProjectileArray.size : 0;
  FUN_140d09c70(apSaveGameBuffer, uiCount);
  for (unsigned i = 0; i < uiCount; ++i) {
    ProjectileData *const &rpData = pArray->GetData()[i];
    unsigned uiPointCount = GetArraySize(&rpData->PointArray);
    FUN_140d09c70(apSaveGameBuffer, uiPointCount);
    for (unsigned j = 0; j < uiPointCount; ++j) {
      const ProjectilePoint &rPoint = rpData->PointArray.GetData()[j];
      apSaveGameBuffer->SaveData(&rPoint.Location, sizeof(rPoint.Location));
      apSaveGameBuffer->SaveData(&rPoint.Velocity, sizeof(rPoint.Velocity));
    }
    TESObjectREFR *pProjectile = rpData->pProjectile;
    FUN_140d09aa0(apSaveGameBuffer,
                  (pProjectile && pProjectile->GetFormID())
                      ? NiPointer<TESObjectREFR>(pProjectile)
                      : NiPointer<TESObjectREFR>(),
                  0);
    FUN_140d09eb0(apSaveGameBuffer, &rpData->uiFlags, 4, 4, 0);
    rpData->Timer.SaveGame(apSaveGameBuffer);
  }
}
}   // namespace f4m_140ff51d0
