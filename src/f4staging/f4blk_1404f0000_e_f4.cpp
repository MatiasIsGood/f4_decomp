// src/f4staging/f4blk_1404f0000_e_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1404fea80
namespace f4m_1404fea80 {
class ScriptLocals;
struct SCRIPT_PARAMETER;
class ExtraDataList;
class TESPackage;
class Actor;
class TESObjectREFR;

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
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T ObjectType;
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static bool GetSmartPointer(const HandleType &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType &aHandle,
                                                                  NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned)spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}

template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
  BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) {
    Interface::GetSmartPointer(aHandle, *this);
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefManager;

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  char pad1b[0x20 - 0x1b];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceData[0x100 - 0x30];
  ExtraDataList *pExtraList;
};

class AIProcess {
public:
  ObjectRefHandle FUN_140e2a230() throw();
  void SetProcedureIndexRunning(int ainumb) throw();
};

class Actor : public TESObjectREFR {
public:
  char data[0x300 - 0x108];
  AIProcess *pCurrentProcess;
  TESPackage *GetPackageSetAsPcurrent() throw();
};

class PlayerCharacter : public Actor {
public:
  bool IsPlayerFollower(Actor *apActor) throw();
  int GetNumberOfFollowers() throw();
};

class ExtraDataList {
public:
  TESPackage *GetPackageExtra() const throw();
};

class TESPackage {
public:
  virtual ~TESPackage();
  char form[0x18];
  unsigned uiPackFlags;
  char cPackType;
  void SetWaiting(bool abVal) throw();
};

extern PlayerCharacter *DAT_145aa4388;
extern int DAT_14371af28;

class Script {
public:
  static bool ParseParameters(const SCRIPT_PARAMETER *, const char *, unsigned int &, TESObjectREFR *,
                              TESObjectREFR *, Script *, ScriptLocals *, ...) throw();
  static bool StopWaitingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                  TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                  ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset);
};

// src: PC_PDB_2019 0x1404fea80
bool Script::StopWaitingFunction(const SCRIPT_PARAMETER *apParameters, const char *apCompiledParams,
                                 TESObjectREFR *apRefObject, TESObjectREFR *apContainer, Script *apScript,
                                 ScriptLocals *apScriptLocals, float &afReturnValue, unsigned int &auiOffset) {
  TESPackage *pPackage = 0;
  if (!ParseParameters(apParameters, apCompiledParams, auiOffset, apRefObject, apContainer, apScript,
                       apScriptLocals, &pPackage))
    return false;
  Actor *pActor = dynamic_cast<Actor *>(apRefObject);
  if (pActor && pPackage) {
    if (pActor->GetPackageSetAsPcurrent() == pPackage || pActor->pExtraList->GetPackageExtra() == pPackage) {
      if (pPackage->cPackType == 2) {
        pPackage->SetWaiting(false);
        pActor->pCurrentProcess->SetProcedureIndexRunning(3);
        return true;
      }
      if (pPackage->cPackType == 7 || pPackage->cPackType == 1) {
        BSPointerHandleSmartPointer<RefManager> sptarget(pActor->pCurrentProcess->FUN_140e2a230());
        Actor *pTarget = 0;
        if (sptarget && sptarget->formType == 0x41)
          pTarget = static_cast<Actor *>(sptarget.m_pObject);
        if (pTarget == DAT_145aa4388 && !DAT_145aa4388->IsPlayerFollower(pActor)) {
          int iMaxFollowers = DAT_14371af28;
          if (DAT_145aa4388->GetNumberOfFollowers() > iMaxFollowers)
            return true;
        }
        pPackage->SetWaiting(false);
      }
    }
  }
  return true;
}
}   // namespace f4m_1404fea80
