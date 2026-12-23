// src/f4staging/f4blk_1424c0000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"


// @f4 0x1424ce500
namespace f4m_1424ce500 {
extern char     DAT_1438cc980[];  // MemoryManager instance
extern uint32_t DAT_1438cce00;    // MemoryManager init state

class ScrapHeap
{
public:
	void* Allocate(size_t aSize, size_t aAlignment) throw();
};

class MemoryManager
{
public:
	static MemoryManager& GetSingleton() throw()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
		return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
	}
	ScrapHeap* GetThreadScrapHeap() throw();

protected:
	static void UpdateInitState(char* a_instance, uint32_t* a_state) throw();
};

class NiPoint3
{
public:
	NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
	float x, y, z;
};

extern const NiPoint3 DAT_145c08da0;  // NiPoint3::ZERO

struct BSPathSmootherPOV
{
	BSPathSmootherPOV() : eType(0xFFFFFFFF), Position(DAT_145c08da0), unk10(0), fWeight(1.0f), pParent(0) {}

	static void* operator new(size_t aSize) { return MemoryManager::GetSingleton().GetThreadScrapHeap()->Allocate(aSize, 8); }
	static void operator delete(void*) {}

	uint32_t eType;        // 00
	NiPoint3 Position;     // 04
	uint32_t unk10;        // 10
	uint8_t unk14[0x1C];   // 14
	float fWeight;         // 30
	uint32_t pad34;        // 34
	void* pParent;         // 38
};

class BSPathSmootherPOVSearchListener
{
public:
	virtual void Unk00();
	virtual void OnGoalPOVAdded(const NiPoint3& arPosition);  // 08
};

class BSPathSmootherPOVSearch
{
public:
	void AddGoalPOV();

	uint8_t unk000[0x1E8];
	NiPoint3 GoalPosition;                        // 1E8
	uint8_t unk1F4[0xFC];
	BSPathSmootherPOV* pGoalPOV;                  // 2F0
	BSPathSmootherPOVSearchListener* pListener;   // 2F8
};

// src: PC_PDB_2019 0x1424ce500
void BSPathSmootherPOVSearch::AddGoalPOV()
{
	pGoalPOV = new BSPathSmootherPOV();
	pGoalPOV->eType = 3;
	pGoalPOV->Position = GoalPosition;
	pGoalPOV->unk10 = 0;
	if (pListener)
		pListener->OnGoalPOVAdded(pGoalPOV->Position);
}
}   // namespace f4m_1424ce500
