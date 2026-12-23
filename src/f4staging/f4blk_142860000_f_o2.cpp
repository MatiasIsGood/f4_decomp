// src/f4staging/f4blk_142860000_f_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>

// @f4 0x14286f060
namespace f4m_14286f060 {
struct Entry_14286f060
{
    void* object;       // 0x00
    uint8_t active;     // 0x08
    char pad09[0x1f];
};

extern Entry_14286f060* DAT_146732718;
extern uint32_t DAT_146732728;

void FUN_142809ce0(void* object);

void FUN_14286f060()
{
    for (uint32_t i = 0; i < DAT_146732728; ++i) {
        Entry_14286f060* e = &DAT_146732718[i];
        if (e->active)
            FUN_142809ce0(e->object);
    }
}
}   // namespace f4m_14286f060

// @f4 0x14286f0c0
namespace f4m_14286f0c0 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A 16-byte entry gathered into the block list.
struct Unknown14286f0c0Pair {
    uint64_t unk00;
    uint64_t unk08;
};

// A 12-byte entry gathered into the scrap array.
struct Unknown14286f0c0Triple {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

static const uint32_t kUnknown14286f0c0BlockCount = 512;

// One block of the block list.
struct Unknown14286f0c0Block {
    Unknown14286f0c0Pair items[kUnknown14286f0c0BlockCount];
    Unknown14286f0c0Block* next;
};

// A list of entries kept in fixed-size blocks.
struct Unknown14286f0c0List {
    Unknown14286f0c0Block* FUN_141b138a0(uint64_t size);

    Unknown14286f0c0Pair* Allocate()
    {
        if (!current || cursor == current->items + kUnknown14286f0c0BlockCount) {
            Unknown14286f0c0Block* block = freeBlocks;
            if (block) {
                freeBlocks = block->next;
            } else {
                block = FUN_141b138a0(sizeof(Unknown14286f0c0Block));
            }
            if (block) {
                block->next = nullptr;
                *tail = block;
                tail = &block->next;
            }
            current = block;
            cursor = block->items;
            if (!first) {
                first = block;
            }
        }
        Unknown14286f0c0Pair* slot = cursor;
        ++count;
        cursor = slot + 1;
        return slot;
    }

    void Push(const Unknown14286f0c0Pair& item)
    {
        Unknown14286f0c0Pair* slot = Allocate();
        if (slot) {
            *slot = item;
        }
    }

    uint64_t unk00;
    uint64_t unk08;
    Unknown14286f0c0Block** tail;
    Unknown14286f0c0Block* current;
    Unknown14286f0c0Block* freeBlocks;
    Unknown14286f0c0Pair* cursor;
    Unknown14286f0c0Block* first;
    uint32_t count;
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown14286f0c0ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14286f0c0Functor {
    const void* const* vtable;
    Unknown14286f0c0ScrapAllocator* allocator;
};

// A BSScrapArray of triples.
struct Unknown14286f0c0Array {
    Unknown14286f0c0Triple* Data() const { return static_cast<Unknown14286f0c0Triple*>(allocator.data); }

    void Push(const Unknown14286f0c0Triple& item)
    {
        Unknown14286f0c0Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(Unknown14286f0c0Triple));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) Unknown14286f0c0Triple(item);
        }
    }

    Unknown14286f0c0ScrapAllocator allocator;
    BSTArrayBase base;
};

// The owner of the pair and triple tables.
struct Unknown14286f0c0Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    Unknown14286f0c0Pair* pairs;
    uint64_t unk78;
    uint64_t unk80;
    Unknown14286f0c0Triple* triples;
};

// A range of pairs and a range of triples of one source.
struct Unknown14286f0c0Record {
    uint64_t unk00;
    uint64_t unk08;
    Unknown14286f0c0Source* source;
    uint32_t pairStart;
    uint32_t pairCount;
    uint32_t tripleStart;
    uint32_t tripleCount;
};

extern Unknown14286f0c0Record* DAT_146732718;
extern uint32_t DAT_146732728;

