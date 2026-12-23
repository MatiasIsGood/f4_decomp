// src/f4staging/f4blk_1408a0000_0_f4_mnipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <intrin.h>

// @f4 0x1408a07c0
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1408a07c0 {
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS

class HandleManager;

enum ACTOR_STANCE_LOCATION
{
	STANCE_LOCATION_HEAD = 0,
	STANCE_LOCATION_TORSO = 1,
	STANCE_LOCATION_DIRECT_AT = 2,
	STANCE_LOCATION_COUNT = 3
};

enum ACTOR_LOS_LOCATION
{
	ACTOR_LOS_LOCATION_NONE = 0,
	ACTOR_LOS_LOCATION_EYE = 1,
	ACTOR_LOS_LOCATION_HEAD = 2,
	ACTOR_LOS_LOCATION_TORSO = 3,
	ACTOR_LOS_LOCATION_FEET = 4,
	ACTOR_LOS_LOCATION_COUNT = 5
};

class ActorStance
{
public:
	uint8_t ucStance;
	uint8_t ucStanceModifier;
	bool bMirrored;
};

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
	NiPoint3& GetActorRotation(NiPoint3& arRotation) const;
	bool GetStanceLocation(ACTOR_STANCE_LOCATION aeStanceLocation, const ActorStance& arStance, const NiPoint3& arActorLocation,
		const NiPoint3& arActorRotation, NiPoint3& arStanceLocation) const;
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
			T* pOld = m_pObject;
			if (apObject)
				apObject->IncRefCount();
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
	// Inline in the engine header; the game keeps one out-of-line copy of it (0x140023870).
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

extern BSPointerHandle<Actor> DAT_1438cce04;   // the invalid handle

// src: PC_PDB_2019 (CombatHandlePtrProxy<Actor>: a cached pointer and a handle; the handle is only used when no pointer
// is cached)
template <class T>
class CombatHandlePtrProxy
{
public:
	CombatHandlePtrProxy(T* apObject, BSPointerHandle<T> ahObject)
		: pObject(apObject), hObject(apObject ? DAT_1438cce04 : ahObject) {}

	T* pObject;                 // 00
	BSPointerHandle<T> hObject; // 08
};

// src: PC_PDB_2019 (CombatHandlePtr<Actor>: holds the looked-up object, or the cached pointer when there was
// no handle to look up)
template <class T>
class CombatHandlePtr
{
public:
	CombatHandlePtr(const CombatHandlePtrProxy<T>& arProxy)
	{
		if (arProxy.hObject)
		{
			BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(arProxy.hObject, spObject);
			pObject = spObject;
		}
		else
			pObject = arProxy.pObject;
	}

	NiPointer<T> spObject;      // 00
	T* pObject;                 // 08
};

class CombatUtilities
{
public:
	static NiPoint3 GetTargetAttackOffset(TESObjectREFR* apObject, ACTOR_LOS_LOCATION aeLOSLocation);
	static bool CalculateExactLOS(Actor* apAttacker, TESObjectREFR* apTarget, const NiPoint3& arAttackerLocation,
		const NiPoint3& arTargetLocation, int aiFlags);
};

// NiPoint3::ZERO
extern const NiPoint3 DAT_145c08da0;

class CombatController
{
public:
	bool CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arTargetLocation) const;

	CombatHandlePtrProxy<Actor> GetAttacker() const
	{
		return CombatHandlePtrProxy<Actor>(spCachedAttacker, hAttacker);
	}

	CombatHandlePtrProxy<Actor> GetTarget() const
	{
		return CombatHandlePtrProxy<Actor>(spCachedTarget, hTarget);
	}

	uint8_t pad00[0x68];
	BSPointerHandle<Actor> hAttacker;       // 68
	BSPointerHandle<Actor> hTarget;         // 6C
	BSPointerHandle<Actor> hLastTarget;     // 70
	uint8_t pad74[0x178 - 0x74];
	NiPointer<Actor> spCachedAttacker;      // 178
	NiPointer<Actor> spCachedTarget;        // 180
};

// src: PC_PDB_2019 0x1408a07c0
bool CombatController::CheckLOS(const ActorStance& arStance, const NiPoint3& arLocation, const NiPoint3& arTargetLocation) const
{
	CombatHandlePtr<Actor> spattacker(GetAttacker());
	CombatHandlePtr<Actor> sptarget(GetTarget());
	// Both start as NiPoint3::ZERO, copied member by member (float loads and stores).
	NiPoint3 attackerLocation(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
	NiPoint3 attackerRotation(DAT_145c08da0.x, DAT_145c08da0.y, DAT_145c08da0.z);
	if (!spattacker.pObject->GetStanceLocation(STANCE_LOCATION_HEAD, arStance, arLocation,
			spattacker.pObject->GetActorRotation(attackerRotation), attackerLocation))
		attackerLocation = CombatUtilities::GetTargetAttackOffset(spattacker.pObject, ACTOR_LOS_LOCATION_HEAD) + arLocation;
	return CombatUtilities::CalculateExactLOS(spattacker.pObject, sptarget.pObject, attackerLocation,
		CombatUtilities::GetTargetAttackOffset(sptarget.pObject, ACTOR_LOS_LOCATION_HEAD) + arTargetLocation, -1);
}
}   // namespace f4m_1408a07c0
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
