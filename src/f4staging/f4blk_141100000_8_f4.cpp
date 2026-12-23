// src/f4staging/f4blk_141100000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x141108c90
namespace f4m_141108c90 {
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

class TESForm
{
public:
	virtual ~TESForm();
	uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm
{
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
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
	uint8_t pad1b4[0x1dc - 0x1b4];
	float fRange1dc;
};

class CombatState
{
public:
	bool GetTargetLastSuspectedLocation(NiPoint3& arLocation) const;
};

class CombatController
{
public:
	uint8_t pad00[0x48];
	CombatState* pState;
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


extern float DAT_145ac7a08;
extern const float DAT_143722928;

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint);
};

class AITimer
{
public:
	void Start(float afInterval) { fStart = DAT_145ac7a08; fEnd = afInterval; }
	bool IsExpired() const { return DAT_145ac7a08 - fStart >= fEnd; }

	float fStart;
	float fEnd;
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }

class CombatPath
{
public:
	enum PATH_STATE
	{
		PATH_STATE_FAILED = 6
	};

	virtual ~CombatPath();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void Update();

	void Stop();
	bool IsActive() const { return eState >= 1 && eState <= 4; }

	uint8_t pad08[0x14 - 0x8];
	PATH_STATE eState;
};

class CombatBehaviorContextFindAttackLocation
{
public:
	static bool CheckTargetVisible();
};

class CombatBehaviorFindAttackLocation
{
public:
	void Update();

	NiPointer<CombatPath> spPath;
	uint64_t unk08;
	AITimer Timer;
};

// src: PC_PDB_2019 0x141108c90
void CombatBehaviorFindAttackLocation::Update()
{
	spPath->Update();
	if (spPath->eState == CombatPath::PATH_STATE_FAILED)
	{
		CombatBehaviorThread* pThread = DAT_146a8c8f0;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
	else if (!spPath->IsActive())
	{
		DAT_146a8c8f0->Ascend();
	}
	else if (Timer.IsExpired())
	{
		CombatController* pController = DAT_146a8c8f0->pTree->pController;
		NiPoint3 kLocation;
		if (pController->pState->GetTargetLastSuspectedLocation(kLocation))
		{
			float fRange = Min(pController->pInventory->fMaxRange1b0, pController->pInventory->fRange1dc);
			Actor* pAttacker = ActorSmartPtr<Actor>(DAT_146a8c8f0->pTree->pController->GetAttacker());
			if (!(CombatUtilities::CalculateDistanceSquared(pAttacker, kLocation) >= fRange * fRange) && CombatBehaviorContextFindAttackLocation::CheckTargetVisible())
				spPath->Stop();
		}
		Timer.Start(DAT_143722928);
	}
}
}   // namespace f4m_141108c90
