// src/f4staging/f4blk_142860000_e_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x14286e0f0
namespace f4m_14286e0f0 {
void FUN_14286e110();

void FUN_14286e0f0(void)
{
    FUN_14286e110();
    return;
}
}   // namespace f4m_14286e0f0

// @f4 0x14286e100
namespace f4m_14286e100 {
void FUN_14286e110();

void FUN_14286e100(void)
{
    FUN_14286e110();
    return;
}
}   // namespace f4m_14286e100

// @f4 0x14286e110
namespace f4m_14286e110 {
struct BSComputeShader
{
    uint8_t pad00[0x2c];
    volatile uint32_t uiSize; // ComputeShaderMap.uiSize // src: PDB 1.10.155
    uint32_t uiFree; // ComputeShaderMap.uiFree // src: PDB 1.10.155

    void FreeComputeShaders(); // src: PDB 1.10.155
};

extern BSComputeShader* DAT_1467326a0;
extern BSComputeShader* DAT_1467326a8;
extern BSComputeShader* DAT_1467326b0;
extern BSComputeShader* DAT_1467326b8;

struct BSMeshCombinerComputeShader
{
    static void ClearShaders();
};

// src: PC_PDB_2019 0x14286e110
void BSMeshCombinerComputeShader::ClearShaders()
{
    BSComputeShader* shader = DAT_1467326a0;
    if (shader && shader->uiSize != shader->uiFree)
        shader->FreeComputeShaders();

    shader = DAT_1467326a8;
    if (shader && shader->uiSize != shader->uiFree)
        shader->FreeComputeShaders();

    shader = DAT_1467326b0;
    if (shader && shader->uiSize != shader->uiFree)
        shader->FreeComputeShaders();

    shader = DAT_1467326b8;
    if (shader && shader->uiSize != shader->uiFree)
        shader->FreeComputeShaders();
}
}   // namespace f4m_14286e110

// @f4 0x14286e190
namespace f4m_14286e190 {
extern uint32_t DAT_1438c99b8;
void FUN_14286e110();

// Stores the value in the global at 0x1438c99b8, then runs FUN_14286e110.
void FUN_14286e190(uint32_t value)
{
    DAT_1438c99b8 = value;
    FUN_14286e110();
}
}   // namespace f4m_14286e190

// @f4 0x14286e1b0
namespace f4m_14286e1b0 {
// A preprocessor define handed to the shader compiler (the layout of D3D_SHADER_MACRO): name and value.
struct ShaderMacro
{
	const char* m_name;        // 00
	const char* m_definition;  // 08
};

int FormatTextBuffer(char* a_buffer, size_t a_size, const char* a_format, ...);

// The thread-group size, as a power of two.
extern int DAT_1438c99b8;
// The text of the group size define, written here.
extern char DAT_1467326c0[10];
// The names of the five optional defines, one per flag bit.
extern const char* DAT_1438c99c0[5];

// Fills the defines of a compute shader variant: GROUP_DIM_X with the group size, then one define per flag bit set
// (bits 0 to 4), and ends the list with an empty name.
void FUN_14286e1b0(unsigned int a_flags, ShaderMacro* a_defines)
{
	unsigned int count = 1;
	a_defines[0].m_name = "GROUP_DIM_X";
	FormatTextBuffer(DAT_1467326c0, 10, "%u", 1 << DAT_1438c99b8);
	a_defines[0].m_definition = DAT_1467326c0;
	if (a_flags & 1)
	{
		a_defines[1].m_name = DAT_1438c99c0[0];
		a_defines[1].m_definition = "";
		count = 2;
	}
	if (a_flags & 2)
	{
		a_defines[count].m_name = DAT_1438c99c0[1];
		a_defines[count].m_definition = "";
		++count;
	}
	if (a_flags & 4)
	{
		a_defines[count].m_name = DAT_1438c99c0[2];
		a_defines[count].m_definition = "";
		++count;
	}
	if (a_flags & 8)
	{
		a_defines[count].m_name = DAT_1438c99c0[3];
		a_defines[count].m_definition = "";
		++count;
	}
	if (a_flags & 0x10)
	{
		a_defines[count].m_name = DAT_1438c99c0[4];
		a_defines[count].m_definition = "";
		++count;
	}
	a_defines[count].m_name = 0;
}
}   // namespace f4m_14286e1b0

