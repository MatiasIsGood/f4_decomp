// src/f4staging/f4blk_140400000_5_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140405c60
namespace f4m_140405c60 {
class BGSAction;
class BGSKeyword;
class TESIdleForm;
class TBO_InstanceData;

class BSFixedString {
public:
  BSFixedString() throw();
  ~BSFixedString() throw();
  unsigned int QLength() const throw();

  const char *pData;
};

class NiAVObject {
public:
  void SetAppCulled(bool abCulled) throw() {
    (*reinterpret_cast<void (***)(NiAVObject *, bool)>(this))[45](this,
                                                                  abCulled);
  }
};

class TESForm {
public:
  virtual ~TESForm();

  char formData[0x18];
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();

  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  void DecRefCount() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0) {
      DeleteThis();
    }
  }

  volatile long refCount;
};

template <class Event> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class BSActiveGraphIfInactiveEvent;
class BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}

class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
  virtual bool NotifyAnimationGraphImpl(const BSFixedString &arEventName);
  virtual void EventSuccessfullyProcessed();
  virtual void ModifyInitialAnimationState(bool abState);

  bool NotifyAnimationGraph(const BSFixedString &arEventName) throw() {
    bool bResult = NotifyAnimationGraphImpl(arEventName);
    return bResult;
  }
};

class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *apKeyword,
                          const TBO_InstanceData *apData) const;

  bool HasKeyword(const BGSKeyword *apKeyword) const throw() {
    return HasKeyword(apKeyword, 0);
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned int uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &arRhs) { uiHandle = arRhs.uiHandle; }
};

class Actor;

class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase {
public:
  void PostAttach(bool abAnimCallback);
  bool IsFurniture() const throw();
  bool QHasExtra(unsigned char aType) const throw();
  BSPointerHandle<Actor> GetMarkerUser(unsigned int aiMarkerIndex,
                                       bool abIgnoreReservations) const
      throw();
  NiAVObject *Get3D() const throw() {
    return (*reinterpret_cast<NiAVObject *(***)(const TESObjectREFR *)>(
        const_cast<TESObjectREFR *>(this)))[140](this);
  }
};

class Actor : public TESObjectREFR {};

template <class T> class NiPointer {
public:
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject) {
      pObject->DecRefCount();
    }
  }
  void Set(T *apValue) throw() {
    T *pOld = pObject;
    if (pOld != apValue) {
      if (apValue) {
        apValue->IncRefCount();
      }
      pObject = apValue;
      if (pOld) {
        pOld->DecRefCount();
      }
    }
  }
  NiPointer(const NiPointer &arRhs) throw() : pObject(arRhs.pObject) {
    if (pObject) {
      pObject->IncRefCount();
    }
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }

  T *pObject;
};

struct HandleEntry {
  unsigned int uiState;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw() {
    unsigned int uiValue = aHandle.uiHandle;
    if (!uiValue) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned int uiIndex = uiValue & 0x1fffff;
      HandleEntry &rEntry = DAT_1438cd030[uiIndex];
      spSmartPointerOut.Set(static_cast<T *>(rEntry.pObject));
      if (!(rEntry.uiState & 0x4000000) ||
          ((rEntry.uiState ^ uiValue) & 0x3e00000) != 0 ||
          (static_cast<unsigned int>(spSmartPointerOut.pObject->refCount) >>
           11) != uiIndex) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.pObject != 0;
  }
};

extern BGSKeyword *FUN_1401e29d0() throw();

class BGSDefaultObjectManager {
public:
  char cDefaultObjects[0x178];
  BGSAction *pPostAttachAction;
};

template <class T> class BSTSingletonImplicit {
public:
  static T &QInstance() throw();
};

__forceinline NiPointer<Actor>
ResolveActor(const BSPointerHandle<Actor> &aHandle) throw() {
  NiPointer<Actor> spActor;
  BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(
      aHandle, spActor);
  return spActor;
}

class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned int u;
    };
    Data(float afValue) : f(afValue) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();

  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned int ePriority;
  Data ActionData;
};

class ActionOutput {
public:
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}

  BSFixedString AnimEvent;
  BSFixedString TargetAnimEvent;
  unsigned int iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned int uiSequenceIndex;
};

class BGSActionData : public ActionInput, public ActionOutput {
public:
  BGSActionData(ACTIONPRIORITY aePriority, TESObjectREFR *apSource,
                BGSAction *apAction, TESObjectREFR *apTarget,
                Data aData) throw()
      : ActionInput(aePriority, apSource, apAction, apTarget, aData),
        uiFlags(0) {}
  virtual ~BGSActionData() throw() {}

  unsigned int uiFlags;
};

class TESIdleManager {
public:
  TESIdleForm *GetIdleToPlay(BGSActionData *apActionData) throw();
};
extern TESIdleManager *DAT_1458d0aa0;

// src: PC_PDB_2019 0x140405c60
void TESObjectREFR::PostAttach(bool abAnimCallback) {
  if (abAnimCallback) {
    ModifyInitialAnimationState(false);
  }
  if (IsFurniture() &&
      HasKeyword(FUN_1401e29d0())) {
    NiPointer<Actor> spusingActor = ResolveActor(GetMarkerUser(0, false));
    if (spusingActor) {
      if (spusingActor->QHasExtra(0xcd) && Get3D()) {
        Get3D()->SetAppCulled(true);
        BGSDefaultObjectManager &rDefaults =
            BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance();
        BGSActionData actionData(ActionInput::Normal, this,
                                 rDefaults.pPostAttachAction, 0,
                                 ActionInput::Data(0.0f));
        DAT_1458d0aa0->GetIdleToPlay(&actionData);
        if (actionData.AnimEvent.QLength()) {
          NotifyAnimationGraph(actionData.AnimEvent);
        }
      }
    }
  }
}
}   // namespace f4m_140405c60
