// src/f4staging/f4blk_1411b0000_e_f5.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "Setting.h"
#include <intrin.h>
#include <math.h>

// @f4 0x1411be920
namespace f4m_1411be920 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3(const NiPoint3 &p) : x(p.x), y(p.y), z(p.z) {}
};
class CombatRange {
public:
  float fMinRange, fMaxRange;
  CombatRange() : fMinRange(0.0f), fMaxRange(0.0f) {}
};

class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  volatile long refCount;
  void IncRefCount() { _InterlockedIncrement(&refCount); }
  void DecRefCount() {
    if (!_InterlockedDecrement(&refCount))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      ptr->IncRefCount();
  }
  NiPointer(const NiPointer &o) : ptr(o.ptr) {
    if (ptr)
      ptr->IncRefCount();
  }
  ~NiPointer() {
    if (ptr) {
      if (!_InterlockedDecrement(&ptr->refCount))
        ptr->DeleteThis();
    }
  }
  NiPointer &operator=(T *p) {
    if (ptr != p) {
      T *old = ptr;
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
    return *this;
  }
};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!(_InterlockedDecrement(&refCount) & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned flags;
  unsigned formID;
  char formState[8];
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
template <class T> class NiPointer;
template <> class NiPointer<Actor> {
  typedef Actor T;

public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->Release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  explicit BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Set(static_cast<T *>(entry.object));
      if (!out.ptr || !(entry.state & 0x4000000) ||
          (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->refCount) >> 11) != index) {
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<Actor, HandleManager> ActorManager;
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *ptr, const ActorHandle &h)
      : direct(ptr), handle(ptr ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  explicit ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else {
      actor = source.direct;
    }
  }
};
class BGSSaveGameBuffer;
class BGSLoadGameBuffer;
class BSPathingLocation;
class CombatAimController : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void aimSlot5();
  virtual void aimSlot6();
  virtual void aimSlot7();
  virtual void aimSlot8();
  virtual void aimSlot9();
  virtual void aimSlot10();
  virtual void aimSlot11();
  virtual void aimSlot12();
  virtual void Update();
  virtual void ClearCombatController();
  virtual CombatAimController *Clone() const;
  char targetAndPriority[0x24];
  unsigned Flags;
};
class CombatInventory {
public:
  char itemsAndEquipment[0x1b0];
  float fMaxRange, fOptimalMinRange, fOptimalMaxRange, fActorExtents;
  char offensiveRanges[0x1c];
  float fDetectionRange;
};
class CombatState;
class CombatController {
public:
  char behaviorState[0x48];
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  char steering[0x10];
  unsigned hAttacker, hTarget;
  char controllerState[0x40];
  CombatAimController *pActiveAimController;
  char actorState[0xc0];
  Actor *spCachedAttacker, *spCachedTarget;
};
extern bool FUN_1408a10f0(const CombatController *, const NiPoint3 &,
                          float) throw();
