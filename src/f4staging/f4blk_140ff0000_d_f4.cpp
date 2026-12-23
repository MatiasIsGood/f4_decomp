// src/f4staging/f4blk_140ff0000_d_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <float.h>
#include <intrin.h>
#include <new>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include "AITimer.h"
#include "BSReadWriteLock.h"

// @f4 0x140ffd4e0
namespace f4m_140ffd4e0 {
class HandleManager;

class BSHandleRefObject : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		if ((_InterlockedDecrement((long*)&m_uiRefCount) & 0x3FF) == 0)
			DeleteThis();
	}
	uint32_t QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x18];
};

class TESWorldSpace;

// A position and the worldspace it is in (returned by value).
class BGSWorldLocation
{
public:
	NiPoint3 Location;          // 00
	TESWorldSpace* pWorldSpace; // 10
};

class TESObjectREFR : public TESForm
{
public:
	BGSWorldLocation GetWorldLocation() const;
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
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

template <unsigned int INDEX_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	enum
	{
		INDEX_MASK = (1 << INDEX_BITS) - 1,
		AGE_MASK = ((1 << AGE_BITS) - 1) << INDEX_BITS,
		IN_USE_BIT = 1 << (INDEX_BITS + AGE_BITS)
	};

	bool IsInUse() const { return (iBits & IN_USE_BIT) != 0; }
	uint32_t QAge() const { return iBits & AGE_MASK; }

	uint32_t iBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
	BSPointerHandle(const BSPointerHandle& a) : hUntyped(a.hUntyped) {}
	BSPointerHandle(const Handle& a) : hUntyped(a) {}
	operator bool() const { return hUntyped.iBits != 0; }
	Handle hUntyped;
};

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry DAT_1438cd030[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	// Inline in the engine header; the game keeps one out-of-line copy of it (0x140023870).
	static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.hUntyped.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
			const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
			BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || arSmartPointerOut->QHandleEntryIndex() != uiIndex)
				arSmartPointerOut = 0;
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

extern BSPointerHandle<Actor> DAT_1438cce04;   // the invalid handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
	CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
		: pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

	T* pObject;                 // 00
	BSPointerHandle<T> hObject; // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
	{
		if (arProxy.hObject)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
			pObject = spObject;
		}
		else
			pObject = arProxy.pObject;
	}

	NiPointer<T> spObject;      // 00
	T* pObject;                 // 08
};

// A time stamp of the AI clock; FLT_MAX below zero when not set.
class AITimeStamp
{
public:
	bool IsSet() const { return fTime > -FLT_MAX; }  // name guessed

	float fTime;  // 00
};

extern float DAT_145ac7a08;  // the current AI time

// A start time and a duration.
class AITimer
{
public:
	float GetElapsedTime() const { return DAT_145ac7a08 - fStartTime; }
	bool IsStarted() const { return fDuration > -FLT_MAX; }
	bool IsExpired() const { return GetElapsedTime() >= fDuration; }
	void Start(float afDuration)
	{
		fStartTime = DAT_145ac7a08;
		fDuration = afDuration;
	}
	void Reset()
	{
		fStartTime = -FLT_MAX;
		fDuration = -FLT_MAX;
	}

	float fStartTime;  // 00
	float fDuration;   // 04
};

class CombatState
{
public:
	float GetUnreachableTargetDistance(Actor* apTarget) const;
	AITimeStamp GetUnknownTimeStamp() const { return UnknownTimeStamp; }  // name guessed

	uint8_t pad00[0x27];
	bool bUnknown27;               // 27 name guessed
	uint8_t pad28[0x5c - 0x28];
	AITimeStamp UnknownTimeStamp;  // 5C name guessed
};

class CombatInventory
{
public:
	uint8_t pad00[0x1cc];
	float fUnknown1CC;  // 1CC name guessed (a range)
};

class CombatController
{
public:
	CombatHandlePtrProxy<Actor> GetAttacker() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedAttacker, hAttacker);
	}

	CombatHandlePtrProxy<Actor> GetTarget() const
	{
		return CombatHandlePtrProxy<Actor>(pCachedTarget, hTarget);
	}

	CombatState* GetCombatState() const { return pCombatState; }

	uint8_t pad00[0x48];
	CombatState* pCombatState;          // 48
	CombatInventory* pCombatInventory;  // 50
	uint8_t pad58[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;   // 68
	BSPointerHandle<Actor> hTarget;     // 6C
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;             // 178
	Actor* pCachedTarget;               // 180
};