// @f4 0x14286e2d0
namespace f4m_14286e2d0 {
extern int DAT_1438c99b8;
extern const char* DAT_1438c99e8;
extern const char* DAT_1438c99f0;
extern const char* DAT_1438c99f8;
extern const char DAT_142c4bb83[];
extern const char DAT_142c4bde0[];
extern char DAT_1467326c0[16];

int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* fmt, ...); // src: symbol in executable

struct Entry
{
    const char* name;
    const char* value;
};

void FUN_14286e2d0(unsigned int flags, Entry* out)
{
    unsigned int idx = 1;
    out[0].name = "GROUP_DIM_X";
    FormatTextBuffer(DAT_1467326c0, 10, DAT_142c4bde0, 1u << DAT_1438c99b8);
    out[0].value = DAT_1467326c0;
    if (flags & 1u)
    {
        out[idx].name = DAT_1438c99e8;
        out[idx].value = DAT_142c4bb83;
        ++idx;
    }
    if (flags & 2u)
    {
        out[idx].name = DAT_1438c99f0;
        out[idx].value = DAT_142c4bb83;
        ++idx;
    }
    if (flags & 4u)
    {
        out[idx].name = DAT_1438c99f8;
        out[idx].value = DAT_142c4bb83;
        ++idx;
    }
    out[idx].name = nullptr;
}
}   // namespace f4m_14286e2d0

// @f4 0x14286e3b0
namespace f4m_14286e3b0 {
extern "C" int FUN_1400431d0(char* buffer, uint64_t size, const char* format, ...);
extern "C" uint32_t DAT_1438c99b8;
extern "C" char DAT_1467326c0[];
extern "C" const char DAT_142c4bde0[];
extern "C" const char DAT_142c4bb83[];

struct Cls_14286e3b0 {
    const char* unk00;
    char* unk08;
    const char* unk10;
    const char* unk18;
    uint64_t unk20;
    uint64_t unk28;
};

extern "C" void FUN_14286e3b0(uint32_t flag, Cls_14286e3b0* self)
{
    self->unk00 = "GROUP_DIM_X";
    uint32_t shift = DAT_1438c99b8;
    uint32_t value = 1U << shift;
    char* buffer = DAT_1467326c0;
    FUN_1400431d0(buffer, 0xa, DAT_142c4bde0, value);
    self->unk08 = buffer;
    if (flag != 0) {
        self->unk10 = nullptr;
        self->unk18 = nullptr;
    } else {
        self->unk10 = "ADD_COLOR_ATTRIBUTE";
        self->unk18 = DAT_142c4bb83;
    }
    self->unk20 = 0;
    self->unk28 = 0;
}
}   // namespace f4m_14286e3b0

// @f4 0x14286e550
namespace f4m_14286e550 {
// mov byte ptr [rip -> DAT_1467326da], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_1467326da; }

void FUN_14286e550(char v)
{
    DAT_1467326da = v;
}
}   // namespace f4m_14286e550

// @f4 0x14286e560
namespace f4m_14286e560 {
extern uint8_t DAT_1467326da;

uint32_t FUN_14286e560()
{
    return DAT_1467326da;
}
}   // namespace f4m_14286e560

// @f4 0x14286e570
namespace f4m_14286e570 {
extern uint8_t DAT_1467326db;

uint32_t FUN_14286e570()
{
    return DAT_1467326db;
}
}   // namespace f4m_14286e570

// @f4 0x14286e780
namespace f4m_14286e780 {
extern char DAT_1438cc980[];        // MemoryManager cbuffer
extern unsigned int DAT_1438cce00;  // MemoryManager uiinitFence

// src: PC_PDB_2019 (member names)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* buffer, unsigned int* initFence);
};

