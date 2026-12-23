// src/f4staging/f4blk_141190000_6_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x141196970
namespace f4m_141196970 {
class Actor;
template <int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned v = 0) { value = v; }
  BSPointerHandle(const BSPointerHandle &h) { value = h.value; }
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();

  void IncRefCount() {
    _InterlockedIncrement(reinterpret_cast<long *>(&m_uiRefCount));
  }
  void DecRefCount() {
    if (!((_InterlockedExchangeAdd(reinterpret_cast<long *>(&m_uiRefCount),
                                   -1) -
           1) &
          0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x134 - sizeof(TESObjectREFR)];
  unsigned movementFlags : 11;
  unsigned nStance : 3;
  unsigned nGunState : 4;
  unsigned interactionFlags : 14;
  bool IsAttackReady() const throw();
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Assign(T *p) {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->IncRefCount();
      ptr = p;
      if (old)
        old->DecRefCount();
    }
  }
};
extern const ActorHandle DAT_1438cce04;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry DAT_1438cd030[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Assign(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index) {
        out.Assign(0);
      }
    } else
      out.Assign(0);
    return out.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<Actor, HandleManager>
    ActorHandleManager;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *a, ActorHandle h)
      : direct(a), handle(a ? DAT_1438cce04 : h) {}
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.value) {
      ActorHandleManager::GetSmartPointer(source.handle, held);
      actor = held.ptr;
    } else
      actor = source.direct;
  }
};
class BSPathingLocation;
class BSPathingLOSGridMap {
public:
  bool IsLocationSeen(const BSPathingLocation &) const throw();
};
struct CombatGroup {
  char groupState[0xa0];
  BSPathingLOSGridMap *spPathingLOSGridMap;
};
struct CombatController {
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char inventoryState[0x68 - 0x48];
  ActorHandle hAttacker;
  char targetState[0x178 - 0x6c];
  Actor *spCachedAttacker;
};
struct CombatBehaviorController {
  char executionState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char threadState[0x158];
  CombatBehaviorController *pController;
  void SetFailed(bool) throw();
  void Ascend() throw();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}
extern const float DAT_142c4b1c4;
struct BSNavmeshTriangle {
  unsigned short Vertices[3], Triangles[3];
  float fHeight;
  unsigned TriangleFlags;
  unsigned char ucTraversalFlags;
  unsigned char edgeData[3];
};
class BSNavmesh {
public:
  virtual ~BSNavmesh() throw();
  long refCount;
  char vertices[0x28 - 12];
  BSNavmeshTriangle *Triangles;
  char GetNeighborCount(unsigned short) const throw();
};
// @f4-second-body 0x1411affc0
char BSNavmesh::GetNeighborCount(unsigned short apTriangle) const throw() {
  char count = 0;
  const unsigned short *side = Triangles[apTriangle].Triangles;
  size_t i = 3;
  do {
    if (*side != 0xffff)
      ++count;
    ++side;
  } while (--i);
  return count;
}
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *mesh = ptr;
    if (mesh && !_InterlockedDecrement(&mesh->refCount))
      delete mesh;
  }
};
struct FindTriangleForLocationFilter {
  virtual ~FindTriangleForLocationFilter() throw() {}
  virtual bool Check() = 0;
};
struct FindTriangleForLocationFilterCheckDeltaZ
    : FindTriangleForLocationFilter {
  float fMinHeight, fMaxHeight;
};
struct FindTriangleForLocationTraversableFilter
    : FindTriangleForLocationFilterCheckDeltaZ {
  bool Check();
  unsigned char ucTraversalFlags;
  FindTriangleForLocationTraversableFilter(unsigned char, float, float) throw();
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  const void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  BSPathingLocation() throw();
  ~BSPathingLocation() throw();
  bool ForceResolveNavMeshInfo(FindTriangleForLocationFilter &) throw();
  bool HasNavMeshData() const throw();
  bool GetNavMesh(
      BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> &) const
      throw();
};
class BSPathingRequest {
public:
  char requestData[0xdc];
  unsigned char ucTraversalFlags;
};
class CombatPath : public NiRefObject {
public:
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Update();
  virtual void Slot6();
  virtual void Start();
  virtual void Slot8();
  virtual bool GetDestination(BSPathingLocation &) const;
  virtual void Slot10();
  virtual bool HasDestination() const;
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual BSPathingRequest *GetRequest();
  unsigned hActor, eState;
  bool Failed() const { return eState == 6; }
  bool Active() const { return eState >= 1 && eState <= 4; }
};
class CombatUtilities {
public:
  static float CalculateDistanceSquared(const TESObjectREFR *,
                                        const NiPoint3 &) throw();
};
struct AITimer {
  float fStartTime, fTargetTime;
};
class CombatBehaviorSearch {
public:
  NiPointer<CombatPath> spPath;
  AITimer CheckTimer;
  void Update() throw();
};
extern float DAT_145ac7a08;
extern float DAT_143723bb8, DAT_143723ba0, DAT_143723b88, DAT_143723b70,
    DAT_143723bd0;
// src: PC_PDB_2019 0x141196970
void CombatBehaviorSearch::Update() throw() {
  spPath.ptr->Update();
  if (spPath.ptr->Failed()) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
  } else if (!spPath.ptr->Active()) {
    DAT_146a8c8f0->Ascend();
  } else if (DAT_145ac7a08 - CheckTimer.fStartTime >= CheckTimer.fTargetTime) {
    BSPathingLocation destination;
    CombatController *controller = CurrentController();
    ActorRef spattacker(
        ActorSource(controller->spCachedAttacker, controller->hAttacker));
    CombatGroup *group = CurrentController()->pCombatGroup;
    Actor *attacker = spattacker.actor;
    bool aiming = attacker->nStance >= 2 && attacker->nStance <= 5 &&
                  (attacker->nGunState == 6 || attacker->nGunState == 8) &&
                  attacker->IsAttackReady();
    if (group->spPathingLOSGridMap &&
        (aiming || spPath.ptr->HasDestination()) &&
        spPath.ptr->GetDestination(destination)) {
      float radius = aiming ? DAT_143723bb8 : DAT_143723ba0;
      float distanceSq = CombatUtilities::CalculateDistanceSquared(
          attacker, destination.Location);
      if (distanceSq < radius * radius) {
        BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spmesh;
        FindTriangleForLocationTraversableFilter filter(
            spPath.ptr->GetRequest()->ucTraversalFlags, 0, DAT_142c4b1c4);
        if (destination.ForceResolveNavMeshInfo(filter) &&
            destination.HasNavMeshData() && destination.GetNavMesh(spmesh) &&
            group->spPathingLOSGridMap->IsLocationSeen(destination)) {
          char neighbors = spmesh.ptr->GetNeighborCount(destination.usTriangle);
          if (neighbors <= 2 && !aiming)
            radius = neighbors == 2 ? DAT_143723b88 : DAT_143723b70;
          if (distanceSq < radius * radius)
            DAT_146a8c8f0->Ascend();
        }
      }
    }
    float interval = DAT_143723bd0;
    CheckTimer.fStartTime = DAT_145ac7a08;
    CheckTimer.fTargetTime = interval;
  }
}
}   // namespace f4m_141196970
