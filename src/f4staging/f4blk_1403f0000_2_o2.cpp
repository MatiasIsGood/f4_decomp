// src/f4staging/f4blk_1403f0000_2_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include <intrin.h>

// @f4 0x1403f2800
namespace f4m_1403f2800 {
class BSFixedString;
class IAnimationGraphManagerHolder;
class NiAVObject;
class NiControllerManager;
class NiControllerSequence;
class NiObjectNET;
class NiUpdateData;
class TES;
class TESObjectCELL;
class TESObjectREFR;
extern bool FUN_14081cdb0(IAnimationGraphManagerHolder const *self) throw();
extern bool FUN_141c944d0(class NiObjectNET *apObj) throw();
extern bool FUN_1400f73a0(TES *self, class TESObjectCELL *apCell,
                          bool abIgnorebuffered) throw();
extern void FUN_1403e0090(TESObjectCELL *self, class TESObjectREFR *apRef,
                          bool abOnTop, bool abQueueAttach) throw();
extern class NiControllerManager *
FUN_141c0f840(class NiObjectNET const *apObject) throw();
extern bool FUN_1401433d0(class TESObjectREFR *apAnimRef,
                          class NiControllerSequence *apEndSeq) throw();
extern bool FUN_141c15670(NiControllerSequence *self, char cPriority,
                          bool bStartOver, float fWeight, float fEaseInTime,
                          class NiControllerSequence *pkTimeSyncSeq,
                          bool bTransition) throw();
extern void FUN_141d81150(class NiAVObject *apObject, bool __formal) throw();
extern void FUN_141ba3be0(NiAVObject *self, class NiUpdateData &arData) throw();
extern class NiControllerSequence *
FUN_14013ec10(NiControllerManager *self,
              class BSFixedString const &kName) throw();
class NiUpdateData {
public:
  float time;
  void *camera;
  unsigned flags, renderObjects, fadeNodeDepth;
  explicit NiUpdateData(float t)
      : time(t), camera(0), flags(1), renderObjects(0), fadeNodeDepth(0) {}
};
class NiObjectNET {
public:
  virtual ~NiObjectNET();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    unsigned remaining = _InterlockedDecrement(&refCount);
    if (remaining == 0)
      DeleteThis();
  }
};
class NiAVObject : public NiObjectNET {
public:
  char objectData[0xf8];
  unsigned __int64 flags;
};
struct NiObjectPointer {
  NiAVObject *ptr;
  NiObjectPointer() : ptr(0) {}
  explicit NiObjectPointer(NiAVObject *p) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refCount);
  }
  ~NiObjectPointer() throw() {
    NiAVObject *old = ptr;
    if (old)
      old->Release();
  }
  void Set(NiAVObject *p) throw() {
    NiAVObject *old = ptr;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      ptr = p;
      if (old)
        old->Release();
    }
  }
};
class BSFixedString {
public:
  const char *str;
  BSFixedString(const char *) throw();
  ~BSFixedString() throw();
};
class NiControllerSequence {
  struct Methods {
    void *methods[40];
    void (*Deactivate)(NiControllerSequence *, float, bool) throw();
  } *methods;

public:
  char sequenceData[0x40];
  float beginKeyTime;
  char timingData[0x1c];
  unsigned state;
  float offset;
  void Deactivate() throw() { methods->Deactivate(this, 0.0f, false); }
  __forceinline void Reset(NiAVObject *object, bool checkState) throw() {
    if (!checkState || !state)
      FUN_141c15670(this, 0, false, 1.0f, 0.0f, 0, false);
    offset = -FLT_MAX;
    FUN_141d81150(object, true);
    NiUpdateData UpdateData(beginKeyTime);
    FUN_141ba3be0(object, UpdateData);
  }
};
class NiControllerManager {
public:
  char controller[0x10];
  unsigned short flags;
  char timeControllerState[0x3e];
  NiControllerSequence **sequences;
  unsigned short sequenceCapacity, sequenceCount;
  NiControllerSequence **activeSequences;
  unsigned activeCapacity, activeCount;
  __forceinline void DeactivateAll() throw() {
    for (unsigned i = 0; i < activeCount; ++i)
      activeSequences[i]->Deactivate();
  }
};
extern __declspec(thread) TESObjectREFR *DAT_146a8c720;
extern __declspec(thread) NiAVObject *DAT_146a8c718;
extern TES *DAT_145aa4288;
extern const char *DAT_1436e04c0, *DAT_1436e04d0;
class IAnimationGraphManagerHolder {
public:
  void *graphMethods;
};
struct LOADED_REF_DATA {
  void *loadedState;
  NiAVObject *data3D;
};
class TESBoundObject {
public:
  struct Methods {
    void *baseMethods[94];
    void (*Clone3D)(TESBoundObject *, TESObjectREFR *,
                    NiObjectPointer &) throw();
  } *methods;
};
class TESObjectREFR {
  struct Methods {
    void *refMethods[133];
    void (*InitHavok)(TESObjectREFR *) throw();
    void *loadMethods[2];
    void (*Set3D)(TESObjectREFR *, NiAVObject *, bool) throw();
  } *methods;
  char referenceBase[0x40];
  IAnimationGraphManagerHolder graphHolder;
  char handleData[0x68];
  TESObjectCELL *pParentCell;
  char transform[0x20];
  TESBoundObject *objectReference;
  void *refState;
  LOADED_REF_DATA *pLoadedData;

public:
  NiAVObject *Get3D() const {
    NiAVObject *object = 0;
    if (this == DAT_146a8c720)
      object = DAT_146a8c718;
    else if (pLoadedData)
      object = pLoadedData->data3D;
    return object;
  }
  void ResetAnimation() throw();
};

// src: PC_PDB_2019 0x1403f2800
void TESObjectREFR::ResetAnimation() throw() {
  if (FUN_14081cdb0(&graphHolder))
    return;
  NiObjectPointer object(Get3D());
  bool replaced = false;
  if (object.ptr && FUN_141c944d0(object.ptr)) {
    NiObjectPointer spnew3D;
    objectReference->methods->Clone3D(objectReference, this, spnew3D);
    methods->Set3D(this, spnew3D.ptr, true);
    methods->InitHavok(this);
    if (pParentCell && FUN_1400f73a0(DAT_145aa4288, pParentCell, false))
      FUN_1403e0090(pParentCell, this, false, false);
    replaced = true;
  }
  object.Set(Get3D());
  NiControllerManager *manager = FUN_141c0f840(object.ptr);
  if (manager) {
    for (unsigned i = 0; i < manager->sequenceCount; ++i) {
      NiControllerSequence *sequence = manager->sequences[i];
      if (sequence && sequence->state)
        FUN_1401433d0(this, sequence);
    }
    manager->DeactivateAll();
    manager->flags |= 8;
    NiControllerSequence *first = manager->sequences[0];
    if (first)
      first->Reset(object.ptr, false);
    manager->DeactivateAll();
    manager->flags &= ~8;
    NiControllerSequence *idle =
        FUN_14013ec10(manager, BSFixedString(DAT_1436e04c0));
    NiControllerSequence *specialIdle =
        FUN_14013ec10(manager, BSFixedString(DAT_1436e04d0));
    if (idle || specialIdle) {
      manager->flags |= 8;
      if (idle)
        idle->Reset(object.ptr, true);
      if (specialIdle)
        specialIdle->Reset(object.ptr, true);
    }
  }
  if (replaced)
    object.ptr->flags &= ~(1ULL << 30);
}
}   // namespace f4m_1403f2800
