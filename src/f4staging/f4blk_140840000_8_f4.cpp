// src/f4staging/f4blk_140840000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x1408483a0
namespace f4m_1408483a0 {
class Actor : public TESObjectREFR {};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T> void SaveData(const T *apData, unsigned auiSize, unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = uiBufferPosition + sizeof(T);
      if (end > uiBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(pBuffer + uiBufferPosition) = value;
      uiBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned uiBufferSize;
  unsigned uiBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};
class BGSLoadGameBuffer;

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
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
  T *operator->() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry DAT_1438cd030[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class CombatObject {
public:
  virtual ~CombatObject();
  void IncRefCount();
  void DecRefCount();
};
class CombatTargetLocation : public CombatObject {};
class CombatTargetSelectorPreferred : public CombatObject {};
class CombatObjectSaveLoadManager;
template <class T, class Manager, class Save, class Load> class CombatObjectT {
public:
  static void Save(Save *apSaveGameBuffer, T *apCombatObject);
};
typedef CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> CombatObjectSaver;

class AITimeStamp {
public:
  void SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) const;
  float fTime;
};

class CombatProblematicTargets {
public:
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
  void *pTargets[3];
};

class CombatBehaviorContextCloseMovement {
public:
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
  char pad0[0x18];
};

class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement {
public:
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const;
  NiPointer<CombatTargetLocation> spChargeTargetLocation;
  BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hMoveTarget;
  NiPointer<CombatTargetSelectorPreferred> spPriorityTarget;
  AITimeStamp AllowFlipDynamicObject;
  AITimeStamp AllowRecheckNearDynamicObject;
  AITimeStamp AllowAOEAttack;
  AITimeStamp AllowSideswipe;
  AITimeStamp AllowChargeRoar;
  AITimeStamp AllowDisengage;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hDynamicObjectThatTargetIsNear;
  float fTimeInCloseProximityToTarget;
  float fTimeNearTargetWithoutHitting;
  bool bKeepTryingToFlipThrow;
  CombatProblematicTargets ProblematicFlipThrowTargets;
};

// src: PC_PDB_2019 0x1408483a0
void CombatBehaviorContextChargingMovement::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) const {
  CombatBehaviorContextCloseMovement::SaveGame(apSaveGameBuffer);
  CombatObjectSaver::Save(apSaveGameBuffer, spChargeTargetLocation);
  CombatObjectSaver::Save(apSaveGameBuffer, spPriorityTarget);
  AllowFlipDynamicObject.SaveGame(apSaveGameBuffer);
  AllowRecheckNearDynamicObject.SaveGame(apSaveGameBuffer);
  AllowAOEAttack.SaveGame(apSaveGameBuffer);
  AllowSideswipe.SaveGame(apSaveGameBuffer);
  AllowChargeRoar.SaveGame(apSaveGameBuffer);
  AllowDisengage.SaveGame(apSaveGameBuffer);
  {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef = hDynamicObjectThatTargetIsNear;
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
    apSaveGameBuffer->SaveFormID(spRef, 0);
  }
  apSaveGameBuffer->SaveData(&fTimeNearTargetWithoutHitting, sizeof(fTimeNearTargetWithoutHitting));
  apSaveGameBuffer->SaveData(&fTimeInCloseProximityToTarget, sizeof(fTimeInCloseProximityToTarget));
  apSaveGameBuffer->SaveData(&bKeepTryingToFlipThrow, sizeof(bKeepTryingToFlipThrow));
  {
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor = hMoveTarget;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hActor, spActor);
    apSaveGameBuffer->SaveFormID(spActor, 0);
  }
  ProblematicFlipThrowTargets.SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_1408483a0