// Gathers the pairs of every record into the list and, when an array is given, their triples into the array.
void FUN_14286f0c0(Unknown14286f0c0List* list, Unknown14286f0c0Array* array)
{
    for (uint32_t i = 0; i < DAT_146732728; ++i) {
        Unknown14286f0c0Record* record = &DAT_146732718[i];
        Unknown14286f0c0Source* source = record->source;
        for (uint32_t j = 0; j < record->pairCount; ++j) {
            list->Push(source->pairs[record->pairStart + j]);
        }
        if (array) {
            for (uint32_t j = 0; j < record->tripleCount; ++j) {
                array->Push(source->triples[record->tripleStart + j]);
            }
        }
    }
}
}   // namespace f4m_14286f0c0

// @f4 0x14286f2c0
namespace f4m_14286f2c0 {
class ScrapHeap;

// src: reasoned layout from the allocator and element count.
struct QueryScratchArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase elements;
};

namespace BSDynamicObjectQueryManager
{
class DeferredTasks
{
public:
    void Reset();

private:
    // The members of the deferred task state are not accessed by the manager's reset.
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint64_t unknown48;
    uint64_t unknown50;
    uint64_t unknown58;
    uint64_t unknown60;
    uint64_t unknown68;
};

// src: PC_PDB_2019 JobData, with array fields inferred from the reset.
struct JobArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase elements;

    void Clear()
    {
        if (allocator.data)
            elements.size = 0;
    }
};

class JobData
{
public:
    void Reset()
    {
        deferredTasks.Reset();
        for (size_t index = 0; index < 2; ++index)
            arrays[index].Clear();
    }

    DeferredTasks deferredTasks;
    JobArray arrays[2];
};

void Reset();
}

extern QueryScratchArray DAT_146732710;
extern BSDynamicObjectQueryManager::JobData DAT_1438c9a00;
extern BSDynamicObjectQueryManager::JobData DAT_146732730[3];

// src: PC_PDB_2019 0x14286f2c0
void BSDynamicObjectQueryManager::Reset()
{
    if (DAT_146732710.allocator.data) {
        DAT_146732710.allocator.Deallocate();
        DAT_146732710.elements.size = 0;
    }

    DAT_1438c9a00.Reset();

    for (size_t index = 0; index < 3; ++index)
        DAT_146732730[index].Reset();
}
}   // namespace f4m_14286f2c0

// @f4 0x14286f370
namespace f4m_14286f370 {
struct Object_14286f370 {
    char pad00[0x30];
    int32_t count;  // 30
};
void** FUN_142870b60(Object_14286f370* object);

// Adds a slot (FUN_142870b60), stores the value in it and returns its index.
int32_t FUN_14286f370(Object_14286f370* object, void* value)
{
    void** slot = FUN_142870b60(object);
    if (slot) {
        *slot = value;
    }
    return object->count - 1;
}
}   // namespace f4m_14286f370

// @f4 0x14286f3a0
namespace f4m_14286f3a0 {
extern "C" void* FUN_142870ad0(void* self);

struct Cls_14286f3a0 {
    uint8_t unk00[0x30];
    uint32_t count;
};

extern "C" uint32_t FUN_14286f3a0(Cls_14286f3a0* self, void* a, void* b)
{
    void* p = FUN_142870ad0(self);
    if (p != nullptr) {
        *reinterpret_cast<void**>(p) = a;
        *reinterpret_cast<void**>(static_cast<uint8_t*>(p) + 8) = b;
    }
    return self->count - 1;
}
}   // namespace f4m_14286f3a0

// @f4 0x14286f660
namespace f4m_14286f660 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
};

class NiAVObject;
class NiCamera;

namespace Umbra
{
class ShadowCullerExt;
class OcclusionBuffer;
class Vector3;
}

namespace BSPreCulledObjects
{
struct ObjectRecord;
void TrackVisibility(NiAVObject* apObject);
}

struct BSTScatterTableDefaultHashPolicy;
struct BSTObjectArenaScrapAlloc;
template <class T, class Policy> class BSTSet;
template <class T, class Alloc, unsigned int N> class BSTObjectArena;
template <class T> class BSScrapArray;

