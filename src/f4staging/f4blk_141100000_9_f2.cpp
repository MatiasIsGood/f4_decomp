// src/f4staging/f4blk_141100000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <math.h>

// @f4 0x141109620
namespace f4m_141109620 {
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
	float GetRadius() const throw();

	uint8_t pad30[0xd0 - 0x30];
	struct { NiPoint3 location; } data;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	void Release() { if (m_pObject) m_pObject->DecRefCount(); }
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

class TESForm;

class BGSWorldLocation
{
public:
	NiPoint3 kLocation;
	TESForm* pSpace;
};

class CombatInventory
{
public:
	uint8_t pad00[0x1b0];
	float fMaxRange1b0;
	uint8_t pad1b4[0x1dc - 0x1b4];
	float fRange1dc;
};

class CombatObjectBase
{
public:
	static uint32_t GenerateClassType(const char* apName) throw();
};

extern uint32_t DAT_145a5cce0;
extern uint32_t DAT_145a5cce4;

class CombatArea
{
public:
	virtual ~CombatArea();
	virtual void vf01();
	virtual uint32_t GetClassType() const;   // +0x10
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual BGSWorldLocation GetWorldLocation() const;   // +0x48
};

class CombatAreaHoldPosition : public CombatArea
{
public:
	static uint32_t GetStaticClassType()
	{
		if (!(DAT_145a5cce4 & 1))
		{
			DAT_145a5cce4 |= 1;
			DAT_145a5cce0 = CombatObjectBase::GenerateClassType("CombatAreaHoldPosition");
		}
		return DAT_145a5cce0;
	}
};

class ActorStance
{
public:
	ActorStance(uint8_t aucStance, bool abFlag, bool abMirrored) : ucStance(aucStance), bFlag(abFlag), bMirrored(abMirrored) {}

	uint8_t ucStance;
	bool bFlag;
	bool bMirrored;
};

class CombatCoverSearchStandIn
{
public:
	virtual void vf00();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual bool vf07(const ActorStance& arStance, const NiPoint3& arLocation);   // +0x38
};

class CombatController
{
public:
	uint8_t pad00[0x50];
	CombatInventory* pInventory;
	uint8_t pad58[0x68 - 0x58];
	BSPointerHandle<Actor> hAttacker;
	BSPointerHandle<Actor> hTarget;
	uint8_t pad70[0xb0 - 0x70];
	CombatCoverSearchStandIn* pCoverSearch;
	uint8_t padb8[0xf8 - 0xb8];
	CombatArea* pCombatArea;
	uint8_t pad100[0x178 - 0x100];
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
	void SetFailed(bool abFailed) throw();
	void Ascend() throw();

	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern float DAT_145ac7a08;
extern const float DAT_142c4b7a8;
extern const float DAT_142d79a04;
extern const float DAT_143722910;

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apRef, const NiPoint3& arPoint) throw();
};

class CombatPositionMap
{
public:
	bool CheckLOF(Actor* apActor, const NiPoint3& arLocation) const throw();
};
extern CombatPositionMap* DAT_145a5cd58;

class CombatThreatMap
{
public:
	bool CheckLocationForThreats(BSPointerHandle<Actor> ahActor, const NiPoint3& arLocation, float afRadius, float afTime) const throw();
};
extern CombatThreatMap* DAT_1458d3478;

class AITimer
{
public:
	void Start(float afInterval) { fStart = DAT_145ac7a08; fEnd = afInterval; }

	float fStart;
	float fEnd;
};

template <class T> inline T Min(T a, T b) { return !(a >= b) ? a : b; }

template <class T>
class FlagsWrap
{
public:
	FlagsWrap& operator=(const FlagsWrap& a) { v = a.v; return *this; }
	T v;
};

template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT(T aFlags) { Flags.v = aFlags; }
	FlagsWrap<T> Flags;
};

class CombatPath
{
public:
	enum SPEED { SPEED_3 = 3 };
	virtual void vf00();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();   // +0x38

