// src/f4staging/f4blk_141160000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "NiRefObject.h"

// @f4 0x141166010
namespace f4m_141166010 {
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : m_uiHandle(arHandle.m_uiHandle) {}

    uint32_t m_uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    long m_uiRefCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        long lCount = _InterlockedDecrement(&m_uiRefCount);
        if ((lCount & 0x3FF) == 0) {
            DeleteThis();
        }
    }
};

template <class T>
class NiPointer {
public:
    NiPointer(T* pObject = nullptr) : m_pObject(pObject) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class TESForm {
public:
    virtual ~TESForm();

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
};

class Actor : public TESObjectREFR {
public:
    bool IsMovementAnimationDriven() const;
    void ForceRepath();
};

class HandleManager;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    // Declared noalias: the game's callers treat this call as keeping no pointer to its arguments (the CombatHandlePtr
    // fields stay in registers across later direct calls); noalias makes callers here assume the same.
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& ahHandle, NiPointer<T>& arsmartPointerOut);
};

// The handle a proxy stores when it already holds the pointer (bss).
extern const BSPointerHandle<Actor> DAT_1438cce04;

// A reference to an actor that is either a cached pointer or a handle to look up.
template <class T>
class CombatHandlePtrProxy {
public:
    CombatHandlePtrProxy(T* apPtr, BSPointerHandle<T> ahHandle) : pPtr(apPtr), hHandle(apPtr ? DAT_1438cce04 : ahHandle) {}

    T* pPtr;
    BSPointerHandle<T> hHandle;
};

// A resolved proxy: keeps the looked-up actor alive while it is used.
template <class T>
class CombatHandlePtr {
public:
    CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy) {
        if (arProxy.hHandle.m_uiHandle) {
            BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hHandle, spPtr);
            pPtr = spPtr;
        } else {
            pPtr = arProxy.pPtr;
        }
    }

    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    NiPointer<T> spPtr;
    T* pPtr;
};

class CombatBlackboardMemberBase {
public:
    CombatBlackboardMemberBase(const char* apName);
    virtual ~CombatBlackboardMemberBase();

    void* pUnknown08;
};

template <class T>
class CombatBlackboardKey : public CombatBlackboardMemberBase {
};

class CombatBlackboard {
public:
    template <class T>
    void Set(const CombatBlackboardKey<T>& arKey, const T& arValue);
};

// The AI clock the timers measure against (bss, runtime-updated).
extern float DAT_145ac7a08;

class AITimeStamp {
public:
    AITimeStamp(float afTime) : fTime(afTime) {}

    static AITimeStamp Now() { return AITimeStamp(DAT_145ac7a08); }

    float fTime;
};

template <>
void CombatBlackboard::Set<AITimeStamp>(const CombatBlackboardKey<AITimeStamp>& arKey, const AITimeStamp& arValue);

// "LastAnimationDrivenAttackTimeStamp" (registered by its static initializer at 0x142abe4c0).
extern CombatBlackboardKey<AITimeStamp> DAT_145ad99f0;

class CombatController {
public:
    CombatHandlePtrProxy<Actor> GetAttacker() const { return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker); }

    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    CombatBlackboard* pBlackboard;            // +0x058
    void* pUnknown060;
    BSPointerHandle<Actor> hAttacker;         // +0x068
    BSPointerHandle<Actor> hTarget;           // +0x06c
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    uint32_t uiCachedHandleCount;             // +0x170
    NiPointer<Actor> spCachedAttacker;        // +0x178
    NiPointer<Actor> spCachedTarget;          // +0x180
};

class CombatBehaviorThread;

class CombatBehaviorController {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    CombatController* pCombatController;    // +0x68

    static CombatController* GetCurrentCombatController();
};

class CombatBehaviorThread {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    void* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    void* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    CombatBehaviorController* pController;    // +0x158

    void Ascend();
};

// The behavior thread running on this thread (TLS).
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

inline CombatController* CombatBehaviorController::GetCurrentCombatController()
{
    return DAT_146a8c8f0->pController->pCombatController;
}