namespace BSJobs
{
// src: PC_PDB_2019 (BSJobs::JobList)
class JobList
{
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    void Submit(JobList* apWaitFor, bool abFlag);
    void FUN_141b50520();   // Reset
};
}

namespace BSGraphics
{
// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
public:
    bool FUN_141d0b400();
    void FUN_141d0b410();   // LockForDebugGeometry
};
}

extern BSGraphics::Renderer DAT_1461e0900;   // the renderer

namespace BSPrecomputedVisibility
{
// src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
class MultiCellVisibilityData
{
public:
    bool ExecuteDynamicObjectQuery(NiAVObject* apObject, const NiCamera* apCamera, const Umbra::ShadowCullerExt* apUmbraObject,
                                   bool abFlag, bool abForce,
                                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apObjectA,
                                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* const apBoundsA);
    bool ExecuteDynamicObjectQuery(NiAVObject* apObject, const NiCamera* apCamera, const Umbra::OcclusionBuffer* apUmbraObject,
                                   bool abFlag, bool abForce,
                                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apObjectA,
                                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* const apBoundsA);
};
}

// The visibility data singleton (BSPrecomputedVisibility::MultiCellVisibilityData::pInstance).
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 (BSDynamicObjectQueryManager::DeferredTasks, size only)
class DeferredTasks
{
public:
    char m_data[0x70];
};

// src: PC_PDB_2019 (BSDynamicObjectQueryManager::JobData)
class JobData
{
public:
    DeferredTasks Deferred;                                                          // 00
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> DynamicObjectA; // 70
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator> DynamicBoundsA;                   // 88
};

// One queued object query and where its results went in the job's arrays.
struct QueryData
{
    NiAVObject* pObject;        // 00
    bool bVisible;              // 08
    JobData* pJobData;          // 10
    uint32_t uiObjectStart;     // 18
    uint32_t uiObjectCount;     // 1c
    uint32_t uiBoundsStart;     // 20
    uint32_t uiBoundsCount;     // 24
};

template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject);
}

// src: PC_PDB_2019 (BSDynamicObjectQueryManager_QueryDataArrayScrap, the members used here)
struct BSDynamicObjectQueryManager_QueryDataArrayScrapBlock
{
    BSDynamicObjectQueryManager::QueryData* pData;   // 00
    uint32_t uiAllocSize;                            // 08
};

struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSDynamicObjectQueryManager_QueryDataArrayScrapBlock, BSTArrayBase
{
};

extern const NiCamera* DAT_1467326d0;                                     // camera of the current queries
extern bool DAT_1467326d8;                                                // passed through to each query
extern bool DAT_1467326d9;                                                // collect the dynamic object bounds too
extern volatile long DAT_146732708;                                       // next query to run
extern BSDynamicObjectQueryManager_QueryDataArrayScrap DAT_146732718;     // queued queries

namespace BSDynamicObjectQueryManager
{
typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> VisibleObjectArena;

void QueueQueries(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA);
void ApplyQueryOutput(VisibleObjectArena& arVisibleObjects, BSScrapArray<Umbra::Vector3>* apDynamicObjectBoundsA);
void ProcessDeferredTasks();
void Reset();
}