// Sets the thread's memory context for a scope; Restore puts the previous one back.
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    void Restore() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

namespace BSJobs {
    class JobList {
    public:
        ~JobList();

        void operator delete(void* pMemory) { MemoryManager::GetSingleton().Deallocate(pMemory, false); }
    };
}

template <class T>
class BSTArray {
public:
    // Frees the block; the items need no destruction.
    void ClearAndFree()
    {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }

    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
};

namespace BSDynamicObjectQueryManager {
    class DeferredTasks {
    public:
        void Kill();

        char pad00[0x70];
    };

    // One query set: its deferred tasks and two work arrays.
    struct QuerySet {
        void Kill()
        {
            kTasks.Kill();
            kArrayA.ClearAndFree();
            kArrayB.ClearAndFree();
        }

        DeferredTasks kTasks;      // 00
        BSTArray<void*> kArrayA;   // 70
        BSTArray<void*> kArrayB;   // 88
    };

    void KillSDM();
}

extern BSJobs::JobList* DAT_1467326f0;                     // the query job list
extern BSDynamicObjectQueryManager::QuerySet DAT_1438c9a00;   // the main query set
extern BSDynamicObjectQueryManager::QuerySet DAT_146732730[3];  // the per-stage query sets

// src: PC_PDB_2019 0x14286e780
void BSDynamicObjectQueryManager::KillSDM()
{
    MemoryContextScope kContext(0x1e);
    delete DAT_1467326f0;
    DAT_1467326f0 = 0;
    DAT_1438c9a00.Kill();
    for (unsigned int i = 0; i < 3; ++i)
        DAT_146732730[i].Kill();
    kContext.Restore();
}
}   // namespace f4m_14286e780

// @f4 0x14286e8c0
namespace f4m_14286e8c0 {
uint64_t FUN_14286f660(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1467326e0;

uint64_t FUN_14286e8c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (value1 == value2) {
        return static_cast<uint64_t>(value1);
    }
    DAT_1467326e0 = arg3;
    const uint64_t callResult1 = FUN_14286f660(arg1, arg2, arg3, arg4, arg5, arg6);
    DAT_1467326e0 = 0;
    return callResult1;
}
}   // namespace f4m_14286e8c0

// @f4 0x14286e910
namespace f4m_14286e910 {
uint64_t FUN_14286f7b0(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern uint64_t DAT_1467326e8;

uint64_t FUN_14286e910(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5, uint64_t arg6)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0xc);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    if (value1 == value2) {
        return static_cast<uint64_t>(value1);
    }
    DAT_1467326e8 = arg3;
    const uint64_t callResult1 = FUN_14286f7b0(arg1, arg2, arg3, arg4, arg5, arg6);
    DAT_1467326e8 = 0;
    return callResult1;
}
}   // namespace f4m_14286e910

// @f4 0x14286e960
namespace f4m_14286e960 {
uint64_t FUN_142870ad0(uint64_t);

extern __declspec(thread) uint64_t DAT_146a8d558;

uint64_t FUN_14286e960(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value411 = DAT_146a8d558;
    const uint64_t callResult451 = FUN_142870ad0(value411);
    if (!(callResult451 == 0)) {
        *reinterpret_cast<uint64_t*>(callResult451) = arg1;
        *reinterpret_cast<uint64_t*>(callResult451 + 0x8) = arg2;
    }
    return callResult451;
}
}   // namespace f4m_14286e960

