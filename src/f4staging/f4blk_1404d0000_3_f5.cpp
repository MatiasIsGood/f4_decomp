// src/f4staging/f4blk_1404d0000_3_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1404d3b50
namespace f4m_1404d3b50 {
class BGSScene;

class TESForm {
public:
  virtual ~TESForm();
  virtual void TESFormVirtual1();
  virtual void TESFormVirtual2();
  virtual void TESFormVirtual3();
  virtual void TESFormVirtual4();
  virtual void TESFormVirtual5();
  virtual void TESFormVirtual6();
  virtual void TESFormVirtual7();
  virtual void TESFormVirtual8();
  virtual void TESFormVirtual9();
  virtual void TESFormVirtual10();
  virtual void TESFormVirtual11();
  virtual void TESFormVirtual12();
  virtual void TESFormVirtual13();
  virtual void TESFormVirtual14();
  virtual void TESFormVirtual15();
  virtual void TESFormVirtual16();
  virtual void TESFormVirtual17();
  virtual void TESFormVirtual18();
  virtual void TESFormVirtual19();
  virtual void TESFormVirtual20();
  virtual void TESFormVirtual21();
  virtual void TESFormVirtual22();
  virtual void TESFormVirtual23();
  virtual void TESFormVirtual24();
  virtual void TESFormVirtual25();
  virtual void TESFormVirtual26();
  virtual void TESFormVirtual27();
  virtual void TESFormVirtual28();
  virtual void TESFormVirtual29();
  virtual void TESFormVirtual30();
  virtual void TESFormVirtual31();
  virtual void TESFormVirtual32();
  virtual void TESFormVirtual33();
  virtual void TESFormVirtual34();
  virtual void TESFormVirtual35();
  virtual void TESFormVirtual36();
  virtual void TESFormVirtual37();
  virtual void TESFormVirtual38();
  virtual void TESFormVirtual39();
  virtual void TESFormVirtual40();
  virtual void TESFormVirtual41();
  virtual void TESFormVirtual42();
  virtual void TESFormVirtual43();
  virtual void TESFormVirtual44();
  virtual void TESFormVirtual45();
  virtual void TESFormVirtual46();
  virtual void TESFormVirtual47();
  virtual void TESFormVirtual48();
  virtual void TESFormVirtual49();
  virtual void TESFormVirtual50();
  virtual void TESFormVirtual51();
  virtual void TESFormVirtual52();
  virtual void TESFormVirtual53();
  virtual void TESFormVirtual54();
  virtual void TESFormVirtual55();
  virtual void TESFormVirtual56();
  virtual void TESFormVirtual57();
  virtual const char *GetDisplayFullName();
  virtual void TESFormVirtual59();
  virtual void TESFormVirtual60();
  virtual void TESFormVirtual61();
  virtual void TESFormVirtual62();
  virtual void TESFormVirtual63();
  virtual void TESFormVirtual64();
  virtual void TESFormVirtual65();
  virtual void TESFormVirtual66();
  virtual void TESFormVirtual67();
  virtual void TESFormVirtual68();
  virtual void TESFormVirtual69();
  virtual void TESFormVirtual70();
  virtual void TESFormVirtual71();
  virtual void TESFormVirtual72();
  virtual void TESFormVirtual73();
  virtual void TESFormVirtual74();
  virtual void TESFormVirtual75();
  virtual void TESFormVirtual76();
  virtual void TESFormVirtual77();
  virtual void TESFormVirtual78();
  virtual void TESFormVirtual79();
  virtual void TESFormVirtual80();
  virtual void TESFormVirtual81();
  virtual void TESFormVirtual82();
  virtual void TESFormVirtual83();
  virtual void TESFormVirtual84();
  virtual void TESFormVirtual85();
  virtual void TESFormVirtual86();
  virtual void TESFormVirtual87();
  virtual void TESFormVirtual88();
  virtual void TESFormVirtual89();
  virtual void TESFormVirtual90();
  virtual void TESFormVirtual92();
  virtual BGSScene *GetCurrentScene() const;
  BGSScene *QCurrentScene() const throw() { return GetCurrentScene(); }
  const char *QDisplayFullName() throw() { return GetDisplayFullName(); }

  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  void DoDeleteThis() throw() { DeleteThis(); }

  void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
  void DecRefCount() {
    if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
      DoDeleteThis();
  }

  unsigned int uiRefCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class PlayerCharacter;
extern PlayerCharacter *DAT_145aa4388;
class PlayerCharacter : public TESObjectREFR {
public:
  static PlayerCharacter *GetSingleton() { return DAT_145aa4388; }
};

template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(nullptr) {}
  ~NiPointer() throw() {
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
  T *operator->() const { return m_pObject; }
  operator T *() const { return m_pObject; }

  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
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
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = nullptr;
    }
  } else {
    spSmartPointerOut = nullptr;
  }
  return spSmartPointerOut.m_pObject != nullptr;
}

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefHandleInterface;

static inline const char *GetRefName(TESObjectREFR *apRef) throw() { return apRef->GetDisplayFullName(); }

template <class Manager> class BSPointerHandleSmartPointer;
template <> class BSPointerHandleSmartPointer<RefHandleInterface> : public NiPointer<TESObjectREFR> {
public:
  BSPointerHandleSmartPointer(const ObjectRefHandle &aHandle) throw() { RefHandleInterface::GetSmartPointer(aHandle, *this); }
};
typedef BSPointerHandleSmartPointer<RefHandleInterface> RefSmartPointer;

class BGSScene {
public:
  ObjectRefHandle GetLastSpeaker() throw();
  ObjectRefHandle GetLastTarget() throw();
};

struct ConditionCheckParams {
  TESObjectREFR *pActionRef;
};

class ConsoleLog;
extern ConsoleLog *DAT_1458e0ae0;
class ConsoleLog {
public:
  static ConsoleLog *GetSingleton() { return DAT_1458e0ae0; }
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;
extern PlayerCharacter *DAT_145aa4388;

class Script {
public:
  static bool IsPlayerInConversationConditionFunction(ConditionCheckParams &arData, void *, void *,
                                                      float &afReturnValue);
};

// src: PC_PDB_2019 0x1404d3b50
bool Script::IsPlayerInConversationConditionFunction(ConditionCheckParams &arData, void *, void *,
                                                     float &afReturnValue) {
  afReturnValue = 0.0f;
  BGSScene *pScene = arData.pActionRef->QCurrentScene();
  if (pScene) {
    RefSmartPointer spspeaker(pScene->GetLastSpeaker());
    RefSmartPointer splistener(pScene->GetLastTarget());

    if (spspeaker && splistener && (PlayerCharacter::GetSingleton() == spspeaker || PlayerCharacter::GetSingleton() == splistener)) {
      afReturnValue = 1.0f;
      if (DAT_146a8c830) {
        ConsoleLog *pLog = ConsoleLog::GetSingleton();
        PlayerCharacter *pPlayer = PlayerCharacter::GetSingleton();
        pLog->PrintLine("Player in the current conversation (is the %s) with %s",
                                 pPlayer == spspeaker ? "speaker" : "listener", arData.pActionRef->GetDisplayFullName());

      }
    }
  }
  if (afReturnValue == 0.0f && DAT_146a8c830)
    ConsoleLog::GetSingleton()->PrintLine("Player NOT in the current conversation (neither speaker or listener) with %s",
                             arData.pActionRef->GetDisplayFullName());
  return true;
}
}   // namespace f4m_1404d3b50
