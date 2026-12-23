// src/f4staging/f4blk_141190000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <float.h>

// @f4 0x1411960d0
namespace f4m_1411960d0 {
class HandleManager;
class CombatSearchLocation;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: PC_PDB_2019 (BSPointerHandle<Actor,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    // Q14: the copy constructor is written out; with the implicit one the looked-up pointer is kept in rcx
    // instead of rdx up to the release.
    BSPointerHandle(const BSPointerHandle& arHandle) : m_handle(arHandle.m_handle) {}

    Handle m_handle;
};

// src: RTTI (BSHandleRefObject; its NiRefObject base, which owns the virtual functions and the count, is folded in)
// src: modding-community layout (DeleteThis in virtual slot 1, the count at 08)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits of the count hold the references)
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    uint32_t QHandleIndex() const { return (uint32_t)m_uiRefCount >> 11; }

    long m_uiRefCount;                  // 08
};

// src: PC_PDB_2019 (TESForm; 0x20 bytes)
// src: modding-community layout (the members)
class TESForm
{
public:
    virtual ~TESForm();                 // 00

    void* sourceFiles;                  // 08  container of the files that define or change the form
    uint32_t formFlags;                 // 10
    uint32_t formID;                    // 14
    uint16_t inGameFormFlags;           // 18
    uint8_t formType;                   // 1a
};

// src: RTTI (TESObjectREFR: TESForm at 0, BSHandleRefObject at 20; 0x110 bytes)
// src: reasoned layout (the members from 30 are not used here)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
};

// src: PC_PDB_2019 (Actor: its TESObjectREFR base is at 0)
class Actor : public TESObjectREFR
{
};

// src: PC_PDB_2019 (NiPointer<Actor>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class BSPointerHandleManagerEntry
{
public:
    uint32_t m_handle;
    BSHandleRefObject* m_pObject;
};
extern BSPointerHandleManagerEntry DAT_1438cd030[];

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor,HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.m_handle.m_handle;
        if (uiHandle) {
            uint32_t uiIndex = uiHandle & 0x1fffff;
            uint32_t uiAge = uiHandle & 0x3e00000;
            BSPointerHandleManagerEntry& entry = DAT_1438cd030[uiIndex];
            arSmartPointer = static_cast<T*>(static_cast<TESObjectREFR*>(entry.m_pObject));
            if (!(entry.m_handle & 0x4000000) || (entry.m_handle & 0x3e00000) != uiAge ||
                arSmartPointer->QHandleIndex() != uiIndex) {
                arSmartPointer = 0;
            }
        } else {
            arSmartPointer = 0;
        }
        return arSmartPointer != 0;
    }
};

// src: reasoned name (the null actor handle)
extern BSPointerHandle<Actor> DAT_1438cce04;

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

    T* pObject;                         // 00
    BSPointerHandle<T> hObject;         // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
    {
        if (arProxy.hObject.m_handle.m_handle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        } else {
            pObject = arProxy.pObject;
        }
    }

    // src: reasoned name (the object it stands for)
    T* GetPointer() const { return pObject; }

    NiPointer<T> spObject;              // 00
    T* pObject;                         // 08
};

// src: PC_PDB_2019 (CombatGroup)
class CombatGroup
{
public:
    // src: PC_PDB_2019 0x14102d2e0
    bool FindSearchLocation(Actor* apActor, uint32_t auiPriority, CombatSearchLocation& arSearchLocation,
        float afMinTime, float afMaxTime) const;
};

// src: PC_PDB_2019 (CombatController)
// src: reasoned layout (the attacker's handle at 68 and its cached pointer at 178)
class CombatController
{
public:
    // src: reasoned name (the actor this controller fights for)
    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(pAttacker, hAttacker);
    }

    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    CombatGroup* pCombatGroup;          // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    BSPointerHandle<Actor> hAttacker;   // 68
    uint32_t unk6c;                     // 6c
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    uint64_t unk158;                    // 158
    uint64_t unk160;                    // 160
    uint64_t unk168;                    // 168
    uint64_t unk170;                    // 170
    Actor* pAttacker;                   // 178
};

// src: PC_PDB_2019 (CombatBehaviorController)
// src: reasoned layout (its combat controller at 68)
class CombatBehaviorController
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    CombatController* pCombatController;    // 68
};