class CombatBehaviorController {
public:
  char state[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char stackAndExecutionState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
extern void FUN_1410c7fd0(CombatBehaviorThread *, bool) throw();
extern void FUN_1410c7be0(CombatBehaviorThread *) throw();

extern void FUN_141241570(Actor *, const NiPoint3 &, CombatRange &) throw();
class CombatPathingRequest;
class CombatPath : public NiRefObject {
public:
  virtual unsigned GetObjectType() const;
  virtual void SaveGame(BGSSaveGameBuffer *) const;
  virtual void LoadGame(BGSLoadGameBuffer *);
  virtual void Update();
  virtual void Queue();
  virtual void Start();
  virtual void vf8();
  virtual bool GetPathDestination(BSPathingLocation &) const;
  virtual bool GetPathDistance(float &) const;
  virtual bool CheckFinalPathSegment() const;
  virtual bool CalculatePathLocation(float, NiPoint3 &) const;
  virtual void vf13();
  virtual void vf14();
  virtual void SetAccelerationDecelerationMult(float, float);
  virtual void vf16();
  virtual CombatPathingRequest *GetPathingRequest();
};

extern NiPoint3 DAT_145c08da0;
extern float DAT_145ac7a08;
extern SettingT<GameSettingCollection> fCombatCoverRushOptimalRangeMult;
extern SettingT<GameSettingCollection> fCombatCoverRushMinAdvanceDistance;
extern SettingT<GameSettingCollection> fCombatCoverRushSearchDistance;
extern SettingT<GameSettingCollection> fCombatCoverRushInitialUpdateTime;
extern void *DAT_1437d2868[];
extern bool FUN_14108d640(CombatState const *, NiPoint3 &) throw();
extern float FUN_1410b6b10(Actor const *, NiPoint3 const &) throw();
extern void FUN_140fef510(CombatAimController *) throw();
extern TESForm *FUN_14040f1d0(Actor const *) throw();
extern void FUN_1411dad60(CombatPath *, float) throw();
extern void *FUN_140863fb0(NiPointer<CombatPath> *, CombatPath *) throw();

class CombatPathingRequest {
public:
  char searchParameters[0xba];
  unsigned short Flags;
};
struct NodeMap {
  char allocatorState[12];
  unsigned capacity, freeEntries, freeIndex;
  void *sentinel;
  void *allocator;
  void *entries;
  NodeMap()
      : capacity(0), freeEntries(0), freeIndex(0), sentinel(DAT_1437d2868),
        entries(0) {}
};
class CombatPathingGoalPolicyFindAttackLocation {
public:
  void *pRequest;
  char searchState[0x20];
  NiPointer<CombatAimController> spAimController;
  CombatRange OptimalRange, MaximumRange;
  Actor *spAttacker, *spTarget;
  NiPoint3 LOSLocationOffset, GoalLocation;
  NodeMap nodes;
  CombatPathingGoalPolicyFindAttackLocation(CombatAimController *aim,
                                            const CombatRange &optimal,
                                            const CombatRange &maximum)
      : pRequest(0), spAimController(aim), OptimalRange(optimal),
        MaximumRange(maximum), spAttacker(0), spTarget(0),
        LOSLocationOffset(DAT_145c08da0), GoalLocation(DAT_145c08da0) {}
  __declspec(noalias) CombatPathingGoalPolicyFindAttackLocation(
      const CombatPathingGoalPolicyFindAttackLocation &) throw();
  __declspec(noalias) ~CombatPathingGoalPolicyFindAttackLocation() throw();
};
struct PathTarget {
  virtual ~PathTarget();
  long references;
};
struct PathReference {
  PathTarget *ptr;
  PathReference() : ptr(0) {}
  ~PathReference() {
    PathTarget *p = ptr;
    if (p && !_InterlockedDecrement(&p->references))
      delete p;
  }
};
struct CombatPathingSearchPolicy {
  void *pState;
  CombatPathingSearchPolicy() : pState(0) {}
};
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
  CombatPathingSearchPolicyStandard()
      : pRequest(0), bBackwardSearch(false), bLargeActor(false), bCanWalk(true),
        bCanSwim(false), bCanFloat(false) {}
  CombatPathingRequest *pRequest;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
};

template <class Goal, class Search> class CombatPathRequestGeneric {
  PathReference spRequest;
  Goal GoalData;
  Search SearchData;

public:
  CombatPathRequestGeneric(const Goal &g, const Search &s)
      : GoalData(g), SearchData(s) {}
};
typedef CombatPathRequestGeneric<CombatPathingGoalPolicyFindAttackLocation,
                                 CombatPathingSearchPolicyStandard>
    PathRequest;
struct BGSWorldLocation {
  NiPoint3 Point;
  TESForm *pSpace;
  BGSWorldLocation(const NiPoint3 &p, TESForm *space)
      : Point(p), pSpace(space) {}
};
struct CombatPathDestinationLocation {
  BGSWorldLocation location;
  float radius;
  CombatPathDestinationLocation(const NiPoint3 &p, TESForm *s, float r)
      : location(p, s), radius(r) {}
};
template <class T> struct CombatFlagsT {
  T bits;
};
extern CombatPath *FUN_14110b080(Actor *, const PathRequest &,
                                 const CombatPathDestinationLocation &,
                                 CombatFlagsT<__int64>) throw();
class CombatBehaviorCoverRush {
public:
  NiPointer<CombatPath> spPath;
  void *spSuppressiveFireBehavior;
  struct {
    float fStartTime, fTargetTime;
  } CheckPathTimer;
  void Enter();
};

// src: PC_PDB_2019 0x1411be920
void CombatBehaviorCoverRush::Enter() {
  CombatController *controller = DAT_146a8c8f0->pController->pCombatController;
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  controller = DAT_146a8c8f0->pController->pCombatController;
  ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                ActorHandle(controller->hTarget)));

  NiPoint3 targetLocation(DAT_145c08da0);
  controller = DAT_146a8c8f0->pController->pCombatController;
  if (controller->pActiveAimController &&
      FUN_14108d640(controller->pCombatState, targetLocation)) {
    CombatRange optimalRange;
    FUN_141241570(attacker, targetLocation, optimalRange);
    const CombatRange *pOptimalRange = &optimalRange;
    float limit =
        pOptimalRange->fMaxRange * fCombatCoverRushOptimalRangeMult.uValue.f;
    if (limit >= controller->pCombatInventory->fDetectionRange)
      limit = controller->pCombatInventory->fDetectionRange;
    float square = FUN_1410b6b10(attacker, targetLocation);
    if (square > limit * limit) {
      const float detection = controller->pCombatInventory->fDetectionRange;
      float high = controller->pCombatInventory->fMaxRange;
      if (high >= detection)
        high = detection;
      float distance = sqrtf(square);
      float approach = distance - fCombatCoverRushMinAdvanceDistance.uValue.f;
      if (approach <= high)
        high = approach < pOptimalRange->fMaxRange
                   ? pOptimalRange->fMaxRange
                   : approach;
      CombatRange maximumRange;
        if ((reinterpret_cast<unsigned __int64>(attacker) & 8) != 0) {
          if ((reinterpret_cast<unsigned __int64>(attacker) & 4) != 0) {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          } else {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          }
        } else {
          if ((reinterpret_cast<unsigned __int64>(attacker) & 4) != 0) {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          } else {
            if ((reinterpret_cast<unsigned __int64>(attacker) & 2) != 0) {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            } else {
              if ((reinterpret_cast<unsigned __int64>(attacker) & 1) != 0) {
                maximumRange.fMaxRange = high;
              } else {
                maximumRange.fMaxRange = high;
              }
            }
          }
        }
      if (FUN_1408a10f0(controller, targetLocation, high)) {
        NiPointer<CombatAimController> aim(
            controller->pActiveAimController->Clone());
        aim.ptr->Flags |= 2;
        FUN_140fef510(aim.ptr);
        CombatPathingGoalPolicyFindAttackLocation findAttackLocationGoal(
            aim.ptr, optimalRange, maximumRange);
        CombatPathDestinationLocation findAttackLocationDestination(
            targetLocation, FUN_14040f1d0(sptarget.actor),
            controller->pCombatInventory->fActorExtents);
        CombatFlagsT<__int64> parameters = {5};
        CombatPath *path =
            FUN_14110b080(spattacker.actor,
                          PathRequest(findAttackLocationGoal,
                                      CombatPathingSearchPolicyStandard()),
                          findAttackLocationDestination, parameters);
        FUN_140863fb0(&spPath, path);
        spPath.ptr->GetPathingRequest()->Flags |= 0x10;
        FUN_1411dad60(spPath.ptr, distance - limit +
                                      fCombatCoverRushSearchDistance.uValue.f);
        spPath.ptr->Queue();
        float interval = fCombatCoverRushInitialUpdateTime.uValue.f;
        CheckPathTimer.fStartTime = DAT_145ac7a08;
        CheckPathTimer.fTargetTime = interval;
      }
    }
  }
  if (!spPath.ptr) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    FUN_1410c7fd0(thread, true);
    FUN_1410c7be0(thread);
  }
}
}   // namespace f4m_1411be920

