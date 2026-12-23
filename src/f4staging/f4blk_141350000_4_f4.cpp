// src/f4staging/f4blk_141350000_4_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <utility>

// @f4 0x141354200
namespace f4m_141354200 {
class TESObjectREFR;

namespace BSScript {

class TypeInfo {
public:
	enum RawType {
		kNone = 0,
		kObject = 1,
		kString = 2,
		kInt = 3,
		kFloat = 4,
		kBool = 5
	};

	TypeInfo() {}
	TypeInfo(RawType aeType) : uiData(0) { eRaw = aeType; }
	RawType GetRawType() const;

	union {
		uint64_t uiData;
		RawType eRaw;
	};
};

class Variable {
public:
	Variable() {}
	~Variable() { Cleanup(); }

	void SetBool(bool abValue)
	{
		kType = TypeInfo(TypeInfo::kBool);
		uiValue = 0;
		if (kType.GetRawType() == TypeInfo::kBool)
			uiValue = abValue ? 1 : 0;
	}

	void Swap(Variable& arOther)
	{
		std::swap(kType, arOther.kType);
		std::swap(uiValue, arOther.uiValue);
	}

	void Cleanup();

	TypeInfo kType;
	uint64_t uiValue;
};


}

class BSScrapArrayAllocator;

void FUN_141354470(BSScript::Variable& arVar, TESObjectREFR* apValue, const void* apVM);

template <class T, class A>
class BSTArray {
public:
	bool SetSize(unsigned int auiSize);
	void* pAllocator;
	T* pData;
	uint32_t uiCapacity;
	uint32_t uiPad14;
	uint32_t uiSize;
};

struct SleepEvent {
	bool bInterrupted;
	TESObjectREFR* pRef;
};

struct SleepHandlerData {
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	const void* pVM;
};

struct SleepLambda {
	const SleepEvent* pEvent;
	const SleepHandlerData* pData;

	bool FUN_141354200(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;
};

// src: PC_PDB_2019 0x141354200
bool SleepLambda::FUN_141354200(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
{
	arArgs.SetSize(2);
	{
		BSScript::Variable kVar;
		kVar.SetBool(pEvent->bInterrupted);
		kVar.Swap(arArgs.pData[0]);
	}
	{
		BSScript::Variable kVar;
		FUN_141354470(kVar, pEvent->pRef, pData->pVM);
		kVar.Swap(arArgs.pData[1]);
	}
	return true;
}
}   // namespace f4m_141354200