void FUN_14286ebc0(void* apData);                                         // the worker job: runs queued queries
extern bool DAT_1467326db;                                                // a query is in progress
extern BSJobs::JobList* DAT_1467326f0;                                    // the job list for the workers
extern void* DAT_146732700;                                               // signalled when the workers are done
extern BSDynamicObjectQueryManager::JobData DAT_146732730[3];             // per-worker job data
extern BSDynamicObjectQueryManager::JobData DAT_1438c9a00;                // this thread's job data

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 0x14286f660
template <class T>
void ExecuteQuery(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA, const NiCamera* apCamera,
                  const T* apUmbraObject, bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                  BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA)
{
    DAT_1467326db = true;
    DAT_1467326d0 = apCamera;
    DAT_1467326d8 = aUpdateFadeNodes;
    DAT_1467326d9 = apOUTDynamicObjectBoundsA != 0;
    QueueQueries(aDynamicObjectsA);

    for (uint32_t i = 0; i < 3; ++i)
    {
        DAT_1467326f0->AddJob(FUN_14286ebc0, &DAT_146732730[i], 0);
    }
    DAT_1467326f0->Submit(0, false);

    ExecuteQueries(DAT_1438c9a00, apUmbraObject);

    bool bWasLocked = DAT_1461e0900.FUN_141d0b400();
    WaitForSingleObjectEx(DAT_146732700, 0xFFFFFFFF, 0);
    DAT_1467326f0->FUN_141b50520();
    if (bWasLocked)
    {
        DAT_1461e0900.FUN_141d0b410();
    }

    ApplyQueryOutput(*apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    ProcessDeferredTasks();

    for (uint32_t i = 0; i < DAT_146732718.size; ++i)
    {
        if (DAT_146732718.pData[i].bVisible)
        {
            BSPreCulledObjects::TrackVisibility(DAT_146732718.pData[i].pObject);
        }
    }

    Reset();
    DAT_1467326db = false;
}

template void ExecuteQuery<Umbra::OcclusionBuffer>(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA,
                                                   const NiCamera* apCamera, const Umbra::OcclusionBuffer* apUmbraObject,
                                                   bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                                                   BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
}
}   // namespace f4m_14286f660

// @f4 0x14286f7b0
namespace f4m_14286f7b0 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* hHandle, unsigned long dwMilliseconds, int bAlertable);

extern __declspec(thread) uint32_t DAT_146a8c9c0;   // this thread's memory context

// Switches the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(DAT_146a8c9c0) { DAT_146a8c9c0 = context; }
    ~MemoryContextScope() { DAT_146a8c9c0 = saved; }
    uint32_t saved;
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t GetSize() const { return size; }
};

class NiAVObject;
class NiCamera;

namespace Umbra
{
class ShadowCullerExt;
class OcclusionBuffer;
class Vector3;
}

namespace BSPreCulledObjects
{
struct ObjectRecord;
void TrackVisibility(NiAVObject* apObject);
}

struct BSTScatterTableDefaultHashPolicy;
struct BSTObjectArenaScrapAlloc;
template <class T, class Policy> class BSTSet;
template <class T, class Alloc, unsigned int N> class BSTObjectArena;
template <class T> class BSScrapArray;

namespace BSJobs
{
// src: PC_PDB_2019 (BSJobs::JobList)
class JobList
{
public:
    void AddJob(void (*apFunc)(void*), void* apData, const char* apName);
    void Submit(JobList* apWaitFor, bool abFlag);
    void FUN_141b50520();   // Reset
};
}

namespace BSGraphics
{
// src: PC_PDB_2019 (BSGraphics::Renderer)
class Renderer
{
public:
    bool FUN_141d0b400();
    void FUN_141d0b410();   // LockForDebugGeometry
};
}

extern BSGraphics::Renderer DAT_1461e0900;   // the renderer

namespace BSPrecomputedVisibility
{
// src: PC_PDB_2019 (BSPrecomputedVisibility::MultiCellVisibilityData)
class MultiCellVisibilityData
{
public:
    bool ExecuteDynamicObjectQuery(NiAVObject* apObject, const NiCamera* apCamera, const Umbra::ShadowCullerExt* apUmbraObject,
                                   bool abFlag, bool abForce,
                                   BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>* apObjectA,
                                   BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>* const apBoundsA);
};
}

// The visibility data singleton (BSPrecomputedVisibility::MultiCellVisibilityData::pInstance).
extern BSPrecomputedVisibility::MultiCellVisibilityData* DAT_1458d0aa8;

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 (BSDynamicObjectQueryManager::DeferredTasks, size only)
class DeferredTasks
{
public:
    char m_data[0x70];
};

// src: PC_PDB_2019 (BSDynamicObjectQueryManager::JobData)
class JobData
{
public:
    DeferredTasks Deferred;                                                          // 00
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator> DynamicObjectA; // 70
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator> DynamicBoundsA;                   // 88
};

