// src/f4staging/f4blk_140010000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "BSTArray.h"
#include <intrin.h>
#include "NiPoint3.h"

// @f4 0x140017730
namespace f4m_140017730 {
class Actor;
class TESPackage;
class ObjectListIterInterface;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(0) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs) : iBits(aRhs.iBits) {}
  unsigned iBits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  const unsigned *Raw() const { return &this->iBits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
extern unsigned DAT_1438cce04;
extern ObjectHandle DAT_145aa4390;

struct SmartPtr_14000ac90;
bool ResolveHandle_14000ac90(const unsigned *, SmartPtr_14000ac90 &) throw();
struct SmartPtr_14000ac90 {
  TESObjectREFR *p;
  SmartPtr_14000ac90() throw() : p(0) {}
  ~SmartPtr_14000ac90() throw() {
    if (p)
      p->DecRefCount();
  }
  void Set(TESObjectREFR *value) throw() {
    TESObjectREFR *old = p;
    if (old != value) {
      if (value)
        value->IncRefCount();
      p = value;
      if (old)
        old->DecRefCount();
    }
  }
};

inline bool ResolveHandle_14000ac90(const unsigned *ahHandle, SmartPtr_14000ac90 &out) throw() {
  if (*ahHandle) {
    unsigned index = *ahHandle & 0x1fffff;
    unsigned age = *ahHandle & 0x3e00000;
    HandleEntry &entry = DAT_1438cd030[index];
    out.Set(static_cast<TESObjectREFR *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (out.p->m_uiRefCount >> 11) != index)
      out.Set(0);
  } else
    out.Set(0);
  return out.p != 0;
}

class HandleManager;
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T *apPtr) throw();
};
static __forceinline ObjectHandle GetHandle(TESObjectREFR *apRef) throw() {
  if (apRef && (apRef->m_uiRefCount & 0x3ff) == 0) {
    ObjectHandle h;
    h.iBits = DAT_1438cce04;
    return h;
  }
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}

struct TargetContext {
  Actor *actor;
  TESPackage *package;
  TargetContext(Actor *actor, TESPackage *package) : actor(actor), package(package) {}
};
class IAITarget {
public:
  virtual void TargetMethod0();
  virtual void TargetMethod1();
  virtual void TargetMethod2();
  virtual void TargetMethod3();
  virtual ObjectHandle GetTarget(const TargetContext &) throw();
  virtual void TargetMethod5();
  virtual void TargetMethod6();
  virtual void TargetMethod7();
  virtual bool HasNextTarget() throw();
  virtual void NextTarget() throw();
};
class IPackageData {
public:
  virtual ~IPackageData();
  unsigned char flags;
};
class TargetData : public IAITarget, public IPackageData {};

class BGSPackageDataList;
struct PackageContext {
  Actor *actor;
  TESPackage *package;
  BGSPackageDataList *data;
};
class BGSProcessContext {
public:
  PackageContext *package;
  void *state;
  BGSPackageDataList &Data() const { return *package->data; }
};
class BGSProcedureBase {
public:
  struct ParameterArray {
    BSTArrayHeapAllocator storage;
    BSTArrayBase count;
    bool bPointerMode;
    IPackageData *FUN_1406c09e0(unsigned, BGSPackageDataList &) const throw();
  };
  virtual ~BGSProcedureBase();
  ParameterArray Parameters;
};

class BGSProcedureRange : public BGSProcedureBase {
public:
  virtual ObjectHandle GetFollowTarget(BGSProcessContext &arContext) const;
};

// src: PC_PDB_2019 0x140017730
ObjectHandle BGSProcedureRange::GetFollowTarget(BGSProcessContext &arContext) const {
  ObjectHandle result;
  SmartPtr_14000ac90 spleaderRef;
  TargetData *pTarget =
      static_cast<TargetData *>(Parameters.FUN_1406c09e0(11, arContext.Data()));
  if (pTarget) {
    TargetContext targContext(arContext.package->actor, arContext.package->package);
    ResolveHandle_14000ac90(pTarget->GetTarget(targContext).Raw(), spleaderRef);
    while (!spleaderRef.p && pTarget->HasNextTarget()) {
      pTarget->NextTarget();
      ResolveHandle_14000ac90(pTarget->GetTarget(targContext).Raw(), spleaderRef);
    }
    result = GetHandle(spleaderRef.p);
  } else {
    result = DAT_145aa4390;
  }
  return result;
}
}   // namespace f4m_140017730