class BGSAttackData;

class AITimer {
public:
    float fStartTime;
    float fDuration;
};

class CombatAttackData {
public:
    BGSAttackData* pAttackData;    // +0x00
    NiPoint3 AttackVector;         // +0x08
    NiPoint3 AttackTranslation;    // +0x14
    float fAttackDistance;         // +0x20
    float fAttackTime;             // +0x24
    AITimer RecoveryTimer;         // +0x28
};

class CombatBehaviorContextMelee {
public:
    void FinishedAttack(const CombatAttackData* apAttackData);
};

// src: PC_PDB_2019 0x141166010
void CombatBehaviorContextMelee::FinishedAttack(const CombatAttackData* apAttackData)
{
    CombatHandlePtr<Actor> spattacker(CombatBehaviorController::GetCurrentCombatController()->GetAttacker());
    if (spattacker->IsMovementAnimationDriven()) {
        spattacker->ForceRepath();
        CombatBehaviorController::GetCurrentCombatController()->pBlackboard->Set(DAT_145ad99f0, AITimeStamp::Now());
    } else if (!apAttackData || !(apAttackData->fAttackDistance < 0.0f)) {
        CombatBehaviorController::GetCurrentCombatController()->pBlackboard->Set(DAT_145ad99f0, AITimeStamp::Now());
    }
}
}   // namespace f4m_141166010

