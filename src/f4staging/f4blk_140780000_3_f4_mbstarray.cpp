// src/f4staging/f4blk_140780000_3_f4_mbstarray.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x140783120
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace f4m_140783120 {
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, in use while bit 31 of the capacity word is set)
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() : uiCapacityAndLocal(0x80000000) {}

    unsigned int uiCapacityAndLocal;   // 0x00
    unsigned int uiPad04;
    union
    {
        void* pHeap;
        char cLocal[N];
    };
};

// src: modding community (BSTArray over an allocator and the shared base)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
};

// src: PC_PDB_2019 (BSNavmeshFlagFilters: the filters, then the traversal flags at 0x54)
struct BSNavmeshFlagFilters
{
    struct FlagFilter
    {
        unsigned int uiFlag;
        float fCosts[3];
    };

    BSNavmeshFlagFilters() : uiFilterMask(0), uiFlags(0) {}

    void AddFlag(unsigned int auiFlag, float afCost, float afMinCost, float afMaxCost);
    void AddFlag(unsigned int auiFlag, bool abRequired, bool abForbidden, float afCost, float afMinCost, float afMaxCost);

    BSTArray<FlagFilter, BSTSmallArrayHeapAllocator<0x40> > kFilters;   // 0x00
    unsigned int uiFilterMask;                                          // 0x50
    unsigned int uiFlags;                                               // 0x54
};

// src: PC_PDB_2019 (NavmeshSearchTriangleFlagFilter, 88 bytes: its flag filters)
struct NavmeshSearchTriangleFlagFilter
{
    NavmeshSearchTriangleFlagFilter(float afPreferredCostMultiplier, float afPreferredCostCrossingMultiplier, bool abCanWalk, bool abCanSwim,
        bool abCanFloat, bool abCanFly, float afWaterCostMultiplier, float afWaterCrossingCostMultiplier, bool abLargeActor);

    BSNavmeshFlagFilters FlagFilters;   // 0x00
};

// Sets up the triangle filters for a mover: preferred triangles with their cost multipliers; water, required when it
// cannot walk and forbidden when it can neither swim, fly nor float, with its own multipliers; then the float and
// large-actor flags.
// src: PC_PDB_2019 0x140783120
NavmeshSearchTriangleFlagFilter::NavmeshSearchTriangleFlagFilter(float afPreferredCostMultiplier, float afPreferredCostCrossingMultiplier, bool abCanWalk,
    bool abCanSwim, bool abCanFloat, bool abCanFly, float afWaterCostMultiplier, float afWaterCrossingCostMultiplier, bool abLargeActor)
{
    FlagFilters.AddFlag(2, afPreferredCostMultiplier, 1.0f, afPreferredCostCrossingMultiplier);
    FlagFilters.AddFlag(4, !abCanWalk, !(abCanSwim || abCanFly || abCanFloat), afWaterCostMultiplier, 1.0f, afWaterCrossingCostMultiplier);
    if (!abCanFloat)
        FlagFilters.uiFlags |= 0x10;
    if (abLargeActor)
        FlagFilters.uiFlags |= 1;
}
}   // namespace f4m_140783120
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