// @f4 0x140017bb0
namespace f4m_140017bb0 {
// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(reinterpret_cast<char*>(&DAT_1438cc980), &DAT_1438cce00);
        }
        return DAT_1438cc980;
    }
    // src: PC_PDB_2019 (bound name)
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 (bound name)
    void Deallocate(void* block, bool aligned);
protected:
    // src: PC_PDB_2019 (bound name)
    static void UpdateInitState(char* instance, unsigned int* state);
    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager DAT_1438cc980;
    static unsigned int DAT_1438cce00;
};

// A reference count kept in the object.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BSIntrusiveRefCounted {
public:
    BSIntrusiveRefCounted() : refCount(0) {}
    long refCount;
};
// A counted pointer to an object with its own count.  src: PC_PDB_2019 (class name)
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pointer(0) {}
    BSTSmartPointer(T* object) : pointer(object)
    {
        if (object)
            _InterlockedIncrement(&object->refCount);
    }
    ~BSTSmartPointer();
    T* pointer;
};

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10d00(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b10fd0(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct ExecArray {
    ExecArray() { FUN_141b10fd0(&allocator); FUN_141b10d00(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// A BSTArray with room for a few items inside it.  src: PC_PDB_2019 (class name BSTSmallArray); layout src: reasoned
struct SmallArray {
    SmallArray() : capacity(0x80000000) { FUN_141b10d00(&base); }
    uint32_t capacity;
    union {
        void* heap;
        uint8_t local[0x18];
    };
    BSTArrayBase base;
};
// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSReadWriteLock {
    BSReadWriteLock() : writerThread(0), lockCount(0) {}
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};

// A value that is -1 until set.  src: reasoned (the first parameter is built by its own constructor)
struct DefaultFloat {
    DefaultFloat() : value(-1.0f) {}
    float value;
};
// The speeds and rotation rates an actor moves with (-1: the default).  src: PC_PDB_2019 (class name); layout src:
// reasoned
class MovementParameters : public BSIntrusiveRefCounted {
public:
    MovementParameters() : speedRun(-1.0f), speedSprint(-1.0f), speedSneak(-1.0f),
                           rotateWalk(-1.0f), rotateRun(-1.0f), rotateSprint(-1.0f) {}
    virtual ~MovementParameters();
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    uint32_t padC;
    DefaultFloat speedWalk;
    float speedRun, speedSprint, speedSneak, rotateWalk, rotateRun, rotateSprint;
};
// An actor's queue of pathing messages, with its lock.  src: PC_PDB_2019 (class name); layout src: reasoned
struct BSActorPathingMessageQueue : public BSIntrusiveRefCounted {
    static void* operator new(size_t size) { return MemoryManager::GetSingleton().Allocate(size, 0, false); }
    static void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
    SmallArray messages;     // +08
    BSReadWriteLock lock;    // +30
};

// A place a path can start or end.  src: PC_PDB_2019 (class name); size src: reasoned
class BSPathingLocation {
public:
    // src: PC_PDB_2019 (bound name)
    BSPathingLocation();
    ~BSPathingLocation();
    void* data00;
    uint8_t pad08[0x28];
};
// Moves a companion next to the player when it falls too far behind.  src: PC_PDB_2019 (class name); size src:
// reasoned
class CompanionWarpUtil {
public:
    // src: PC_PDB_2019 (bound names)
    CompanionWarpUtil();
    void Initialize(uint32_t a, float b, uint32_t c, bool d);
    uint8_t pad00[0xC];
};
namespace BSRandom {
    // A random number between low and high.  src: PC_PDB_2019 (bound name)
    float Float(float low, float high);
}
// A setting and constants the range procedure reads.  src: reasoned
extern float DAT_145ac7a08;
extern const uint32_t DAT_1436cc420;
extern const float DAT_1436cc438;

// The state of one running procedure of an actor's package.  src: PC_PDB_2019 (class name)
class IProcedureTreeExecState {
public:
    virtual ~IProcedureTreeExecState();
};
// Names the concrete type of an item.  src: PC_PDB_2019 (class name)
template <class T, class Base>
class BGSTypedItem : public Base {
};
// Receives events of one type.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
class MovementMessageUpdateRequestImmediate;

class NiNode;
class TESObjectREFR;
class Actor;
class BSPathingRequest;
class BSPathingSolution;
// A counted reference to a NetImmerse object.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();
    T* m_pObject;
};
// A handle to an actor.  src: PC_PDB_2019 (class name BSPointerHandle); layout src: reasoned
struct ActorHandle {
    ActorHandle() : iHandle(0) {}
    uint32_t iHandle;
};
// A point in AI time; -FLT_MAX when unset.  src: PC_PDB_2019 (class name); layout src: reasoned
struct AITimeStamp {
    AITimeStamp() : fTime(-3.402823466e+38f) {}
    float fTime;
};
// A point on the navmesh.  src: PC_PDB_2019 (class name); layout src: reasoned
struct BSNavmeshWaypoint {
    uint8_t pad00[0xC];
    uint16_t usTriangle;
    uint8_t pad0E[6];
};

// The state of a running Range procedure.  src: PC_PDB_2019 (class name, bases and layout)
class BGSProcedureRangeExecState : public BGSTypedItem<BGSProcedureRangeExecState, IProcedureTreeExecState>,
                                   public BSTEventSink<MovementMessageUpdateRequestImmediate> {
public:
    // src: PC_PDB_2019 (bound name)
    BGSProcedureRangeExecState();
    virtual ~BGSProcedureRangeExecState();

    // What the actor is doing.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum RANGE_STATE {
        kRangeState_0 = 0
    };
    // Where the actor is heading.  src: PC_PDB_2019 (enum name); values src: reasoned
    enum DESTINATION_MODE {
        kDestination_2 = 2
    };

    NiPointer<NiNode> spWaypointGeometry;                               // +10
    BSPathingLocation CurrentTargetLocation;                            // +18
    ExecArray ValidWaypoints;                                           // +48
    ExecArray InvalidWaypoints;                                         // +60
    BSNavmeshWaypoint CurrentWaypoint;                                  // +78
    CompanionWarpUtil WarpUtil;                                         // +8C
    float fLastWaypointEvalTime;                                        // +98
    ActorHandle hActor;                                                 // +9C
    BSTSmartPointer<BSPathingRequest> spRequest;                        // +A0
    BSTSmartPointer<MovementParameters> spParameters;                   // +A8
    BSTSmartPointer<BSActorPathingMessageQueue> spMessageQueue;                      // +B0
    BSTSmartPointer<BSPathingRequest> spRequestFromLeaderToLocation;    // +B8
    RANGE_STATE eState;                                                 // +C0
    DESTINATION_MODE eDestination;                                      // +C4
    BSTSmartPointer<BSPathingSolution> spSolution;                      // +C8
    int32_t iSpliceStartIndex;                                          // +D0
    int32_t iSpliceEndIndex;                                            // +D4
    AITimeStamp MovementTimer;                                          // +D8
    AITimeStamp GoToLeaderCooldown;                                     // +DC
    AITimeStamp SideSwitchCooldown;                                     // +E0
    NiPoint3 IdleWanderPoint;                                           // +E4
    bool bDoSplice;                                                     // +F0
    bool bPreferRightSide;                                              // +F1
    bool RequiresDirectPathFromLeader;                                  // +F2
    bool IsVisible;                                                     // +F3
    NiPointer<TESObjectREFR> spLeaderRef;                               // +F8
};

// Builds the state with the default movement parameters and an empty message queue, then picks a random first
// movement time and sets up the companion warp.
// src: PC_PDB_2019 0x140017bb0
BGSProcedureRangeExecState::BGSProcedureRangeExecState()
    : spParameters(new MovementParameters), spMessageQueue(new BSActorPathingMessageQueue), eState(kRangeState_0),
      eDestination(kDestination_2), bPreferRightSide(true), RequiresDirectPathFromLeader(false), IsVisible(true)
{
    CurrentWaypoint.usTriangle = 0xffff;
    fLastWaypointEvalTime = -3.402823466e+38f;
    float delay = BSRandom::Float(1.0f, 3.0f);
    MovementTimer.fTime = DAT_145ac7a08 + delay;
    WarpUtil.Initialize(DAT_1436cc420, DAT_1436cc438, 2, true);
}
}   // namespace f4m_140017bb0