// @f4 0x141166410
namespace f4m_141166410 {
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
class NiRefObject {
public:
  virtual ~NiRefObject();
  virtual void DeleteThis();
  long refCount;
  void Release() {
    if (!_InterlockedDecrement(&refCount))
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
class BGSEquipSlot;
class BGSEquipIndex {
public:
  unsigned int uiIndex;
  bool operator==(BGSEquipIndex o) const { return uiIndex == o.uiIndex; }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  BGSEquipIndex GetEquipIndex(const BGSEquipSlot *apEquipSlot) const;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(const NiPointer &o) { T *p = o.ptr; if (p) _InterlockedIncrement(&p->refCount); ptr = p; }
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
class BGSAttackData : public NiRefObject {
public:
  char name[0x28 - 0x10];
  unsigned int flags;
  char data[0x50 - 0x2c];
  BGSEquipSlot *pAttackEquipSlot;
  bool GetFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
};
struct AttackDataEntry {
  void *key;
  NiPointer<BGSAttackData> value;
  AttackDataEntry *next;
};
struct AttackDataTable {
  char hashState[0xc];
  unsigned int capacity;
  unsigned int free, good;
  void *sentinel;
  void *allocatorPad;
  AttackDataEntry *entries;
  struct iterator {
    AttackDataEntry *cur, *last;
    explicit iterator(AttackDataEntry *e) : cur(e), last(e) {}
    iterator() : cur(0), last(0) {}
    void Skip() {
      bool found = false;
      while (!found && cur < last) {
        if (cur->next)
          found = true;
        else
          ++cur;
      }
    }
    AttackDataEntry &operator*() const { return *cur; }
    bool operator!=(const iterator &o) const { return cur != o.cur; }
    iterator &operator++() {
      do
        ++cur;
      while (cur < last && !cur->next);
      return *this;
    }
  };
  iterator begin() const {
    iterator it;
    if (entries) {
      it.cur = entries;
      it.last = entries + capacity;
      it.Skip();
    }
    return it;
  }
  iterator end() const {
    AttackDataEntry *e = entries ? entries + capacity : 0;
    return iterator(e);
  }
};
class BGSAttackDataMap : public NiRefObject {
public:
  AttackDataTable attackDataMap;
};
class Actor : public TESObjectREFR {
public:
  const NiPointer<BGSAttackDataMap> &GetAttackDataMap() const;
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
  ActorSource(Actor *ptr, ActorHandle h)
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
class CombatController {
public:
  char controllerState[0x68];
  ActorHandle hAttacker, hTarget;
  char cacheState[0x178 - 0x70];
  Actor *spCachedAttacker, *spCachedTarget;
};
class CombatBehaviorController {
public:
  char behaviorState[0x68];
  CombatController *pCombatController;
};
class CombatBehaviorThread {
public:
  char frameState[0x158];
  CombatBehaviorController *pController;
};
extern __declspec(thread) CombatBehaviorThread *DAT_146a8c8f0;
inline CombatController *CurrentController() {
  return DAT_146a8c8f0->pController->pCombatController;
}

class CombatAttackData;
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  template <class U> unsigned int Add(U aValue);
};
class CombatMeleeAimController;
class CombatBehaviorContextMelee {
public:
  enum ATTACK_TYPE { ATTACK_TYPE_NORMAL = 0, ATTACK_TYPE_BASH = 1 };
  BSTArray<CombatAttackData, BSTArrayHeapAllocator> AttackDataArray;
  BSTArray<CombatAttackData, BSTArrayHeapAllocator> ChargeAttackDataArray;
  ATTACK_TYPE eType;
  float fReach, fMinAttackDistance, fMaxAttackDistance, fSpeedMult;
  void *CurrentEquipmentSet;
  TESForm *pItem;
  void *pInstanceData;
  BGSEquipIndex EquipIndex;
  NiPointer<CombatMeleeAimController> *spAimController;

protected:
  void GatherAttackData();
  void CalculateAnimationData();
};

// src: PC_PDB_2019 0x141166410
void CombatBehaviorContextMelee::GatherAttackData() {
  const BGSEquipIndex &equipIndex = EquipIndex;
  CombatController *c = CurrentController();
  ActorRef spattacker(ActorSource(c->spCachedAttacker, c->hAttacker));
  for (AttackDataEntry &entry : spattacker.actor->GetAttackDataMap().ptr->attackDataMap) {
    if (entry.value.ptr->GetFlag(1) == (eType == ATTACK_TYPE_BASH)) {
      BGSEquipSlot *slot = entry.value.ptr->pAttackEquipSlot;
      if (!slot || spattacker.actor->GetEquipIndex(slot) == equipIndex) {
        AttackDataArray.Add(entry.value);
        if (entry.value.ptr->GetFlag(3))
          ChargeAttackDataArray.Add(entry.value);
      }
    }
  }
  CalculateAnimationData();
}
}   // namespace f4m_141166410

// @f4 0x141166da0
namespace f4m_141166da0 {
class HandleManager;
class TESObjectWEAP;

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

class TESObjectREFR : public TESForm
{
};

class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool CanMeleeAttack() const;
	void SetAttackState(BGSEquipIndex aEquipIndex, ATTACK_STATE_ENUM aeState);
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
			if (apObject)
				apObject->IncRefCount();
			T* pOld = m_pObject;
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

extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;   // the invalid handle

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

// A cached raw pointer, or (when there is none) the handle to resolve; stand-in name.
template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle<21,5>& ahHandle) : pPointer(apPointer), hHandle(ahHandle) {}
};

// Holds the resolved reference for the scope of the local (spAttacker in the PDB); stand-in name.
template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
			pPointer = ar.pPointer;
	}
	operator T*() const { return pPointer; }
};


struct CombatBehaviorStackFrame
{
	uint64_t unk00;
	uint32_t uiDataOffset;
	uint32_t unk0c;
};

struct CombatBehaviorStack
{
	char* pDataBuffer;
	uint64_t unk08;
	uint32_t uiCapacity : 31;
	uint32_t bLocal : 1;
	uint32_t unk14;
	union
	{
		CombatBehaviorStackFrame* pHeap;
		CombatBehaviorStackFrame kLocal[1];
	};

	CombatBehaviorStackFrame* GetFrames() { return bLocal ? kLocal : pHeap; }
	template <class T> T* GetData(uint32_t uiFrame) { return (T*)(pDataBuffer + GetFrames()[uiFrame].uiDataOffset); }

