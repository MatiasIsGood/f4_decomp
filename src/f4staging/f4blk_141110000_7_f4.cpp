// src/f4staging/f4blk_141110000_7_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "Setting.h"
#include <intrin.h>
#include "TESForm.h"
#include <xmmintrin.h>

// @f4 0x141117180
namespace f4m_141117180 {
// src: PC_PDB_2019 0x141117180 (function name and the locals)
// src: PDB 1.10.155 (class, struct, member, method, parameter name and layout of the stand-in types; untouched ranges are gaps named by their offset)

class Actor;
class CombatInventory;
class CombatTargetLocation;
class HandleManager;
class TESObjectCELL;

// The stalk range setting (src: PC_PDB_2019, the global fCombatFlankingStalkRange in the shared map)
extern SettingT<GameSettingCollection> fCombatFlankingStalkRange;

// src: PDB 1.10.155 (base over the shared NiRefObject, IncRefCount, DecRefCount and QHandleEntryIndex): a private
// stand-in because the shared BSHandleRefObject header declares no QHandleEntryIndex
class BSHandleRefObject : public NiRefObject
{
public:
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&m_uiRefCount)); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3FF) == 0)
            DeleteThis();
    }
    unsigned int QHandleEntryIndex() const { return m_uiRefCount >> 11; }
};

// src: PDB 1.10.155 (class, the virtual destructor, the size 0x20)
class TESForm
{
public:
    virtual ~TESForm();
    uint8_t unknown008[0x18];
};

// src: PDB 1.10.155 (class template, member, the constructor, the destructor, the assignment from a pointer, the
// conversion and the dereference)
template <class TObject>
class NiPointer
{
public:
    NiPointer(TObject* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    NiPointer& operator=(TObject* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            TObject* pOldObject = m_pObject;
            m_pObject = apObject;
            if (pOldObject)
                pOldObject->DecRefCount();
        }
        return *this;
    }
    operator TObject*() const { return m_pObject; }
    TObject* operator->() const { return m_pObject; }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class template, member, IsInUse and QAge)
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

// src: PDB 1.10.155 (class template, the base, the constructors)
template <class TObject, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& a) : Handle(a) {}
    BSPointerHandle(const Handle& a) : Handle(a) {}
};

// the invalid handle (src: PDB 1.10.155, BSUntypedPointerHandle<21,5>::hNull), read through its placeholder
extern const BSUntypedPointerHandle<21, 5> DAT_1438cce04;

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;

// src: PDB 1.10.155 (the handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object)
struct BSHandleEntry
{
    BSUntypedPointerHandle21_5 hBits;
    BSHandleRefObject* pPointer;
};

extern BSHandleEntry DAT_1438cd030[];

