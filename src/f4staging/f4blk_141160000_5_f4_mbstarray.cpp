// src/f4staging/f4blk_141160000_5_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiPoint3.h"

// @f4 0x1411654d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1411654d0 {
#define BSTARRAY_SPECIAL_MEMBERS

class TESObjectREFR;
class BGSAction;

class BSFixedString
{
public:
	BSFixedString();
	~BSFixedString();
	BSFixedString& operator=(const BSFixedString& arRhs);
	bool operator==(const BSFixedString& arRhs) const { return pData == arRhs.pData; }

	const char* pData;
};

template <class T>
class NiPointer
{
public:
	operator T*() const { return m_pObject; }
	T* operator->() const { return m_pObject; }
	T* m_pObject;
};

class BGSEquipIndex
{
public:
	uint32_t uiIndex;
};

class ActionInput
{
public:
	enum ACTIONPRIORITY
	{
		ACTIONPRIORITY_2 = 2
	};

	struct Data
	{
		BGSEquipIndex kEquipIndex;
		Data(BGSEquipIndex akEquipIndex) : kEquipIndex(akEquipIndex) {}
	};

	virtual ~ActionInput();

	NiPointer<TESObjectREFR> spSource;
	NiPointer<TESObjectREFR> spTarget;
	BGSAction* pAction;
	ACTIONPRIORITY ePriority;
	Data kData;
};

struct BGSActionDataNames
{
	BSFixedString strActionName;
	BSFixedString strAnimEvent;
};

class BGSActionData : public ActionInput, public BGSActionDataNames
{
public:
	virtual ~BGSActionData();

	uint32_t uiUnk38;
	void* pUnk40;
	void* pUnk48;
	uint32_t uiUnk50;
	uint32_t uiUnk54;
	uint32_t uiUnk58;
	uint32_t uiUnk5c;
};

class TESActionData : public BGSActionData
{
public:
	virtual ~TESActionData();
};

namespace AnimationSystemUtils
{
	class UtilsClipData
	{
	public:
		~UtilsClipData();

		uint8_t pad00[0x20];
	};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	void Clear()
	{
		T* pData = (T*)this->data;
		if (pData)
		{
			uint32_t uiCount = size;
			if (uiCount)
			{
				uint64_t n = uiCount;
				do
				{
					pData->~T();
					++pData;
				} while (--n);
			}
			size = 0;
		}
	}
	T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
	const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(this->data)[auiIndex]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

class TESObjectREFR
{
};

class BGSAttackData
{
public:
	uint8_t pad00[0x10];
	BSFixedString strEventName;
};

class Actor : public TESObjectREFR
{
public:
	const NiPointer<BGSAttackData>& GetCurrentAttackData() const;
};

class CombatAnimation
{
public:
	enum ANIM
	{
		ANIM_0 = 0
	};

	enum STATE
	{
		STATE_0 = 0
	};

	CombatAnimation(Actor* apActor, ANIM aeAnim, ActionInput::Data aData);
	~CombatAnimation();

	void SetAnimEvent(const BSFixedString& arEvent)
	{
		ActionData.strActionName = arEvent;
		ClipData.Clear();
		eState = STATE_0;
	}
	bool Execute();

