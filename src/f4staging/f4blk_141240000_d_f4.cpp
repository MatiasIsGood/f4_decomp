// src/f4staging/f4blk_141240000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>

// @f4 0x14124d6f0
namespace f4m_14124d6f0 {
class TESForm {
public:
  virtual ~TESForm();
  void *pSourceFiles;
  unsigned iFormFlags;
  unsigned iFormID;
  unsigned short sInGameFormFlags;
  unsigned char cFormType;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DeleteThis();
  }
  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};

class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg);
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T> void SaveData(const T *apData, unsigned auiSize, unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = iBufferPosition + sizeof(T);
      if (end > iBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(pBuffer + iBufferPosition) = value;
      iBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  char *pBuffer;
  unsigned iBufferSize;
  unsigned iBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {};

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
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

class TESCamera;

class BSIntrusiveRefCounted {
public:
  long uiRefCount;
};

class BSInputEventUser {
public:
  virtual ~BSInputEventUser();
  virtual void Reserved01();
  virtual void Reserved02();
  virtual void Reserved03();
  virtual void Reserved04();
  virtual void Reserved05();
  virtual void Reserved06();
  virtual void Reserved07();
  virtual void Reserved08();
  virtual void Reserved09();
  virtual void Reserved0A();
  virtual void Reserved0B();
  virtual void Reserved0C();
  virtual void Reserved0D();

  bool bInputEventHandlingEnabled;
};

class TESCameraState : public BSIntrusiveRefCounted, public BSInputEventUser {
public:
  virtual void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);

  TESCamera *pCamera;
  unsigned uiID;
};

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  BSTSmartPointer(const BSTSmartPointer &aRhs) : pPointer(aRhs.pPointer) {
    if (aRhs.pPointer)
      _InterlockedIncrement(&aRhs.pPointer->uiRefCount);
  }
  BSTSmartPointer &operator=(T *apPointer) {
    T *pOld = pPointer;
    if (apPointer != pOld) {
      if (apPointer)
        _InterlockedIncrement(&apPointer->uiRefCount);
      pPointer = apPointer;
      if (pOld) {
        if (_InterlockedDecrement(&pOld->uiRefCount) == 0)
          delete pOld;
      }
    }
    return *this;
  }
  T *operator->() const { return pPointer; }
  T *pPointer;
};

template <unsigned N> class BSTSmallArrayHeapAllocator {
public:
  void *QBuffer() { return bLocal ? static_cast<void *>(Buffer) : pHeap; }
  unsigned uiCapacity : 31;
  unsigned bLocal : 1;
  union {
    void *pHeap;
    char Buffer[N];
  };
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  struct iterator {
    iterator() : pItem(0) {}
    iterator(T *apItem) : pItem(apItem) {}
    iterator &operator=(const iterator &aRhs) {
      if (this != &aRhs)
        pItem = aRhs.pItem;
      return *this;
    }
    T &operator*() const { return *pItem; }
    iterator &operator++() {
      ++pItem;
      return *this;
    }
    bool operator!=(const iterator &aRhs) const { return pItem != aRhs.pItem; }
    T *pItem;
  };
  T *QData() { return static_cast<T *>(this->QBuffer()); }
  iterator begin() {
    iterator it;
    it = iterator(size == 0 ? 0 : QData());
    return it;
  }
  iterator end() {
    iterator it;
    it = iterator(size == 0 ? 0 : QData() + size);
    return it;
  }
  unsigned Add(const T &aValue) {
    unsigned uiAllocSize = this->uiCapacity;
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned uiIndex = AddUninitialized(functor, uiAllocSize, sizeof(T));
    if (uiIndex != 0xffffffff)
      new (QData() + uiIndex) T(aValue);
    return uiIndex;
  }
};

namespace UserEvents {
enum INPUT_CONTEXT_ID { kLooksMenu = 10 };
}

class ControlMap {
public:
  bool PopInputContext(UserEvents::INPUT_CONTEXT_ID aeContext);
  void PushInputContext(UserEvents::INPUT_CONTEXT_ID aeNewActiveContext);
};
extern ControlMap *DAT_1459da210;

class TESCamera {
public:
  virtual ~TESCamera();
  char cameraFields[0x20];
  BSTSmartPointer<TESCameraState> currentState;
  void SetState(TESCameraState *apState) { currentState = apState; }
};

class PlayerCamera : public TESCamera {
public:
  char receivers[0x64 - 0x30];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCameraTarget;
  BSTArray<BSTSmartPointer<TESCameraState>, BSTSmallArrayHeapAllocator<104> > TempReturnStatesA;
  BSTSmartPointer<TESCameraState> CameraStatesA[13];
  char physics[0x160 - 0x148];
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hSavedCollidedActor;
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCollisionIgnoredReference;
  float fWorldFOV;
  float f1stPersonFOV;
  float fFOVAdjustCurrent;
  float fFOVAdjustTarget;
  float fFOVAdjustPerSec;
  float fFOVAnimatorAdjust;
  float fCollisionDistPercent;
  float fCurPlayerVisible;
  float bufferedCameraPos[3];
  float fHeading;
  float fTimeInPitchZero;
  float fOriginalPitchToZero;
  unsigned uiFurnitureCollisionGroup;
  bool bAllowAutoVanityMode;
  bool bBowZoomedIn;
  bool bFreeRotationReady;
  bool bCameraPosBuffered;
  bool bZeroOutPitch;