// @f4 0x1411bee00
namespace f4m_1411bee00 {
// src: PC_PDB_2019 0x1411bee00
// CombatBehaviorCoverRush::Update
// Unit: Game/AI/Combat/CombatBehaviorUseCover.cpp (CombatBehaviorUseCover.obj)
//
// One step of the rush out of cover: run the path, and react to the state it reports.  A failed
// path fails the behaviour thread; a path that found no cover stamps the cover search delay on the
// blackboard and aborts the thread.  While the path is still searching, the rush destination is
// offered to the cover context for suppressive fire, and the path is restarted whenever there is
// no destination to suppress or no behaviour to wait for.  Once the suppressive fire behaviour is
// ready the path is restarted as well, and on the check timer the rush is stopped when the
// attacker has come inside its optimal range of the target's last suspected location.

// gamebryo/corelibs/nimain/nirefobject.h
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount));
    }

    unsigned int m_uiRefCount;
};

// The reference counted object behind a pointer handle: the low bits of the count are the count,
// the rest belongs to the handle manager.
class BSHandleRefObject : public NiRefObject
{
public:
    unsigned int DecRefCount()
    {
        const unsigned int uiCount = static_cast<unsigned int>(
            _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)));

        if ((uiCount & 0x3ff) == 0)
            DeleteThis();

        return uiCount;
    }
};

