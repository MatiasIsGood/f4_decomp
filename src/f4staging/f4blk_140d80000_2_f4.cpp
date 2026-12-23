// src/f4staging/f4blk_140d80000_2_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140d82540
#pragma push_macro("V16")
#pragma push_macro("V4")
namespace f4m_140d82540 {
class AIProcess;
class Actor;
class ActorMover;
class ActorValueInfo;
class TESObjectREFR;
class HandleManager;

extern __declspec(thread) unsigned int DAT_146a8c9c0;   // thread memory context
extern unsigned int DAT_1438cce04;                      // null handle bits

class MemoryContext {
public:
  explicit MemoryContext(unsigned int context) throw() : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
  ~MemoryContext() throw() { DAT_146a8c9c0 = previous; }
  unsigned int previous;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() throw() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) throw() : iBits(aRhs.iBits) {}
  unsigned int iBits;
};

template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() throw() {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

class TESObjectREFR {
public:
  char pad00[0x28];
  unsigned int uiRefCount;   // handle refcount (BSHandleRefObject at 0x20)
  ObjectRefHandle GetHandle() throw();
};

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
  static HandleType CreateHandle(T *apPtr) throw();
  static HandleType GetHandle(T *apPtr) throw() {
    if (apPtr && (apPtr->uiRefCount & 0x3ff) == 0) {
      HandleType hNull;
      hNull.iBits = DAT_1438cce04;
      return hNull;
    }
    return CreateHandle(apPtr);
  }
};

enum COMMAND_TYPE {};
enum PACK_INTERRUPT_TARGET {};
enum PACK_INTERRUPT_LOCATION {};

class TESPackage {
public:
  char pad00[0x20];
  unsigned int iPackFlags;   // 0x20
};
extern TESPackage *DAT_1459dbad0;

class BGSPackageDataList {
public:
  void RemapInterruptData(PACK_INTERRUPT_TARGET aeTarget, PACK_INTERRUPT_LOCATION aeLocation, ObjectRefHandle ahRef) throw();
};

struct PackageData {
  void *pad00;
  BGSPackageDataList kDataList;   // 0x08
};

class AIProcess {
public:
  char pad00[0x28];
  PackageData *pPackageData;   // 0x28

  void ComputeLastTimeProcessed() throw();
  void ClearCurrentPackage(Actor &arActor) throw();
  void SetTarget(Actor *apActor, ObjectRefHandle ahTarget) throw();
  void SetCommandPackage(TESPackage *apPack) throw();
  bool StopCurrentIdle(Actor &arActor, bool abInstant, bool abKillFlavor) throw();
  void SetCommandType(COMMAND_TYPE aeType) throw();
  void SetPCapLineFired(bool abLineFired) throw();
};

class ActorValue {
public:
  char pad00[0x278];
  ActorValueInfo *pAV278;
};
extern ActorValue &FUN_14006b1f0() throw();

class ActorValueOwner {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void SetBaseActorValue(const ActorValueInfo &arInfo, float afValue);
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void SetActorValue(const ActorValueInfo &arInfo, float afValue);
};

class ActorMover {
public:
  void ClearPath() throw();
};

#define V4(n) virtual void v##n##0(); virtual void v##n##1(); virtual void v##n##2(); virtual void v##n##3();
#define V16(n) V4(n##0) V4(n##1) V4(n##2) V4(n##3)

class ActorBase {
public:
  V16(0) V16(1) V16(2) V16(3) V16(4) V16(5) V16(6) V16(7) V16(8) V16(9) V16(a) V16(b) V16(c) V16(d) V16(e)
  V4(f0) V4(f1)
  virtual void v_f8();
  virtual void v_f9();
  virtual void PutCreatedPackage(TESPackage *apPack, bool abTempPack, bool abIsACreatedPackage, bool abAllowFromFurniture);   // 0xfa
};

class Actor : public ActorBase {
public:
  char pad08[0x50];
  ActorValueOwner kActorValueOwner;   // 0x58
  char pad60[0xd4];
  unsigned char cFlags134;            // 0x134
  char pad135[0x300 - 0x135];
  AIProcess *pCurrentProcess;         // 0x300

  void EndInterruptPackage(bool bNotRunOnceDialogue) throw();
  ActorMover *GetCurrentActorMover() const throw();
  void InitiateCommandModeActivatePackage(TESObjectREFR *apRef, COMMAND_TYPE aeType);
};

