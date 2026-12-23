// src/f4staging/f4blk_140e30000_0_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"

// @f4 0x140e30010
namespace f4m_140e30010 {
extern float DAT_142c4b1f0;

void FUN_140e2a800(void* self, void* arg, int mode);

struct Sub_140e30010
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual bool unk250(void* arg, int r8, float xmm3, uint8_t stackArg);
};

struct Inner_140e30010
{
    char pad00[0x20];
    uint32_t flags;
};

struct Owner_140e30010
{
    char pad00[0x20];
    Sub_140e30010* sub;
};

bool FUN_140e30010(Owner_140e30010* self, void* arg)
{
    Sub_140e30010* sub = self->sub;
    if (sub != 0)
    {
        if (!sub->unk250(arg, 0, DAT_142c4b1f0, 0))
        {
            FUN_140e2a800(self, arg, -1);
            return false;
        }
    }

    if ((uint8_t)(((Inner_140e30010*)self->sub)->flags >> 2) & 1)
        FUN_140e2a800(self, arg, 1);

    return false;
}
}   // namespace f4m_140e30010

// @f4 0x140e30080
namespace f4m_140e30080 {
extern const unsigned DAT_1438cce04;
class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() throw() {
        unsigned remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (!(remaining & 0x3ff)) DeleteThis();
    }
};
class TESBoundObject : public TESForm {};
class TESObjectLIGH : public TESBoundObject {
public:
    bool TestFlag(unsigned bit) const { return ((data.flags >> bit) & 1) != 0; }
    char components[0x128];
    struct { int time; unsigned radius, color, flags; } data;
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {};
struct OBJ_REFR { NiPoint3A Angle, Location; TESBoundObject* pObjectReference; };
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    char referenceComponents[0x90];
    OBJ_REFR data;
};
enum PROCESS_TYPE {};
class Actor : public TESObjectREFR { public: PROCESS_TYPE GetCurrentProcessType() const; };
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T* object) : m_pObject(object) { if (object) object->IncRefCount(); }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject) apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld) pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(DAT_1438cce04) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;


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
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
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
typedef BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> ReferenceHandles;