// One queued object query and where its results went in the job's arrays.
struct QueryData
{
    NiAVObject* pObject;        // 00
    bool bVisible;              // 08
    JobData* pJobData;          // 10
    uint32_t uiObjectStart;     // 18
    uint32_t uiObjectCount;     // 1c
    uint32_t uiBoundsStart;     // 20
    uint32_t uiBoundsCount;     // 24
};

template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject);
}

// src: PC_PDB_2019 (BSDynamicObjectQueryManager_QueryDataArrayScrap, the members used here)
struct BSDynamicObjectQueryManager_QueryDataArrayScrapBlock
{
    BSDynamicObjectQueryManager::QueryData* pData;   // 00
    uint32_t uiAllocSize;                            // 08
};

struct BSDynamicObjectQueryManager_QueryDataArrayScrap : BSDynamicObjectQueryManager_QueryDataArrayScrapBlock, BSTArrayBase
{
};

extern const NiCamera* DAT_1467326d0;                                     // camera of the current queries
extern bool DAT_1467326d8;                                                // passed through to each query
extern bool DAT_1467326d9;                                                // collect the dynamic object bounds too
extern volatile long DAT_146732708;                                       // next query to run
extern BSDynamicObjectQueryManager_QueryDataArrayScrap DAT_146732718;     // queued queries

namespace BSDynamicObjectQueryManager
{
typedef BSTObjectArena<BSPreCulledObjects::ObjectRecord, BSTObjectArenaScrapAlloc, 512> VisibleObjectArena;

void QueueQueries(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA);
void ApplyQueryOutput(VisibleObjectArena& arVisibleObjects, BSScrapArray<Umbra::Vector3>* apDynamicObjectBoundsA);
void ProcessDeferredTasks();
void Reset();
}

void FUN_14286ebc0(void* apData);                                         // the worker job: runs queued queries
extern bool DAT_1467326db;                                                // a query is in progress
extern BSJobs::JobList* DAT_1467326f0;                                    // the job list for the workers
extern void* DAT_146732700;                                               // signalled when the workers are done
extern BSDynamicObjectQueryManager::JobData DAT_146732730[3];             // per-worker job data
extern BSDynamicObjectQueryManager::JobData DAT_1438c9a00;                // this thread's job data

namespace BSDynamicObjectQueryManager
{
// src: PC_PDB_2019 0x14286f7b0
template <class T>
void ExecuteQuery(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA, const NiCamera* apCamera,
                  const T* apUmbraObject, bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                  BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA)
{
    DAT_1467326db = true;
    DAT_1467326d0 = apCamera;
    DAT_1467326d8 = aUpdateFadeNodes;
    DAT_1467326d9 = apOUTDynamicObjectBoundsA != 0;
    QueueQueries(aDynamicObjectsA);

    for (uint32_t i = 0; i < 3; ++i)
    {
        DAT_1467326f0->AddJob(FUN_14286ebc0, &DAT_146732730[i], 0);
    }
    DAT_1467326f0->Submit(0, false);

    ExecuteQueries(DAT_1438c9a00, apUmbraObject);

    bool bWasLocked = DAT_1461e0900.FUN_141d0b400();
    WaitForSingleObjectEx(DAT_146732700, 0xFFFFFFFF, 0);
    DAT_1467326f0->FUN_141b50520();
    if (bWasLocked)
    {
        DAT_1461e0900.FUN_141d0b410();
    }

    ApplyQueryOutput(*apOUTVisibleObjects, apOUTDynamicObjectBoundsA);
    ProcessDeferredTasks();

    for (uint32_t i = 0; i < DAT_146732718.size; ++i)
    {
        if (DAT_146732718.pData[i].bVisible)
        {
            BSPreCulledObjects::TrackVisibility(DAT_146732718.pData[i].pObject);
        }
    }

    Reset();
    DAT_1467326db = false;
}

template void ExecuteQuery<Umbra::ShadowCullerExt>(const BSTSet<NiAVObject*, BSTScatterTableDefaultHashPolicy>& aDynamicObjectsA,
                                                   const NiCamera* apCamera, const Umbra::ShadowCullerExt* apUmbraObject,
                                                   bool aUpdateFadeNodes, VisibleObjectArena* apOUTVisibleObjects,
                                                   BSScrapArray<Umbra::Vector3>* const apOUTDynamicObjectBoundsA);
}
}   // namespace f4m_14286f7b0

