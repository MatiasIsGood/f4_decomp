#include "f4_common.h"

class BGSHeadPart;

struct TESNPC
{
	void CopyHeadPartsFrom(BGSHeadPart* const* apFromHeadPartsA, unsigned int auiFromNumHeadParts,
			       BGSHeadPart**& apToHeadPartsA, unsigned int& auiToNumHeadParts);
};

extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

void FUN_141b0f450(void* manager, unsigned int* pInitFence);
void* FUN_141b0efd0(void* manager, size_t size, unsigned int alignment, bool zero);
void FUN_141b0f2e0(void* manager, void* block, bool flag);

inline void* operator new[](size_t size)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	return FUN_141b0efd0(&DAT_1438cc980, size, 0, false);
}

inline void operator delete[](void* block)
{
	if (DAT_1438cce00 != 2)
		FUN_141b0f450(&DAT_1438cc980, &DAT_1438cce00);
	FUN_141b0f2e0(&DAT_1438cc980, block, false);
}

// TESNPC::CopyHeadPartsFrom  // src: PC_PDB_2019 0x1405b98c0
void TESNPC::CopyHeadPartsFrom(BGSHeadPart* const* apFromHeadPartsA, unsigned int auiFromNumHeadParts,
			       BGSHeadPart**& apToHeadPartsA, unsigned int& auiToNumHeadParts)
{
	if (auiFromNumHeadParts == 0)
		return;

	unsigned int oldCount = auiToNumHeadParts;
	if (apToHeadPartsA != 0) {
		BGSHeadPart** newData = new BGSHeadPart*[oldCount + auiFromNumHeadParts];
		for (unsigned int i = 0; i < auiToNumHeadParts; ++i)
			newData[i] = apToHeadPartsA[i];
		delete[] apToHeadPartsA;
		apToHeadPartsA = newData;
	} else {
		apToHeadPartsA = new BGSHeadPart*[auiFromNumHeadParts];
	}

	unsigned int remaining = auiFromNumHeadParts;
	if (remaining > 0) {
		unsigned __int64 offset = (unsigned __int64)oldCount * 8;
		__int64 n = remaining;
		char* source = (char*)apFromHeadPartsA - offset;
		do {
			*(BGSHeadPart**)((char*)apToHeadPartsA + offset) = *(BGSHeadPart**)(source + offset);
			offset += 8;
		} while (--n != 0);
	}

	auiToNumHeadParts = (unsigned char)(oldCount + auiFromNumHeadParts);
}