class PackageTarget {
    friend class AIProcess;
    ObjectHandle GetTargReference() const;
};
class TESPackage : public TESForm {
public:
    bool TestFlag(unsigned bit) const { return ((PackData.iPackFlags >> bit) & 1) != 0; }
    virtual bool IsActorAtLocation(Actor*, bool, float, bool);
    struct { unsigned iPackFlags; char cPackType; } PackData;
    int GetInitialTargetCount();
    char packageData[24];
    PackageTarget* pPackTarg;
    void* pIdleCollection;
    struct { struct { char dateAndTime[8]; int iDuration; } PSData; } packSched;
    char packageActions[100];
    int ePROCEDURE_TYPE;
};
class AIProcess {
private:
    bool CheckIfHasObject_LowOrMiddleHigh(Actor*, int);
    bool ProcessActivate_Low(Actor*, bool);
    void ProcessEscort_Low(Actor*);
public:
    bool SetTargetForPackage(Actor*);
    void SetProcedureIndexRunning(int);
    void AddToProcedureIndexRunning(Actor*, int);
private:
    void ProcessAcquire_Low(Actor* apActor) throw();
    void* processLevels[3];
    struct { unsigned lock[2]; TESPackage* pPackage; } CurrentPackage;
    char processState[0x94];
    ObjectHandle hTarget;
};
// src: PC_PDB_2019 0x140e30080
void AIProcess::ProcessAcquire_Low(Actor* apActor) throw() {
    NiPointer<TESObjectREFR> sptarget;
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    if (!sptarget.m_pObject) {
        SetTargetForPackage(apActor);
        ReferenceHandles::GetSmartPointer(hTarget, sptarget);
    }
    if (sptarget.m_pObject) {
        TESPackage* package = CurrentPackage.pPackage;
        PackageTarget* target = package->pPackTarg;
        if (sptarget.m_pObject && (package->PackData.cPackType == 8 || package->PackData.cPackType == 16)) {
            TESBoundObject* base = sptarget.m_pObject->data.pObjectReference;
            switch (base->cFormType) {
            case 27: case 31: case 32: case 36: case 37: case 39: case 40:
            case 41: case 42: case 45: case 46: case 55: case 65:
                AddToProcedureIndexRunning(apActor, 1);
                return;
            case 34: {
                TESObjectLIGH* light = dynamic_cast<TESObjectLIGH*>(base);
                if (light && !light->TestFlag(1))
                    AddToProcedureIndexRunning(apActor, 1);
                return;
            }
            }
        }
        if (target && target->GetTargReference().iBits)
            goto checkInventory;
    }
    if (CurrentPackage.pPackage->TestFlag(2)) {
checkInventory:
        int count = 1;
        if (CurrentPackage.pPackage->pPackTarg)
            count = CurrentPackage.pPackage->GetInitialTargetCount();
        if (CheckIfHasObject_LowOrMiddleHigh(apActor, count)) {
            if (!CurrentPackage.pPackage->IsActorAtLocation(apActor, false, -1.0f, false)
                && CurrentPackage.pPackage->PackData.cPackType == 3)
                SetProcedureIndexRunning(0);
            else if (CurrentPackage.pPackage->ePROCEDURE_TYPE == 24 && !CurrentPackage.pPackage->packSched.PSData.iDuration)
                AddToProcedureIndexRunning(apActor, 2);
            else
                AddToProcedureIndexRunning(apActor, 1);
            if (CurrentPackage.pPackage->PackData.cPackType == 2)
                ProcessEscort_Low(apActor);
        } else if (apActor->GetCurrentProcessType() >= 2)
            ProcessActivate_Low(apActor, true);
    } else {
        if (CurrentPackage.pPackage->ePROCEDURE_TYPE == 24)
            AddToProcedureIndexRunning(apActor, 2);
        else
            AddToProcedureIndexRunning(apActor, 1);
    }
}
}   // namespace f4m_140e30080

