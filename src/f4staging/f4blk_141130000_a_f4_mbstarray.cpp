// src/f4staging/f4blk_141130000_a_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSScrapArray.h"

// @f4 0x14113ac90
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_14113ac90 {
#define BSTARRAY_SPECIAL_MEMBERS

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

class BGSWorldLocation
{
public:
	NiPoint3 kLocation;
	void* pWorldSpace;
};

class TESObjectREFR : public TESForm
{
public:
	BGSWorldLocation GetWorldLocation() const;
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
	bool FUN_140d719e0() const;   // a flag of the actor's race/process data (unbound in the map)
	float GetRadius() const;
};

template <class T>
class NiPointer
{
public:
	NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
	~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
	__forceinline NiPointer& operator=(T* apObject)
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

	ActorPtrOrHandle<Actor> GetTarget() const
	{
		BSPointerHandle<Actor> h(hTarget);
		return ActorPtrOrHandle<Actor>(pCachedTarget, pCachedTarget ? DAT_1438cce04 : h.hUntyped);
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
	CombatController* GetCombatController() const { return pTree->pController; }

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

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

extern float DAT_145ac7a08;

class AITimer
{
public:
	bool IsExpired() const { return DAT_145ac7a08 - fStart >= fEnd; }

	float fStart;
	float fEnd;
};

class CombatObject : public RefCounted
{
public:
	__forceinline void* operator new(size_t auiSize) { return GetMemoryManager().Allocate(auiSize, 0, false); }
};

class CombatCoverLocation : public RefCounted
{
};

class CombatCoverSearch : public RefCounted
{
};

class CombatCoverSearchResult : public RefCounted
{
public:
	bool GetResult(NiPointer<CombatCoverLocation>& arspLocation);
};

class CombatPathController : public CombatObject
{
};

class CombatEnterCoverPathController : public CombatPathController
{
public:
	CombatEnterCoverPathController(CombatCoverLocation* apLocation, float af1, float af2, float af3, float af4);

	uint8_t pad10[0x40 - 0x10];
};

template <class T>
class CombatFlagsT
{
public:
	CombatFlagsT() { kFlags = 0; }
	CombatFlagsT(T aValue) : kFlags(aValue) {}

	struct Value
	{
		Value() {}
		Value(T aValue) : iValue(aValue) {}
		Value& operator=(T aValue) { iValue = aValue; return *this; }
		T iValue;
	};
	Value kFlags;
};

class CombatAimController : public CombatObject
{
public:
	enum PRIORITY
	{
		PRIORITY_5 = 5
	};

	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual void vf09();
	virtual void vf10();
	virtual void vf11();
	virtual void vf12();
	virtual void vf13();

	bool QFlag(uint32_t n) const { return (uiFlags >> n) & 1; }
	bool IsNotFlag1() const { return !((uiFlags >> 1) & 1); }

	uint8_t pad10[0x34 - 0x10];
	uint32_t uiFlags;
	AITimer Timer;
};

class CombatDisableAimController : public CombatAimController
{
public:
	CombatDisableAimController(CombatController* apController, PRIORITY aePriority, CombatFlagsT<int> aFlags);

};

class CombatPathingRequestStandIn
{
public:
	void SetFlag2(bool abSet) { if (abSet) ucFlagsDC |= 2; else ucFlagsDC &= ~2; }

	uint8_t pad00[0xba];
	uint16_t usFlagsBA;
	uint8_t padbc[0xdc - 0xbc];
	uint8_t ucFlagsDC;
};

class CombatPath : public CombatObject
{
public:
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void Update();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual void vf09();
	virtual void vf0a();
	virtual void vf0b();
	virtual void vf0c();
	virtual void vf0d();
	virtual void vf0e();
	virtual void vf0f();
	virtual void vf10();
	virtual CombatPathingRequestStandIn* GetRequest();   // slot 17 (+0x88)

	enum SPEED
	{
		SPEED_5 = 5
	};
	static float CalculateSpeed(Actor* apActor, SPEED aeSpeed);
	void AddPathController(CombatPathController* apController);
	bool IsDone() const { return eState == 5 || eState == 6; }
	bool IsFailed() const { return eState == 6; }

	uint32_t unk10;
	uint32_t eState;
	uint32_t eLastState;
};

class CombatBehaviorFleeBase
{
public:
	NiPointer<CombatPath> spPath;
	NiPointer<CombatDisableAimController> spAimController;
};

class BSReadWriteLock
{
public:
	void LockForRead();
	void UnlockRead();

	uint32_t uiThreadID;
	volatile uint32_t uiLockCount;
};

class BSAutoReadLock
{
public:
	BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
	~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

	BSReadWriteLock* pLock;
};

template <class K, class V, class S>
struct BSTScatterTableEntry
{
	K key;
	V value;
	BSTScatterTableEntry* pNext;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class K>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class E, unsigned int N>
struct BSTScatterTableHeapAllocator
{
};

template <class K, class V, class S, class H, class A>
struct BSTScatterTableTraits
{
};

template <class TRAITS>
class BSTScatterTableBase
{
public:
	// ForEachImpl<VisitReferenceHandle_141141eb0> (0x141141eb0); the map's decorated name for it is malformed
	// (two '@' short, no compiler can emit it), so the call binds by its address placeholder.
	void FUN_141141eb0(const struct VisitReferenceHandle_141141eb0& arFunctor) const;

	uint8_t pad00[0x30];
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
typedef BSTScatterTableBase<BSTScatterTableTraits<uint32_t, ObjectRefHandle, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<uint32_t>,
	BSTScatterTableHeapAllocator<BSTScatterTableEntry<uint32_t, ObjectRefHandle, BSTScatterTableDefaultKVStorage>, 8> > > ReferenceHandleTable;

// The singleton at DAT_1459d64c8 holds a read-write lock and a table of reference handles at +0xe0 (stand-in layout).
class ReferenceHandleRegistry
{
public:
	struct LockedTable
	{
		BSReadWriteLock kLock;
		uint8_t pad08[0x10 - 0x08];
		ReferenceHandleTable kTable;
	};

	uint8_t pad00[0xe0];
	LockedTable kReferences;
};

extern ReferenceHandleRegistry* DAT_1459d64c8;

template <class T1, class T2>
struct BSTTuple
{
	T1 first;
	T2 second;
};

class BSScrapArrayAllocatorInit : public BSScrapArrayAllocator
{
public:
	BSScrapArrayAllocatorInit()
	{
		heap = 0;
		data = 0;
		capacity = 0;
	}
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	BSTArray() {}
	~BSTArray()
	{
		if (this->data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocatorInit>
{
};

class CombatBehaviorContextFlee
{
public:
	static void AddFleeAvoidNodes(CombatPath* apPath, float afCost);
};

class CombatPathUtilities
{
public:
	static CombatPath* CreatePath(Actor* apActor, const BSScrapArray<BSTTuple<BGSWorldLocation, float> >& arLocations, CombatFlagsT<__int64> aFlags);
};

class CombatPathSpeed
{
};

// The reference visitor's captures (stand-in for the game's lambda).
struct FleeToAllyVisitor
{
	ActorSmartPtr<Actor>* pAttacker;
	ActorSmartPtr<Actor>* pTarget;
	BGSWorldLocation* pAttackerLocation;
	BGSWorldLocation* pTargetLocation;
	float* pRadius;
	float* pSpeed;
	BSScrapArray<BSTTuple<BGSWorldLocation, float> >* pLocations;
};

struct VisitReferenceHandle_141141eb0
{
	const FleeToAllyVisitor* pVisitor;
};

extern const float DAT_142c48d68;

class CombatBehaviorFleeToAlly : public CombatBehaviorFleeBase
{
public:
	void Enter();
};

// src: PC_PDB_2019 0x14113ac90
void CombatBehaviorFleeToAlly::Enter()
{
	ActorSmartPtr<Actor> spattacker(DAT_146a8c8f0->pTree->pController->GetAttacker());
	ActorSmartPtr<Actor> sptarget(DAT_146a8c8f0->pTree->pController->GetTarget());
	if (sptarget.pPointer)
	{
		BGSWorldLocation attackerLocation = spattacker.pPointer->GetWorldLocation();
		BGSWorldLocation targetLocation = sptarget.pPointer->GetWorldLocation();
		float fSpeed = CombatPath::CalculateSpeed(spattacker.pPointer, CombatPath::SPEED_5);
		BSScrapArray<BSTTuple<BGSWorldLocation, float> > allyLocations;
		float fRadius = spattacker.pPointer->GetRadius();
		FleeToAllyVisitor kVisitor = { &spattacker, &sptarget, &attackerLocation, &targetLocation, &fRadius, &fSpeed, &allyLocations };
		{
			ReferenceHandleRegistry::LockedTable& kReferences = DAT_1459d64c8->kReferences;
			BSAutoReadLock kLock(&kReferences.kLock);
			VisitReferenceHandle_141141eb0 kVisit = { &kVisitor };
			kReferences.kTable.FUN_141141eb0(kVisit);
		}
		if (allyLocations.size)
		{
			spPath = CombatPathUtilities::CreatePath(spattacker.pPointer, allyLocations, CombatFlagsT<__int64>(7));
			spPath->GetRequest()->SetFlag2(spattacker.pPointer->FUN_140d719e0());
			CombatBehaviorContextFlee::AddFleeAvoidNodes(spPath, DAT_142c48d68);
			spPath->vf07();
			spAimController = new CombatDisableAimController(DAT_146a8c8f0->GetCombatController(), CombatAimController::PRIORITY_5, CombatFlagsT<int>());
			if (spAimController->Timer.IsExpired() && spAimController->IsNotFlag1())
				spAimController->vf13();
		}
	}
	if (!spPath)
	{
		CombatBehaviorThread* pThread = DAT_146a8c8f0;
		pThread->SetFailed(true);
		pThread->Ascend();
	}
}
}   // namespace f4m_14113ac90
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