// src: PDB 1.10.155 (class template; GetSmartPointer with its parameters)
template <class TObject, class TManager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<TObject>& aHandle, NiPointer<TObject>& spSmartPointerOut)
    {
        const uint32_t uiBits = aHandle.iBits;
        if (uiBits)
        {
            const uint32_t uiIndex = uiBits & BSUntypedPointerHandle21_5::INDEX_MASK;
            const uint32_t uiAge = uiBits & BSUntypedPointerHandle21_5::AGE_MASK;
            BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
            spSmartPointerOut = static_cast<TObject*>(rEntry.pPointer);
            if (!rEntry.hBits.IsInUse() || rEntry.hBits.QAge() != uiAge || spSmartPointerOut->QHandleEntryIndex() != uiIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};

// src: PDB 1.10.155 (class template, members, the constructor, the conversion and the dereference)
template <class TObject>
class CombatHandlePtrProxy
{
public:
    CombatHandlePtrProxy(TObject* apObject, BSPointerHandle<TObject> ahObject)
        : pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject)
    {
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    TObject* pObject;                              // 00
    BSPointerHandle<TObject> hObject;              // 08
};

// src: PDB 1.10.155 (class template, members, the constructor from the proxy, the conversion and the dereference)
template <class TObject>
class CombatHandlePtr
{
public:
    CombatHandlePtr(const CombatHandlePtrProxy<TObject>& arProxy)
    {
        if (arProxy.hObject.iBits)
        {
            BSPointerHandleManagerInterface<TObject, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
            pObject = spObject;
        }
        else
            pObject = arProxy.pObject;
    }

    operator TObject*() const { return pObject; }
    TObject* operator->() const { return pObject; }

    NiPointer<TObject> spObject; // 00
    TObject* pObject;            // 08
};

// src: PDB 1.10.155 (class, the member at its offset, the size 0x1f8)
class CombatInventory
{
public:
    uint8_t unknown000[0x1b0];
    float fMaxRange; // 1b0
    uint8_t unknown1b4[0x1f8 - 0x1b4];
};

// src: PDB 1.10.155 (class, the members at their offsets, GetAttacker, GetTarget, the size 0x190)
class CombatController
{
public:
    uint8_t unknown000[0x50];
    CombatInventory* pCombatInventory; // 50
    uint8_t unknown058[0x68 - 0x58];
    BSPointerHandle<Actor> hAttacker; // 68
    BSPointerHandle<Actor> hTarget;   // 6c
    uint8_t unknown070[0x178 - 0x70];
    NiPointer<Actor> spCachedAttacker; // 178
    NiPointer<Actor> spCachedTarget;   // 180
    uint8_t unknown188[0x8];

    CombatHandlePtrProxy<Actor> GetTarget() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
    }

    CombatHandlePtrProxy<Actor> GetAttacker() const
    {
        return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
    }
};

// src: PDB 1.10.155 (class, the member at its offset, the size 0x78)
class CombatBehaviorController
{
public:
    uint8_t unknown000[0x68];
    CombatController* pCombatController; // 68
    uint8_t unknown070[0x8];
};

// src: PDB 1.10.155 (class, the member at its offset, the size 0x198)
class CombatBehaviorThread
{
public:
    uint8_t unknown000[0x158];
    CombatBehaviorController* pController; // 158
    uint8_t unknown160[0x198 - 0x160];
};

// the current combat behaviour thread (src: PDB 1.10.155, CombatBehaviorController::pCurrentThread), a
// thread-local global read through its placeholder
extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

// src: PDB 1.10.155 (class, bases, the member at its offset, the size 0x110)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    uint8_t unknown030[0xb8 - 0x30];
    TESObjectCELL* pParentCell; // b8
    OBJ_REFR data;              // c0
    uint8_t unknown0f0[0x110 - 0xf0];
};

// src: PDB 1.10.155 (class, the first base, IsPointInAimCone with its parameters, the size 0x490)
class Actor : public TESObjectREFR
{
public:
    bool IsPointInAimCone(const NiPoint3& arPoint, float afFOV) const;

    uint8_t unknown110[0x490 - 0x110];
};

// src: PDB 1.10.155 (class)
class CombatTargetLocation
{
};

// src: PDB 1.10.155 (class, CalculateDistanceSquared with its parameters)
class CombatUtilities
{
public:
    static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

// the aim cone in degrees (src: PDB 1.10.155, the global DEG_60), read through its placeholder
extern const float DAT_145ad9274;

// src: PDB 1.10.155 (class, the member, the size 0x8)
class CombatBehaviorContextFlankingMovement
{
public:
    bool CheckShouldStalk() const;

    NiPointer<CombatTargetLocation> spTargetLocation; // 00
};

// src: PC_PDB_2019 0x141117180
bool CombatBehaviorContextFlankingMovement::CheckShouldStalk() const
{
    bool bResult = false;
    CombatHandlePtr<Actor> spattacker(DAT_146a8c8f0->pController->pCombatController->GetAttacker());
    CombatHandlePtr<Actor> sptarget(DAT_146a8c8f0->pController->pCombatController->GetTarget());
    if (spattacker.pObject->IsPointInAimCone(sptarget.pObject->data.Location, DAT_145ad9274))
    {
        float fStalkRange = fCombatFlankingStalkRange.uValue.f;
        bResult = CombatUtilities::CalculateDistanceSquared(spattacker.pObject, sptarget.pObject) <
            (fStalkRange + DAT_146a8c8f0->pController->pCombatController->pCombatInventory->fMaxRange) *
            (fStalkRange + DAT_146a8c8f0->pController->pCombatController->pCombatInventory->fMaxRange);
    }
    return bResult;
}
}   // namespace f4m_141117180

// @f4 0x141117370
namespace f4m_141117370 {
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

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	bool GetMoving() const;
	const NiPoint3& GetPosition() const { return data.location; }

