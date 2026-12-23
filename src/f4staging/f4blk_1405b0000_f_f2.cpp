// src/f4staging/f4blk_1405b0000_f_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1405bfec0
namespace f4m_1405bfec0 {
// src: PC_PDB_2019 0x1405bfec0

extern uint32_t DAT_1438cce00;
extern MemoryManager DAT_1438cc980;

void FUN_141b0f450(char* apManager, uint32_t* apState);

inline MemoryManager& GetMemoryManager()
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450((char*)&DAT_1438cc980, &DAT_1438cce00);
	return DAT_1438cc980;
}

struct BSTArrayHeapAllocatorParts : BSTArrayHeapAllocator
{
	void FUN_141b11250();
};

struct BSTArrayBaseParts : BSTArrayBase
{
	void FUN_141b10fc0();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	__declspec(nothrow) explicit BSTArray(uint32_t auiCount);
	~BSTArray()
	{
		if (this->data)
		{
			Allocator::Deallocate();
			size = 0;
		}
		static_cast<BSTArrayBaseParts*>(static_cast<BSTArrayBase*>(this))->FUN_141b10fc0();
		static_cast<BSTArrayHeapAllocatorParts*>(static_cast<Allocator*>(this))->FUN_141b11250();
	}

	void* operator new(size_t aSize) { return GetMemoryManager().Allocate(aSize, 0, false); }
	void operator delete(void* apMemory) { GetMemoryManager().Deallocate(apMemory, false); }

	void AddDefault(uint32_t auiCount)
	{
		if (SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, size + auiCount, sizeof(T)))
		{
			T* pItems = (T*)this->data + size;
			for (uint32_t i = 0; i < auiCount; ++i)
				new (&pItems[i]) T();
			size += auiCount;
		}
	}

	T& operator[](uint32_t auiIndex) { return ((T*)this->data)[auiIndex]; }
};

class BGSCharacterMorph
{
public:
	enum BODY_MORPH_REGION { BMR_HEAD, BMR_UPPER_TORSO, BMR_ARMS, BMR_LOWER_TORSO, BMR_LEGS, BMR_COUNT };
};

class TESNPC
{
public:
	void SetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION aeRegion, float afValue);

	uint8_t unk00[0x2d8];
	BSTArray<float, BSTArrayHeapAllocator>* pBodyMorphRegionsA;
};

void TESNPC::SetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION aeRegion, float afValue)
{
	if (afValue < -1.0f)
		afValue = -1.0f;
	else if (afValue > 1.0f)
		afValue = 1.0f;

	if (afValue == 0.0f)
	{
		bool bAllZero = true;
		if (pBodyMorphRegionsA)
		{
			for (uint32_t i = 0; bAllZero && i < BGSCharacterMorph::BMR_COUNT; ++i)
			{
				if (i != aeRegion && (*pBodyMorphRegionsA)[i] != 0.0f)
					bAllZero = false;
			}
		}
		if (bAllZero)
		{
			BSTArray<float, BSTArrayHeapAllocator>* pArray = pBodyMorphRegionsA;
			if (pArray)
			{
				pArray->~BSTArray();
				GetMemoryManager().Deallocate(pArray, false);
			}
			pBodyMorphRegionsA = 0;
		}
		else
		{
			(*pBodyMorphRegionsA)[aeRegion] = 0.0f;
		}
	}
	else
	{
		if (!pBodyMorphRegionsA)
		{
			pBodyMorphRegionsA = new BSTArray<float, BSTArrayHeapAllocator>(BGSCharacterMorph::BMR_COUNT);
			pBodyMorphRegionsA->AddDefault(BGSCharacterMorph::BMR_COUNT);
		}
		(*pBodyMorphRegionsA)[aeRegion] = afValue;
	}
}
}   // namespace f4m_1405bfec0
