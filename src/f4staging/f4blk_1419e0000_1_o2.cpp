// src/f4staging/f4blk_1419e0000_1_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>

// @f4 0x1419e1720
namespace f4m_1419e1720 {
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct hkTaskGraph;
class hknpSolverStepInfo;

class hkTask : public hkReferencedObject {
public:
    virtual void process() = 0;
    virtual void getName(hkStringBuf& name, hkStringBuf* attributes) const;
    virtual void* getSpuElf();
};

struct hknpSolverSchedulerTaskData {
    enum ProcessType { SOLVE, SUB_INTEGRATE, GARBAGE_COLLECT_INACTIVE_CACHES, ADD_ACTIVE_BODY_PAIRS };

    hknpSolverSchedulerTaskData() {}
    explicit hknpSolverSchedulerTaskData(ProcessType type)
        : m_processType(type), m_gridType(0), m_linkIndex(0), m_cellIndex(0xff), m_otherCellIndex(0xff),
          m_subIntegrateFlags(0) {}

    hkEnum<ProcessType, hkUint8> m_processType;
    hkUint8 m_gridType;
    hkUint8 m_linkIndex;
    hkUint8 m_cellIndex;
    hkUint8 m_otherCellIndex;
    hkUint8 m_subIntegrateFlags;
};

__declspec(align(16)) struct hknpSolverSchedulerTask : hkTask {
    hknpSolverSchedulerTask() {}
    hknpSolverSchedulerTask(hknpSolverSchedulerTaskData::ProcessType type, hknpSolverStepInfo* stepInfo)
        : m_stepInfo(stepInfo), m_iteration(0), m_subStep(0)
    {
        ::new (reinterpret_cast<hkPlacementNewArg*>(&m_data)) hknpSolverSchedulerTaskData(type);
    }

    virtual void process();
    virtual void getName(hkStringBuf& name, hkStringBuf* attributes) const;

    hknpSolverStepInfo* m_stepInfo;
    hknpSolverSchedulerTaskData m_data;
    hkUint16 m_taskDataPadding;
    hkUint8 m_iteration;
    hkUint8 m_subStep;
};

class hknpSolverScheduler {
public:
    static void addNonSolverTasks(hkTaskGraph* graph, hkArray<hknpSolverSchedulerTask>& tasks, int numTypes,
                                  const hknpSolverSchedulerTaskData::ProcessType* types, hknpSolverStepInfo* stepInfo);
};

// src: PC_PDB_2019 0x1419e1720
void hknpSolverScheduler::addNonSolverTasks(hkTaskGraph*, hkArray<hknpSolverSchedulerTask>& tasks, int numTypes,
                                           const hknpSolverSchedulerTaskData::ProcessType* types,
                                           hknpSolverStepInfo* stepInfo)
{
    for (int i = 0; i < numTypes; ++i) {
        const hknpSolverSchedulerTaskData::ProcessType type = types[i];
        new (&tasks._expandOne(DAT_14382a4d0)) hknpSolverSchedulerTask(type, stepInfo);
    }
}
}   // namespace f4m_1419e1720

