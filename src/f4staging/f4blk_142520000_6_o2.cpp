// src/f4staging/f4blk_142520000_6_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x142526f00
namespace f4m_142526f00 {
// Vtables of the line of sight filter interface and of the triangle flag adapter.  src: RTTI
extern const unsigned char DAT_142d32b08[];
extern const unsigned char DAT_143031ea0[];
// The pathing singleton.  src: PDB 1.10.155
extern void* DAT_1458ceb18;

struct CheckLineOfSightFilter_vtbl;
struct CheckLineOfSightFilter {
    CheckLineOfSightFilter_vtbl* __vftable;
};

struct BSNavmeshFlagFilters;
struct BSPathingLocation;

// Adapts the triangle flag filters of a request for the line of sight test.  src: PDB 1.10.155
struct CheckLineOfSightTriangleFlagFiltersAdapter : CheckLineOfSightFilter {
    const BSNavmeshFlagFilters* rFlagFilters;
};

// Block state of a small inline array.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocatorCore {
    uint32_t uiAllocSize : 31;
    uint32_t uiUsingInternalBuffer : 1;
    union BufferValue {
        uint8_t InternalA[8];
        void* pExternal;
    } Buffer;
};

// The inline storage of a small array, overlaid by the block state.  src: PDB 1.10.155
union BSTArrayExtendedBuffer {
    BSTSmallArrayHeapAllocatorCore Core;
    uint8_t BufferSpaceExtension[0x48];
};

// The block of a small inline array.  src: PDB 1.10.155
struct BSTSmallArrayHeapAllocator {
    BSTArrayExtendedBuffer ExtendedBuffer;
};

// A forced or forbidden navmesh flag with the cost of every outcome.  src: PDB 1.10.155
struct FlagCosts {
    uint32_t uiFlag;
    float fHasFlagCost;
    float fDoesntHaveFlagCost;
    float fChangedFlagCost;
};

// The inline four-entry flag cost array of a filter set.  src: PDB 1.10.155
struct FlagCostsArray : BSTSmallArrayHeapAllocator, BSTArrayBase {
};

// The navmesh flags a search must have and must not have.  src: PDB 1.10.155
struct BSNavmeshFlagFilters {
    FlagCostsArray FlagCostsA;
    uint32_t uiMustHaveFlags;
    uint32_t uiCantHaveFlags;
};

// One intrusive smart pointer, only read here.  src: PDB 1.10.155
struct BSTSmartPointerValue {
    void* pPtr;
};

// Builds and validates paths on the navmesh.  src: PDB 1.10.155
struct BSPathBuilder {
    char pad_00[0x38];
    BSTSmartPointerValue spRequest;
    BSTSmartPointerValue spSolution;

    bool TryBuildStraightPath(BSPathingLocation* aStartLocation, BSPathingLocation* aGoalLocation);
};

// Array count constructor and destructor.  src: BSTArray.h
void FUN_141b10d00(BSTArrayBase* apCount);
void FUN_141b10fc0(BSTArrayBase* apCount);

// Frees the block of a small array allocator.  src: PDB 1.10.155
void FUN_141b11be0(BSTSmallArrayHeapAllocatorCore* apCore);

// Fills the flag filters from the current request.  src: PDB 1.10.155
void FUN_142529720(BSTSmartPointerValue* apRequest, BSNavmeshFlagFilters* apFilters);

// Builds a straight path between two locations.  src: PDB 1.10.155
bool FUN_142492330(void* apPathing, void* apStart, void* apGoal, void* apRequest,
                   CheckLineOfSightFilter* apFilter, void* apSolution);

// Tries a straight line between the start and the goal, filtered by the request's flags.  src: PDB 1.10.155
bool BSPathBuilder::TryBuildStraightPath(BSPathingLocation* aStartLocation, BSPathingLocation* aGoalLocation)
{
    CheckLineOfSightTriangleFlagFiltersAdapter triangleFlagsAdapter;
    BSNavmeshFlagFilters flagFilters;
    BSTSmallArrayHeapAllocatorCore* pCore;
    bool result;

    pCore = &flagFilters.FlagCostsA.ExtendedBuffer.Core;
    pCore->uiAllocSize = 0;
    pCore->uiUsingInternalBuffer = 1;
    FUN_141b10d00(&flagFilters.FlagCostsA);
    flagFilters.uiMustHaveFlags = 0;
    flagFilters.uiCantHaveFlags = 0;
    FUN_142529720(&this->spRequest, &flagFilters);
    triangleFlagsAdapter.__vftable = (CheckLineOfSightFilter_vtbl*)DAT_143031ea0;
    triangleFlagsAdapter.rFlagFilters = &flagFilters;
    result = FUN_142492330(DAT_1458ceb18, aStartLocation, aGoalLocation, this->spRequest.pPtr,
                           &triangleFlagsAdapter, this->spSolution.pPtr);
    triangleFlagsAdapter.__vftable = (CheckLineOfSightFilter_vtbl*)DAT_142d32b08;
    if (pCore->uiUsingInternalBuffer != 0 || pCore->Buffer.pExternal != nullptr)
    {
        FUN_141b11be0(pCore);
        flagFilters.FlagCostsA.size = 0;
    }
    FUN_141b10fc0(&flagFilters.FlagCostsA);
    return result;
}
}   // namespace f4m_142526f00
