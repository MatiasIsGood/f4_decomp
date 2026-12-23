// src/f4staging/f4blk_1404b0000_0_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1404b09d0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_1404b09d0 {
// BGSListForm::RemoveAllScriptAddedForms
// src: PC_PDB_2019 0x1404b09d0
// src: New Vegas twin BGSListForm::RemoveAllScriptAddedForms (fnv_decomp fallout_shared/bgslistform.cpp), CC0
#define BSTARRAY_SPECIAL_MEMBERS

// MemoryManager's singleton storage and its init fence.
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// MemoryManager::UpdateInitState(char*, unsigned int*), protected static in the game.
void FUN_141b0f450(char* apBuffer, unsigned int* apFence);

inline MemoryManager& GetMemoryManager_1404b09d0()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	~BSTArray()
	{
		if (Allocator::data)
		{
			Allocator::Deallocate();
			size = 0;
		}
	}

	void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
	{
		uint32_t uiRemaining = size - auiIndex - auiCount;
		uint32_t uiMove = uiRemaining < auiCount ? uiRemaining : auiCount;
		MoveItems(Allocator::data, auiIndex, size - uiMove, uiMove, sizeof(T));
		size -= auiCount;
	}

	static void operator delete(void* apMemory) { GetMemoryManager_1404b09d0().Deallocate(apMemory, false); }
};

class TESForm;

class BGSListForm
{
public:
	void RemoveAllScriptAddedForms();

	uint8_t pad00[0x20];
	BSTArray<TESForm*> ArrayOfForms;            // 20
	BSTArray<uint32_t>* pScriptAddedTempFormA;   // 38
	uint32_t iScriptAddedFormCount;              // 40
};

void BGSListForm::RemoveAllScriptAddedForms()
{
	if (pScriptAddedTempFormA)
	{
		iScriptAddedFormCount -= pScriptAddedTempFormA->size;
		delete pScriptAddedTempFormA;
		pScriptAddedTempFormA = 0;
	}
	uint32_t uiIndex = ArrayOfForms.size - iScriptAddedFormCount;
	while (iScriptAddedFormCount)
	{
		ArrayOfForms.RemoveFast(uiIndex);
		--iScriptAddedFormCount;
	}
}
}   // namespace f4m_1404b09d0
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
