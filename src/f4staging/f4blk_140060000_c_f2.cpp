// src/f4staging/f4blk_140060000_c_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x14006cfe0
namespace f4m_14006cfe0 {
// Effect item data: magnitude, area and duration. // src: PDB 1.10.155
struct EffectItemDataFields
{
	float fMagnitude;
	int iArea;
	int iDuration;
};

// Effect setting flags live at this offset in the setting data. // src: PDB 1.10.155
struct EffectSettingFlags
{
	char padding[0x70];
	unsigned int iFlags;

	bool ignoresMagnitude() const
	{
		return ((iFlags >> 10) & 1) != 0;
	}
	bool ignoresArea() const
	{
		return ((iFlags >> 11) & 1) != 0;
	}
	bool ignoresDuration() const
	{
		return ((iFlags >> 9) & 1) != 0;
	}
};

// A condition list is a single pointer to its first condition item. // src: PDB 1.10.155
struct TESConditionList
{
	void* pHead;
};

// Effect item layout used by Compare. // src: PDB 1.10.155
struct EffectItemFields
{
	EffectItemDataFields data;
	EffectSettingFlags* pEffectSetting;
	float fRawCost;
	TESConditionList Conditions;
};

extern bool FUN_14072acd0(TESConditionList* aCondition, const TESConditionList* aOther);

// EffectItem::Compare // src: PDB 1.10.155
bool FUN_14006cfe0(EffectItemFields* thisItem, const EffectItemFields* other)
{
	EffectSettingFlags* otherSetting = other->pEffectSetting;
	EffectSettingFlags* thisSetting = thisItem->pEffectSetting;
	if (otherSetting == thisSetting)
	{
		float otherMagnitude = otherSetting->ignoresMagnitude() ? 0.0f : other->data.fMagnitude;
		float thisMagnitude = thisSetting->ignoresMagnitude() ? 0.0f : thisItem->data.fMagnitude;
		if (otherMagnitude != thisMagnitude)
			goto different;

		int otherArea = otherSetting->ignoresArea() ? 0 : other->data.iArea;
		int thisArea = thisSetting->ignoresArea() ? 0 : thisItem->data.iArea;
		if (otherArea != thisArea)
			goto different;

		int otherDuration = otherSetting->ignoresDuration() ? 0 : other->data.iDuration;
		int thisDuration = thisSetting->ignoresDuration() ? 0 : thisItem->data.iDuration;
		if (otherDuration != thisDuration)
			goto different;

		bool result = FUN_14072acd0(&thisItem->Conditions, &other->Conditions);
		if (result)
			goto different;
		return result;
	}
different:
	return true;
}
}   // namespace f4m_14006cfe0