// @f4 0x14286f900
namespace f4m_14286f900 {
struct ChunkedQueueEntry_14286f900
{
    void* item;
    uint64_t arg;
};

struct ChunkedQueue_14286f900
{
    uint8_t* chunk;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    ChunkedQueueEntry_14286f900* cursor;
    uint32_t remaining;
};

void FUN_14285b6b0(void* item, uint64_t arg);

int FUN_14286f900(ChunkedQueue_14286f900* queue)
{
    uint8_t* chunk = queue->chunk;
    ChunkedQueueEntry_14286f900* cursor = queue->cursor;
    uint32_t remaining = queue->remaining;
    uint8_t* chunkEnd = chunk + 0x2000;

    while (remaining != 0)
    {
        --remaining;
        FUN_14285b6b0(cursor->item, cursor->arg);
        ++cursor;
        if ((uint8_t*)cursor >= chunkEnd)
        {
            chunk = *(uint8_t**)(chunk + 0x2000);
            if (chunk != 0)
            {
                cursor = (ChunkedQueueEntry_14286f900*)chunk;
                chunkEnd = chunk + 0x2000;
            }
        }
    }

    return 1;
}
}   // namespace f4m_14286f900

// @f4 0x14286fa00
namespace f4m_14286fa00 {
void FUN_14286fa20(void* self, void** value);

void FUN_14286fa00(void* self, void* value)
{
    void* saved = value;
    FUN_14286fa20((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_14286fa00

// @f4 0x14286fa20
namespace f4m_14286fa20 {
class NiAVObject;

// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown14286fa20Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

struct Unknown14286fa20JobData;

// One object to query.  src: PC_PDB_2019 (BSDynamicObjectQueryManager::QueryData)
struct Unknown14286fa20QueryData {
    explicit Unknown14286fa20QueryData(NiAVObject* ap3d)
        : p3d(ap3d), AnyVisible(false), pOwner(nullptr), DynamicObjectIndex(0), DynamicObjectCount(0), DynamicBoundsIndex(0), DynamicBoundsCount(0)
    {
    }

    NiAVObject* p3d;
    bool AnyVisible;
    const Unknown14286fa20JobData* pOwner;
    uint32_t DynamicObjectIndex;
    uint32_t DynamicObjectCount;
    uint32_t DynamicBoundsIndex;
    uint32_t DynamicBoundsCount;
};

// A BSScrapArray<BSDynamicObjectQueryManager::QueryData>.
class Unknown14286fa20QueryArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void Add(const Unknown14286fa20QueryData& item)
    {
        Unknown14286fa20Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(Unknown14286fa20QueryData));
        functor.vtable = DAT_142c496c8;
        new (static_cast<Unknown14286fa20QueryData*>(data) + index) Unknown14286fa20QueryData(item);
    }
};

// The objects of the frame's queries.
extern Unknown14286fa20QueryArray DAT_146732710;

// One entry of a BSTSet<NiAVObject*>; a free entry has no next pointer.  src: PC_PDB_2019 (BSTScatterTableEntry)
struct Unknown14286fa20Entry {
    NiAVObject* key;
    Unknown14286fa20Entry* next;
};

// A position in the set: the entry and the end of the table.
struct Unknown14286fa20Iterator {
    Unknown14286fa20Iterator(Unknown14286fa20Entry* entry, Unknown14286fa20Entry* last) : entry(entry), last(last) {}

    bool SkipEntry() const { return entry < last && !entry->next; }

    Unknown14286fa20Iterator& operator++()
    {
        do {
            ++entry;
        } while (entry < last && !entry->next);
        return *this;
    }
    bool operator!=(Unknown14286fa20Entry* other) const { return entry != other; }

    Unknown14286fa20Entry* entry;
    Unknown14286fa20Entry* last;
};

// The lambda: queues a query for the object.
struct Unknown14286fa20Func {
};

// A BSTSet<NiAVObject*>.  src: PC_PDB_2019 (BSTScatterTableBase)
class Unknown14286fa20 {
public:
    Unknown14286fa20Iterator begin()
    {
        Unknown14286fa20Iterator it(nullptr, nullptr);
        if (table) {
            it.entry = table;
            it.last = table + capacity;
            while (it.SkipEntry()) {
                ++it.entry;
            }
        }
        return it;
    }
    Unknown14286fa20Entry* end()
    {
        Unknown14286fa20Entry* last;
        if (table) {
            last = table + capacity;
        } else {
            last = nullptr;
        }
        return last;
    }

    void FUN_14286fa20(Unknown14286fa20Func& aFunctor);

    uint32_t traits;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Unknown14286fa20Entry* sentinel;
    uint64_t allocator;
    Unknown14286fa20Entry* table;
};

// Calls the functor on every object of the set: each one gets a query.  src: PC_PDB_2019 0x14286fa20
void Unknown14286fa20::FUN_14286fa20(Unknown14286fa20Func& aFunctor)
{
    Unknown14286fa20Iterator it = begin();
    Unknown14286fa20Entry* last = end();
    for (; it != last; ++it) {
        DAT_146732710.Add(Unknown14286fa20QueryData(it.entry->key));
    }
}
}   // namespace f4m_14286fa20

// @f4 0x14286fb70
namespace f4m_14286fb70 {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* FUN_14286fb70();
};

void FUN_141b10d00(Member* member);

// Starts empty and constructs the member.
Holder* Holder::FUN_14286fb70()
{
    first = 0;
    second = 0;
    count = 0;
    FUN_141b10d00(&member);
    return this;
}
}   // namespace f4m_14286fb70

// @f4 0x14286fba0
namespace f4m_14286fba0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14286fba0: construct the array allocator and base, then return it.
void* FUN_14286fba0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14286fba0

// @f4 0x14286fbc0
namespace f4m_14286fbc0 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* FUN_141b10d00(BSTArrayBase* base);

PointerListB* FUN_14286fbc0(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    FUN_141b10d00(&self->base);
    return self;
}
}   // namespace f4m_14286fbc0

