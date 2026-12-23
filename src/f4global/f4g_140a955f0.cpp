#include "f4_common.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <new>

class TBO_InstanceData;
class BGSKeyword;
class TESBoundObject : public TESForm
{
};

class ExtraDataList
{
public:
	TBO_InstanceData* GetInstanceData() const;
};

struct REFR_LOCK
{
	unsigned char cBaseLevel;
	TESForm* pKey;
	unsigned char cFlags;

	bool IsLocked() const { return (cFlags & 1) != 0; }
};

class ExtraLock
{
public:
	void* pVTable;
	void* pNext;
	unsigned char ucType;
	REFR_LOCK* pLock;
};

REFR_LOCK* FUN_14047fee0(const TESObjectREFR* refr);
const ExtraLock* FUN_140480070(const TESObjectREFR* refr);

struct RefCalculation;
TESObjectREFR*& FUN_140a9e8b0(RefCalculation* calc);

extern BGSKeyword* DAT_1458df0e8;

typedef bool (*HasKeywordFunc)(IKeywordFormBase* keywords, const BGSKeyword* keyword, const TBO_InstanceData* instance);
typedef bool (*IsDeadFunc)(const Actor* actor, bool notEssential);

template <class T, class F>
struct CachedCalculation
{
	T value;
	bool bHasValue;
	F func;

	CachedCalculation(const F& f) : bHasValue(false), func(f) {}

	__forceinline T& operator()()
	{
		if (!bHasValue)
		{
			T result = func();
			if (bHasValue)
				value = result;
			else
			{
				new (&value) T(result);
				bHasValue = true;
			}
		}
		return value;
	}
};

struct FormTypeCalculation
{
	int iValue;
	bool bHasValue;
	RefCalculation* pRefCalc;

	int& operator()()
	{
		if (!bHasValue)
		{
			int result = FUN_140a9e8b0(pRefCalc)->data.pObjectReference->cFormType;
			if (bHasValue)
				iValue = result;
			else
			{
				new (&iValue) int(result);
				bHasValue = true;
			}
		}
		return iValue;
	}
};

inline bool RefIsLocked(const TESObjectREFR* ref)
{
	const REFR_LOCK* lock = FUN_140480070(ref) ? FUN_140480070(ref)->pLock : FUN_14047fee0(ref);
	return lock && lock->IsLocked();
}

inline bool HasKeyword(const Actor& actor, const BGSKeyword* keyword, const TBO_InstanceData* data)
{
	// the IKeywordFormBase base of TESObjectREFR sits at +0x50
	IKeywordFormBase* keywords = (IKeywordFormBase*)((char*)&actor + 0x50);
	return (*(HasKeywordFunc**)keywords)[1](keywords, keyword, data);
}

inline bool IsDead(const Actor& actor, bool notEssential)
{
	return (*(IsDeadFunc**)&actor)[0x600 / 8](&actor, notEssential);
}

inline Actor* AsActor(TESObjectREFR* ref)
{
	if (ref->cFormType == 0x41)
		return static_cast<Actor*>(ref);
	return nullptr;
}

struct QuickContainerCanOpen
{
	FormTypeCalculation* pFormType;
	RefCalculation* pRef;

	bool FUN_140a955f0();
};

// src: PC_PDB_2019 0x140a955f0
bool QuickContainerCanOpen::FUN_140a955f0()
{
	bool bCanOpen = true;
	switch ((*pFormType)())
	{
	case 0x1f:
		bCanOpen = RefIsLocked(FUN_140a9e8b0(pRef)) == false;
		break;
	case 0x2d:
	{
		TESObjectREFR* ref = FUN_140a9e8b0(pRef);
		Actor* pactor = AsActor(ref);
		BGSKeyword* pdisableTradeKeyword = DAT_1458df0e8;
		auto hasKeywordFunc = [&]() -> bool
		{
			if (!pdisableTradeKeyword)
				return false;
			const TBO_InstanceData* data = pactor->spExtraList.pPtr->GetInstanceData();
			return HasKeyword(*pactor, pdisableTradeKeyword, data);
		};
		auto isAliveFunc = [&]() -> bool
		{
			return pactor && !IsDead(*pactor, true);
		};
		CachedCalculation<bool, decltype(hasKeywordFunc)> hasKeyword(hasKeywordFunc);
		CachedCalculation<bool, decltype(isAliveFunc)> isAlive(isAliveFunc);
		if (pactor)
			bCanOpen = !hasKeyword() && !isAlive();
		break;
	}
	case 0x37:
		bCanOpen = false;
		break;
	}
	return bCanOpen;
}
