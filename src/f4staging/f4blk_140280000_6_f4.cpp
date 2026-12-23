// src/f4staging/f4blk_140280000_6_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSFixedString.h"

// @f4 0x1402868e0
namespace f4m_1402868e0 {
class TESForm
{
public:
	TESForm();
	virtual ~TESForm();
	virtual void SetFormID(unsigned int auiID, bool abUpdateFile);

	unsigned char pad08[0x1a - 8];
	unsigned char cFormType;
	unsigned char pad1b[0x20 - 0x1b];
};

template <class T>
class BSTSingletonImplicit
{
};

template <class T>
class NiPointer
{
public:
	T* m_pObject;
};

class BSNavmeshObstacleCoverDataArray;

// The shared end-of-chain sentinel for scatter tables (no symbol yet).
extern const void* const g_1436df0f4;

// Layout of BSTHashMap<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, BSTDefaultScatterTable>.
class ObstacleCoverMap
{
public:
	ObstacleCoverMap() :
		uiSize(0),
		uiFree(0),
		uiLastFree(0),
		pSentinel(&g_1436df0f4),
		pTable(0)
	{
	}

	unsigned __int64 pad00;
	unsigned int pad08;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	const void* pSentinel;
	unsigned __int64 pad20;
	void* pTable;
};

class NavMeshObstacleCoverManager : public TESForm, public BSTSingletonImplicit<NavMeshObstacleCoverManager>
{
public:
	NavMeshObstacleCoverManager();

	ObstacleCoverMap ObstacleCoverMap;
};

// src: PC_PDB_2019 0x1402868e0
NavMeshObstacleCoverManager::NavMeshObstacleCoverManager()
{
	cFormType = 0x9a;
	SetFormID(0x26, true);
}
}   // namespace f4m_1402868e0