// @f4 0x14286e9b0
namespace f4m_14286e9b0 {
// Inside the thread's memory context 0x1e: asks the thread's current context object (thread-local at +0x1558) for
// a slot in its part at +0x38 (FUN_142870b60) and, if it gets one, records this object there. Real names unknown.

// The thread's current memory context id (a field of the thread-local block).
extern __declspec(thread) uint32_t DAT_146a8c9c0;

// Sets the thread's memory context for a scope.  Reasoned name.
struct MemoryContextScope14286e9b0
{
    MemoryContextScope14286e9b0(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope14286e9b0() { DAT_146a8c9c0 = saved; }

    uint32_t saved;
};

struct ContextPart14286e9b0
{
    void** FUN_142870b60() throw();
};

struct ThreadContext14286e9b0
{
    char unk00[0x38];
    ContextPart14286e9b0 part;   // 38
};

// The thread's current context object (a field of the thread-local block).
extern __declspec(thread) ThreadContext14286e9b0* DAT_146a8d558;

struct Owner14286e9b0
{
    void Register();
};

void Owner14286e9b0::Register()
{
    MemoryContextScope14286e9b0 scope(0x1e);
    if (void** slot = DAT_146a8d558->part.FUN_142870b60())
        *slot = this;
}
}   // namespace f4m_14286e9b0

// @f4 0x14286ea80
namespace f4m_14286ea80 {
extern BSScrapArrayAllocator DAT_146732710;
extern int DAT_146732708;
extern uint32_t DAT_146732720;
extern BSTArrayBase DAT_146732728;

struct Range_14286ea80
{
    char pad00[4];
    uint32_t end;               // 0x04
    uint32_t begin;             // 0x08
};

struct Result_14286ea80
{
    bool found;
};

struct Visitor_14286ea80
{
    Result_14286ea80* result;
};
void FUN_141b10f40(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t newCapacity, uint32_t itemSize);
void FUN_14286fa20(Range_14286ea80* range, Visitor_14286ea80* visitor);

struct Owner_14286ea80
{
    void FUN_14286ea80();

    char pad00[8];
    Range_14286ea80 range;      // 0x08
};

void Owner_14286ea80::FUN_14286ea80()
{
    Range_14286ea80* r = &range;
    DAT_146732708 = 0;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&DAT_146732710);
    FUN_141b10f40(&DAT_146732728, functor, DAT_146732720, r->end - r->begin, 0x28);
    Result_14286ea80 result = {};
    Visitor_14286ea80 visitor;
    visitor.result = &result;
    FUN_14286fa20(r, &visitor);
}
}   // namespace f4m_14286ea80

// @f4 0x14286eb00
namespace f4m_14286eb00 {
// The lambda's call operator, written out as the closure the compiler generates (an empty closure), because the lambda's operator() is itself the target.
// src: PDB 1.10.155 (function name; class, member, method, parameter and enumerator names, layouts)

// Private stand-ins until include/ has the types.

namespace BSContainer
{
// src: PDB 1.10.155 (enumerators)
enum ForEachResult
{
    Stop = 0,
    Continue = 1,
    SkipChildren = 2
};
}

class NiAVObject;

namespace BSDynamicObjectQueryManager
{
class JobData;

// src: PDB 1.10.155 (members and the constructor with its parameter)
struct QueryData
{
    QueryData(NiAVObject* ap3dArg)
        : p3d(ap3dArg), AnyVisible(false), pOwner(0), DynamicObjectIndex(0), DynamicObjectCount(0), DynamicBoundsIndex(0),
          DynamicBoundsCount(0)
    {
    }

    NiAVObject* p3d;
    bool AnyVisible;
    const JobData* pOwner;
    unsigned int DynamicObjectIndex;
    unsigned int DynamicObjectCount;
    unsigned int DynamicBoundsIndex;
    unsigned int DynamicBoundsCount;
};
}

// src: PDB 1.10.155 (the array over the shared BSScrapArray.h and BSTArray.h base types: QAllocSize and Add with its
// parameter); the inline member with its body as the template defines it
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    unsigned int QAllocSize() const { return BlockAllocator::QAllocSize(); }