// CombatUtilities::CalculateAttackRange (its decorated name is not in the symbol map)
float FUN_1410b82a0(const Actor* apActor, const Actor* apTarget);

extern const float DAT_14371ea70;  // fCombatRangedDistance
extern const float DAT_143724db8;  // fCombatAreaHoldPositionAttackRangeBufferDistance
extern const float DAT_143724e90;  // fCombatAreaHoldPreferredPositionInvalidateBufferTime

class CombatAreaHoldPosition
{
public:
	enum HOLD_AREA
	{
		kHoldArea1 = 1,  // name guessed
		kHoldArea2 = 2   // name guessed
	};

	struct Area
	{
		HOLD_AREA eArea;           // 00
		uint8_t pad04[0xb8 - 4];
	};

	virtual ~CombatAreaHoldPosition();
	virtual void Virtual01();
	virtual void Virtual02();
	virtual void Virtual03();
	virtual void Virtual04();
	virtual void Virtual05();
	virtual bool IsLocationInArea(const BGSWorldLocation& arLocation, float afBuffer);  // name guessed

protected:
	bool CheckActiveAreaValid();
	float CalculateInvalidateAreaTime();

public:

	uint64_t uiUnknown08;
	CombatController* pCombatController;  // 10
	uint8_t pad18[0xe8 - 0x18];
	Area* pAreas;                         // E8
	uint8_t padF0[0x100 - 0xf0];
	AITimer InvalidateTimer;              // 100 name guessed
	uint32_t iActiveArea;                 // 108
};

// src: PC_PDB_2019 0x140ffd4e0
bool CombatAreaHoldPosition::CheckActiveAreaValid()
{
	bool bValid = true;
	CombatHandlePtr<Actor> spattacker(pCombatController->GetAttacker());
	CombatHandlePtr<Actor> sptarget(pCombatController->GetTarget());
	if (pAreas[iActiveArea].eArea != kHoldArea2 && pCombatController->pCombatInventory->fUnknown1CC < DAT_14371ea70
		&& (!IsLocationInArea(sptarget.pObject->GetWorldLocation(), 0.0f)
			|| pCombatController->GetCombatState()->GetUnreachableTargetDistance(0) > 0.0f)
		&& FUN_1410b82a0(sptarget.pObject, 0) > DAT_143724db8 + pCombatController->pCombatInventory->fUnknown1CC)
	{
		bValid = false;
	}
	else if (pAreas[iActiveArea].eArea == kHoldArea2)
	{
		if (pCombatController->pCombatState->GetUnknownTimeStamp().IsSet() || pCombatController->pCombatState->bUnknown27)
			bValid = false;
	}
	else if (pAreas[iActiveArea].eArea == kHoldArea1)
	{
		float fTime = CalculateInvalidateAreaTime();
		if (fTime >= 0.0f)
		{
			if (!InvalidateTimer.IsStarted())
			{
				InvalidateTimer.Start(fTime);
			}
			else
			{
				if (!(fTime >= InvalidateTimer.fDuration))
				{
					float fMinimum = InvalidateTimer.GetElapsedTime() + DAT_143724e90;
					fTime = fTime > fMinimum ? fTime : fMinimum;
					fTime = fTime >= InvalidateTimer.fDuration ? InvalidateTimer.fDuration : fTime;
				}
				InvalidateTimer.fDuration = fTime;
				bValid = !InvalidateTimer.IsExpired();
			}
		}
		else if (!(-FLT_MAX >= InvalidateTimer.fDuration))
		{
			InvalidateTimer.Reset();
		}
	}
	return bValid;
}
}   // namespace f4m_140ffd4e0