	TESActionData ActionData;
	BSScrapArray<AnimationSystemUtils::UtilsClipData> ClipData;
	STATE eState;
};

class CombatUtilities
{
public:
	static float CalculateDistanceSquared(const TESObjectREFR* apRef1, const TESObjectREFR* apRef2);
	static bool IsTargetWithinStrikeAngle(Actor* apAttacker, TESObjectREFR* apTarget, BGSAttackData* apAttackData, float afAngle, float* apfAngleOut, bool abFlag);
};

class AITimer
{
public:
	float fStart;
	float fEnd;
};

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

class CombatInventory
{
public:
	uint8_t pad00[0x1bc];
	float fMaxRange1bc;
};

class CombatController
{
public:
	uint8_t pad00[0x50];
	CombatInventory* pInventory;
};

struct CombatBehaviorTree
{
	uint8_t pad00[0x68];
	CombatController* pController;
};

class CombatBehaviorThread
{
public:
	uint8_t pad00[0x158];
	CombatBehaviorTree* pTree;
};

extern __declspec(thread) CombatBehaviorThread* DAT_146a8c8f0;
extern const float DAT_14371d3a8;
extern const float DAT_14371d3c0;

class TESForm;
class TBO_InstanceData;

class BGSObjectInstance
{
public:
	TESForm* pObject;
	TBO_InstanceData* pInstanceData;
};

template <class T>
class BSTHeapArray
{
public:
	template <class F> uint32_t Find(const F& arFunc) const
	{
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = 0; i < size && uiIndex == (uint32_t)-1; ++i)
		{
			if (arFunc((*this)[i]))
				uiIndex = i;
		}
		return uiIndex;
	}
	T& operator[](uint32_t auiIndex) { return pData[auiIndex]; }
	const T& operator[](uint32_t auiIndex) const { return pData[auiIndex]; }

	T* pData;
	uint32_t uiCapacity;
	uint32_t pad0c;
	uint32_t uiSize;
	uint32_t pad14;
};

class CombatBehaviorContextMelee
{
public:
	enum ATTACK_TYPE
	{
	};

	uint32_t GetChargeAttackIndex(const BSFixedString& arEvent) const
	{
		const BSTArray<CombatAttackData, BSTArrayHeapAllocator>& rArray = ChargeAttackDataArray;
		uint32_t uiIndex = (uint32_t)-1;
		for (uint32_t i = 0; i < rArray.size && uiIndex == (uint32_t)-1; ++i)
		{
			if (rArray[i].pAttackData->strEventName == arEvent)
				uiIndex = i;
		}
		return uiIndex;
	}
	const CombatAttackData* StartChargeAttack(Actor& arAttacker, Actor& arTarget);
	bool CheckAttack(Actor& arAttacker, Actor& arTarget, const CombatAttackData& arAttackData);

	BSTArray<CombatAttackData, BSTArrayHeapAllocator> AttackDataArray;
	BSTArray<CombatAttackData, BSTArrayHeapAllocator> ChargeAttackDataArray;
	ATTACK_TYPE eType;
	float fReach;
	float fMinAttackDistance;
	float fMaxAttackDistance;
	float fSpeedMult;
	uint64_t CurrentEquipmentSet;
	BGSObjectInstance Item;
	BGSEquipIndex EquipIndex;
};

// src: PC_PDB_2019 0x1411654d0
const CombatAttackData* CombatBehaviorContextMelee::StartChargeAttack(Actor& arAttacker, Actor& arTarget)
{
	const CombatAttackData* pResult = 0;
	const NiPointer<BGSAttackData>& spAttackData = arAttacker.GetCurrentAttackData();
	uint32_t uiIndex = spAttackData ? GetChargeAttackIndex(spAttackData->strEventName) : (uint32_t)-1;
	if (uiIndex < ChargeAttackDataArray.size)
	{
		const CombatAttackData& rAttackData = ChargeAttackDataArray[uiIndex];
		float fDistance = rAttackData.fAttackDistance + fReach + DAT_146a8c8f0->pTree->pController->pInventory->fMaxRange1bc + DAT_14371d3a8;
		if (!(CombatUtilities::CalculateDistanceSquared(&arAttacker, &arTarget) >= fDistance * fDistance)
			&& CombatUtilities::IsTargetWithinStrikeAngle(&arAttacker, &arTarget, rAttackData.pAttackData, DAT_14371d3c0, 0, false)
			&& CheckAttack(arAttacker, arTarget, rAttackData))
		{
			CombatAnimation anim(&arAttacker, CombatAnimation::ANIM_0, ActionInput::Data(EquipIndex));
			anim.SetAnimEvent(rAttackData.pAttackData->strEventName);
			if (anim.Execute())
				pResult = &rAttackData;
		}
	}
	return pResult;
}
}   // namespace f4m_1411654d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