// src: PC_PDB_2019 (CombatBehaviorThread)
// src: reasoned layout (its behavior controller at 158)
class CombatBehaviorThread
{
public:
    uint64_t unk0;                      // 0
    uint64_t unk8;                      // 8
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    uint64_t unk20;                     // 20
    uint64_t unk28;                     // 28
    uint64_t unk30;                     // 30
    uint64_t unk38;                     // 38
    uint64_t unk40;                     // 40
    uint64_t unk48;                     // 48
    uint64_t unk50;                     // 50
    uint64_t unk58;                     // 58
    uint64_t unk60;                     // 60
    uint64_t unk68;                     // 68
    uint64_t unk70;                     // 70
    uint64_t unk78;                     // 78
    uint64_t unk80;                     // 80
    uint64_t unk88;                     // 88
    uint64_t unk90;                     // 90
    uint64_t unk98;                     // 98
    uint64_t unka0;                     // a0
    uint64_t unka8;                     // a8
    uint64_t unkb0;                     // b0
    uint64_t unkb8;                     // b8
    uint64_t unkc0;                     // c0
    uint64_t unkc8;                     // c8
    uint64_t unkd0;                     // d0
    uint64_t unkd8;                     // d8
    uint64_t unke0;                     // e0
    uint64_t unke8;                     // e8
    uint64_t unkf0;                     // f0
    uint64_t unkf8;                     // f8
    uint64_t unk100;                    // 100
    uint64_t unk108;                    // 108
    uint64_t unk110;                    // 110
    uint64_t unk118;                    // 118
    uint64_t unk120;                    // 120
    uint64_t unk128;                    // 128
    uint64_t unk130;                    // 130
    uint64_t unk138;                    // 138
    uint64_t unk140;                    // 140
    uint64_t unk148;                    // 148
    uint64_t unk150;                    // 150
    CombatBehaviorController* pController;  // 158
};

// src: reasoned name (the combat behavior thread that runs on the current thread)
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern float DAT_145ac7a08;
extern float DAT_143723b58;
extern float DAT_143723b40;

// src: PC_PDB_2019 (AITimer)
class AITimer
{
public:
    // src: reasoned name (starts the timer now for the given time)
    void Start(float afTime)
    {
        fStartTime = DAT_145ac7a08;
        fTargetTime = afTime;
    }

    float fStartTime;                   // 00
    float fTargetTime;                  // 04
};

// src: PC_PDB_2019 (AITimeStamp)
class AITimeStamp
{
public:
    float fTimeStamp;                   // 00
};

// src: PC_PDB_2019 (CombatBehaviorContextSearch; 0x30 bytes)
class CombatBehaviorContextSearch
{
public:
    bool FindSearchLocation(CombatSearchLocation& arSearchLocation);

    uint64_t spCoverLocation;           // 00
    uint64_t unk8;                      // 08
    uint64_t unk10;                     // 10
    uint64_t unk18;                     // 18
    AITimer CheckInterruptTimer;        // 20
    AITimeStamp fCurrentSearchStartTimeStamp;   // 28
    uint32_t uiCurrentSearchPriority;   // 2c
};

// src: PC_PDB_2019 0x1411960d0
bool CombatBehaviorContextSearch::FindSearchLocation(CombatSearchLocation& arSearchLocation)
{
    bool bFound = false;
    if (DAT_145ac7a08 - CheckInterruptTimer.fStartTime >= CheckInterruptTimer.fTargetTime) {
        CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
        CombatGroup* pGroup = DAT_146a8c8f0->pController->pCombatController->pCombatGroup;
        float fMinTime;
        if (CheckInterruptTimer.fStartTime - DAT_143723b58 > fCurrentSearchStartTimeStamp.fTimeStamp)
            fMinTime = CheckInterruptTimer.fStartTime - DAT_143723b58;
        else
            fMinTime = fCurrentSearchStartTimeStamp.fTimeStamp;
        bFound = pGroup->FindSearchLocation(spattacker.GetPointer(), uiCurrentSearchPriority, arSearchLocation,
            fMinTime, DAT_145ac7a08 - DAT_143723b58);
        float fUpdateTime = DAT_143723b40;
        CheckInterruptTimer.fStartTime = DAT_145ac7a08;
        CheckInterruptTimer.fTargetTime = fUpdateTime;
    }
    return bFound;
}
}   // namespace f4m_1411960d0