// @f4 0x140e307b0
namespace f4m_140e307b0 {
extern __declspec(thread) unsigned DAT_146a8c9c0;
struct MemoryContextScope {
  unsigned previous;
  explicit MemoryContextScope(unsigned context) : previous(DAT_146a8c9c0) {
    DAT_146a8c9c0 = context;
  }
  ~MemoryContextScope() { DAT_146a8c9c0 = previous; }
};
class BSHandleRefObject : public NiRefObject {
public:
  void Release() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class Actor : public TESForm, public BSHandleRefObject {};
class PlayerCharacter : public Actor {
public:
  char playerData[0xdfc - 0x30];
  unsigned char : 3;
  unsigned char bTransporting : 1;
  unsigned char otherFlags[2];
  unsigned char : 4;
  unsigned char bPositioning : 1;
};
extern PlayerCharacter *DAT_145aa4388;
extern float DAT_14371c380;
class Calendar;
extern Calendar *DAT_1458d0ac0;
extern char FUN_140d1dac0(const Calendar *);
struct BSPathingGoal {
  char targetAndLocation[72];
  float fNormalizedSpeedAtGoal;
};
class PathingRequest {
public:
  virtual ~PathingRequest();
  virtual unsigned GetType() const;
  long uiRefCount;
  char start[0x48 - 0xc];
  BSPathingGoal Goal;
};
template <class T> class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  ~BSTSmartPointer() {
    T *old = pPtr;
    if (old && _InterlockedDecrement(&old->uiRefCount) == 0)
      delete old;
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
};
class TESCustomPackageData {
public:
  char parameters[58];
  bool bAlwaysRecheckConditions;
};
struct PackageSchedule {
  char start[8];
  int iDuration;
};
class TESPackage : public TESForm {
public:
  char packageData[0x30];
  PackageSchedule packSched;
  TESCustomPackageData *GetCustomPackageData() const;
  bool GetOncePerDay();
  PackageSchedule *GetSchedule() { return &packSched; }
};
class ActorPackage {
public:
  BSSpinLock PackageLock;
  TESPackage *pPackage;
  char runtimeData[0x20];
};
class IProcedure;
class BGSProcessContext;
class IVisitProcedures {
public:
  virtual ~IVisitProcedures() {}
  virtual void Visit(IProcedure *, BGSProcessContext &) const = 0;
};
class BGSVisitProceduresProcess : public IVisitProcedures {
public:
  BGSVisitProceduresProcess() : bMaintainSpeedThroughGoal(false) {}
  virtual void Visit(IProcedure *, BGSProcessContext &) const;
  mutable bool bMaintainSpeedThroughGoal;
};
extern unsigned FUN_140798c50();
extern unsigned FUN_140798180();
extern bool FUN_140dae8e0(const Actor *, BSTSmartPointer<PathingRequest> &);
extern bool FUN_140e0f810(Actor *, NiPointer<Actor> &);
extern float FUN_140d872f0(const Actor *, bool, bool);
extern void FUN_140da6e10(Actor *, TESPackage *, char);
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh, *pHigh;
  ActorPackage CurrentPackage;
  char processState[0xe6 - 0x48];
  bool InitializingPosition;
  void SetProcedureEvalTimer(float);
  ActorPackage *GetActorPackageThatIsRunning();
  bool VisitProcedureTree(Actor &, ActorPackage &, IVisitProcedures &, float,
                          bool, bool, bool);
  void AddToProcedureIndexRunning(Actor *, int);

private:
  void ProcessCustom(Actor *apActor, bool abNewPackage, bool abPackageDone,
                     float afSeconds) throw();
};
extern float FUN_140e3bfc0(const AIProcess *);
extern TESPackage *FUN_140e72bb0(AIProcess *);

// src: PC_PDB_2019 0x140e307b0
void AIProcess::ProcessCustom(Actor *apActor, bool abNewPackage,
                              bool abPackageDone, float afSeconds) throw() {
  MemoryContextScope context(0x70);
  bool evaluate;
  if (abNewPackage || !(FUN_140e3bfc0(this) > 0.0f) ||
      DAT_145aa4388->bPositioning || DAT_145aa4388->bTransporting) {
    evaluate = true;
    SetProcedureEvalTimer(DAT_14371c380);
  } else {
    evaluate = false;
  }
  BGSVisitProceduresProcess processVisitor;
  ActorPackage *active = GetActorPackageThatIsRunning();
  bool done = false;
  if (pHigh && active->pPackage) {
    TESCustomPackageData *custom = active->pPackage->GetCustomPackageData();
    if (custom && custom->bAlwaysRecheckConditions)
      evaluate = true;
  }
  if (active && !InitializingPosition)
    done = VisitProcedureTree(*apActor, *active, processVisitor, afSeconds,
                              evaluate, abPackageDone, true);

  BSTSmartPointer<PathingRequest> sppathRequest;
  FUN_140dae8e0(apActor, sppathRequest);
  if (sppathRequest.pPtr) {
    unsigned type = sppathRequest.pPtr->GetType();
    if (processVisitor.bMaintainSpeedThroughGoal && type != FUN_140798c50() &&
        type != FUN_140798180()) {
      NiPointer<Actor> spactor;
      FUN_140e0f810(apActor, spactor);
      sppathRequest.pPtr->Goal.fNormalizedSpeedAtGoal =
          FUN_140d872f0(spactor.ptr, false, false);
    }
  }
  if (!abPackageDone && done && GetActorPackageThatIsRunning() == active) {
    TESPackage *runOnce = FUN_140e72bb0(this);
    TESPackage *package = runOnce ? runOnce : CurrentPackage.pPackage;
    if (package && package->GetOncePerDay() &&
        (!package->GetSchedule() || !package->GetSchedule()->iDuration))
      FUN_140da6e10(apActor, package,
                    static_cast<char>(FUN_140d1dac0(DAT_1458d0ac0)));
    AddToProcedureIndexRunning(apActor, 1);
  }
}
}   // namespace f4m_140e307b0
