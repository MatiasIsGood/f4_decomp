// src/f4staging/f4blk_140570000_0_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140570ef0
namespace f4m_140570ef0 {
// src: PC_PDB_2019 0x140570ef0
// Walks perk conditions; for sex (0x46) runs GetIsSexConditionFunction and keeps the 1.0 result.

class TESObjectREFR;

struct ConditionCheckParams {
	ConditionCheckParams(TESObjectREFR* apActionRef);

	TESObjectREFR* pActionRef;
	TESObjectREFR* pTargetRef;
	const void* pScopeQuest;
	const void* pScopeEvent;
	void* pScopeActor;
	const void* pRunningPackageData;
	void* pObjectTemplateItem;
	const void* pExtraForms[5];
	unsigned int uiExtraFormCount;
	bool bOutDispFailure;
};

class Script {
public:
	static bool GetIsSexConditionFunction(
		ConditionCheckParams& akParams,
		void* apValue1,
		void* apValue2,
		float& afReturnVal);
};

// Q5: private types the shared headers lack; offsets from the PDB and target shape.
struct TESConditionItem {
	TESConditionItem* pNext;  // +0x00
	uint8_t _pad0[0x10];
	unsigned short usFunctionCode;  // +0x18
	uint8_t _pad1[0x6];
	void* pComparisonValue;  // +0x20
};

class BGSPerk {
public:
	bool IsPerkAttainable(TESObjectREFR* apActionRef) const;

private:
	uint8_t _pad0[0x60];
	TESConditionItem* pPerkConditions;  // +0x60 (TESCondition head)
};

bool BGSPerk::IsPerkAttainable(TESObjectREFR* apActionRef) const
{
	TESConditionItem* pcurrCondition = pPerkConditions;
	bool bresult = true;

	while (pcurrCondition) {
		if (pcurrCondition->usFunctionCode == 0x46) {
			float freturnVal = 0.0f;
			ConditionCheckParams kdata(apActionRef);
			Script::GetIsSexConditionFunction(
				kdata, pcurrCondition->pComparisonValue, 0, freturnVal);
			bresult = (freturnVal == 1.0f);
		}
		pcurrCondition = pcurrCondition->pNext;
	}

	return bresult;
}
}   // namespace f4m_140570ef0