// @f4 0x1419e1820
namespace f4m_1419e1820 {
// src: PC_PDB_2019 0x1419e1820
class hknpSolverData;
class hknpDeactivationStepInfo;
template <typename T> class hknpGrid {};
struct hknpIdxRange {};

class hknpSimulationThreadContext {
public:
    unsigned char m_f00[0x250];
    hknpDeactivationStepInfo* m_f250;
    hknpGrid<hknpIdxRange>* m_f258;
};

class hknpSolverStepInfo {
public:
    unsigned char m_f00[0x18];
    const hknpSolverData* m_f18;
    unsigned char m_f20[8];
    struct {
        unsigned char m_f00[0xbc];
        int m_f0bc;
    }* m_f28;
};

struct hknpSolverSchedulerTaskData {
    unsigned char m_type;
    unsigned char m_f01;
    unsigned char m_f02;
    unsigned char m_f03;
    unsigned char m_f04;
    unsigned char m_flags;
};

void hknpAddActiveBodyPairsProcess(const hknpSolverData* a, hknpDeactivationStepInfo* b, hknpGrid<hknpIdxRange>* c);
void hknpGarbageCollectInactiveCachesProcess(const hknpSimulationThreadContext& a, unsigned char b);
void hknpSubIntegrateProcess(const hknpSimulationThreadContext& a, int b, int c, int d, unsigned char e, hknpSolverStepInfo* f);
void hknpStepConstraintJacobianProcess(const hknpSimulationThreadContext& a, int b, int c, int d, unsigned char e, unsigned char f, unsigned char g, unsigned char h, hknpSolverStepInfo* i);

class hknpSolverScheduler {
public:
    static bool executeTask(const hknpSimulationThreadContext& threadCtx, hknpSolverStepInfo* __restrict stepInfo, int a, int b, int c, const hknpSolverSchedulerTaskData& taskData);
};

bool hknpSolverScheduler::executeTask(const hknpSimulationThreadContext& threadCtx, hknpSolverStepInfo* __restrict stepInfo, int a, int b, int c, const hknpSolverSchedulerTaskData& taskData) {
    bool isFirst = (a == 0 && b == 0);
    bool isLast = (b == stepInfo->m_f28->m_f0bc - 1);
    unsigned char f4 = taskData.m_f04;
    unsigned char f3 = taskData.m_f03;
    switch (taskData.m_type) {
    case 0:
        hknpStepConstraintJacobianProcess(threadCtx, a, b, c, taskData.m_f01, taskData.m_f02, f3, f4, stepInfo);
        break;
    case 1:
        if (isLast) {
            hknpSubIntegrateProcess(threadCtx, a, b, c, f3, stepInfo);
        }
        break;
    case 2:
        if (isFirst) {
            hknpGarbageCollectInactiveCachesProcess(threadCtx, f3);
        }
        break;
    case 3:
        if (isFirst) {
            hknpAddActiveBodyPairsProcess(stepInfo->m_f18, threadCtx.m_f250, threadCtx.m_f258);
        }
        break;
    }
    if (isLast) {
        if (taskData.m_flags & 1) {
            hknpSubIntegrateProcess(threadCtx, a, b, c, f3, stepInfo);
        }
        if (taskData.m_flags & 2) {
            hknpSubIntegrateProcess(threadCtx, a, b, c, f4, stepInfo);
        }
    }
    return false;
}
}   // namespace f4m_1419e1820

// @f4 0x1419e19b0
namespace f4m_1419e19b0 {
bool FUN_1419e19b0(const int* left, const int* right)
{
    return *left > *right;
}
}   // namespace f4m_1419e19b0

// @f4 0x1419e1bf0
namespace f4m_1419e1bf0 {
// src: PC_PDB_2019 0x14159bb20 (twin 0x1419e1bf0)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1419e1bf0 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
};

extern "C" void* FUN_141506f20(StackAlloc_1419e1bf0* self, int size);

void* FUN_1419e1bf0(int n, const char*) {
    StackAlloc_1419e1bf0* s = reinterpret_cast<StackAlloc_1419e1bf0*>(TlsGetValue(DAT_145b02960));
    int sz = (n * 4 + 0x7f) & ~0x7f;
    char* p = s->cur;
    char* next = p + sz;
    if (sz <= s->maxSize && next <= s->end) {
        s->cur = next;
        return p;
    }
    return FUN_141506f20(s, sz);
}
}   // namespace f4m_1419e1bf0

// @f4 0x1419e1c40
namespace f4m_1419e1c40 {
// src: PC_PDB_2019 0x14159bc10 (twin 0x1419e1c40)

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t DAT_145b02960;

struct StackAlloc_1419e1c40 {
    uint64_t f0[2];
    int maxSize;
    int f14;
    char* cur;
    char* end;
    void* base;
};

extern "C" void FUN_141507190(StackAlloc_1419e1c40* self, void* ptr, int size);

void FUN_1419e1c40(void* ptr, int n) {
    int sz = (n * 4 + 0x7f) & ~0x7f;
    StackAlloc_1419e1c40* s = reinterpret_cast<StackAlloc_1419e1c40*>(TlsGetValue(DAT_145b02960));
    int aligned = (sz + 0xf) & ~0xf;
    if (sz <= s->maxSize && (static_cast<char*>(ptr) + aligned) == s->cur && s->base != ptr) {
        s->cur = static_cast<char*>(ptr);
        return;
    }
    FUN_141507190(s, ptr, aligned);
}
}   // namespace f4m_1419e1c40