// @f4 0x14286fbf0
namespace f4m_14286fbf0 {
extern "C" {
void FUN_141b10fd0(void* self);
void FUN_141b10d00(void* self);
}

// FUN_14286fbf0: construct the array allocator and base, then return it.
void* FUN_14286fbf0(void* array)
{
    FUN_141b10fd0(array);
    FUN_141b10d00((char*)array + 0x10);
    return array;
}
}   // namespace f4m_14286fbf0

// @f4 0x14286fcb0
namespace f4m_14286fcb0 {
void FUN_141b10fd0(BSTArrayHeapAllocator* a_allocator);
void FUN_141b10d00(BSTArrayBase* a_base);

// BSTObjectArena<AddFadeNodeToLightTask> / <RemoveFencedLightsTask>. src: PDB 1.10.155
struct ObjectArena
{
    void Init()
    {
        pHead = nullptr;
        pAvail = nullptr;
        pCurrAddPos = nullptr;
        pCurrHeadPos = nullptr;
        pCurr = nullptr;
        Size = 0;
        ppTail = &pHead;
    }

    void* pHead;
    void** ppTail;
    void* pAvail;
    void* pCurrAddPos;
    void* pCurrHeadPos;
    void* pCurr;
    unsigned int Size;
};

// Deferred task storage of JobData. src: PDB 1.10.155
struct DeferredTasks
{
    DeferredTasks()
    {
        addFadeNodeArena.Init();
        removeFencedLightsArena.Init();
    }

    ObjectArena addFadeNodeArena;
    ObjectArena removeFencedLightsArena;
};

// A BSTArray with the heap allocator. src: PDB 1.10.155
struct DynamicArray
{
    DynamicArray()
    {
        FUN_141b10fd0(&allocator);
        FUN_141b10d00(&base);
    }
    ~DynamicArray();

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSDynamicObjectQueryManager::JobData. src: PDB 1.10.155
struct JobData
{
    DeferredTasks Deferred;
    DynamicArray DynamicObjectA;
    DynamicArray DynamicBoundsA;