// src: PC_PDB_2019 NiPointer<T>  (gamebryo/corelibs/nimain/nismartpointer.h)
template <class T>
class NiPointer
{
public:
    NiPointer() { }

    NiPointer& operator=(T* apObject)
    {
        T* pOldObject = m_pObject;
        if (pOldObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();

            m_pObject = apObject;

            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;

private:
    NiPointer(NiPointer&);
};

// src: PC_PDB_2019 NiPoint3  (gamebryo/corelibs/nimain/nipoint3.h)
class NiPoint3
{
public:
    NiPoint3() { }
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) { }
    NiPoint3& operator=(const NiPoint3& arPoint)
    {
        x = arPoint.x;
        y = arPoint.y;
        z = arPoint.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// src: PC_PDB_2019 AITimer  (game/ai/aitimer.h)
// AITimer::fTimer, the AI clock the timers are stamped from, is a static member of AITimer; its
// address is not in the shared symbol map, so it keeps its placeholder name.
extern float DAT_145ac7a08;

class AITimer
{
public:
    void Reset(float afTargetTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTargetTime;
    }

    bool CheckExpired() const
    {
        return DAT_145ac7a08 - fStartTime >= fTargetTime;
    }

    float fStartTime;
    float fTargetTime;
};

// src: PC_PDB_2019 AITimeStamp  (game/ai/aitimer.h)
class AITimeStamp
{
public:
    float fTimeStamp;
};

class TESForm
{
public:
    virtual ~TESForm();

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
};

class MagicTarget
{
public:
    virtual ~MagicTarget();

    uint64_t unk008;
    uint64_t unk010;
};

class IMovementState
{
public:
    virtual ~IMovementState();
};

// src: PC_PDB_2019 ActorState  (game/ai/actorstate.h)
class ActorState : public IMovementState
{
public:
    unsigned int nMoveMode : 14;
    unsigned int nFlyState : 3;
    unsigned int nLifeState : 4;
    unsigned int nKnockState : 4;
    unsigned int nMeleeAttackState : 3;
    unsigned int bTalkingToPlayer : 1;
    unsigned int bForceRun : 1;
    unsigned int bForceSneak : 1;
    unsigned int bHeadTracking : 1;

    unsigned int bReanimating : 1;
    unsigned int nWeaponState : 3;
    unsigned int bWantBlocking : 1;
    unsigned int bFlightBlocked : 1;
    unsigned int nRecoil : 2;
    unsigned int bAllowFlying : 1;
    unsigned int bStaggered : 1;
    unsigned int bInWrongProcessLevel : 1;
    unsigned int nStance : 3;
    unsigned int nGunState : 4;
    unsigned int nInteractingState : 2;
    unsigned int bHeadTrackRotation : 1;
    unsigned int bInSyncAnim : 1;
};

class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
};

// src: PC_PDB_2019 BSUntypedPointerHandle<21,5>  (bscore/bspointerhandlemanager.h)
template <unsigned int FREE_LIST_BITS, unsigned int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() { }
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iBits(arHandle.iBits) { }
    BSUntypedPointerHandle& operator=(const BSUntypedPointerHandle& arHandle)
    {
        iBits = arHandle.iBits;
        return *this;
    }

    unsigned int iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
    BSPointerHandle() { }
    BSPointerHandle(const BSPointerHandle& arHandle) : H(arHandle) { }
    BSPointerHandle& operator=(const BSPointerHandle& arHandle)
    {
        H::operator=(arHandle);
        return *this;
    }
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class HandleManager;

// BSPointerHandleManagerInterface<Actor,HandleManager>::GetSmartPointer under the placeholder
// name the pack resolves by address: the resolve only reads the handle it is given and writes
// the smart pointer it is handed, and it publishes neither to global state.
__declspec(noalias) bool FUN_140023870(const ActorHandle& arHandle, NiPointer<Actor>& arspOut);

// The null actor handle (BSUntypedPointerHandle<21,5>::hNull).
extern const ActorHandle DAT_1438cce04;

// src: PC_PDB_2019 CombatFlagsT<T>  (game/ai/combat/combatdefs.h)
template <class T>
class CombatFlagsT
{
public:
    CombatFlagsT(T aFlags) : Flags(aFlags) { }

    T Flags;
};

class BGSSaveGameBuffer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 CombatObject  (game/ai/combat/combatobject.h)
class CombatObject : public NiRefObject
{
public:
    virtual int GetObjectType() const;
    virtual void SaveGame(BGSSaveGameBuffer* apBuffer) const;
    virtual void LoadGame(BGSLoadGameBuffer* apBuffer);
    virtual void Update();
    virtual void Queue();
};

class BSNavmeshInfo;
class BSPathingCell;

// src: PC_PDB_2019 BSPathingLocation  (bspathfinding/bspathinglocation.h)
class BSPathingLocation
{
public:
    BSPathingLocation();                 // 0x142488da0
    ~BSPathingLocation();                // 0x1424891c0

    NiPoint3 Location;                   // +0x00
    unsigned int unk00c;                 // +0x0c
    const BSNavmeshInfo* pNavMesh;       // +0x10
    const void* pNavMeshes;              // +0x18
    BSPathingCell* pCell;                // +0x20
    unsigned short usTriangle;           // +0x28
    unsigned char uiFlags;               // +0x2a
    unsigned char uiClientData;          // +0x2b
    unsigned int unk02c;                 // +0x2c

private:
    BSPathingLocation(const BSPathingLocation&);
    BSPathingLocation& operator=(const BSPathingLocation&);
};

class CombatPathController;

// src: PC_PDB_2019 CombatPath  (game/ai/combat/combatpath.h)
class CombatPath : public CombatObject
{
public:
    virtual void Start();                                                   // 0x1411d91a0
    virtual void Unk_008();
    virtual bool GetRushDestination(BSPathingLocation& arDestination) const;

    void Stop();                                                            // 0x1411d9300

    __forceinline bool QDestinationUnreachable() const
    {
        return ((static_cast<unsigned int>(Flags.Flags) >> 1) & 1) != 0;
    }

    ActorHandle hActor;                              // +0x10
    unsigned int eState;                             // +0x14
    unsigned int eLastState;                         // +0x18
    unsigned int eSpeed;                             // +0x1c
    AITimer RetryTimer;                              // +0x20
    AITimer WaitTimer;                               // +0x28
    NiPointer<CombatPathController> spPathController; // +0x30
    CombatFlagsT<int> Flags;                         // +0x38
};

// src: PC_PDB_2019 CombatSharedObject  (game/ai/combat/combattacticalutilities.h)
class CombatSharedObject : public NiRefObject
{
};

// src: PC_PDB_2019 CombatSuppressiveFireBehavior  (game/ai/combat/combattacticalutilities.h)
class CombatSuppressiveFireBehavior : public CombatSharedObject
{
public:
    bool CheckReady() const;                         // 0x1409b4fc0

    NiPoint3 ThreatLocation;                         // +0x10
    ActorHandle hSuppressor;                         // +0x1c
    ActorHandle hRequester;                          // +0x20
    AITimer WaitTimer;                               // +0x24
    unsigned int eType;                              // +0x2c
    CombatFlagsT<int> Flags;                         // +0x30
};

// src: PC_PDB_2019 CombatState  (game/ai/combat/combatstate.h)
class CombatState
{
public:
    bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;   // 0x14108d640
};

// src: PC_PDB_2019 CombatBlackboardKey<T>  (game/ai/combat/combatblackboard.h)
class CombatBlackboardMemberBase;

template <class T>
class CombatBlackboardKey
{
public:
    const CombatBlackboardMemberBase* pMember;
};

// src: PC_PDB_2019 CombatBlackboard  (game/ai/combat/combatblackboard.h)
class CombatBlackboard
{
public:
    template <class T>
    __declspec(noalias) void Set(const CombatBlackboardKey<T>& arKey,
                                const T& arValue);                     // 0x1409bb070
};

// The blackboard key the cover search delay is stamped under; the shared symbol map has no name
// for it, so it keeps its placeholder name.
extern const CombatBlackboardKey<AITimer> DAT_145ada218;

class CombatInventory;
class CombatBehaviorController;
class TESCombatStyle;

// src: PC_PDB_2019 CombatController  (game/ai/combat/combatcontroller.h)
class CombatController
{
public:
    uint64_t EventSource[8];                         // +0x000
    uint64_t pCombatGroup;                           // +0x040
    CombatState* pCombatState;                       // +0x048
    CombatInventory* pCombatInventory;               // +0x050
    CombatBlackboard* pCombatBlackboard;             // +0x058
    CombatBehaviorController* pBehaviorController;   // +0x060
    ActorHandle hAttacker;                           // +0x068
    ActorHandle hTarget;                             // +0x06c
    ActorHandle hLastTarget;                         // +0x070
    unsigned int eCurrentStance;                     // +0x074
    unsigned int eDesiredStance;                     // +0x078
    unsigned int unk07c;
    TESCombatStyle* pCurrentCombatStyle;             // +0x080
    AITimer UpdateTimer;                             // +0x088
    float fLowMovementDelta;                         // +0x090
    unsigned int unk094;
    uint64_t AimControllerArray[3];                  // +0x098
    uint64_t pActiveAimController;                   // +0x0b0
    uint64_t pCurrentAimController;                  // +0x0b8
    uint64_t ViewControllerArray[3];                 // +0x0c0
    uint64_t pActiveViewController;                  // +0x0d8
    uint64_t CombatAreaArray[3];                     // +0x0e0
    uint64_t pActiveCombatArea;                      // +0x0f8
    uint64_t TargetSelectorArray[3];                 // +0x100
    uint64_t spDefaultTargetSelector;                // +0x118
    uint64_t pActiveTargetSelector;                  // +0x120
    uint64_t CombatObjectArray[3];                   // +0x128
    uint64_t BehaviorTreeMap[6];                     // +0x140
    unsigned int uiCacheCount;                       // +0x170
    unsigned int unk174;
    NiPointer<Actor> spCachedAttacker;               // +0x178
    NiPointer<Actor> spCachedTarget;                 // +0x180
    bool bFirstUpdate;                               // +0x188
};

// src: PC_PDB_2019 CombatBehaviorStack  (game/ai/combat/combatbehaviorstack.h)
class CombatBehaviorStack
{
public:
    unsigned char* pBuffer;
    unsigned int uiBufferSize;
    unsigned int uiSize;
};

// src: PC_PDB_2019 BSTTuple<T1,T2>  (bscore/bsttuple.h)
template <class T1, class T2>
class BSTTuple
{
public:
    T1 First;
    T2 Second;
};

// The small array's block: its own storage while the capacity fits, a heap block after that.
template <class T, unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacity : 31;
    unsigned int bLocal : 1;
    unsigned int uiPad;
    union
    {
        T* pHeap;
        char aLocal[N * sizeof(T)];
    };
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>
{
public:
    unsigned int uiSize;
};

class CombatBehaviorTreeNode;

// src: PC_PDB_2019 CombatBehaviorThread  (game/ai/combat/combatbehaviorthread.h)
class CombatBehaviorThread
{
public:
    class ObjectPtr
    {
    public:
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };

    static CombatBehaviorThread* GetCurrentThread();

    void SetFailed(bool abFailed);      // 0x1410c7fd0
    void Ascend();                      // 0x1410c7be0
    void Abort();                       // 0x1410c7e40

    CombatBehaviorStack Stack;                                                      // +0x000
    BSTSmallArray<BSTTuple<const CombatBehaviorTreeNode*, unsigned int>, 16>
        StackFrameArray;                                                            // +0x010
    unsigned int uiStackPosition;                                                   // +0x120
    unsigned int unk124;
    ObjectPtr ContextPtr;                                                           // +0x128
    const CombatBehaviorTreeNode* pCurrentNode;                                     // +0x138
    const CombatBehaviorTreeNode* pPreviousNode;                                    // +0x140
    int eStatus;                                                                    // +0x148
    int eState;                                                                     // +0x14c
    CombatFlagsT<int> Flags;                                                        // +0x150
    unsigned int uiThreadID;                                                        // +0x154
    CombatBehaviorController* pController;                                          // +0x158
    CombatBehaviorThread* pParentThread;                                            // +0x160
    BSTSmallArray<CombatBehaviorThread*, 4> ChildThreadArray;                       // +0x168
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatBehaviorThread* CombatBehaviorThread::GetCurrentThread()
{
    return DAT_146a8c8f0;
}

// src: PC_PDB_2019 CombatBehaviorController  (game/ai/combat/combatbehaviorcontroller.h)
class CombatBehaviorController
{
public:
    uint64_t ResourceMap[6];                     // +0x000
    uint64_t ThreadArray[3];                     // +0x030
    uint64_t CurrentThreadStack[3];              // +0x048
    CombatBehaviorThread* pDefaultThread;        // +0x060
    CombatController* pCombatController;         // +0x068
    unsigned int uiNextThreadID;                 // +0x070
};

// An actor named by the combat controller: its cached pointer, and the handle to resolve when
// there is none.
struct CombatActorRef
{
    Actor* pActor;
    ActorHandle hActor;
};

// An actor held for the length of one step: the smart pointer that keeps a resolved actor alive,
// and the pointer to use (the resolved one, or the controller's cached one).
struct CombatActorPtr
{
    NiPointer<Actor> spActor;
    Actor* pActor;
};

class CombatBehaviorAccessors
{
public:
    static CombatController* GetCombatController()
    {
        return CombatBehaviorThread::GetCurrentThread()->pController->pCombatController;
    }
    static CombatState* GetCombatState() { return GetCombatController()->pCombatState; }

    // src: PC_PDB_2019 0x1410ecfd0
    static ActorHandle GetAttackerHandle() { return GetCombatController()->hAttacker; }
    static Actor* GetCachedAttacker()
    {
        return GetCombatController()->spCachedAttacker.m_pObject;
    }

    // The attacker for the length of one expression: the controller's cached pointer when it has
    // one, otherwise resolved from its handle, which the resolve's own reference is released at
    // once because the controller keeps the actor alive for the step either way.
    __forceinline static Actor* GetAttacker()
    {
        CombatActorPtr kAttacker;
        Actor* pHeldAttacker;
        Actor* pAttacker;
        const ActorHandle hController = GetAttackerHandle();
        CombatActorRef kRef;
        kRef.pActor = GetCachedAttacker();
        kRef.hActor = kRef.pActor ? DAT_1438cce04 : hController;
        kAttacker.spActor.m_pObject = 0;
        pHeldAttacker = 0;
        pAttacker = kRef.pActor;
        if (kRef.hActor.iBits)
        {
            FUN_140023870(kRef.hActor, kAttacker.spActor);
            pHeldAttacker = kAttacker.spActor.m_pObject;
            pAttacker = pHeldAttacker;
            kAttacker.pActor = pAttacker;
        }
        else
        {
            kAttacker.pActor = pAttacker;
        }

        if (pHeldAttacker)
            pHeldAttacker->DecRefCount();

        return kAttacker.pActor;
    }
};

// bsmath/nimath.h
template <class T>
__forceinline T Square(T aValue)
{
    return aValue * aValue;
}

class CombatUtilities
{
public:
    // src: PC_PDB_2019 0x1410b6b10
    static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arLocation);
};

class CombatAIFormulas
{
public:
    // src: PC_PDB_2019 0x141241830
    static float CalcOptimalMaxRange(Actor& arActor, const NiPoint3& arLocation);
};

// src: PC_PDB_2019 CombatBehaviorContextFindAttackLocation
// (game/ai/combat/combatbehaviorfindattacklocation.h)
class CombatBehaviorContextFindAttackLocation
{
public:
    static bool CheckTargetVisible();                 // 0x1411079c0
};

class CombatCoverLocation;

// src: PC_PDB_2019 CombatBehaviorContextCover  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorContextCover
{
public:
    // src: PC_PDB_2019 0x1411bc0d0
    bool RequestSuppressiveFire(const NiPoint3& arDestination,
                                NiPointer<CombatSuppressiveFireBehavior>& arspBehavior) const;

    NiPointer<CombatCoverLocation> spCoverLocation;                     // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer UpdateTimer;                                                // +0x10
    AITimeStamp fEnteredCoverTimeStamp;                                 // +0x18
    AITimeStamp fAttackedFromCoverTimeStamp;                            // +0x1c
    unsigned char ucAttackFromCoverFailedCount;                         // +0x20
    bool bAttackLocationThreatened;                                     // +0x21
    bool bAttackLocationInvalid;                                        // +0x22
};

// game/ai/combat/combatbehaviorcontext.h
class CombatBehaviorAction
{
};

template <class TContext, class TParent>
class CombatBehaviorContextChild : public TParent
{
public:
    TContext* GetContext() const;       // 0x1411d2130
};

template <class TContext>
class CombatBehaviorContextAction
    : public CombatBehaviorContextChild<TContext, CombatBehaviorAction>
{
};

// How long the rush waits between path checks, and how long it waits before searching for cover
// again once the path found none.
extern SettingT<GameSettingCollection> fCombatCoverRushUpdateTime;
extern SettingT<GameSettingCollection> fCombatCoverRushCoverSearchDelayTime;

// src: PC_PDB_2019 CombatBehaviorCoverRush  (game/ai/combat/combatbehaviorusecover.h)
class CombatBehaviorCoverRush : public CombatBehaviorContextAction<CombatBehaviorContextCover>
{
public:
    void Update();

protected:
    void StartPath();                                                   // 0x1411bf280

public:
    NiPointer<CombatPath> spPath;                                       // +0x00
    NiPointer<CombatSuppressiveFireBehavior> spSuppressiveFireBehavior; // +0x08
    AITimer CheckPathTimer;                                             // +0x10
};

// src: PC_PDB_2019 0x1411bee00
void CombatBehaviorCoverRush::Update()
{
    spPath->Update();

    const CombatPath* const pPath = spPath.m_pObject;
    const unsigned int eState = pPath->eState;

    if (eState == 6)
    {
        CombatBehaviorThread* const pThread = CombatBehaviorThread::GetCurrentThread();
        pThread->SetFailed(true);
        pThread->Ascend();
    }
    else if (eState == 5)
    {
        {
            AITimer kCoverSearchDelay;
            kCoverSearchDelay.Reset(fCombatCoverRushCoverSearchDelayTime.uValue.f);
            CombatBehaviorAccessors::GetCombatController()->pCombatBlackboard->Set(
                DAT_145ada218, kCoverSearchDelay);
        }
        CombatBehaviorThread::GetCurrentThread()->Abort();
    }
    else if (pPath->eLastState == 7 && eState != 1 && eState != 3 && eState != 7 && eState != 9)
    {
        BSPathingLocation rushDestination;
        const CombatPath* const pRushPath = spPath.m_pObject;

        if (pRushPath->QDestinationUnreachable() ||
            !pRushPath->GetRushDestination(rushDestination) ||
            !GetContext()->RequestSuppressiveFire(rushDestination.Location,
                                                 spSuppressiveFireBehavior) ||
            (spSuppressiveFireBehavior->Flags.Flags & 1) != 0)
        {
            StartPath();
        }
    }
    else if (eState == 8)
    {
        if (!spSuppressiveFireBehavior.m_pObject || spSuppressiveFireBehavior->CheckReady())
            StartPath();
    }
    else if (CheckPathTimer.CheckExpired())
    {
        NiPoint3 targetLocation;
        if (CombatBehaviorAccessors::GetCombatState()->GetTargetLastSuspectedLocation(
                targetLocation))
        {
            Actor* const pRangeAttacker = CombatBehaviorAccessors::GetAttacker();

            const float fDistanceSquared = CombatUtilities::CalculateDistanceSquared(
                CombatBehaviorAccessors::GetAttacker(), targetLocation);

            if (fDistanceSquared <
                    Square(CombatAIFormulas::CalcOptimalMaxRange(*pRangeAttacker,
                                                                 targetLocation)) &&
                CombatBehaviorContextFindAttackLocation::CheckTargetVisible())
            {
                spPath->Stop();
            }
        }

        CheckPathTimer.Reset(fCombatCoverRushUpdateTime.uValue.f);
    }
}
}   // namespace f4m_1411bee00
