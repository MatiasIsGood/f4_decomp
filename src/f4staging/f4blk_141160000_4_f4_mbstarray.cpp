// src/f4staging/f4blk_141160000_4_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x1411649e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1411649e0 {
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
	uint8_t pad08[0x1a - 0x8];
	uint8_t ucFormType;
	uint8_t pad1b[0x20 - 0x1b];
};

class TBO_InstanceData
{
public:
	virtual void Release(uint32_t auiFlags);   // slot 0, called when the count drops to zero
	uint32_t uiRefCount;
};

class BGSObjectInstance
{
public:
	BGSObjectInstance(TESForm* apObject, TBO_InstanceData* apInstanceData);
	BGSObjectInstance(const BGSObjectInstance& a);
	~BGSObjectInstance()
	{
		TBO_InstanceData* p = pInstanceData;
		if (p && !_InterlockedDecrement((long*)&p->uiRefCount))
			p->Release(1);
	}
	BGSObjectInstance& operator=(const BGSObjectInstance& a);

	TESForm* pObject;
	TBO_InstanceData* pInstanceData;
};

class TESObjectWEAP;

template <class T>
class BGSObjectInstanceT : public BGSObjectInstance
{
public:
	BGSObjectInstanceT(const BGSObjectInstance& a) : BGSObjectInstance(a) {}
	BGSObjectInstanceT(TESForm* apObject, TBO_InstanceData* apData) : BGSObjectInstance(apObject, apData) {}
};

class BGSEquipSlot;

class BGSEquipIndex
{
public:
	BGSEquipIndex() : uiIndex((uint32_t)-1) {}
	BGSEquipIndex& operator=(const BGSEquipIndex& a) { uiIndex = a.uiIndex; return *this; }
	uint32_t uiIndex;
};

class TESObjectREFR : public TESForm
{
public:
	BGSEquipIndex GetEquipIndex(const BGSEquipSlot* apSlot) const;
};


enum ATTACK_STATE_ENUM
{
	ATTACK_STATE_2 = 2
};

class Actor : public TESObjectREFR, public BSHandleRefObject
{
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


class CombatAimController : public CombatObject
{
public:
	enum PRIORITY
	{
		PRIORITY_3 = 3
	};

	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual void vf06();
	virtual void vf07();
	virtual void vf08();
	virtual void vf09();
	virtual void vf0a();
	virtual void vf0b();
	virtual void vf0c();
	virtual void vf0d();   // +0x68

	bool IsNotFlag1() const { return !((uiFlags >> 1) & 1); }

	uint8_t pad10[0x34 - 0x10];
	uint32_t uiFlags;
	AITimer Timer;
};

class CombatMeleeAimController : public CombatAimController
{
public:
	CombatMeleeAimController(CombatController* apController, PRIORITY aePriority, float afMin, float afMax);
	uint8_t pad40[0x50 - 0x40];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

class BGSAttackData;

class CombatAttackData
{
public:
	BGSAttackData* pAttackData;
	NiPoint3 AttackVector;
	NiPoint3 AttackTranslation;
	float fAttackDistance;
	float fAttackTime;
	AITimer RecoveryTimer;
};


class SubgraphIdentifier
{
public:
	SubgraphIdentifier() { FUN_1414a5bd0(); }
	void FUN_1414a5bd0();   // SubgraphIdentifier's constructor body (unbound in the map)
	uint64_t uiValue;
};

class CombatFormObject
{
public:
	virtual ~CombatFormObject();
	virtual void vf01();
	virtual void vf02();
	virtual void vf03();
	virtual void vf04();
	virtual void vf05();
	virtual float GetReach() const;   // +0x30
	uint8_t pad08[0x10 - 0x8];
};

class CombatInventoryItem : public CombatFormObject
{
public:
	BGSObjectInstance GetItem() const { return Item; }

