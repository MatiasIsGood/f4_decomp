// src/f4staging/f4blk_1411c0000_1_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>

// @f4 0x1411c1780
namespace f4m_1411c1780 {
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

enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_15 = 15
};

class BGSEquipIndex
{
public:
	uint32_t uiIndex;
};

class Actor : public TESForm, public BSHandleRefObject
{
public:
	bool IsAttacking(BGSEquipIndex aEquipIndex) const;

	uint8_t pad30[0x134 - 0x30];
	uint32_t uiPad134 : 14;
	uint32_t uiLifeState : 4;
	uint32_t uiPad134b : 14;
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

class CombatState;

struct CombatController
{
	uint8_t pad00[0x48];
	CombatState* pState;
	uint8_t pad50[0x68 - 0x50];
	BSPointerHandle<Actor> hAttacker;
	uint8_t pad6c[0x178 - 0x6c];
	Actor* pCachedAttacker;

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
};

struct CombatBehaviorStackObjectPtr
{
	CombatBehaviorStack* pStack;
	uint32_t uiIndex;

	template <class T> T* Get() const { return pStack->GetData<T>(uiIndex); }
};

class CombatBehaviorThread
{
public:
	bool GetInitialUpdate() const;
	void Ascend();
	CombatBehaviorStackObjectPtr GetCurrentObject() const { return kCurrentObject; }

	uint8_t pad00[0x128];
	CombatBehaviorStackObjectPtr kCurrentObject;
	uint8_t pad138[0x20];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;

extern float DAT_145ac7a08;
extern const float DAT_142c4b1f4;
extern const float DAT_143720c90;
extern const BGSEquipIndex DAT_1436e000c;

class AITimeStamp
{
public:
	float GetElapsedTime() const { return DAT_145ac7a08 - fTime; }
	float fTime;
};

class CombatState
{
public:
	AITimeStamp GetLastStamp() const { return kStamp58; }
	uint8_t pad00[0x58];
	AITimeStamp kStamp58;
};

class AITimer
{
public:
	float GetElapsedTime() const { return DAT_145ac7a08 - fStart; }
	bool IsExpired() const { return GetElapsedTime() >= fDuration; }
	void SetEndTime(float afTime) { fDuration = afTime - fStart; }
	void Start(float afDuration) { fStart = DAT_145ac7a08; fDuration = afDuration; }

	float fStart;
	float fDuration;
};

class CombatAIFormulas
{
public:
	static float CalcCoverBlindFireTime();
};

struct CombatBlindFireData
{
	uint64_t unk00;
	uint32_t uiCount;
	uint8_t pad0c[0x1c - 0xc];
	uint32_t uiA;
	uint32_t uiB;
};

class CombatBehaviorContextCover
{
public:
	uint64_t unk00;
	CombatBlindFireData* pData;
};

class CombatBehaviorBlindFireFromCover
{
public:
	void Update();

	uint32_t unk00;
	AITimer kTimer;
	AITimer kBlindFireTimer;
};

// src: PC_PDB_2019 0x1411c1780
void CombatBehaviorBlindFireFromCover::Update()
{
	if (!(DAT_142c4b1f4 >= kBlindFireTimer.fDuration))
	{
		ActorSmartPtr<Actor> spattacker(DAT_146a8c8f0->pTree->pController->GetAttacker());
		if (kBlindFireTimer.IsExpired())
		{
			CombatBehaviorContextCover* pContext = DAT_146a8c8f0->GetCurrentObject().Get<CombatBehaviorContextCover>();
			if (pContext->pData && pContext->pData->uiA && pContext->pData->uiCount >= (uint32_t)(pContext->pData->uiA != pContext->pData->uiB) + 1)
				kBlindFireTimer.SetEndTime(DAT_145ac7a08 + DAT_143720c90);
			else
				DAT_146a8c8f0->Ascend();
		}
		else if (spattacker.pPointer->uiLifeState == 4 || !spattacker.pPointer->IsAttacking(DAT_1436e000c))
		{
			DAT_146a8c8f0->Ascend();
		}
	}
	else if (kTimer.IsExpired())
	{
		DAT_146a8c8f0->Ascend();
	}
	else if (!(DAT_146a8c8f0->pTree->pController->pState->GetLastStamp().GetElapsedTime() > kTimer.GetElapsedTime()))
	{
		kBlindFireTimer.Start(CombatAIFormulas::CalcCoverBlindFireTime());
	}
}
}   // namespace f4m_1411c1780