// src: PC_PDB_2019 0x140d82540
void Actor::InitiateCommandModeActivatePackage(TESObjectREFR *apRef, COMMAND_TYPE aeType) {
  MemoryContext kContext(0x6d);
  TESPackage *pPackage = DAT_1459dbad0;
  if (pPackage) {
    pCurrentProcess->ComputeLastTimeProcessed();
    EndInterruptPackage(false);
    pCurrentProcess->ClearCurrentPackage(*this);
    PutCreatedPackage(pPackage, false, true, false);
    pCurrentProcess->SetTarget(this, apRef->GetHandle());
    pCurrentProcess->SetCommandPackage(pPackage);
    pCurrentProcess->StopCurrentIdle(*this, false, true);
    pCurrentProcess->SetCommandType(aeType);
    pCurrentProcess->SetPCapLineFired(true);
    const ActorValueInfo &rInfo = *FUN_14006b1f0().pAV278;
    kActorValueOwner.SetActorValue(rInfo, 0.0f);
    if (cFlags134 & 0xe)
      pPackage->iPackFlags |= 0x800000;
    else
      pPackage->iPackFlags &= ~0x800000;
    PackageData *pData = pCurrentProcess->pPackageData;
    if (pData) {
      BGSPackageDataList &rList = pData->kDataList;
      rList.RemapInterruptData(PACK_INTERRUPT_TARGET(6), PACK_INTERRUPT_LOCATION(6),
                               BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(apRef));
    }
    MemoryContext kMoverContext(0x4a);
    GetCurrentActorMover()->ClearPath();
  }
}
}   // namespace f4m_140d82540
#pragma pop_macro("V16")
#pragma pop_macro("V4")

// @f4 0x140d82700
namespace f4m_140d82700 {
extern "C" uint32_t DAT_1438cce04;

enum MEM_CONTEXT { kActorMoverContext = 0x4a, kPackageContext = 0x6d };
extern __declspec(thread) MEM_CONTEXT DAT_146a8c9c0;

class AutoMemContext {
public:
    explicit AutoMemContext(MEM_CONTEXT context) : previous(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~AutoMemContext() { DAT_146a8c9c0 = previous; }
    void Set(MEM_CONTEXT context) { DAT_146a8c9c0 = context; }

private:
    MEM_CONTEXT previous;
};

class TESPackage;
class Actor;
class TESObjectREFR {
public:
    bool HasReferences() const { return (refCount & 0x3ff) != 0; }

private:
    char refState[0x28];
    uint32_t refCount;
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : value(DAT_1438cce04) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& other) : value(other.value) {}

private:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public Handle {};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* reference);
};
typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> ObjectRefHandles;

enum PACK_INTERRUPT_TARGET { kWorkstationTarget = 7 };
enum PACK_INTERRUPT_LOCATION { kWorkstationLocation = 7 };
class BGSPackageDataList {
public:
    void RemapInterruptData(PACK_INTERRUPT_TARGET target, PACK_INTERRUPT_LOCATION location, ObjectRefHandle reference);
};

class ActorPackageData {
public:
    void* dispatch;
    BGSPackageDataList data;
};

class AIProcess {
public:
    void ComputeLastTimeProcessed();
    void ClearRunOncePackage(Actor& actor);
    void ClearCurrentPackage(Actor& actor);
    void SetTarget(Actor* actor, ObjectRefHandle reference);
    bool StopCurrentIdle(Actor& actor, bool force, bool reset);
    ActorPackageData* GetRunOncePackageInstanceData();
};

class ActorMover {
public:
    void ClearPath();
};

extern "C" TESPackage* DAT_1459dbb08;

class Actor {
public:
    void InitiateLeaveWorkstationPackage(TESObjectREFR* workstation);
    void InitiateBumpReactionPackage(TESObjectREFR* reference, bool force, bool leaveWorkstation);
    void EndInterruptPackage(bool evaluate);
    ActorMover* GetCurrentActorMover() const;

private:
    struct Dispatch {
        void* precedingMethods[0x7d0 / sizeof(void*)];
        void (*startPackage)(Actor*, TESPackage*, bool, bool, bool);
    };
    Dispatch* dispatch;
    char actorState[0x300 - sizeof(Dispatch*)];
    AIProcess* currentProcess;
};

// src: PC_PDB_2019 0x140d82700
void Actor::InitiateLeaveWorkstationPackage(TESObjectREFR* workstation)
{
    TESPackage* package = DAT_1459dbb08;
    AutoMemContext context(kPackageContext);
    if (package) {
        currentProcess->ComputeLastTimeProcessed();
        currentProcess->ClearRunOncePackage(*this);
        currentProcess->ClearCurrentPackage(*this);
        EndInterruptPackage(false);
        dispatch->startPackage(this, package, true, false, true);
        ObjectRefHandle target;
        if (workstation && !workstation->HasReferences())
            target = ObjectRefHandle();
        else {
            const ObjectRefHandle created = ObjectRefHandles::CreateHandle(workstation);
            target = created;
        }
        currentProcess->SetTarget(this, target);
        currentProcess->StopCurrentIdle(*this, false, true);
        if (ActorPackageData* instance = currentProcess->GetRunOncePackageInstanceData())
            instance->data.RemapInterruptData(kWorkstationTarget, kWorkstationLocation, target);
        context.Set(kActorMoverContext);
        GetCurrentActorMover()->ClearPath();
    } else {
        InitiateBumpReactionPackage(workstation, false, true);
    }
}
}   // namespace f4m_140d82700
