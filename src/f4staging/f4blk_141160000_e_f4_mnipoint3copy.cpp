// src/f4staging/f4blk_141160000_e_f4_mnipoint3copy.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "Actor.h"
#include "AITimer.h"
#include <intrin.h>

// @f4 0x14116eb40
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace f4m_14116eb40 {
#define NIPOINT3COPY_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x14116eb40
// CombatBehaviorReturnToCombatArea::Enter (Game/AI/Combat/CombatBehaviorMisc.cpp)

class HandleManager;
class TESWorldSpace;
class BSNavmesh;

typedef BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle21_5;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle21_5> ActorHandle;

// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
	BSUntypedPointerHandle21_5 hBits;
	BSHandleRefObject* pPointer;
};

extern BSHandleEntry DAT_1438cd030[];
extern const BSUntypedPointerHandle21_5 DAT_1438cce04;   // BSUntypedPointerHandle<21,5>::hNull

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
	static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle21_5>& arHandle, NiPointer<T>& arSmartPointerOut)
	{
		const uint32_t uiBits = arHandle.iBits;
		if (uiBits)
		{
			const uint32_t uiIndex = uiBits & ((1u << 21) - 1);
			const uint32_t uiAge = uiBits & (((1u << 5) - 1) << 21);
			BSHandleEntry& rEntry = DAT_1438cd030[uiIndex];
			arSmartPointerOut = static_cast<T*>(rEntry.pPointer);
			if ((rEntry.hBits.iBits & (1u << 26)) == 0
				|| (rEntry.hBits.iBits & (((1u << 5) - 1) << 21)) != uiAge
				|| (arSmartPointerOut->m_uiRefCount >> 11) != uiIndex)
			{
				arSmartPointerOut = 0;
			}
		}
		else
		{
			arSmartPointerOut = 0;
		}
		return arSmartPointerOut != 0;
	}
};

template <class T>
struct ActorPtrOrHandle
{
	T* pPointer;
	BSPointerHandle<T, BSUntypedPointerHandle21_5> hHandle;
	ActorPtrOrHandle(T* apPointer, const BSUntypedPointerHandle21_5& ahHandle) : pPointer(apPointer)
	{
		hHandle.iBits = ahHandle.iBits;
	}
};

template <class T>
struct ActorSmartPtr
{
	NiPointer<T> spPointer;
	T* pPointer;
	ActorSmartPtr(const ActorPtrOrHandle<T>& ar)
	{
		if (ar.hHandle.iBits != 0)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(ar.hHandle, spPointer);
			pPointer = spPointer;
		}
		else
		{
			pPointer = ar.pPointer;
		}
	}
	operator T*() const { return pPointer; }
};

class BGSWorldLocation
{
public:
	NiPoint3 Point;
	TESWorldSpace* pSpace;
};

class CombatObject : public NiRefObject
{
public:
	unsigned int DecRef() { return _InterlockedDecrement((long*)&m_uiRefCount); }
	void CallDeleteThis() { DeleteThis(); }
	virtual int GetObjectType() const;
	virtual void SaveGame(void*) const;
	virtual void LoadGame(void*);
	virtual void Update();
	virtual void Queue();
};

class CombatArea : public CombatObject
{
public:
	virtual void Unk38();
	virtual void Unk40();
	virtual BGSWorldLocation GetWorldLocation() const;   // slot 9
};

extern float DAT_145ac7a08;   // the AI timer clock
extern float DAT_14371cfe8;   // path retry interval
extern float DAT_142d79a04;   // default goal radius

inline void StartAITimer(AITimer& arTimer, float afDuration)
{
	arTimer.fStartTime = DAT_145ac7a08;
	arTimer.fTargetTime = afDuration;
}

class CombatPath : public CombatObject
{
public:
	virtual void Start();   // slot 7

	AITimer& QRetryTimer() { return RetryTimer; }