	uint8_t pad30[0xd0 - 0x30];
	struct { NiPoint3 location; } data;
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

class CombatInventory
{
public:
	uint8_t pad00[0x1b0];
	float fMaxRange1b0;
};

class CombatController
{
public:
	uint8_t pad00[0x50];
	CombatInventory* pInventory;
	uint8_t pad58[0x68 - 0x58];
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

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class BGSEquipIndex
{
public:
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

class ActionInput
{
public:
	struct Data
	{
		BGSEquipIndex kEquipIndex;
		Data(BGSEquipIndex akEquipIndex) { kEquipIndex = akEquipIndex; }
	};
};


extern const float DAT_142c48d60;

class CombatTargetLocation
{
public:
	bool CheckAngle(const NiPoint3& arTargetPos, const NiPoint3& arAttackerPos, float afAngle) const;
};

class CombatTargetMapUtilities
{
public:
	static bool ReserveCurrentLocation(Actor* apAttacker, Actor* apTarget, NiPointer<CombatTargetLocation>& arspLocation);
};

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
};

class CombatBehaviorContextFlankingMovement
{
public:
	bool CheckShouldStop(float afDistance);

	NiPointer<CombatTargetLocation> spTargetLocation;
};

// src: PC_PDB_2019 0x141117370
bool CombatBehaviorContextFlankingMovement::CheckShouldStop(float afDistance)
{
	bool bResult = false;
	if (spTargetLocation)
	{
		ActorSmartPtr<Actor> spattacker(DAT_146a8c8f0->pTree->pController->GetAttacker());
		ActorSmartPtr<Actor> sptarget(DAT_146a8c8f0->pTree->pController->GetTarget());
		if (!sptarget.pPointer->GetMoving() && !(CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, sptarget.pPointer) >= afDistance * afDistance))
		{
			if (spTargetLocation->CheckAngle(sptarget.pPointer->GetPosition(), spattacker.pPointer->GetPosition(), DAT_142c48d60))
				bResult = true;
			else if (CombatTargetMapUtilities::ReserveCurrentLocation(spattacker.pPointer, sptarget.pPointer, spTargetLocation))
				bResult = true;
		}
	}
	return bResult;
}
}   // namespace f4m_141117370

// @f4 0x1411175a0
namespace f4m_1411175a0 {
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
  bool HasFlag(unsigned bit) const { return (flags >> bit) & 1; }
};
class TESObjectCELL;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceState[0xb8 - 0x30];
  TESObjectCELL *parentCell;
  char transformState[0x10];
  union {
    __m128 position;
    NiPoint3 location;
  };
};
class Actor : public TESObjectREFR {};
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
class Actor;
class CombatGroup {
public:
  char groupState[0x30];
  unsigned int uiMemberCount;
};
extern Actor *FUN_14102a3a0(const CombatGroup *self, Actor *apTarget,
                            Actor *apIgnoreMember) throw();
class CombatBehaviorController;
class CombatController {
public:
  char controllerState[0x40];
  CombatGroup *pCombatGroup;
  char groupState[0x20];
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
class CombatUtilities {
public:
  static bool IsActorFightingTarget(Actor *apActor, Actor *apTarget) throw();
};
class CombatAIFormulas {
public:
  static float CalcDistractChance(Actor *apActor, Actor *apTarget) throw();
};
namespace BSRandom {
float Float0To1() throw();
}
class CombatTargetLocation;
class CombatBehaviorContextFlankingMovement {
public:
  NiPointer<CombatTargetLocation> spTargetLocation;
  bool CheckShouldDistract() const;
};
// src: PC_PDB_2019 0x1411175a0
bool CombatBehaviorContextFlankingMovement::CheckShouldDistract() const {
  bool distract = false;
  CombatController *c = CurrentController();
  CombatGroup *group = c->pCombatGroup;
  if (group->uiMemberCount > 1) {
    ActorRef spattacker(ActorSource(c->spCachedAttacker, c->hAttacker));
    c = CurrentController();
    ActorRef sptarget(ActorSource(c->spCachedTarget, c->hTarget));
    if (CombatUtilities::IsActorFightingTarget(sptarget.actor, spattacker.actor) &&
        FUN_14102a3a0(group, sptarget.actor, spattacker.actor))
      distract = CombatAIFormulas::CalcDistractChance(spattacker.actor, sptarget.actor) >=
                 BSRandom::Float0To1();
  }
  return distract;
}
}   // namespace f4m_1411175a0

// @f4 0x141117ea0
namespace f4m_141117ea0 {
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
	bool IsMeleeAttacking() const;
	bool FUN_140e00c30() const;   // Actor::IsMidMeleeAttack (unbound in the map)
	bool IsMovementAnimationDriven() const;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	NiPointer& operator=(T* apObject)
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRefCount();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRefCount();
		}
		return *this;
	}
	NiPointer& operator=(const NiPointer& arPointer) { return operator=(arPointer.m_pObject); }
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

class CombatController
{
public:
	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0x178 - 0x70];
	Actor* pCachedAttacker;
	Actor* pCachedTarget;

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

