// src/f4staging/f4blk_1411c0000_0_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include <intrin.h>

// @f4 0x1411c0540
namespace f4m_1411c0540 {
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

enum ACTOR_STANCE
{
	ACTOR_STANCE_4 = 4,
	ACTOR_STANCE_5 = 5
};

class ActorStance
{
public:
	ActorStance(ACTOR_STANCE aeStance, bool abFlag, bool abMirrored) : ucStance((uint8_t)aeStance), bFlag(abFlag), bMirrored(abMirrored) {}

	uint8_t ucStance;
	bool bFlag;
	bool bMirrored;
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
public:
	float GetStanceHeight(const ActorStance& arStance) const;

	uint8_t pad30[0x134 - 0x30];
	uint32_t uiPad134 : 11;
	uint32_t uiSitSleepState : 3;
	uint32_t uiPad134b : 18;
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

class CombatCoverEdge
{
public:
	uint8_t pad00[0x10];
};

class CombatCoverLocation : public RefCounted
{
public:
	void UnreserveCoverLocation();
	bool QFlag6e(uint32_t n) const { return ((uint32_t)sFlags6e >> n) & 1; }

	CombatCoverEdge kEdge;
	uint8_t pad20[0x6e - 0x20];
	int16_t sFlags6e;
	uint8_t pad70[0xb0 - 0x70];
	float fHeight;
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

	struct Value
	{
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

class CombatPath : public CombatObject
{
public:
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void Update();
	virtual void vf06();
	virtual void vf07();

	void AddPathController(CombatPathController* apController);
	bool IsDoneState() const { return eState == 5 || eState == 6; }
	bool IsDone() const { return eState == 5 || eState == 6; }
	bool IsFailed() const { return eState == 6; }

	uint32_t unk10;
	uint32_t eState;
	uint32_t eLastState;
};


class CombatCoverUtilities
{
public:
	static void GetConnectedCoverHeight(const CombatCoverEdge& arEdge, float afHeight, const CombatCoverEdge& arConnectedEdge, float afConnectedHeight, unsigned int auiDirection, unsigned char& arucMaxHeight, unsigned char& arucMinHeight);
};

class BSNavmeshCoverEdge
{
public:
	static unsigned char GetCoverHeight(float afHeight, bool abFlag1, bool abFlag2);
};

class AITimeStamp
{
public:
	AITimeStamp() { kValue.f = -3.402823466e+38F; }
	struct { float f; } kValue;
};

class CombatBehaviorContextCover
{
public:
	void ChangeCoverStance(ACTOR_STANCE aeStance, bool abMirrored);
	void StopAttackFromCover();
	bool CheckCoverLocation(const CombatCoverLocation* apLocation) const;

	NiPointer<CombatCoverLocation> spCoverLocation;
	uint8_t pad08[0x18 - 0x08];
	AITimeStamp kStamp18;
};

class CombatBehaviorAccessors
{
public:
	static void Fail();
};

class AITimer2
{
public:
	bool IsExpired() const { return DAT_145ac7a08 - fStart >= fEnd; }
	void Start(float afTime) { fStart = DAT_145ac7a08; fEnd = afTime; }

	float fStart;
	float fEnd;
};

extern const float DAT_142c4b1f4;
extern const float DAT_143720f00;
extern const float DAT_143720ee8;
extern const float DAT_143720f30;
extern const float DAT_1437207b0;
extern const float DAT_1437207c8;

class CombatBehaviorChangeCoverPosition
{
public:
	void Update();
	CombatBehaviorContextCover* FUN_1411d2130();   // the context of this behaviour's thread frame (folded, unbound)

	NiPointer<CombatPath> spPath;
	NiPointer<CombatCoverLocation> spCoverLocation;
	unsigned int uiConnectedCoverDirection;
	AITimer2 CheckCoverLocationTimer;
};

// src: PC_PDB_2019 0x1411c0540
void CombatBehaviorChangeCoverPosition::Update()
{
	spPath->Update();
	if (spPath->eState == 8)
	{
		ActorSmartPtr<Actor> spattacker(DAT_146a8c8f0->pTree->pController->GetAttacker());
		CombatBehaviorContextCover* pContext = DAT_146a8c8f0->GetCurrentObject().Get<CombatBehaviorContextCover>();
		if (spattacker.pPointer->uiSitSleepState == 5)
		{
			unsigned char ucmaxHeight = 0;
			unsigned char ucminHeight = 0;
			CombatBehaviorContextCover* pCurrent = DAT_146a8c8f0->kCurrentObject.Get<CombatBehaviorContextCover>();
			CombatCoverUtilities::GetConnectedCoverHeight(pCurrent->spCoverLocation->kEdge, pCurrent->spCoverLocation->fHeight, spCoverLocation->kEdge, spCoverLocation->fHeight, uiConnectedCoverDirection, ucmaxHeight, ucminHeight);
			if (ucmaxHeight < BSNavmeshCoverEdge::GetCoverHeight(spattacker.pPointer->GetStanceHeight(ActorStance(ACTOR_STANCE_5, false, false)), true, false))
				pContext->ChangeCoverStance(ACTOR_STANCE_4, uiConnectedCoverDirection == 0);
		}
		pContext->StopAttackFromCover();
		spPath->AddPathController(new CombatEnterCoverPathController(spCoverLocation, spCoverLocation->QFlag6e(2) ? DAT_143720f00 : DAT_143720ee8, DAT_143720f30, -3.402823466e+38F, -3.402823466e+38F));
		if (pContext->spCoverLocation)
		{
			pContext->spCoverLocation->UnreserveCoverLocation();
			pContext->spCoverLocation = 0;
		}
		pContext->kStamp18 = AITimeStamp();
		spPath->vf07();
		CheckCoverLocationTimer.Start(DAT_1437207b0);
	}
	else if (spPath->IsDoneState())
	{
		CombatBehaviorThread* pThread = DAT_146a8c8f0;
		pThread->SetFailed(spPath->IsFailed());
		pThread->Ascend();
	}
	else if (!(DAT_142c4b1f4 >= CheckCoverLocationTimer.fEnd) && CheckCoverLocationTimer.IsExpired())
	{
		CombatBehaviorContextCover* pCover = FUN_1411d2130();
		if (!pCover->CheckCoverLocation(spCoverLocation))
			CombatBehaviorAccessors::Fail();
		CheckCoverLocationTimer.Start(DAT_1437207c8);
	}
}
}   // namespace f4m_1411c0540
