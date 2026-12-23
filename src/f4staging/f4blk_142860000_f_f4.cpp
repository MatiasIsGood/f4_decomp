// src/f4staging/f4blk_142860000_f_f4.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14286f3e0
namespace f4m_14286f3e0 {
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
}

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
// src: PC_PDB_2019 0x14286f3e0
template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject)
{
    MemoryContextScope memoryContext(30);
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>& rObjectA = arJobData.DynamicObjectA;
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>& rBoundsA = arJobData.DynamicBoundsA;
    for (uint32_t uiIndex = _InterlockedExchangeAdd(&DAT_146732708, 1); uiIndex < DAT_146732718.size;
         uiIndex = _InterlockedExchangeAdd(&DAT_146732708, 1))
    {
        QueryData& rQuery = DAT_146732718.pData[uiIndex];
        rQuery.pJobData = &arJobData;
        rQuery.uiObjectStart = rObjectA.GetSize();
        rQuery.uiBoundsStart = DAT_1467326d9 == true ? rBoundsA.GetSize() : 0;
        rQuery.bVisible = DAT_1458d0aa8->ExecuteDynamicObjectQuery(rQuery.pObject, DAT_1467326d0, apUmbraObject, DAT_1467326d8, false,
                                                                   &rObjectA, DAT_1467326d9 == true ? &rBoundsA : 0);
        rQuery.uiObjectCount = rObjectA.GetSize() - rQuery.uiObjectStart;
        rQuery.uiBoundsCount = DAT_1467326d9 == true ? rBoundsA.GetSize() - rQuery.uiBoundsStart : 0;
    }
}

template void ExecuteQueries<Umbra::OcclusionBuffer>(JobData& arJobData, const Umbra::OcclusionBuffer* apUmbraObject);
}
}   // namespace f4m_14286f3e0

// @f4 0x14286f520
namespace f4m_14286f520 {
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
}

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
// src: PC_PDB_2019 0x14286f520
template <class T>
void ExecuteQueries(JobData& arJobData, const T* apUmbraObject)
{
    MemoryContextScope memoryContext(30);
    BSTArray<BSPreCulledObjects::ObjectRecord, BSTArrayHeapAllocator>& rObjectA = arJobData.DynamicObjectA;
    BSTArray<Umbra::Vector3, BSTArrayHeapAllocator>& rBoundsA = arJobData.DynamicBoundsA;
    for (uint32_t uiIndex = _InterlockedExchangeAdd(&DAT_146732708, 1); uiIndex < DAT_146732718.size;
         uiIndex = _InterlockedExchangeAdd(&DAT_146732708, 1))
    {
        QueryData& rQuery = DAT_146732718.pData[uiIndex];
        rQuery.pJobData = &arJobData;
        rQuery.uiObjectStart = rObjectA.GetSize();
        rQuery.uiBoundsStart = DAT_1467326d9 == true ? rBoundsA.GetSize() : 0;
        rQuery.bVisible = DAT_1458d0aa8->ExecuteDynamicObjectQuery(rQuery.pObject, DAT_1467326d0, apUmbraObject, DAT_1467326d8, false,
                                                                   &rObjectA, DAT_1467326d9 == true ? &rBoundsA : 0);
        rQuery.uiObjectCount = rObjectA.GetSize() - rQuery.uiObjectStart;
        rQuery.uiBoundsCount = DAT_1467326d9 == true ? rBoundsA.GetSize() - rQuery.uiBoundsStart : 0;
    }
}

template void ExecuteQueries<Umbra::ShadowCullerExt>(JobData& arJobData, const Umbra::ShadowCullerExt* apUmbraObject);
}
}   // namespace f4m_14286f520