    unsigned int Add(T&& aValue)
    {
        unsigned int index = AddUninitialized(BSTArrayAllocatorFunctor<BlockAllocator>(this), QAllocSize(), sizeof(T));
        ConstructItems<T&&>(index, 1, static_cast<T&&>(aValue));
        return index;
    }

private:
    template <class ItemArgument>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, ItemArgument aP0)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            new (item) T(static_cast<T&&>(aP0));
            ++item;
        }
    }
};
// src: PDB 1.10.155 (the scrap array)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// the array of queries QueueQueries fills, a global the shared map does not name
extern BSScrapArray<BSDynamicObjectQueryManager::QueryData> DAT_146732710;

// src: PDB 1.10.155 (the closure of QueueQueries's lambda: no members; the name is ours)
struct QueueQueriesLambda
{
    BSContainer::ForEachResult operator()(NiAVObject* const ap3d) const;
};

BSContainer::ForEachResult QueueQueriesLambda::operator()(NiAVObject* const ap3d) const
{
    DAT_146732710.Add(BSDynamicObjectQueryManager::QueryData(ap3d));
    return BSContainer::Continue;
}
}   // namespace f4m_14286eb00

// @f4 0x14286ebc0
namespace f4m_14286ebc0 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern __declspec(thread) void* DAT_146a8d558;
extern void* DAT_1467326e0;
extern void* DAT_1467326e8;
void FUN_14286f3e0(void*, void*);
void FUN_14286f520(void*, void*);

void FUN_14286ebc0(void* apArg1)
{
    DAT_146a8d558 = apArg1;
    if (DAT_1467326e0 != 0)
    {
        FUN_14286f3e0(apArg1, DAT_1467326e0);
        return;
    }
    FUN_14286f520(apArg1, DAT_1467326e8);
}
}   // namespace f4m_14286ebc0

// @f4 0x14286ec00
namespace f4m_14286ec00 {
// Queues the job routine once for each of the three work slots on the job list, then starts the list.

struct WorkSlot
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
	uint64_t unk40;  // 40
	uint64_t unk48;  // 48
	uint64_t unk50;  // 50
	uint64_t unk58;  // 58
	uint64_t unk60;  // 60
	uint64_t unk68;  // 68
	uint64_t unk70;  // 70
	uint64_t unk78;  // 78
	uint64_t unk80;  // 80
	uint64_t unk88;  // 88
	uint64_t unk90;  // 90
	uint64_t unk98;  // 98
};

struct JobList
{
	void FUN_141b503d0(void (*a_job)(void*), void* a_data, uint32_t a_flags);
	void FUN_141b50500(void* a_unk1, void* a_unk2);
};

void FUN_14286ebc0(void* a_data);

extern JobList* DAT_1467326f0;
extern WorkSlot DAT_146732730[3];

void FUN_14286ec00()
{
	WorkSlot* slot = DAT_146732730;
	for (int64_t i = 3; i != 0; --i) {
		DAT_1467326f0->FUN_141b503d0(FUN_14286ebc0, slot, 0);
		++slot;
	}
	DAT_1467326f0->FUN_141b50500(0, 0);
}
}   // namespace f4m_14286ec00

// @f4 0x14286ec70
namespace f4m_14286ec70 {
extern "C" void* DAT_1461e0900;
extern "C" void* DAT_146732700;
extern "C" void* DAT_1467326f0;
extern "C" bool FUN_141d0b400(void* self);
extern "C" void FUN_141d0b410(void* self);
extern "C" void FUN_141b50520(void* self);
extern "C" __declspec(dllimport) uint32_t __stdcall WaitForSingleObjectEx(void* handle, uint32_t milliseconds, int alertable);

extern "C" void FUN_14286ec70()
{
    bool locked = FUN_141d0b400(&DAT_1461e0900);
    WaitForSingleObjectEx(DAT_146732700, 0xFFFFFFFFU, 0);
    FUN_141b50520(DAT_1467326f0);
    if (locked) {
        FUN_141d0b410(&DAT_1461e0900);
    }
}
}   // namespace f4m_14286ec70

