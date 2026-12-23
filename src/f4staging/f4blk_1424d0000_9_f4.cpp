// src/f4staging/f4blk_1424d0000_9_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1424d94f0
namespace f4m_1424d94f0 {
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void* apAttributes, int abManualReset, int abInitialState, const char* apName);

void FUN_141b10fd0(BSTArrayHeapAllocator* apAllocator);
void FUN_141b10d00(BSTArrayBase* apBase);

template <class T>
class BSTArray
{
public:
	BSTArray()
	{
		FUN_141b10fd0(&allocator);
		FUN_141b10d00(&base);
	}

	BSTArrayHeapAllocator allocator;
	BSTArrayBase base;
};

class BSEventFlag
{
public:
	BSEventFlag() { hEvent = CreateEventA(0, 1, 0, 0); }

	void* hEvent;
};

template <class T>
class BSTSmartPointer
{
public:
	BSTSmartPointer() : pObject(0) {}

	T* pObject;
};

class NavMeshInfo;

class BSThread
{
public:
	BSThread();
	virtual ~BSThread();
	virtual uint32_t ThreadProc();

	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	uint64_t unk20;
	uint64_t unk28;
	uint64_t unk30;
	uint64_t unk38;
	uint64_t unk40;
	uint64_t unk48;
};

class DynamicNavmesh
{
public:
	class BuildTask;

	class BuildThread : public BSThread
	{
	public:
		struct NavmeshReplacementRecord
		{
			uint64_t unk00;
		};

		struct InjectedNavmeshRecord
		{
			uint64_t unk00;
		};

		BuildThread();
		virtual uint32_t ThreadProc();

		BSTArray<NavmeshReplacementRecord> CurrentNavmeshReplacementsA;
		BSTArray<InjectedNavmeshRecord> InjectedNavmeshesA;
		BSTArray<NavMeshInfo*> PreviousInjectedNavmeshesA;
		BSEventFlag HasWork;
		BSEventFlag WorkComplete;
		BSTSmartPointer<BuildTask> spBuildTask;
		bool Exiting;
	};
};

// src: PC_PDB_2019 0x1424d94f0
DynamicNavmesh::BuildThread::BuildThread() : Exiting(false)
{
}
}   // namespace f4m_1424d94f0
