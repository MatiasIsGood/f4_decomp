// src/f4staging/f4blk_140780000_d_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14078d2d0
namespace f4m_14078d2d0 {
// The lookup key.  src: reasoned name
struct Key {
    uint8_t m_pad000[0x40];
    uint64_t m_uField40;   // +0x40
};

// The search state.  src: RTTI (NavMeshSearchMultipleGoals)
struct Self {
    uint8_t m_pad000[0x1c0];
    uint32_t* m_pField1c0;   // +0x1c0
    uint8_t m_pad1c8[8];
    uint32_t m_uField1d0;    // +0x1d0
    uint8_t m_pad1d4[4];
    uint32_t m_uField1d8;    // +0x1d8
};

// Finds the key in the id array and records its index.  src: reasoned name
bool FUN_14078d2d0(Self* self, Key* key)
{
    bool found = false;

    for (uint32_t i = 0; i < self->m_uField1d0; i++)
    {
        if (found)
            break;

        if (key->m_uField40 == self->m_pField1c0[i])
        {
            self->m_uField1d8 = i;
            found = true;
        }
    }

    return found;
}
}   // namespace f4m_14078d2d0

// @f4 0x14078d320
namespace f4m_14078d320 {
extern "C" {
extern const void* const DAT_142d003d8[];
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void __fastcall FUN_141b114b0(void* alloc);
void __fastcall FUN_141b10fc0(void* base);
void __fastcall FUN_14251a5e0(void* self);
void __fastcall FUN_141b0f450(void* mm, uint32_t* state);
void __fastcall FUN_141b0f2e0(void* mm, void* ptr, bool aligned);
}

struct ScrapArr_14078d320 {
    void* allocator;
    void* data;
    uint32_t cap;
    uint32_t pad14;
    uint32_t size;

    __forceinline ~ScrapArr_14078d320() {
        if (data) {
            FUN_141b114b0(this);
            size = 0;
        }
        FUN_141b10fc0(&size);
    }
};

struct NavMeshSearchMultipleGoals_14078d320 {
    const void* vftable;
    uint8_t pad08[0x1b0];
    ScrapArr_14078d320 arr;