// @f4 0x1411963a0
namespace f4m_1411963a0 {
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
extern const NiPoint3 DAT_145c08da0;
class BGSWorldLocation {
public:
  BGSWorldLocation() : Point(DAT_145c08da0), pSpace(0) {}
  NiPoint3 Point;
  TESForm *pSpace;
  float GetDistanceSquared(const BGSWorldLocation &) const;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() {
    if (!((_InterlockedExchangeAdd(&uiRefCount, -1) - 1) & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSWorldLocation GetWorldLocation() const;
  TESForm *GetSpace() const;
};
class TESRace {
public:
  char raceState[0x1a0];
  unsigned iFlags;
};
class Actor : public TESObjectREFR {
public:
  char actorState[0x418 - sizeof(TESObjectREFR)];
  TESRace *pRace;
  ActorHandle GetActorHandle();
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
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Assign(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->uiRefCount) >> 11) != index) {
        handle.value = 0;
        out.Assign(0);
      }
    } else
      out.Assign(0);
    return out.ptr != 0;
  }
  static bool GetSmartPointer(
      BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> const &handle,
      NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = DAT_1438cd030[index];
      out.Assign(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->uiRefCount) >> 11) != index) {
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
  explicit ActorRef(ActorHandle h) {
    ActorHandleManager::GetSmartPointer(h, held);
    actor = held.ptr;
  }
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
extern const float DAT_142d77678;
class CombatSearchLocation {
public:
  BGSWorldLocation WorldLoc;
  ActorHandle hActor;
  unsigned eType;
  float fTimeStamp, fRadius;
  unsigned Flags;
  CombatSearchLocation() : fTimeStamp(-FLT_MAX), Flags(0) {}
};
struct CombatMember {
  ActorHandle hActor;
  float fWeightedDPS, fCombatStrength;
  unsigned Flags;
  void *spCluster;
};
class BSPathingLOSGridMap {
public:
  char grid[0x80];
  long refs;
};
struct BSPathingLOSMap {
  char mapState[0x70];
  long refs;
};
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *ptr;
  operator T *() const { return ptr; }
  BSTSmartPointer(const BSTSmartPointer &other) : ptr(other.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refs);
  }
};
struct CombatGroup {
  char groupState[0x20];
  CombatMember *members;
  unsigned memberCapacity, alignment, memberCount;
  char searchState[0xa0 - 0x34];
  BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>
      spPathingLOSGridMap;
  char timers[0xbc - 0xa8];
  ActorHandle hSearchingMember;
  BGSWorldLocation SearchCenter;
  bool FindSearchLocation(Actor *, unsigned, CombatSearchLocation &, float,
                          float) const;
  void SetSearchingMember(Actor *);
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
  void SetFailed(bool);
  void Ascend();
  void Restart();
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}
extern bool FUN_140db03e0(Actor *, NiPoint3 &);
extern char DAT_142c496c8[], DAT_142c4a948[];
template <class T, class Alloc>
class BSTArray : public Alloc, public BSTArrayBase {
public:
  BSTArray(const BSTArray &other);
  void Append(const T &point) {
    unsigned index;
    {
      struct {
        const void *vtable;
        BSTArrayHeapAllocator *allocator;
      } functor = {DAT_142c4a948, this};
      index = AddUninitialized(reinterpret_cast<IAllocatorFunctor &>(functor),
                               capacity, sizeof(T));
      functor.vtable = DAT_142c496c8;
    }
    if (index != ~0u) {
      T *slot = static_cast<T *>(data) + index;
      if (slot) {
        slot->x = point.x;
        slot->y = point.y;
        slot->z = point.z;
      }
    }
  }
};
class CombatPathingGoalPolicySearch {
public:
  void *pSearch;
  ActorHandle hActor;
  BSTSmartPointer<BSPathingLOSGridMap, BSTSmartPointerIntrusiveRefCount>
      spLOSGridMap;
  BSTArray<NiPoint3, BSTArrayHeapAllocator> IgnoreLocationArray;
  NiPoint3 SearchLocation, GoalLocation;
  BSPathingLOSMap *spLOSMap;
  CombatPathingGoalPolicySearch(
      const ActorHandle &,
      const BSTSmartPointer<BSPathingLOSGridMap,
                            BSTSmartPointerIntrusiveRefCount> &,
      const NiPoint3 &);
  ~CombatPathingGoalPolicySearch();
  CombatPathingGoalPolicySearch(const CombatPathingGoalPolicySearch &g)
      : pSearch(g.pSearch), hActor(g.hActor), spLOSGridMap(g.spLOSGridMap),
        IgnoreLocationArray(g.IgnoreLocationArray), spLOSMap(g.spLOSMap) {
    SearchLocation.x = g.SearchLocation.x;
    SearchLocation.y = g.SearchLocation.y;
    SearchLocation.z = g.SearchLocation.z;
    GoalLocation.x = g.GoalLocation.x;
    GoalLocation.y = g.GoalLocation.y;
    GoalLocation.z = g.GoalLocation.z;
    if (spLOSMap)
      _InterlockedIncrement(&spLOSMap->refs);
  }
};
class BSPathingLockData {
public:
  virtual ~BSPathingLockData();
  long refs;
};
template <class T> struct RequestPointer {
  T *ptr;
  RequestPointer(T *p = 0) : ptr(p) {
    if (p)
      _InterlockedIncrement(&p->refs);
  }
  ~RequestPointer() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refs))
      delete old;
  }
};
class PathingLockData : public BSPathingLockData {
public:
  char state[0x48 - sizeof(BSPathingLockData)];
  PathingLockData(const unsigned *, bool);
};
class CombatSearchLockData : public PathingLockData {
public:
  CombatSearchLockData(ActorHandle handle)
      : PathingLockData(&handle.value, true) {}
};
struct BSPathingRequest {
  virtual ~BSPathingRequest();
  long refs;
};
extern void FUN_1424c26d0(BSPathingRequest *,
                          const RequestPointer<BSPathingLockData> &);
