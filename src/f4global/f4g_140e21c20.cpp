#include "TESForm.h"
#include "BSSpinLock.h"
#include "NiRefObject.h"

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        long count = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((count & 0x3ff) == 0) DeleteThis();
    }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};

struct BGSSaveLoadBuffer { char* pBuffer; };
class BGSSaveGameBuffer {
public:
  virtual ~BGSSaveGameBuffer();
  virtual TESForm* GetForm();
  virtual TESObjectREFR* GetReference();
  virtual Actor* GetActor();
  void SaveFormID(const TESForm *apForm, unsigned aiUnusuedMetaDataArg) throw(); // Q14: nonthrowing form ID write
  void SaveDataEndian(const void *apData, unsigned auiSize, unsigned auiElementSize, unsigned aiUnusuedMetaDataArg);
  template <class T> void SaveData(const T *apData, unsigned auiSize, unsigned aiUnusuedMetaDataArg = 0) {
    if (auiSize == sizeof(T)) {
      T value = *apData;
      unsigned end = iBufferPosition + sizeof(T);
      if (end > iBufferSize)
        ExpandBuffer(end);
      *reinterpret_cast<T *>(Buffer.pBuffer + iBufferPosition) = value;
      iBufferPosition = end;
    } else {
      SaveDataEndian(apData, auiSize, sizeof(T), aiUnusuedMetaDataArg);
    }
  }

protected:
  void ExpandBuffer(unsigned auiMinSize);

public:
  BGSSaveLoadBuffer Buffer;
  unsigned iBufferSize;
  unsigned iBufferPosition;
};
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
public:
  char formState[0x10];
  TESForm* pForm;
};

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
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw(); // Q14: nonthrowing handle lookup
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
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

struct PACKAGE_DATA {
    unsigned iPackFlags;
    char cPackType;
};
class TESPackage : public TESForm {
public:
    virtual bool IsActorAtLocation(Actor*, bool, float, bool);
    virtual bool IsActorAtSecondLocation(Actor*, Actor*, bool, float, bool);
    virtual bool IsActorAtRefTarget(Actor*, int);
    virtual bool IsTargetAtLocation(Actor*, int);
    virtual bool IsPackageOwner(Actor*);
    PACKAGE_DATA PackData;
};
class TESDataHandler {
public:
    bool IsFormIDCreated(unsigned);
};
extern TESDataHandler* DAT_1458cf080;
class IProcedureTreeExecState;
class ActorPackageData {
public:
    virtual ~ActorPackageData();
    virtual int GetType() const;
    virtual void ResetPackData(TESPackage*);
    virtual void SetProcedureExecState(IProcedureTreeExecState&);
    virtual IProcedureTreeExecState* GetProcedureExecState();
    virtual void SaveGame(BGSSaveFormBuffer*);
};
class ActorPackage {
public:
    BSSpinLock PackageLock;
    TESPackage* pPackage;
    ActorPackageData* pData;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > hTarget;
    int iCurrentProcedureIndex;
    float fPackageStartTime;
    unsigned iModifiedPackageFlag;
    unsigned short iModifiedInterruptFlag;
    unsigned char ucActorPackageFlags, ucPreferredSpeed;
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// src: PC_PDB_2019 0x140e21c20
void ActorPackage::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) {
    Actor* actor = apSaveGameBuffer->GetActor();
    apSaveGameBuffer->SaveFormID(pPackage, 0);
    if (!pPackage)
        return;
    if (DAT_1458cf080->IsFormIDCreated(pPackage->iFormID)) {
        char cpackType = pPackage->PackData.cPackType;
        if (!pPackage->IsPackageOwner(actor))
            cpackType = -1;
        apSaveGameBuffer->SaveData(&cpackType, sizeof(cpackType));
        if (cpackType != -1)
            pPackage->SaveGame(apSaveGameBuffer);
    }
    char cpackDataType = pData ? static_cast<char>(pData->GetType()) : -1;
    apSaveGameBuffer->SaveData(&cpackDataType, sizeof(cpackDataType));
    if (cpackDataType != -1) {
        TESForm* form = apSaveGameBuffer->GetForm();
        apSaveGameBuffer->pForm = pPackage;
        pData->SaveGame(apSaveGameBuffer);
        apSaveGameBuffer->pForm = form;
    }
    apSaveGameBuffer->SaveData(&iCurrentProcedureIndex, sizeof(iCurrentProcedureIndex));
    apSaveGameBuffer->SaveData(&fPackageStartTime, sizeof(fPackageStartTime));
    apSaveGameBuffer->SaveData(&iModifiedPackageFlag, sizeof(iModifiedPackageFlag));
    apSaveGameBuffer->SaveData(&iModifiedInterruptFlag, sizeof(iModifiedInterruptFlag));
    apSaveGameBuffer->SaveData(&ucActorPackageFlags, sizeof(ucActorPackageFlags));
    apSaveGameBuffer->SaveData(&ucPreferredSpeed, sizeof(ucPreferredSpeed));
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > handle = hTarget;
    NiPointer<TESObjectREFR> target;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, target);
    apSaveGameBuffer->SaveFormID(target, 0);
}