  bool QCameraEquals(int aeState) const {
    return currentState.pPointer && currentState.pPointer == CameraStatesA[aeState].pPointer;
  }
  void SaveGame(BGSSaveFormBuffer *apSaveGameBuffer);

private:
  TESCameraState *PopState();
};

// src: PC_PDB_2019 0x14124d6f0
void PlayerCamera::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
  if (QCameraEquals(3))
    DAT_1459da210->PopInputContext(UserEvents::kLooksMenu);

  bool bFirstPopped = QCameraEquals(1);
  bool bFirstPoppedAlt = QCameraEquals(6);
  bool bSecondPopped = false;
  bool bSecondPoppedAlt = false;
  if (bFirstPopped || bFirstPoppedAlt) {
    SetState(PopState());
    bSecondPopped = QCameraEquals(1);
    bSecondPoppedAlt = QCameraEquals(6);
    if (bSecondPopped || bSecondPoppedAlt)
      SetState(PopState());
  }

  apSaveGameBuffer->SaveData(&bAllowAutoVanityMode, sizeof(bAllowAutoVanityMode));
  apSaveGameBuffer->SaveData(&bFreeRotationReady, sizeof(bFreeRotationReady));
  apSaveGameBuffer->SaveData(&fWorldFOV, sizeof(fWorldFOV));
  apSaveGameBuffer->SaveData(&f1stPersonFOV, sizeof(f1stPersonFOV));
  {
    NiPointer<TESObjectREFR> spIgnored;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIgnored(hCollisionIgnoredReference);
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hIgnored, spIgnored);
    apSaveGameBuffer->SaveFormID(spIgnored, 0);
  }
  apSaveGameBuffer->SaveData(&uiFurnitureCollisionGroup, sizeof(uiFurnitureCollisionGroup));

  CameraStatesA[0]->SaveGame(apSaveGameBuffer);
  CameraStatesA[8]->SaveGame(apSaveGameBuffer);
  CameraStatesA[1]->SaveGame(apSaveGameBuffer);
  CameraStatesA[2]->SaveGame(apSaveGameBuffer);
  CameraStatesA[3]->SaveGame(apSaveGameBuffer);
  CameraStatesA[4]->SaveGame(apSaveGameBuffer);
  CameraStatesA[9]->SaveGame(apSaveGameBuffer);
  CameraStatesA[6]->SaveGame(apSaveGameBuffer);
  CameraStatesA[10]->SaveGame(apSaveGameBuffer);
  CameraStatesA[5]->SaveGame(apSaveGameBuffer);
  CameraStatesA[11]->SaveGame(apSaveGameBuffer);
  CameraStatesA[7]->SaveGame(apSaveGameBuffer);
  CameraStatesA[12]->SaveGame(apSaveGameBuffer);

  unsigned uistateID = currentState->uiID;
  apSaveGameBuffer->SaveData(&uistateID, sizeof(uistateID));
  unsigned uinumTempStates = TempReturnStatesA.size;
  apSaveGameBuffer->SaveData(&uinumTempStates, sizeof(uinumTempStates));
  for (auto &rState : TempReturnStatesA) {
    uistateID = rState->uiID;
    apSaveGameBuffer->SaveData(&uistateID, sizeof(uistateID));
  }

  apSaveGameBuffer->SaveData(&fTimeInPitchZero, sizeof(fTimeInPitchZero));
  apSaveGameBuffer->SaveData(&fOriginalPitchToZero, sizeof(fOriginalPitchToZero));
  apSaveGameBuffer->SaveData(&bZeroOutPitch, sizeof(bZeroOutPitch));

  if (bSecondPopped) {
    TESCameraState *pState = CameraStatesA[1].pPointer;
    TempReturnStatesA.Add(currentState);
    SetState(pState);
  } else if (bSecondPoppedAlt) {
    TESCameraState *pState = CameraStatesA[6].pPointer;
    TempReturnStatesA.Add(currentState);
    SetState(pState);
  }
  if (bFirstPopped) {
    TESCameraState *pState = CameraStatesA[1].pPointer;
    TempReturnStatesA.Add(currentState);
    SetState(pState);
  } else if (bFirstPoppedAlt) {
    TESCameraState *pState = CameraStatesA[6].pPointer;
    TempReturnStatesA.Add(currentState);
    SetState(pState);
  }

  if (QCameraEquals(3))
    DAT_1459da210->PushInputContext(UserEvents::kLooksMenu);
}
}   // namespace f4m_14124d6f0