// @f4 0x1419e1cb0
namespace f4m_1419e1cb0 {
struct CmpLess
{
    void* m_pContext;
};

void FUN_1419e1cf0(void* pArr, int iLow, int iHigh, CmpLess cmpLess);

void FUN_1419e1cb0(void* pArr, int iSize, CmpLess cmpLess)
{
    if (iSize > 1)
        FUN_1419e1cf0(pArr, 0, iSize - 1, cmpLess);
}
}   // namespace f4m_1419e1cb0

// @f4 0x1419e1cf0
namespace f4m_1419e1cf0 {
namespace
{
// Orders jacobian grid cells by their priority byte.  src: PDB name; layout from the code (8-byte entries, priority at +4)
struct JacGridPrioritySorter
{
    struct Cell
    {
        uint32_t uiData;
        uint8_t ucPriority;
        uint8_t pad05[3];
    };

    bool operator()(unsigned char a, unsigned char b) const { return m_cells[a].ucPriority < m_cells[b].ucPriority; }

    const Cell* m_cells;
};
}

// hkAlgorithm::quickSortRecursive<unsigned char, JacGridPrioritySorter> (Havok's hkSort.inl).
// src: PC_PDB_2019 0x1419e1cf0
void FUN_1419e1cf0(unsigned char* pArr, int d, int h, JacGridPrioritySorter cmpLess)
{
    int i, j;
    unsigned char zal;
begin:
    i = h;
    j = d;
    zal = pArr[(d + h) >> 1];
    do
    {
        while (cmpLess(pArr[j], zal)) j++;
        while (cmpLess(zal, pArr[i])) i--;
        if (i >= j)
        {
            if (i != j)
            {
                unsigned char t = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = t;
            }
            i--;
            j++;
        }
    } while (j <= i);
    if (d < i) FUN_1419e1cf0(pArr, d, i, cmpLess);
    if (j < h)
    {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_1419e1cf0

// @f4 0x1419e1dd0
namespace f4m_1419e1dd0 {
// src: PDB 1.10.155
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Elem_141ac7db0 { uint64_t raw; };

void quickSortRecursive_1419e1dd0(
    Elem_141ac7db0* pArr,
    int d,
    int h,
    bool (*cmpLess)(const Elem_141ac7db0&, const Elem_141ac7db0&))
{
    int i, j;
    __declspec(align(16)) Elem_141ac7db0 str;

begin:
    i = h;
    j = d;
    str = pArr[(d + h) >> 1];

    do {
        while (cmpLess(pArr[j], str)) j++;
        while (cmpLess(str, pArr[i])) i--;

        if (i >= j) {
            if (i != j) {
                Elem_141ac7db0 zal = pArr[i];
                pArr[i] = pArr[j];
                pArr[j] = zal;
            }
            i--;
            j++;
        }
    } while (j <= i);

    if (d < i) {
        quickSortRecursive_1419e1dd0(pArr, d, i, cmpLess);
    }
    if (j < h) {
        d = j;
        goto begin;
    }
}
}   // namespace f4m_1419e1dd0

// @f4 0x1419e1f90
namespace f4m_1419e1f90 {
class hkMemoryAllocator
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void* bufAlloc(int& reqNumBytesInOut);  // 18

	template <class T> T* _bufAlloc(int& reqNumInOut)
	{
		const int SIZE_ELEM = sizeof(T);
		int n = reqNumInOut * SIZE_ELEM;
		void* p = bufAlloc(n);
		reqNumInOut = n / SIZE_ELEM;
		return static_cast<T*>(p);
	}
};

extern hkMemoryAllocator DAT_14382a4d0;  // container heap allocator

struct hkContainerHeapAllocator
{
	static hkMemoryAllocator& get() { return DAT_14382a4d0; }
};

template <class T, class Allocator> class hkArray
{
public:
	enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
	hkArray(int n);
	T* m_data;
	int m_size;
	int m_capacityAndFlags;
};

// src: PC_PDB_2019 0x1419e1f90
template <>
hkArray<unsigned char, hkContainerHeapAllocator>::hkArray(int n)
{
	m_data = 0;
	m_size = 0;
	m_capacityAndFlags = DONT_DEALLOCATE_FLAG;
	const int size = n;
	unsigned char* p = 0;
	if (n)
		p = hkContainerHeapAllocator::get()._bufAlloc<unsigned char>(n);
	m_data = p;
	m_size = size;
	m_capacityAndFlags = n ? n : DONT_DEALLOCATE_FLAG;
}
}   // namespace f4m_1419e1f90