// @f4 0x14286ecd0
namespace f4m_14286ecd0 {
class BSFadeNode
{
};

struct BSLight
{
    void AddFadeNode(BSFadeNode* node);
};

struct DeferredTask
{
    BSLight* light;
    BSFadeNode* node;
};

struct TaskBlock
{
    DeferredTask tasks[512];
    TaskBlock* next;
};

class BSDynamicObjectQueryManager
{
public:
    void ProcessDeferredAddFadeNodeToLightTasks();

private:
    TaskBlock* m_blocks;
    void* m_objectList;
    void* m_actorList;
    void* m_lightList;
    void* m_nodeList;
    DeferredTask* m_current;
    unsigned int m_count;
};

// src: PDB 1.10.155
void BSDynamicObjectQueryManager::ProcessDeferredAddFadeNodeToLightTasks()
{
    TaskBlock* block = m_blocks;
    unsigned int count = m_count;
    DeferredTask* task = m_current;
    DeferredTask* end = block->tasks + 512;

    while (count != 0)
    {
        BSFadeNode* node = task->node;
        BSLight* light = task->light;
        --count;
        light->AddFadeNode(node);
        ++task;

        if (task >= end)
        {
            block = block->next;
            if (block != 0)
            {
                task = block->tasks;
                end = block->tasks + 512;
            }
        }
    }
}
}   // namespace f4m_14286ecd0

// @f4 0x14286ed50
namespace f4m_14286ed50 {
struct Pair_14286ed50 {
    void* first;   // 00
    void* second;  // 08
};
void FUN_14285b6b0(void* first, void* second);

// Calls FUN_14285b6b0 with the pair and answers 1.
uint32_t FUN_14286ed50(void* unused, Pair_14286ed50* pair)
{
    FUN_14285b6b0(pair->first, pair->second);
    return 1;
}
}   // namespace f4m_14286ed50

// @f4 0x14286ed70
namespace f4m_14286ed70 {
// FUN_14286ed70
struct Pair_14286ed70 {
    void* first;
    void* second;
};

void FUN_14285b6b0(void* a, void* b);

int FUN_14286ed70(Pair_14286ed70* p)
{
    FUN_14285b6b0(p->first, p->second);
    return 1;
}
}   // namespace f4m_14286ed70

// @f4 0x14286eda0
namespace f4m_14286eda0 {
struct Element;

struct ElementPart
{
	void FUN_1428b9c10(Element* a_owner);
};

struct Element
{
	uint8_t     unk000[0x140];
	ElementPart part;  // 140
};

struct ElementBlock
{
	Element*      items[0x200];  // 0000
	ElementBlock* next;          // 1000
};

class ElementList
{
public:
	void FUN_14286eda0();

	uint8_t       unk00[0x38];
	ElementBlock* firstBlock;  // 38
	uint8_t       unk40[0x20];
	Element**     first;       // 60
	uint32_t      count;       // 68
};

void ElementList::FUN_14286eda0()
{
	ElementBlock* block = firstBlock;
	uint32_t remaining = count;
	Element** it = first;
	Element** end = block->items + 0x200;
	while (remaining) {
		Element* element = *it;
		--remaining;
		element->part.FUN_1428b9c10(element);
		++it;
		if (it >= end) {
			block = block->next;
			if (block) {
				it = block->items;
				end = block->items + 0x200;
			}
		}
	}
}
}   // namespace f4m_14286eda0

// @f4 0x14286ee20
namespace f4m_14286ee20 {
struct Inner_14286ee20 {
    char pad00[0x140];
    char member[1];  // 140
};
void FUN_1428b9c10(void* member, Inner_14286ee20* inner);

// Calls FUN_1428b9c10 for the object the second argument points to; answers 1.
uint32_t FUN_14286ee20(void* unused, Inner_14286ee20** holder)
{
    Inner_14286ee20* inner = *holder;
    FUN_1428b9c10(inner->member, inner);
    return 1;
}
}   // namespace f4m_14286ee20

