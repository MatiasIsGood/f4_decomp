// src/f4staging/f4blk_140710000_8_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x140718a60
namespace f4m_140718a60 {
class MemoryManager
{
public:
	void* Allocate(size_t aSize, uint32_t aAlignment, bool abAligned);
	void Deallocate(void* apMemory, bool abAligned);

	static MemoryManager& GetSingleton();

protected:
	static void UpdateInitState(char* apBuffer, uint32_t* apInitFence);
};

extern char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
	return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
}

class TESForm;
class TESPackageData;
class PackageLocation;

class PackageTarget
{
public:
	PackageTarget();
	~PackageTarget();

	void Copy(PackageTarget* apOther);

	static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().Allocate(aSize, 0, false); }
	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	uint8_t eTargType;
	TESForm* pObject;
	int32_t iValue;
};

struct PACKAGE_DATA
{
	uint32_t iPackFlags;
	uint8_t cPackType;
	uint8_t cInterruptOverrideType;
	uint8_t cMaxSpeed;
	uint8_t pad07;
	uint16_t sFOFlags;
	uint16_t sTypeFlags;
	uint32_t pad0C;
};

class TESForm
{
public:
	const void* const* vtable;
	void* pSourceFiles;
	uint32_t iFormFlags;
	uint32_t iFormID;
	uint16_t sInGameFormFlags;
	uint8_t cFormType;
	uint8_t pad1B;
	uint32_t pad1C;
};

class TESPackage : public TESForm
{
public:
	void SetPackageTarget(PackageTarget* apPackTarg);

	PACKAGE_DATA PackData;
	TESPackageData* pPackData;
	PackageLocation* pPackLoc;
	PackageTarget* pPackTarg;
};

// src: PC_PDB_2019 0x140718a60
void TESPackage::SetPackageTarget(PackageTarget* apPackTarg)
{
	if (apPackTarg)
	{
		if (!pPackTarg)
			pPackTarg = new PackageTarget;
		pPackTarg->Copy(apPackTarg);
	}
	else
	{
		delete pPackTarg;
		pPackTarg = 0;
	}
}
}   // namespace f4m_140718a60