    void* ScalarDtor(uint32_t flags);
};

// Destroys NavMeshSearchMultipleGoals array and optionally deallocates the instance.
// src: PC_PDB_2019 0x14078d320
void* NavMeshSearchMultipleGoals_14078d320::ScalarDtor(uint32_t flags) {
    vftable = DAT_142d003d8;
    arr.~ScrapArr_14078d320();
    FUN_14251a5e0(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            FUN_141b0f450(DAT_1438cc980, &DAT_1438cce00);
        }
        FUN_141b0f2e0(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_14078d320

// @f4 0x14078d3c0
namespace f4m_14078d3c0 {
uint64_t FUN_14251a590();

extern unsigned char DAT_142d00418[];

uint64_t FUN_14078d3c0(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    FUN_14251a590();
    *reinterpret_cast<uint64_t*>(arg1 + 0x1e0) = arg2;
    *reinterpret_cast<uint64_t*>(arg1 + 0x1e8) = arg4;
    *reinterpret_cast<uint64_t*>(arg1 + 0x1f0) = arg3;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d00418);
    const float value6 = *reinterpret_cast<const float*>(arg2 + 0x178);
    const float value7 = *reinterpret_cast<const float*>(arg2 + 0x8c);
    *reinterpret_cast<float*>(arg1 + 0x1f8) = (value6 + value7);
    const float value9 = *reinterpret_cast<const float*>(arg2 + 0x17c);
    const float value10 = *reinterpret_cast<const float*>(arg2 + 0x8c);
    *reinterpret_cast<float*>(arg1 + 0x1fc) = (value9 + value10);
    return arg1;
}
}   // namespace f4m_14078d3c0

// @f4 0x14078d460
namespace f4m_14078d460 {
struct DispatchObject14078d460 { const void* dispatch; };
extern const char DAT_142d00418[];
void FUN_14251a5e0(DispatchObject14078d460* self);

void FUN_14078d460(DispatchObject14078d460* self)
{
    self->dispatch = DAT_142d00418;
    FUN_14251a5e0(self);
}
}   // namespace f4m_14078d460

// @f4 0x14078d860
namespace f4m_14078d860 {
// External routines used by this search.
void FUN_1406d84d0(void* p);                       // avoid-node array DecRefCount
void FUN_141b11be0(void* p);                       // small-array allocator Deallocate
void FUN_141b10fc0(void* p);                       // BSTArrayBase destructor
void FUN_140783350(void* p);                       // navmesh smart-pointer array destructor
void FUN_142519dd0(void* filters, const void* request, const void* highLevel, const void* badNodes);
bool FUN_14251a600(void* self, const void* start, const void* goal, void* nodes, void* links, void* filters, const void* navmesh);
void FUN_142519db0(void* p);                       // filter-set base destructor

struct BSFastNavmeshTriLocation { char opaque[32]; };
struct BSFastNavmeshEdgeHandle { char opaque[8]; };
struct BSPathingRequest { char opaque[8]; };
struct BSNavmeshInfo { char opaque[8]; };

template <class T> class BSScrapArray { public: char opaque[32]; };

// A released-by-reference-count array of avoid nodes held by the filter set.
struct BSTArrayRefCountedBSPathingAvoidNode { char opaque[8]; };

// An intrusive-reference-counted target released with an argument of one.
struct IntrusiveRefTarget {
    void* vftable;
    volatile long refCount;
};

// The allocator and array bookkeeping of the small avoid-node array.
struct SmallArrayPart {
    uint32_t flags;
    uint32_t reserved0;
    void* data;
    char inlineStorage[0x38];
    uint32_t size;
    char tail[8];
};

// Layout of the filter set built by the constructor.
struct FiltersLayout {
    char base[0x10];
    char navmeshes[0x128];
    IntrusiveRefTarget* navmeshRef;      // +0x138
    char gap[0x18];
    SmallArrayPart small;                // +0x158
    BSTArrayRefCountedBSPathingAvoidNode* avoidNodes; // +0x1b0
    char tail[8];
};

class NavMeshSearchSLPoint {
    char base[0x1e0];
    const BSPathingRequest* currentRequest;                         // +0x1e0
    const BSScrapArray<const BSNavmeshInfo*>* badNodes;             // +0x1e8
    const BSScrapArray<BSFastNavmeshEdgeHandle>* highLevelSolution; // +0x1f0
public:
    // src: PC_PDB_2019 0x14078d860
    bool BuildPathToSafeStraightLine(BSFastNavmeshTriLocation& arStartNode, BSFastNavmeshTriLocation& arGoalNode, BSScrapArray<BSFastNavmeshTriLocation>& arNodesA, BSScrapArray<BSFastNavmeshEdgeHandle>& arLinksA);
};

bool NavMeshSearchSLPoint::BuildPathToSafeStraightLine(BSFastNavmeshTriLocation& arStartNode, BSFastNavmeshTriLocation& arGoalNode, BSScrapArray<BSFastNavmeshTriLocation>& arNodesA, BSScrapArray<BSFastNavmeshEdgeHandle>& arLinksA)
{
    FiltersLayout filters;
    FUN_142519dd0(&filters, currentRequest, highLevelSolution, badNodes);
    const bool result = FUN_14251a600(this, &arStartNode, &arGoalNode, &arNodesA, &arLinksA, &filters, 0);

    if (filters.avoidNodes)
        FUN_1406d84d0(filters.avoidNodes);
    if ((filters.small.flags & 0x80000000u) || filters.small.data) {
        FUN_141b11be0(&filters.small);
        filters.small.size = 0;
    }
    FUN_141b10fc0(&filters.small.size);
    IntrusiveRefTarget* ref = filters.navmeshRef;
    if (ref) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            typedef void (__fastcall* ReleaseFn)(IntrusiveRefTarget*, int);
            (reinterpret_cast<ReleaseFn*>(ref->vftable))[0](ref, 1);
        }
    }
    FUN_140783350(filters.navmeshes);
    FUN_142519db0(&filters);
    return result;
}
}   // namespace f4m_14078d860