	static float CalculateSpeed(Actor* apActor, SPEED aeSpeed) throw();
};

class CombatPathUtilities
{
public:
	static CombatPath* CreatePath(Actor* apActor, const BGSWorldLocation& arLocation, float afDistance, CombatFlagsT<__int64> aFlags) throw();
};

// NiPointer<CombatPath>, its assignment unbound in the map (FUN_140863fb0); stand-in.
class CombatPathPointer
{
public:
	CombatPathPointer& FUN_140863fb0(CombatPath* apPath) throw();
	CombatPath* operator->() const { return pPath; }
	operator CombatPath*() const { return pPath; }
	CombatPath* pPath;
};

inline float Sqrt(float af) { return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(af))); }

inline float GetSquaredDistance(const NiPoint3& a, const NiPoint3& b)
{
	float dx = a.x - b.x;
	float dy = a.y - b.y;
	float dz = a.z - b.z;
	return dx * dx + dy * dy + dz * dz;
}

class CombatBehaviorFindHoldPositionAttackLocation
{
public:
	void Enter();

	CombatPathPointer spPath;
	AITimer CheckLOSTimer;
};

bool FUN_1410a90d0(const CombatThreatMap* apMap, const BSPointerHandle<Actor>& ahActor, const NiPoint3& arLocation, float afRadius, float afTime) throw();
// src: PC_PDB_2019 0x141109620
void CombatBehaviorFindHoldPositionAttackLocation::Enter()
{
	CombatController* pController = DAT_146a8c8f0->pTree->pController;
	CombatArea* pArea = pController->pCombatArea;
	CombatCoverSearchStandIn* pSearch = pController->pCoverSearch;
	if (pSearch && pArea && pArea->GetClassType() == CombatAreaHoldPosition::GetStaticClassType())
	{
		ActorSmartPtr<Actor> spattacker(DAT_146a8c8f0->pTree->pController->GetAttacker());
		ActorSmartPtr<Actor> sptarget(DAT_146a8c8f0->pTree->pController->GetTarget());
		BGSWorldLocation holdPositionWorldLoc = pArea->GetWorldLocation();
		if (CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, holdPositionWorldLoc.kLocation) > DAT_142c4b7a8)
		{
			float fRange = Min(pController->pInventory->fMaxRange1b0, pController->pInventory->fRange1dc);
			if (!(GetSquaredDistance(holdPositionWorldLoc.kLocation, sptarget.pPointer->GetPosition()) >= fRange * fRange)
				&& DAT_145a5cd58->CheckLOF(spattacker.pPointer, holdPositionWorldLoc.kLocation))
			{
				float fDistance = sqrtf(CombatUtilities::CalculateDistanceSquared(spattacker.pPointer, holdPositionWorldLoc.kLocation));
				CombatThreatMap* pThreatMap = DAT_1458d3478;
				BSPointerHandle<Actor> h(DAT_146a8c8f0->pTree->pController->hAttacker);
				float fTime = fDistance / CombatPath::CalculateSpeed(spattacker.pPointer, CombatPath::SPEED_3);
				if (!FUN_1410a90d0(pThreatMap, h, holdPositionWorldLoc.kLocation, spattacker.pPointer->GetRadius(), fTime)
					&& pSearch->vf07(ActorStance(0, false, false), holdPositionWorldLoc.kLocation))
				{
					spPath.FUN_140863fb0(CombatPathUtilities::CreatePath(spattacker.pPointer, holdPositionWorldLoc, DAT_142d79a04, CombatFlagsT<__int64>(3)));
					spPath->vf07();
					CheckLOSTimer.Start(DAT_143722910);
				}
			}
		}
		sptarget.spPointer.Release();
		spattacker.spPointer.Release();
	}
	if (!spPath)
	{
		CombatBehaviorThread* pThread = DAT_146a8c8f0;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace f4m_141109620