	struct ObjectPtr
	{
		CombatBehaviorStack* pStack;
		uint32_t uiIndex;

		template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
	};
};

class CombatState
{
public:
	uint8_t pad00[0x22];
	bool bFlag22;
};

class CombatController
{
public:
	uint8_t pad00[0x48];
	CombatState* pState;
	uint8_t pad50[0x68 - 0x50];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

	ActorPtrOrHandle<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return ActorPtrOrHandle<Actor>(pCachedTarget, pCachedTarget ? DAT_1438cce04 : h.hUntyped);
	}

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		BSPointerHandle<Actor> h(hAttacker);
		return ActorPtrOrHandle<Actor>(pCachedAttacker, pCachedAttacker ? DAT_1438cce04 : h.hUntyped);
	}
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();
	CombatBehaviorStack::ObjectPtr GetCurrentObject() const { return kCurrentObject; }

	uint8_t pad00[0x128];
	CombatBehaviorStack::ObjectPtr kCurrentObject;
	uint8_t pad138[0x158 - 0x138];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class ActionInput
{
public:
	struct Data
	{
		BGSEquipIndex kEquipIndex;
		Data(BGSEquipIndex akEquipIndex) { kEquipIndex = akEquipIndex; }
	};
};

class CombatAnimation
{
public:
	enum ANIM
	{
		ANIM_3 = 3
	};
	static bool Execute(Actor* apActor, TESObjectREFR* apTarget, ANIM aeAnim, ActionInput::Data aData);
};

extern float DAT_145ac7a08;
extern const float DAT_142c4b1f0;
extern const float DAT_142c4b1f4;
extern const float DAT_14371d528;
extern const float DAT_14371d570;

class AITimer
{
public:
	void Start(float afInterval) { fStart = DAT_145ac7a08; fEnd = afInterval; }

	float fStart;
	float fEnd;
};

class BGSAttackData
{
public:
	uint8_t pad00[0x28];
	uint32_t uiFlags;
	bool QFlag(uint32_t n) const { return (uiFlags >> n) & 1; }
};

class CombatAttackData
{
public:
	BGSAttackData* pAttackData;
};

class CombatDialogueManager
{
public:
	bool StartDialogue(CombatController* apController, int aiType, int aiTopic, bool abForce, float afDelay) const;
};

extern CombatDialogueManager* DAT_145a5c978;

class CombatBehaviorContextMelee
{
public:
	const CombatAttackData* StartAttack(Actor& arAttacker, Actor& arTarget);
};

class CombatBehaviorAttack
{
public:
	void Enter();

	uint64_t unk00;
	const CombatAttackData* pAttackData;
	AITimer Timer;
};

// src: PC_PDB_2019 0x141166da0
void CombatBehaviorAttack::Enter()
{
	ActorSmartPtr<Actor> spattacker(DAT_146a8c8f0->pTree->pController->GetAttacker());
	ActorSmartPtr<Actor> sptarget(DAT_146a8c8f0->pTree->pController->GetTarget());
	if (spattacker.pPointer->CanMeleeAttack() && DAT_146a8c8f0->pTree->pController->pState->bFlag22)
	{
		pAttackData = DAT_146a8c8f0->GetCurrentObject().Get<CombatBehaviorContextMelee>()->StartAttack(*spattacker.pPointer, *sptarget.pPointer);
		if (pAttackData)
		{
			DAT_145a5c978->StartDialogue(DAT_146a8c8f0->pTree->pController, 3, pAttackData->pAttackData->QFlag(2) ? 0x1a : 0x19, false, DAT_142c4b1f0);
			float fTime;
			if (pAttackData->pAttackData->QFlag(3))
				fTime = DAT_14371d528;
			else if (pAttackData->pAttackData->QFlag(5))
				fTime = DAT_14371d570;
			else
				fTime = DAT_142c4b1f4;
			Timer.Start(fTime);
		}
	}
	if (!pAttackData)
	{
		CombatBehaviorThread* pThread = DAT_146a8c8f0;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace f4m_141166da0