// @f4 0x14286ee50
namespace f4m_14286ee50 {
struct Object;
struct Type1_0;

struct Object
{
	Type1_0* p0;
};

struct Member140_Type1_0
{
	char data[0x8];
};

struct Type1_0
{
	char pad00[0x140];
	Member140_Type1_0 k140;
};

void FUN_1428b9c10(void*, Type1_0*);

unsigned int FUN_14286ee50(Object* apThis)
{
	FUN_1428b9c10(&apThis->p0->k140, apThis->p0);
	return 1;
}
}   // namespace f4m_14286ee50

// @f4 0x14286ee90
namespace f4m_14286ee90 {
class BSFadeNode;

class BSLight {
public:
    void AddFadeNode(BSFadeNode* fadeNode);
};

class BSShaderPropertyLightData {
public:
    void RemoveFencedLights(BSFadeNode* fadeNode);
};

class BSFadeNode {
public:
    char m_pad[0x140];
    BSShaderPropertyLightData m_lightData;
};

struct AddFadeNodeEntry {
    BSLight* m_light;
    BSFadeNode* m_fadeNode;
};

template <class T, int PageBytes>
struct DeferredPageQueue {
    struct Page {
        T m_items[PageBytes / sizeof(T)];
        Page* m_next;
    };
    Page* m_head;
    char m_pad[0x20];
    T* m_cursor;
    int m_count;
};

struct DeferredQueues {
    DeferredPageQueue<AddFadeNodeEntry, 0x2000> m_add;
    DeferredPageQueue<BSFadeNode*, 0x1000> m_remove;
    char m_pad1[0x30];
};

extern DeferredQueues DAT_146732730[3];
extern DeferredPageQueue<AddFadeNodeEntry, 0x2000> DAT_1438c9a00;
extern DeferredPageQueue<BSFadeNode*, 0x1000> DAT_1438c9a38;

static __forceinline void ProcessAdds(DeferredPageQueue<AddFadeNodeEntry, 0x2000>& q)
{
    DeferredPageQueue<AddFadeNodeEntry, 0x2000>::Page* page = q.m_head;
    AddFadeNodeEntry* entry = q.m_cursor;
    AddFadeNodeEntry* end = page->m_items + 0x2000 / sizeof(AddFadeNodeEntry);
    int remaining = q.m_count;
    while (remaining) {
        remaining--;
        entry->m_light->AddFadeNode(entry->m_fadeNode);
        entry++;
        if (entry >= end) {
            page = page->m_next;
            if (page) {
                entry = page->m_items;
                end = page->m_items + 0x2000 / sizeof(AddFadeNodeEntry);
            }
        }
    }
}

static __forceinline void ProcessRemoves(DeferredPageQueue<BSFadeNode*, 0x1000>& q)
{
    DeferredPageQueue<BSFadeNode*, 0x1000>::Page* page = q.m_head;
    BSFadeNode** entry = q.m_cursor;
    BSFadeNode** end = page->m_items + 0x1000 / sizeof(BSFadeNode*);
    int remaining = q.m_count;
    while (remaining) {
        BSFadeNode* node = *entry;
        remaining--;
        node->m_lightData.RemoveFencedLights(node);
        entry++;
        if (entry >= end) {
            page = page->m_next;
            if (page) {
                entry = page->m_items;
                end = page->m_items + 0x1000 / sizeof(BSFadeNode*);
            }
        }
    }
}

class BSDynamicObjectQueryManager {
public:
    static void ProcessDeferredTasks();
};

// src: PC_PDB_2019 0x14286ee90
void BSDynamicObjectQueryManager::ProcessDeferredTasks()
{
    DeferredQueues* queues = DAT_146732730;
    for (size_t remaining = 3; remaining; remaining--, queues++)
        ProcessAdds(queues->m_add);
    ProcessAdds(DAT_1438c9a00);
    queues = DAT_146732730;
    for (size_t remaining = 3; remaining; remaining--, queues++)
        ProcessRemoves(queues->m_remove);
    ProcessRemoves(DAT_1438c9a38);
}
}   // namespace f4m_14286ee90