	BGSObjectInstance Item;
	float fScore;
	uint32_t Flags;
	const BGSEquipSlot* pSlot;
};

class CombatBehaviorContextBase
{
};

template <class T, class B>
class CombatBehaviorStaticBlackboardBase : public B
{
};

template <class B>
class CombatStaticBlackboard : public B
{
public:
	CombatStaticBlackboard();
};

template <class T>
class CombatBehaviorContext : public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T, CombatBehaviorContextBase> >
{
};

class CombatUtilities
{
public:
	static float GetWeaponReach(Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon);
};

class CombatFormulas
{
public:
	static float CalcWeaponAnimationSpeed(const Actor* apActor, const BGSObjectInstanceT<TESObjectWEAP>& arWeapon, BGSEquipIndex aEquipIndex);
};

extern const float DAT_143726d80;
extern const float DAT_142c48d60;
extern const float DAT_14371d630;
extern const float DAT_14371d648;

class CombatBehaviorContextMelee : public CombatBehaviorContext<CombatBehaviorContextMelee>
{
public:
	enum ATTACK_TYPE
	{
		ATTACK_TYPE_1 = 1
	};

	CombatBehaviorContextMelee(const CombatInventoryItem* apEquippedItem, ATTACK_TYPE aeType);

	BSTArray<CombatAttackData> AttackDataArray;
	BSTArray<CombatAttackData> ChargeAttackDataArray;
	ATTACK_TYPE eType;
	float fReach;
	float fMinAttackDistance;
	float fMaxAttackDistance;
	float fSpeedMult;
	SubgraphIdentifier CurrentEquipmentSet;
	BGSObjectInstance Item;
	BGSEquipIndex EquipIndex;
	NiPointer<CombatMeleeAimController> spAimController;
};

// src: PC_PDB_2019 0x1411649e0
CombatBehaviorContextMelee::CombatBehaviorContextMelee(const CombatInventoryItem* apEquippedItem, ATTACK_TYPE aeType)
	: eType(aeType), fReach(-1.0f), fMinAttackDistance(-3.402823466e+38F), fMaxAttackDistance(-3.402823466e+38F), fSpeedMult(1.0f), Item(0, 0), spAimController(0)
{
	ActorSmartPtr<Actor> spattacker(DAT_146a8c8f0->pTree->pController->GetAttacker());
	EquipIndex = spattacker.pPointer->GetEquipIndex(apEquippedItem->pSlot);
	BGSObjectInstance& rItem = Item;
	rItem = apEquippedItem->GetItem();
	BGSObjectInstanceT<TESObjectWEAP> weapon(rItem.pObject->ucFormType == 0x2b ? BGSObjectInstanceT<TESObjectWEAP>(rItem.pObject, rItem.pInstanceData) : BGSObjectInstanceT<TESObjectWEAP>(0, 0));
	if (eType == ATTACK_TYPE_1)
		fReach = DAT_143726d80;
	else if (weapon.pObject && (uint8_t)(((uint8_t*)weapon.pObject)[0x2cf] - 7) <= 2)
		fReach = CombatUtilities::GetWeaponReach(spattacker.pPointer, weapon);
	else
		fReach = apEquippedItem->GetReach();
	float fSpeed;
	fSpeedMult = (eType != ATTACK_TYPE_1 && (fSpeed = CombatFormulas::CalcWeaponAnimationSpeed(spattacker.pPointer, weapon, EquipIndex)) > 0.0f) ? DAT_142c48d60 / fSpeed : DAT_142c48d60;
	if (eType != ATTACK_TYPE_1)
	{
		spAimController = new CombatMeleeAimController(DAT_146a8c8f0->GetCombatController(), CombatAimController::PRIORITY_3, fReach + DAT_14371d630, fReach + DAT_14371d648);
		if (spAimController->Timer.IsExpired() && spAimController->IsNotFlag1())
			spAimController->vf0d();
	}
}
}   // namespace f4m_1411649e0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
