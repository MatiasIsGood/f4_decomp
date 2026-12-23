// src/f4staging/f4blk_140720000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <math.h>

// @f4 0x140724420
namespace f4m_140724420 {
// src: PC_PDB_2019 0x140724420
// TESUseWeaponPackageData::Compare - true when the two use-weapon package
// data sets differ.


class TESObjectWEAP;

class TESPackageData
{
public:
	virtual ~TESPackageData();
};

class PackageTarget
{
public:
	bool Compare(PackageTarget* apCompare);
};

class PackageLocation
{
public:
	bool Compare(PackageLocation* apCompare);
};

class TESUseWeaponPackageData : public TESPackageData
{
public:
	virtual bool Compare(TESPackageData* apCompare);

	PackageTarget*		pAttackTarget;
	PackageLocation*	pTargetLocation;
	bool				bAlwaysHit;
	bool				bDoNoDamage;
	bool				bCrouch;
	bool				bHoldFire;
	bool				bVolleyFire;
	bool				bRepeatFire;
	unsigned short		sBurstCount;
	unsigned short		sVolleyShotsMin;
	unsigned short		sVolleyShotsMax;
	float				fVolleyWaitMin;
	float				fVolleyWaitMax;
	TESObjectWEAP*		pWeapon;
};

bool TESUseWeaponPackageData::Compare(TESPackageData* apCompare)
{
	TESUseWeaponPackageData* pCompare = dynamic_cast<TESUseWeaponPackageData*>(apCompare);
	if (!pCompare)
		return true;
	if (pWeapon != pCompare->pWeapon)
		return true;
	if (pAttackTarget)
	{
		if (pAttackTarget->Compare(pCompare->pAttackTarget))
			return true;
	}
	else if (pCompare->pAttackTarget)
	{
		return true;
	}
	if (pTargetLocation)
	{
		if (pTargetLocation->Compare(pCompare->pTargetLocation))
			return true;
	}
	else if (pCompare->pTargetLocation)
	{
		return true;
	}
	if (bAlwaysHit != pCompare->bAlwaysHit)
		return true;
	if (bDoNoDamage != pCompare->bDoNoDamage)
		return true;
	if (bCrouch != pCompare->bCrouch)
		return true;
	if (bHoldFire != pCompare->bHoldFire)
		return true;
	if (bVolleyFire != pCompare->bVolleyFire)
		return true;
	if (bRepeatFire != pCompare->bRepeatFire)
		return true;
	if (sBurstCount != pCompare->sBurstCount)
		return true;
	if (sVolleyShotsMin != pCompare->sVolleyShotsMin)
		return true;
	if (sVolleyShotsMax != pCompare->sVolleyShotsMax)
		return true;
	if (fabsf(fVolleyWaitMin - pCompare->fVolleyWaitMin) > 0.01)
		return true;
	if (fabsf(fVolleyWaitMax - pCompare->fVolleyWaitMax) > 0.01)
		return true;
	else
		return false;
}
}   // namespace f4m_140724420
