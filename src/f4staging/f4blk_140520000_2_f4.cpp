// src/f4staging/f4blk_140520000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1405227a0
#pragma push_macro("VF1")
namespace f4m_1405227a0 {
struct SCRIPT_PARAMETER;
class ScriptLocals;
class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
class Script;
class BGSKeyword;

#define VF1(n) virtual void vf##n();

class TESForm {
public:
  virtual ~TESForm();
  VF1(1) VF1(2) VF1(3) VF1(4) VF1(5) VF1(6) VF1(7) VF1(8)
  VF1(9) VF1(10) VF1(11) VF1(12) VF1(13) VF1(14) VF1(15) VF1(16)
  VF1(17) VF1(18) VF1(19) VF1(20) VF1(21) VF1(22) VF1(23) VF1(24)
  VF1(25) VF1(26) VF1(27) VF1(28) VF1(29) VF1(30) VF1(31) VF1(32)
  VF1(33) VF1(34) VF1(35) VF1(36) VF1(37) VF1(38) VF1(39) VF1(40)
  VF1(41) VF1(42) VF1(43) VF1(44) VF1(45) VF1(46) VF1(47) VF1(48)
  VF1(49) VF1(50) VF1(51) VF1(52) VF1(53) VF1(54) VF1(55) VF1(56)
  VF1(57)
  virtual const char *GetName();
  __forceinline const char *Name() throw() { return GetName(); }
  char pad08[0xc];
  unsigned formID;
  __forceinline unsigned GetFormID() const { return formID; }
  char pad18[2];
  unsigned char formType;
  char pad1b[5];
};

class TESObject : public TESForm {};

class TESFaction : public TESForm {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  __forceinline void Release() throw() { DeleteThis(); }
  void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(reinterpret_cast<long *>(&refCount));
    if ((count & 0x3ff) == 0)
      Release();
  }
  void IncRefCount() throw() {
    _InterlockedIncrement(reinterpret_cast<long *>(&refCount));
  }
  unsigned refCount;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool IsFurniture() const throw();
  void SetLinkedRef(TESObjectREFR *apRef, BGSKeyword *apKeyword) throw();
};

class Actor : public TESObjectREFR {
public:
  void AddFaction(TESFaction *apFaction, int aiRank) throw();
};

class BSExtraData {
public:
  char pad[0x18];
  TESForm *data;
};

class BGSDefaultObjectManager {
public:
  char pad[0xb98];
  TESObject *object;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned handle;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &o) { handle = o.handle; }
  bool operator==(const BSPointerHandle &o) const { return handle == o.handle; }
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  NiPointer(const NiPointer &o) throw() : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T Object;
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.handle;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = DAT_1438cd030[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

class ReferencePointer : public NiPointer<TESObjectREFR> {
public:
  explicit ReferencePointer(const ObjectHandle &handle) {
    BSPointerHandleManagerInterface<TESObjectREFR,
                                    HandleManager>::GetSmartPointer(handle,
                                                                    *this);
  }
};
extern ConsoleLog *DAT_1458e0ae0;
__forceinline ConsoleLog *GetLog() { return DAT_1458e0ae0; }

extern TESObjectREFR *DAT_145aa4388;
extern ObjectHandle DAT_145adb4a8;
extern const char DAT_142c9fe50[];
extern const char DAT_142c9fc60[];
extern const char DAT_142c9fcd0[];
extern const char DAT_142c9fd80[];
extern const char DAT_142c9fdd0[];
extern float DAT_142c48d60;

extern bool FUN_1404e37d0(const SCRIPT_PARAMETER *arg0, const char *arg1,
                          unsigned &arg2, TESObjectREFR *arg3,
                          TESObjectREFR *arg4, Script *arg5, ScriptLocals *arg6,
                          ...) throw();
extern BGSDefaultObjectManager &FUN_14006b2a0() throw();
extern ObjectHandle FUN_1405121d0(TESObjectREFR *apPlaceAtRef,
                                  TESObject *apObject, int aiCount,
                                  int aiDistance, int aiDirection,
                                  float afHealthPerc,
                                  bool abForcePersist) throw();
extern BSExtraData *FUN_140045ee0(const TESObjectREFR *self,
                                  unsigned char aType) throw();

class Script {
public:
  static bool PlaceFurnTestFunction(const SCRIPT_PARAMETER *, const char *,
                                    TESObjectREFR *, TESObjectREFR *, Script *,
                                    ScriptLocals *, float &, unsigned &);
};

// src: PC_PDB_2019 0x1405227a0
bool Script::PlaceFurnTestFunction(const SCRIPT_PARAMETER *apParameters,
                                   const char *apCompiledParams,
                                   TESObjectREFR *apRefObject,
                                   TESObjectREFR *apContainer, Script *apScript,
                                   ScriptLocals *apScriptLocals,
                                   float &afReturnValue, unsigned &auiOffset) {
  afReturnValue = 0;
  TESObject *pitem = 0;
  if (!FUN_1404e37d0(apParameters, apCompiledParams, auiOffset, apRefObject,
                     apContainer, apScript, apScriptLocals, &pitem))
    return false;
  if (!pitem) {
    pitem = FUN_14006b2a0().object;
    if (!pitem) {
      GetLog()->PrintLine(DAT_142c9fe50);
      return true;
    }
  }
  if (pitem->formType == 0x2d) {
    ObjectHandle handle = DAT_145adb4a8;
    ReferencePointer sptarget(handle);
    if (sptarget.ptr) {
      if (sptarget.ptr->IsFurniture()) {
        ReferencePointer spplacedref(
            FUN_1405121d0(DAT_145aa4388, pitem, 1, 0, 0, DAT_142c48d60, false));
        if (spplacedref.ptr) {
          Actor *actor = spplacedref.ptr->formType == 0x41
                             ? static_cast<Actor *>(spplacedref.ptr)
                             : 0;
          if (actor) {
            actor->SetLinkedRef(sptarget.ptr, 0);
            BSExtraData *extra = FUN_140045ee0(sptarget.ptr, 0x21);
            if (extra) {
              TESForm *faction = extra->data;
              if (faction && faction->formType == 0xe)
                actor->AddFaction(static_cast<TESFaction *>(faction), 10);
              else {
                unsigned formID = sptarget.ptr->GetFormID();
                ConsoleLog *log = GetLog();
                log->PrintLine(DAT_142c9fc60, sptarget.ptr->Name(), formID);
              }
            }
            afReturnValue = 1.0f;
          } else {
            {
              unsigned itemID = pitem->GetFormID();
              unsigned placedID = spplacedref.ptr->GetFormID();
              ConsoleLog *log = GetLog();
              log->PrintLine(DAT_142c9fcd0, pitem->Name(), itemID,
                             spplacedref.ptr->Name(), placedID);
            }
          }
        } else {
          {
            unsigned formID = pitem->GetFormID();
            ConsoleLog *log = GetLog();
            log->PrintLine("The NPC %s (%08x) failed to instantiate.",
                           pitem->Name(), formID);
          }
        }
      } else {
        {
          unsigned formID = sptarget.ptr->GetFormID();
          ConsoleLog *log = GetLog();
          log->PrintLine("The target ref %s (%08x) is not furniture.",
                         sptarget.ptr->Name(), formID);
        }
      }
    } else {
      GetLog()->PrintLine(DAT_142c9fd80);
    }
    return true;
  }
  {
    unsigned formID = pitem->GetFormID();
    ConsoleLog *log = GetLog();
    log->PrintLine(DAT_142c9fdd0, pitem->Name(), formID);
  }
  return true;
}
}   // namespace f4m_1405227a0
#pragma pop_macro("VF1")
