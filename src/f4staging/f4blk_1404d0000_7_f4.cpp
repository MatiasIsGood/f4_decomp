// src/f4staging/f4blk_1404d0000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x1404d7850
namespace f4m_1404d7850 {
class BGSKeyword;
class TBO_InstanceData;
class CombatGroup;
class ConsoleLog;
class TESObjectREFR;
class Actor;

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
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry DAT_1438cd030[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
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
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;

class TESForm {
public:
  virtual ~TESForm();
  virtual void F00_0();  virtual void F00_1();  virtual void F00_2();  virtual void F00_3();
  virtual void F01_0();  virtual void F01_1();  virtual void F01_2();  virtual void F01_3();
  virtual void F02_0();  virtual void F02_1();  virtual void F02_2();  virtual void F02_3();
  virtual void F03_0();  virtual void F03_1();  virtual void F03_2();  virtual void F03_3();
  virtual void F10_0();  virtual void F10_1();  virtual void F10_2();  virtual void F10_3();
  virtual void F11_0();  virtual void F11_1();  virtual void F11_2();  virtual void F11_3();
  virtual void F12_0();  virtual void F12_1();  virtual void F12_2();  virtual void F12_3();
  virtual void F13_0();  virtual void F13_1();  virtual void F13_2();  virtual void F13_3();
  virtual void F20_0();  virtual void F20_1();  virtual void F20_2();  virtual void F20_3();
  virtual void F21_0();  virtual void F21_1();  virtual void F21_2();  virtual void F21_3();
  virtual void F22_0();  virtual void F22_1();  virtual void F22_2();  virtual void F22_3();
  virtual void F23_0();  virtual void F23_1();  virtual void F23_2();  virtual void F23_3();
  virtual void F30_0();  virtual void F30_1();  virtual void F30_2();  virtual void F30_3();
  virtual void F31_0();  virtual void F31_1();  virtual void F31_2();  virtual void F31_3();
  virtual void F32_0();  virtual void F32_1();  virtual void F32_2();  virtual void F32_3();
  virtual void F33_0();  virtual void F33_1();  virtual void F33_2();  virtual void F33_3();
  virtual void F40_0();  virtual void F40_1();  virtual void F40_2();  virtual void F40_3();
  virtual void F41_0();  virtual void F41_1();  virtual void F41_2();  virtual void F41_3();
  virtual void F42_0();  virtual void F42_1();  virtual void F42_2();  virtual void F42_3();
  virtual void F43_0();  virtual void F43_1();  virtual void F43_2();  virtual void F43_3();
  virtual void F50_0();  virtual void F50_1();  virtual void F50_2();  virtual void F50_3();
  virtual void F51_0();  virtual void F51_1();  virtual void F51_2();  virtual void F51_3();
  virtual void F52_0();  virtual void F52_1();  virtual void F52_2();  virtual void F52_3();
  virtual void F53_0();  virtual void F53_1();  virtual void F53_2();  virtual void F53_3();
  virtual void F60_0();  virtual void F60_1();  virtual void F60_2();  virtual void F60_3();
  virtual void F61_0();  virtual void F61_1();  virtual void F61_2();  virtual void F61_3();
  virtual void F62_0();  virtual void F62_1();  virtual void F62_2();  virtual void F62_3();
  virtual void F63_0();  virtual void F63_1();  virtual void F63_2();  virtual void F63_3();
  virtual void F70_0();  virtual void F70_1();  virtual void F70_2();  virtual void F70_3();
  virtual void F71_0();  virtual void F71_1();  virtual void F71_2();  virtual void F71_3();
  virtual void F72_0();  virtual void F72_1();  virtual void F72_2();  virtual void F72_3();
  virtual void F73_0();  virtual void F73_1();  virtual void F73_2();  virtual void F73_3();
  virtual void F80_0();  virtual void F80_1();  virtual void F80_2();  virtual void F80_3();
  virtual void F81_0();  virtual void F81_1();  virtual void F81_2();  virtual void F81_3();
  virtual void F82_0();  virtual void F82_1();  virtual void F82_2();  virtual void F82_3();
  virtual void F83_0();  virtual void F83_1();  virtual void F83_2();  virtual void F83_3();
  virtual void F90_0();  virtual void F90_1();  virtual void F90_2();  virtual void F90_3();
  virtual void F91_0();  virtual void F91_1();  virtual void F91_2();  virtual void F91_3();
  virtual void F92_0();  virtual void F92_1();  virtual void F92_2();  virtual void F92_3();
  virtual void F93_0();  virtual void F93_1();  virtual void F93_2();  virtual void F93_3();
  virtual void F100_0();  virtual void F100_1();  virtual void F100_2();  virtual void F100_3();
  virtual void F101_0();  virtual void F101_1();  virtual void F101_2();  virtual void F101_3();
  virtual void F102_0();  virtual void F102_1();  virtual void F102_2();  virtual void F102_3();
  virtual void F103_0();  virtual void F103_1();  virtual void F103_2();  virtual void F103_3();
  virtual void F110_0();  virtual void F110_1();  virtual void F110_2();  virtual void F110_3();
  virtual void F111_0();  virtual void F111_1();  virtual void F111_2();  virtual void F111_3();
  virtual void F112_0();  virtual void F112_1();  virtual void F112_2();  virtual void F112_3();
  virtual void F113_0();  virtual void F113_1();  virtual void F113_2();  virtual void F113_3();
  virtual void F120_0();  virtual void F120_1();  virtual void F120_2();  virtual void F120_3();
  virtual void F121_0();  virtual void F121_1();  virtual void F121_2();  virtual void F121_3();
  virtual void F122_0();  virtual void F122_1();  virtual void F122_2();  virtual void F122_3();
  virtual void F123_0();  virtual void F123_1();  virtual void F123_2();  virtual void F123_3();
  virtual void F130_0();  virtual void F130_1();  virtual void F130_2();  virtual void F130_3();
  virtual void F131_0();  virtual void F131_1();  virtual void F131_2();  virtual void F131_3();
  virtual void F132_0();  virtual void F132_1();  virtual void F132_2();  virtual void F132_3();
  virtual void F133_0();  virtual void F133_1();  virtual void F133_2();  virtual void F133_3();
  virtual void F140_0();  virtual void F140_1();  virtual void F140_2();  virtual void F140_3();
  virtual void F141_0();  virtual void F141_1();  virtual void F141_2();  virtual void F141_3();
  virtual void F142_0();  virtual void F142_1();  virtual void F142_2();  virtual void F142_3();
  virtual void F143_0();  virtual void F143_1();  virtual void F143_2();  virtual void F143_3();
  virtual void F150_0();
  void *sourceFiles;
  unsigned formFlags;
  unsigned formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};

template <class T> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
  virtual bool HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const throw();
};

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSink<int>,
                      public BSTEventSink<char>, public BSTEventSink<short>, public IAnimationGraphManagerHolder,
                      public IKeywordFormBase {
public:
  Actor *AsActor() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
};

class Actor : public TESObjectREFR {
public:
  virtual CombatGroup *GetCombatGroup() const;
};

struct CombatTarget {
  ActorHandle hActor;
  char targetData[0xcc];
};

struct CombatTargetArray {
  CombatTarget *data;
  unsigned capacity;
  unsigned pad;
  unsigned size;
};

class CombatGroup {
public:
  unsigned int uiGroupID;
  unsigned int uiGroupNum;
  CombatTargetArray TargetArray;
};

struct ConditionCheckParams {
  TESObjectREFR *pActionRef;
};

class ConsoleLog {
public:
  void PrintLine(const char *apFormat, ...) throw();
};
extern ConsoleLog *DAT_1458e0ae0;
extern __declspec(thread) bool DAT_146a8c830;

class Script {
public:
  static bool GetCombatTargetHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1,
                                                         void *apParam2, float &afReturnValue);
};

// src: PC_PDB_2019 0x1404d7850
bool Script::GetCombatTargetHasKeywordConditionFunction(ConditionCheckParams &arData, void *apParam1,
                                                        void *apParam2, float &afReturnValue) {
  afReturnValue = 0.0f;
  if (arData.pActionRef) {
    Actor *pActor = arData.pActionRef->AsActor();
    if (pActor && apParam1) {
      CombatGroup *pGroup = pActor->GetCombatGroup();
      if (pGroup) {
        for (unsigned int i = 0; i < pGroup->TargetArray.size; ++i) {
          ActorHandle hTarget = pGroup->TargetArray.data[i].hActor;
          NiPointer<Actor> sptarget;
          ActorManager::GetSmartPointer(hTarget, sptarget);
          if (sptarget && sptarget->HasKeyword(static_cast<const BGSKeyword *>(apParam1), 0)) {
            afReturnValue = 1.0f;
            break;
          }
        }
      }
    }
  }
  if (DAT_146a8c830)
    DAT_1458e0ae0->PrintLine("GetCombatTargetHasKeyword >> %0.2f", afReturnValue);
  return true;
}
}   // namespace f4m_1404d7850