	uint64_t unk10;
	uint64_t unk18;
	AITimer RetryTimer;     // 0x20
};

class CombatController
{
public:
	uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
	uint64_t unk40, unk48, unk50, unk58, unk60;
	ActorHandle hAttacker;            // 0x68
	uint32_t unk6c;
	uint64_t unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8;
	uint64_t unkb0, unkb8, unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0;
	NiPointer<CombatArea> spCombatArea; // 0xf8
	uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
	uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170;
	Actor* pCachedAttacker;           // 0x178

	const ActorHandle& QAttackerHandle() const { return hAttacker; }
	const NiPointer<CombatArea>& QCombatArea() const { return spCombatArea; }
	Actor* QCachedAttacker() const { return pCachedAttacker; }

	ActorPtrOrHandle<Actor> GetAttacker() const
	{
		ActorHandle h(QAttackerHandle());
		Actor* pAttacker = QCachedAttacker();
		return ActorPtrOrHandle<Actor>(pAttacker, pAttacker ? DAT_1438cce04 : static_cast<const BSUntypedPointerHandle21_5&>(h));
	}
};

struct CombatBehaviorController
{
	uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
	uint64_t unk40, unk48, unk50, unk58, unk60;
	CombatController* pCombatController;   // 0x68

	CombatController* QCombatController() const { return pCombatController; }
};

class CombatBehaviorThread
{
public:
	void SetFailed(bool abFailed);
	void Ascend();

	CombatBehaviorController* QController() const { return pController; }

	uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
	uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
	uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
	uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
	uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
	uint64_t unk140, unk148, unk150;
	CombatBehaviorController* pController;   // 0x158
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

class BSPathingLocation
{
public:
	~BSPathingLocation();
	bool ResolveNavMeshInfo();
	NiPoint3 Location;                // 00
	const void* pNavMesh;             // 10 BSNavmeshInfo
	const void* pNavMeshes;           // 18
	void* pCell;                      // 20 BSTSmartPointer<BSPathingCell>
	uint16_t usTriangle;              // 28
	uint8_t uiFlags;                  // 2a
	uint8_t uiClientData;             // 2b
};

class Pathing
{
public:
	BSPathingLocation MakePathingLocation(const Actor* apActor);
	BSPathingLocation MakePathingLocation(const BGSWorldLocation& arLocation);
	bool CheckLocationsConnected(BSPathingLocation& arStart, BSPathingLocation& arEnd) const;
};

extern Pathing* DAT_1458cd038;

template <class T>
struct FlagHolder
{
	FlagHolder& operator=(T a) { Value = a; return *this; }
	T Value;
};

template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT(T aFlags) { Flags = aFlags; }
	FlagHolder<T> Flags;
};

struct BSFastNavmeshTriHandle
{
	BSFastNavmeshTriHandle() {}
	BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& a) : pNavmesh(a.pNavmesh), usTriangle(a.usTriangle) {}
	BSNavmesh* pNavmesh;
	uint16_t usTriangle;
};

struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle
{
	BSFastNavmeshTriLocation() {}
	NiPoint3 Location;
};

class CombatPathingRequest;

class CombatPathingGoalPolicy
{
public:
	CombatPathingGoalPolicy() {}
	CombatPathingGoalPolicy(const CombatPathingGoalPolicy&) : pRequest(0) {}
	CombatPathingRequest* pRequest;
};

class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy
{
public:
	BSFastNavmeshTriLocation kGoal;
};

template <class T>
struct AreaPtrPolicy
{
	static T* Acquire(T* apPtr) { if (apPtr) apPtr->IncRefCount(); return apPtr; }
	static void Release(T*& apPtr) { if (apPtr && apPtr->DecRef() == 0) apPtr->CallDeleteThis(); }
};