// @f4 0x140ffd850
namespace f4m_140ffd850 {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
struct ReferenceHandle {
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> handle;
};
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry DAT_1438cd030[];

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5>> ActorHandle;
// @f4-second-body 0x140023870
bool FUN_140023870(const ActorHandle &aHandle, NiPointer<Actor> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry = DAT_1438cd030[iIndex];
    spSmartPointerOut = static_cast<Actor *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
extern const ActorHandle DAT_1438cce04;
struct ActorSource {
  Actor *direct;
  ActorHandle handle;
  ActorSource(Actor *actor, const ActorHandle &ref) : direct(actor) {
    handle.iBits = (actor ? DAT_1438cce04 : ref).iBits;
  }
};
struct ActorRef {
  NiPointer<Actor> held;
  Actor *actor;
  ActorRef(const ActorSource &source) {
    if (source.handle.iBits) {
      FUN_140023870(source.handle, held);
      actor = held;
    } else
      actor = source.direct;
  }
};
extern void FUN_141b107a0(unsigned &, unsigned, unsigned);
inline size_t Hash(const unsigned &key) {
  unsigned hash;
  FUN_141b107a0(hash, key, 0);
  return hash;
}
struct HandleEntry {
  ReferenceHandle key;
  HandleEntry *next;
};
struct HandleStorage {
  typedef HandleEntry Entry;
  void Add(const ReferenceHandle &);
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
struct HandlePolicy {
  void *policy;
};
struct HandleSet : HandlePolicy, HandleStorage {
  __forceinline void Insert(const ReferenceHandle &k) { Add(k); }
};
// Rehash receives the storage base immediately after the policy.
extern void FUN_140c2f2e0(HandleStorage *self);

static __forceinline bool InsertHandle(HandleStorage &table, HandleEntry *cells, size_t hash,
                                       const ReferenceHandle &key) {
  if (!cells)
    return false;
  HandleEntry *home = cells + (hash & (table.capacity - 1));
  if (!home->next) {
    HandleEntry *next = table.sentinel;
    new (&home->key) ReferenceHandle(key);
    home->next = next;
    --table.freeCount;
    return true;
  }
  HandleEntry *p = home;
  do {
    if (p->key.handle == key.handle)
      return true;
    p = p->next;
  } while (p != table.sentinel);
  const unsigned mask = table.capacity - 1;
  HandleEntry *slot = 0;
  unsigned freeEntries = table.freeCount;
  if (!freeEntries)
    return false;
  do {
    table.lastFree = (table.lastFree - 1) & mask;
    HandleEntry *entry = cells + table.lastFree;
    if (!entry->next)
      slot = entry;
  } while (!slot);
  table.freeCount = freeEntries - 1;
  HandleEntry *prev = cells + (Hash(home->key.handle.iBits) & (table.capacity - 1));
  if (home == prev) {
    HandleEntry *next = home->next;
    new (&slot->key) ReferenceHandle(key);
    slot->next = next;
    home->next = slot;
  } else {
    while (prev->next != home)
      prev = prev->next;
    memcpy_s(slot, sizeof(HandleEntry), home, sizeof(HandleEntry));
    prev->next = slot;
    HandleEntry *next = table.sentinel;
    new (&home->key) ReferenceHandle(key);
    home->next = next;
  }
  return true;
}

__forceinline void HandleStorage::Add(const ReferenceHandle &key) {
  size_t hash = Hash(key.handle.iBits);
  while (!InsertHandle(*this, entries, hash, key))
    FUN_140c2f2e0(this);
}
struct ScopedRelease {
  BSSpinLock *lock;
  explicit ScopedRelease(BSSpinLock &held)
      : lock(held.owningThread == GetCurrentThreadId() ? &held : 0) {
    if (lock)
      lock->Unlock();
  }
  ~ScopedRelease() {
    if (lock)
      lock->Lock();
  }
};
struct ScopedWrite {
  BSReadWriteLock *lock;
  explicit ScopedWrite(BSReadWriteLock &rw) : lock(&rw) { lock->LockForWrite(); }
  ~ScopedWrite() {
    if (lock)
      lock->UnlockWrite();
  }
};
class CombatBlackboard {
public:
  char MapAndStack[64];
  BSReadWriteLock Lock;
};
class CombatGroup {
public:
  char groupState[120];
  CombatBlackboard *pCombatBlackboard;
};
class CombatHoldPositionAreaInvalidatedEvent;
class CombatController {
public:
  template <class Event> void NotifyGroupMembers(const Event &, Actor *);
  char eventSource[48];
  BSSpinLock Lock;
  char eventState[8];
  CombatGroup *pCombatGroup;
  char controllers[32];
  ActorHandle hAttacker;
  char combatState[268];
  Actor *spCachedAttacker;
};
class CombatHoldPositionAreaInvalidatedEvent {
public:
  CombatHoldPositionAreaInvalidatedEvent(Actor *actor, const ReferenceHandle &ref, unsigned area)
      : attacker(actor), hRef(ref), type(area) {}
  Actor *attacker;
  ReferenceHandle hRef;
  unsigned type;
};
class CombatAreaHoldPosition {
public:
  struct Area {
    char Shape[160];
    void *pSpace;
    ReferenceHandle hRef;
  };
  struct HoldArea {
    unsigned type;
    Area area;
  };
  char baseState[16];
  CombatController *pCombatController;
  char shapeAndRef[208];
  BSTArray<HoldArea, BSTArrayHeapAllocator> HoldAreaArray;
  AITimer InvalidateAreaTimer;
  int iActiveAreaIndex;

protected:
  const HoldArea &ActiveArea() const {
    return static_cast<HoldArea *>(HoldAreaArray.data)[static_cast<unsigned>(iActiveAreaIndex)];
  }
  void SetActiveArea(int);
  void InvalidateActiveArea();
};
extern void FUN_140fff390(const CombatGroup *, const CombatHoldPositionAreaInvalidatedEvent &, Actor *);
template <class T> class CombatBlackboardKey;
extern CombatBlackboardKey<HandleSet> DAT_145ad7328;
// The blackboard takes the address of its set key and returns the handle set by reference.
extern HandleSet &FUN_140ffea50(CombatBlackboard *, const CombatBlackboardKey<HandleSet> &);

template <class Event>
inline void CombatController::NotifyGroupMembers(const Event &event, Actor *ignore) {
  ScopedRelease release(Lock);
  FUN_140fff390(this->pCombatGroup, event, ignore);
}
// src: PC_PDB_2019 0x140ffd850
void CombatAreaHoldPosition::InvalidateActiveArea() {
  ReferenceHandle hinvalidateAreaRef(ActiveArea().area.hRef);
  const unsigned type = ActiveArea().type;
  SetActiveArea(iActiveAreaIndex - 1);
  if (!type)
    return;

  ActorHandle hAttacker(pCombatController->hAttacker);
  ActorRef spattacker(ActorSource(pCombatController->spCachedAttacker, hAttacker));
  CombatHoldPositionAreaInvalidatedEvent event(spattacker.actor, hinvalidateAreaRef, type);
  pCombatController->NotifyGroupMembers(event, spattacker.actor);
  if (type == 2) {
    CombatBlackboard *blackboard = pCombatController->pCombatGroup->pCombatBlackboard;
    ScopedWrite guard(blackboard->Lock);
    FUN_140ffea50(blackboard, DAT_145ad7328).Insert(hinvalidateAreaRef);
  }
}
}   // namespace f4m_140ffd850

// @f4 0x140ffdb30
namespace f4m_140ffdb30 {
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
class Actor : public TESObjectREFR {
public:
  char refState[0xa0];
  NiPoint3 position;
  float GetHealthPercentage() const;
};
template <class T> class NiPointer {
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
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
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
class AITimeStamp {
public:
  float fTimeStamp;
  AITimeStamp(const AITimeStamp &other) { *this = other; }
  float GetTime() const { return fTimeStamp; }
  bool operator>=(const AITimeStamp &r) const {
    return GetTime() >= r.GetTime();
  }
};
struct CombatState {
  char base[0x28];
  bool bTargetObstructed;
  char stateData[0x1f];
  AITimeStamp fTargetLastSeenTimeStamp;
  AITimeStamp GetTargetLastSeenTime() const { return fTargetLastSeenTimeStamp; }
};
struct CombatInventory {
  char state[0x1b0];
  float fMaxRange;
  char ranges[40];
  float fDetectionRange;
};
class Actor;
class CombatGroup {
public:
  bool GetTargetKnown(Actor *) const;
  bool GetTargetHostile(Actor *) const;
  float GetTargetLastSuspectedTime(Actor *) const;
};
class CombatController {
public:
  bool IsSearching() const;
  char behaviorState[0x40];
  CombatGroup *pCombatGroup;
  CombatState *pCombatState;
  CombatInventory *pCombatInventory;
  class CombatBlackboard *pCombatBlackboard;
  void *behavior;
  unsigned hAttacker, hTarget;
  char actorState[0x108];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatUtilities {
public:
  static float CalculateAccurateAttackRange(Actor &, TESObjectREFR *);
};
class CombatAIFormulas {
public:
  static float Interpolate(float, float, float);
};
template <class T> class CombatBlackboardKey;
class CombatBlackboard {
public:
  template <class T> T GetValue(const CombatBlackboardKey<T> &) const;
};
extern const CombatBlackboardKey<AITimeStamp> DAT_145ad9120;
extern const float DAT_143724dd0, DAT_143724de8, DAT_143724e00, DAT_143724e18,
    DAT_143724e30, DAT_143724e48, DAT_143724e60, DAT_143724e78;
class CombatAreaHoldPosition {
public:
  virtual void Slot0();
  virtual void Slot1();
  virtual void Slot2();
  virtual void Slot3();
  virtual void Slot4();
  virtual void Slot5();
  virtual void Slot6();
  virtual void Slot7();
  virtual void Slot8();
  virtual void Slot9();
  virtual void Slot10();
  virtual float CalculateDistance(const NiPoint3 &) const;
  void *owner;
  CombatController *pCombatController;
  CombatController *GetController() const { return pCombatController; }
  CombatGroup *GetGroup() const { return GetController()->pCombatGroup; }
  CombatState *GetState() const { return GetController()->pCombatState; }
  CombatBlackboard *GetBlackboard() const {
    return GetController()->pCombatBlackboard;
  }
  CombatInventory *GetInventory() const {
    return GetController()->pCombatInventory;
  }
  bool IsLastSeenSince(const AITimeStamp &stamp) const {
    return GetState()->GetTargetLastSeenTime() >= stamp;
  }

protected:
  float CalculateInvalidateAreaTime();
};
// src: PC_PDB_2019 0x140ffdb30
float CombatAreaHoldPosition::CalculateInvalidateAreaTime() {
  float result = -FLT_MAX;
  CombatController *controller = GetController();
  ActorRef spattacker(ActorSource(controller->spCachedAttacker,
                                  ActorHandle(controller->hAttacker)));
  Actor *attacker = spattacker.actor;
  controller = GetController();
  ActorRef sptarget(ActorSource(controller->spCachedTarget,
                                ActorHandle(controller->hTarget)));
  Actor *target = sptarget.actor;
  if (GetGroup()->GetTargetHostile(target)) {
    float distance = CalculateDistance(target->position);
    float range =
        CombatUtilities::CalculateAccurateAttackRange(*attacker, target);
    CombatInventory *combat = GetInventory();
    float detectionRange = combat->fDetectionRange;
    float maxRange = combat->fMaxRange;
    float threshold = maxRange;
    if (maxRange >= detectionRange)
      threshold = detectionRange;
    if (!(range >= threshold))
      threshold = range;

    if (distance > threshold || GetController()->IsSearching() ||
        !GetGroup()->GetTargetKnown(target) ||
        !IsLastSeenSince(GetBlackboard()->GetValue(DAT_145ad9120))) {
      float lastSuspectedTime = GetGroup()->GetTargetLastSuspectedTime(target);
      float healthThreshold = DAT_143724dd0;
      float health = attacker->GetHealthPercentage();
      float suspectedTimeLimit = DAT_143724e18;
      if (!(health >= healthThreshold))
        result = DAT_143724de8;
      else if (!GetState()->bTargetObstructed)
        result = DAT_143724e00;
      else if (!(lastSuspectedTime >= suspectedTimeLimit))
        result = DAT_143724e30;
      else
        result = DAT_143724e78;
      float interpolatedLimit =
          distance > range && !(lastSuspectedTime >= suspectedTimeLimit)
              ? CombatAIFormulas::Interpolate(range / distance, DAT_143724e48,
                                              DAT_143724e60)
              : FLT_MAX;
      if (result >= interpolatedLimit)
        result = interpolatedLimit;
    }
  }
  return result;
}
}   // namespace f4m_140ffdb30