    JobData* FUN_14286fcb0();
};

// BSDynamicObjectQueryManager::JobData::JobData  // src: PDB 1.10.155
JobData* JobData::FUN_14286fcb0()
{
    Deferred.DeferredTasks::DeferredTasks();
    DynamicObjectA.DynamicArray::DynamicArray();
    DynamicBoundsA.DynamicArray::DynamicArray();
    return this;
}
}   // namespace f4m_14286fcb0

// @f4 0x14286fdb0
namespace f4m_14286fdb0 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14286fdb0();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14286fdb0()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14286fdb0

// @f4 0x14286fde0
namespace f4m_14286fde0 {
struct BSPreCulledObjects_ObjectRecord;  // BSPreCulledObjects::ObjectRecord
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>
struct BSPreCulledObjects_ObjectRecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14286fde0();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSPreCulledObjects_ObjectRecordArray::FUN_14286fde0()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14286fde0

// @f4 0x14286fe20
namespace f4m_14286fe20 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void FUN_14286fe20();
};

void FUN_141b114b0(AllocatorArray* array);
void FUN_141b10fc0(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::FUN_14286fe20()
{
    if (data) {
        FUN_141b114b0(this);
        count.size = 0;
    }
    FUN_141b10fc0(&count);
}
}   // namespace f4m_14286fe20

// @f4 0x14286fe50
namespace f4m_14286fe50 {
struct Umbra_Vector3;  // Umbra::Vector3
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void FUN_141b10fc0(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void FUN_141b11250(BSTArrayHeapAllocator* allocator);

// BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>
struct Umbra_Vector3Array : BSTArrayHeapAllocator, BSTArrayBase {
    void FUN_14286fe50();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Umbra_Vector3Array::FUN_14286fe50()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    FUN_141b10fc0(this);
    FUN_141b11250(this);
}
}   // namespace f4m_14286fe50

// @f4 0x14286fe90
namespace f4m_14286fe90 {
struct Slot_14286fe90 {
    uint64_t f0, f1;
};

struct Block_14286fe90 {
    Slot_14286fe90 slots[512];
    Block_14286fe90* next;
};

struct BlockQueue_14286fe90 {
    Block_14286fe90* head;
    Block_14286fe90** tailPtr;
    Block_14286fe90* tail;
    Block_14286fe90* freeList;
    Slot_14286fe90* writeCur;
    Slot_14286fe90* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_14286fe90* blk);
    void FUN_14286fe90();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_14286fe90::FUN_14286fe90() {
    while (count != 0) {
        ++readCur;
        Slot_14286fe90* end = reinterpret_cast<Slot_14286fe90*>(&head->next);
        if (readCur >= end) {
            Block_14286fe90* next = *reinterpret_cast<Block_14286fe90**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_14286fe90* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_14286fe90* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_14286fe90

// @f4 0x14286ff90
namespace f4m_14286ff90 {
struct Slot_14286ff90 {
    uint64_t f0;
};

struct Block_14286ff90 {
    Slot_14286ff90 slots[512];
    Block_14286ff90* next;
};

struct BlockQueue_14286ff90 {
    Block_14286ff90* head;
    Block_14286ff90** tailPtr;
    Block_14286ff90* tail;
    Block_14286ff90* freeList;
    Slot_14286ff90* writeCur;
    Slot_14286ff90* readCur;
    uint32_t count;

    void FUN_141b137e0(Block_14286ff90* blk);
    void FUN_14286ff90();
};

// src: reasoned name (BlockQueue destructor)
void BlockQueue_14286ff90::FUN_14286ff90() {
    while (count != 0) {
        ++readCur;
        Slot_14286ff90* end = reinterpret_cast<Slot_14286ff90*>(&head->next);
        if (readCur >= end) {
            Block_14286ff90* next = *reinterpret_cast<Block_14286ff90**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            FUN_141b137e0(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block_14286ff90* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        FUN_141b137e0(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block_14286ff90* next = freeList->next;
        FUN_141b137e0(freeList);
        freeList = next;
    }
}
}   // namespace f4m_14286ff90