template <class T>
class AreaPtr
{
public:
	AreaPtr(T* apPtr = 0) : pPtr(apPtr) { if (apPtr) apPtr->IncRefCount(); }
	AreaPtr(const AreaPtr& ar) { pPtr = AreaPtrPolicy<T>::Acquire(ar.pPtr); }
	~AreaPtr() { AreaPtrPolicy<T>::Release(pPtr); }
	T* pPtr;
};

class CombatPathingGoalPolicyReturnToCombatArea : public CombatPathingGoalPolicyLocation
{
public:
	CombatPathingGoalPolicyReturnToCombatArea(CombatArea* apCombatArea) : spCombatArea(apCombatArea) {}
	CombatPathingGoalPolicyReturnToCombatArea(const CombatPathingGoalPolicyReturnToCombatArea& a)
		: CombatPathingGoalPolicyLocation(a), spCombatArea(a.spCombatArea)
	{
		GoalLocation.x = a.GoalLocation.x;
		GoalLocation.y = a.GoalLocation.y;
		GoalLocation.z = a.GoalLocation.z;
	}
	AreaPtr<CombatArea> spCombatArea;
	NiPoint3 GoalLocation;
};

class CombatPathingSearchPolicy
{
public:
	CombatPathingSearchPolicy() : pRequest(0) {}
	CombatPathingRequest* pRequest;
};

class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy
{
public:
	CombatPathingSearchPolicyStandard() : pRequest(0)
	{
		bBackwardSearch = false;
		bLargeActor = false;
		bCanWalk = true;
		bCanSwim = false;
		bCanFloat = false;
	}
	CombatPathingRequest* pRequest;
	bool bBackwardSearch;
	bool bLargeActor;
	bool bCanWalk;
	bool bCanSwim;
	bool bCanFloat;
};

class CombatPathingRequest
{
public:
	virtual void DeleteThis(unsigned int auiFlags);
	unsigned int DecRef() { return _InterlockedDecrement((long*)&uiRefCount); }
	uint32_t uiRefCount;
};

template <>
struct BSTSmartPointerIntrusiveRefCount<CombatPathingRequest>
{
	static void Release(CombatPathingRequest*& apPtr)
	{
		if (apPtr && apPtr->DecRef() == 0)
			apPtr->DeleteThis(1);
	}
};

template <>
class BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount>
{
public:
	BSTSmartPointer() : pPtr(0) {}
	~BSTSmartPointer() { BSTSmartPointerIntrusiveRefCount<CombatPathingRequest>::Release(pPtr); }
	CombatPathingRequest* pPtr;
};

class CombatPathRequest
{
public:
	void CreateRequest(Actor* apActor) const;
	BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
};

template <class G, class S>
class CombatPathRequestGeneric : public CombatPathRequest, public G, public S
{
public:
	CombatPathRequestGeneric(const G& arGoal, const S& arSearch) : G(arGoal), S(arSearch) {}
};

class CombatPathDestinationLocation
{
public:
	CombatPathDestinationLocation(const BGSWorldLocation& arLocation, float afRadius) : fRadius(afRadius)
	{
		Destination = arLocation;
	}
	BGSWorldLocation Destination;
	float fRadius;
};

class CombatPathUtilities
{
public:
	template <class R, class D>
	static CombatPath* CreatePath(Actor* apActor, R aRequest, const D& arDestination, CombatFlagsT<__int64> aFlags)
	{
		return CreateCombatPath<R, D>(apActor, aRequest, arDestination, aFlags);
	}
	static CombatPath* CreatePath(Actor* apActor, const BGSWorldLocation& arLocation, float afDistance, CombatFlagsT<__int64> aFlags);
protected:
	// @f4-second-body 0x1411713b0
	// Template instantiated in CombatBehaviorMisc.obj; visible in this translation unit so the compiler
	// knows arDestination does not escape while arRequest is passed to request creation.
	template <class R, class D>
	static CombatPath* CreateCombatPath(Actor* apActor, const R& arRequest, const D& arDestination, CombatFlagsT<__int64> aFlags)
	{
		arRequest.CreateRequest(apActor);
		BGSWorldLocation loc = arDestination.Destination;
		CombatPath* pPath = CreatePath(apActor, loc, arDestination.fRadius, aFlags);
		for (int i = 0; i < 4; ++i)
		{
			if (pPath)
			{
				pPath->Update();
				pPath->Queue();
				if (arRequest.spRequest.pPtr)
					pPath->Start();
				if (arDestination.fRadius > 0.0f)
					pPath->Update();
				if (aFlags.Flags.Value & (1LL << i))
					pPath->Queue();
				pPath->Start();
			}
		}
		return pPath;
	}
};