class CombatPath : public NiRefObject {
public:
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Start();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual void Slot11();
  virtual void Slot12();
  virtual void Slot13();
  virtual void Slot14();
  virtual void Slot15();
  virtual void Slot16();
  virtual BSPathingRequest *GetRequest();
};
struct CombatPathingSearchPolicyStandard {
  void *search;
  void *request;
  bool bBackwardSearch, bLargeActor, bCanWalk, bCanSwim, bCanFloat;
  CombatPathingSearchPolicyStandard() : search(0), request(0) {
    bBackwardSearch = false;
    bLargeActor = false;
    bCanWalk = true;
    bCanSwim = false;
    bCanFloat = false;
  }
};
struct CombatPathRequestGeneric {
  RequestPointer<BSPathingRequest> spRequest;
  CombatPathingGoalPolicySearch GoalData;
  CombatPathingSearchPolicyStandard SearchData;
  CombatPathRequestGeneric(const CombatPathingGoalPolicySearch &g,
                           const CombatPathingSearchPolicyStandard &s)
      : GoalData(g), SearchData(s) {}
};
struct CombatPathDestinationNone {
  CombatPathDestinationNone() {}
};
extern CombatPath *FUN_14119dd90(Actor *, const CombatPathRequestGeneric &,
                                 const CombatPathDestinationNone &, __int64);
extern int FUN_14119a0c0();
extern float DAT_143723c00, DAT_143723bd0, DAT_145ac7a08;
class CombatBehaviorSearch {
public:
  NiPointer<CombatPath> spPath;
  struct {
    float fStartTime, fTargetTime;
  } CheckTimer;
  void Enter();
};
// src: PC_PDB_2019 0x1411963a0
void CombatBehaviorSearch::Enter() {
  CombatController *controller = CurrentController();
  ActorRef spattacker(
      ActorSource(controller->spCachedAttacker, controller->hAttacker));
  CombatGroup *group = CurrentController()->pCombatGroup;
  BGSWorldLocation attackerWorldLoc = spattacker.actor->GetWorldLocation();
  if (!group->spPathingLOSGridMap || attackerWorldLoc.GetDistanceSquared(
                                         group->SearchCenter) > DAT_142d77678) {
    CombatBehaviorThread *thread = DAT_146a8c8f0;
    thread->SetFailed(true);
    thread->Ascend();
    return;
  }
  if (group->hSearchingMember.value) {
    DAT_146a8c8f0->Restart();
    return;
  }
  CombatSearchLocation searchLocation;
  group->FindSearchLocation(spattacker.actor, 1, searchLocation, -FLT_MAX,
                            FLT_MAX);
  TESForm *space = searchLocation.WorldLoc.pSpace;
  const NiPoint3 &center = space == spattacker.actor->GetSpace()
                               ? searchLocation.WorldLoc.Point
                               : DAT_145c08da0;
  CombatPathingGoalPolicySearch goalPolicy(spattacker.actor->GetActorHandle(),
                                           group->spPathingLOSGridMap, center);
  for (unsigned i = 0; i < group->memberCount; ++i) {
    ActorRef spmember(group->members[i].hActor);
    NiPoint3 goalLocation;
    if (spmember.actor && FUN_140db03e0(spmember.actor, goalLocation))
      goalPolicy.IgnoreLocationArray.Append(goalLocation);
  }
  unsigned __int64 flags = static_cast<__int64>(FUN_14119a0c0()) | 0x9800;

  flags = (flags & 0xffffffffffffULL) |
          static_cast<unsigned __int64>(static_cast<unsigned>(DAT_143723c00))
              << 48;
  CombatPath *path = FUN_14119dd90(
      spattacker.actor,
      CombatPathRequestGeneric(goalPolicy, CombatPathingSearchPolicyStandard()),
      CombatPathDestinationNone(), flags);
  spPath.Assign(path);
  FUN_1424c26d0(
      spPath.ptr->GetRequest(),
      !static_cast<bool>((spattacker.actor->pRace->iFlags >> 20) & 1)
          ? RequestPointer<BSPathingLockData>(
                new (MemoryManager::Instance().Allocate(
                    sizeof(CombatSearchLockData), 0, false))
                    CombatSearchLockData(CurrentController()->hAttacker))
          : RequestPointer<BSPathingLockData>());
  spPath.ptr->Start();
  group->SetSearchingMember(spattacker.actor);
  float interval = DAT_143723bd0;
  CheckTimer.fStartTime = DAT_145ac7a08;
  CheckTimer.fTargetTime = interval;
}
}   // namespace f4m_1411963a0