class RefCounted : public NiRefObject
{
public:
	void IncRefCount() { _InterlockedIncrement((long*)&m_uiRefCount); }
	void DecRefCount()
	{
		unsigned int uiCount = _InterlockedDecrement((long*)&m_uiRefCount);
		if (!uiCount)
			DeleteThis();
	}
};

class CombatTargetLocation : public RefCounted
{
};


class CombatObjectBase
{
public:
	static uint32_t GenerateClassType(const char* apName);
};

extern uint32_t DAT_145ad9020;
extern uint32_t DAT_145ad9024;

class CombatPathController
{
public:
	uint8_t pad00[0x34];
	uint8_t ucFlags;
};

class CombatApproachTargetPathController : public CombatPathController
{
public:
	static uint32_t GetClassType()
	{
		if (!(DAT_145ad9024 & 1))
		{
			DAT_145ad9024 |= 1;
			DAT_145ad9020 = CombatObjectBase::GenerateClassType("CombatApproachTargetPathController");
		}
		return DAT_145ad9020;
	}
};

class CombatPath : public RefCounted
{
public:
	enum PATH_STATE
	{
		PATH_STATE_FAILED = 6
	};

	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void Update();

	void Stop();
	CombatPathController* GetPathController(uint32_t auiType) const;
	template <class T> T* GetPathController() const { return static_cast<T*>(GetPathController(T::GetClassType())); }
	bool IsActive() const { return eState >= 1 && eState <= 4; }

	uint32_t unk10;
	PATH_STATE eState;
	uint32_t eRequestState;
};

class CombatBehaviorContextFlankingMovement
{
public:
	bool CheckShouldStop(float afDistance);

	NiPointer<CombatTargetLocation> spTargetLocation;
};

class CombatBehavior
{
protected:
	bool CheckTargetChanged();
};

class CombatTargetLocationSearch : public RefCounted
{
public:
	uint8_t pad10[0x60 - 0x10];
	float fStopDistance;
};

class CombatDisableAimController : public RefCounted
{
};

class CombatTargetLocationSearchResult : public RefCounted
{
public:
	bool GetResult(NiPointer<CombatTargetLocation>& arspLocation);
};

template <class T>
class CombatBehaviorContextAction : public CombatBehavior
{
};

class CombatBehaviorFlank : public CombatBehaviorContextAction<CombatBehaviorContextFlankingMovement>
{
public:
	void Update();
	static __forceinline void SetLocation(CombatTargetLocation* p) { DAT_146a8c8f0->GetCurrentObject().Get<CombatBehaviorContextFlankingMovement>()->spTargetLocation = p; }
	static __forceinline bool GetShouldStop(float f) { CombatBehaviorThread* pThread = DAT_146a8c8f0; uint32_t i = pThread->kCurrentObject.uiIndex; return pThread->kCurrentObject.pStack->GetData<CombatBehaviorContextFlankingMovement>(i)->CheckShouldStop(f); }

	NiPointer<CombatPath> spPath;
	NiPointer<CombatDisableAimController> spAimController;
	NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
	NiPointer<CombatTargetLocationSearchResult> spTargetLocationSearchResult;
};

// src: PC_PDB_2019 0x141117ea0
void CombatBehaviorFlank::Update()
{
	spPath->Update();
	NiPointer<CombatTargetLocation> sptargetLocation;
	if ((spPath->eRequestState == 1 || spPath->eRequestState == 7)
		&& !(spPath->eState == 1 || spPath->eState == 3 || spPath->eState == 7 || spPath->eState == 9)
		&& spTargetLocationSearchResult->GetResult(sptargetLocation))
	{
		SetLocation(sptargetLocation);
	}
	ActorSmartPtr<Actor> spattacker(DAT_146a8c8f0->pTree->pController->GetAttacker());
	if (spPath->IsActive() && (spPath->GetPathController<CombatApproachTargetPathController>()->ucFlags & 1)
		&& GetShouldStop(spTargetLocationSearch->fStopDistance))
	{
		spPath->Stop();
	}
	else if (spPath->IsActive() && spattacker.pPointer->IsMeleeAttacking() && !spattacker.pPointer->FUN_140e00c30() && spattacker.pPointer->IsMovementAnimationDriven())
	{
		spPath->Stop();
	}
	if (spPath->eState == CombatPath::PATH_STATE_FAILED)
	{
		CombatBehaviorThread* pThread = DAT_146a8c8f0;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
	else if (!spPath->IsActive() || CheckTargetChanged())
	{
		DAT_146a8c8f0->Ascend();
	}
}
}   // namespace f4m_141117ea0