typedef CombatPathRequestGeneric<CombatPathingGoalPolicyReturnToCombatArea, CombatPathingSearchPolicyStandard> ReturnToCombatAreaRequest;

bool FUN_1403f4d70(TESObjectREFR* apRef);   // TESObjectREFR::IsCellAttached

class CombatBehaviorReturnToCombatArea
{
public:
	void Enter();

	NiPointer<CombatPath> spPath;
	NiPointer<CombatArea> spCombatArea;
};

static_assert(sizeof(CombatBehaviorReturnToCombatArea) == 16, "behavior size");
static_assert(offsetof(CombatBehaviorReturnToCombatArea, spCombatArea) == 8, "area");
static_assert(sizeof(BSHandleEntry) == 16, "entry stride");
static_assert(offsetof(CombatPath, RetryTimer) == 0x20, "retry timer offset");
static_assert(offsetof(CombatController, hAttacker) == 0x68, "attacker handle offset");
static_assert(offsetof(CombatController, spCombatArea) == 0xf8, "combat area offset");
static_assert(offsetof(CombatController, pCachedAttacker) == 0x178, "cached attacker offset");
static_assert(offsetof(CombatBehaviorController, pCombatController) == 0x68, "combat controller offset");
static_assert(offsetof(CombatBehaviorThread, pController) == 0x158, "controller offset");

// src: PC_PDB_2019 0x14116eb40
void CombatBehaviorReturnToCombatArea::Enter()
{
	spCombatArea = DAT_146a8c8f0->QController()->QCombatController()->QCombatArea();
	if (spCombatArea)
	{
		ActorSmartPtr<Actor> spattacker(DAT_146a8c8f0->QController()->QCombatController()->GetAttacker());
		BSPathingLocation attackerPathingLocation = DAT_1458cd038->MakePathingLocation(spattacker.pPointer);
		Pathing* pPathing = DAT_1458cd038;
		BSPathingLocation combatAreaPathingLocation = pPathing->MakePathingLocation(spCombatArea->GetWorldLocation());
		spPath = (FUN_1403f4d70(spattacker.pPointer)
				&& (!attackerPathingLocation.ResolveNavMeshInfo() || !combatAreaPathingLocation.ResolveNavMeshInfo()
					|| DAT_1458cd038->CheckLocationsConnected(attackerPathingLocation, combatAreaPathingLocation)))
			? CombatPathUtilities::CreatePath(spattacker.pPointer,
				ReturnToCombatAreaRequest(CombatPathingGoalPolicyReturnToCombatArea(spCombatArea), CombatPathingSearchPolicyStandard()),
				CombatPathDestinationLocation(spCombatArea->GetWorldLocation(), DAT_142d79a04), CombatFlagsT<__int64>(5))
			: CombatPathUtilities::CreatePath(spattacker.pPointer, spCombatArea->GetWorldLocation(), DAT_142d79a04, CombatFlagsT<__int64>(5));
		StartAITimer(spPath->QRetryTimer(), DAT_14371cfe8);
		spPath->Start();
	}
	if (!spPath)
	{
		CombatBehaviorThread* pThread = DAT_146a8c8f0;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace f4m_14116eb40
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
