// src/f4staging/f4blk_142510000_9_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "NiPoint3.h"
#include "Setting.h"
#include <cfloat>
#include <intrin.h>

// @f4 0x142519010
namespace f4m_142519010 {
struct WeightedModifier {
    float fWeight;
    float Value;
};

struct WeightedModifierVisitor {
    struct VTable {
        void* reserved;
        bool (*GetFirst)(WeightedModifierVisitor* self, WeightedModifier& modifier);
        bool (*GetNext)(WeightedModifierVisitor* self, WeightedModifier& modifier);
    }* vftable;
};

bool FUN_142519010(void* self, WeightedModifierVisitor& arVisitor, float& arRetValue)
{
    (void)self;
    WeightedModifier modifier;
    modifier.fWeight = 0.0f;
    bool result = false;
    if (arVisitor.vftable->GetFirst(&arVisitor, modifier))
    {
        float fWeight = modifier.fWeight;
        if (fWeight == 0.0f)
        {
            do
            {
                if (!arVisitor.vftable->GetNext(&arVisitor, modifier))
                    goto done;
                fWeight = modifier.fWeight;
            } while (fWeight == 0.0f);
        }

        arRetValue = modifier.Value;
        if (arVisitor.vftable->GetNext(&arVisitor, modifier))
        {
            do
            {
                float weight = modifier.fWeight;
                if (weight != 0.0f)
                {
                    arRetValue = modifier.Value + arRetValue;
                    fWeight = fWeight + weight;
                }
            } while (arVisitor.vftable->GetNext(&arVisitor, modifier));
        }
        if (fWeight == 0.0f)
            goto done;
        arRetValue = arRetValue / fWeight;
        result = true;
    }
done:
    return result;
}
}   // namespace f4m_142519010

// @f4 0x142519dd0
namespace f4m_142519dd0 {
extern SettingT<INISettingCollection> fPreferredTriangleMultiplierSC;
extern SettingT<INISettingCollection> fAvoidPreferredTriangleMultiplierSC;
extern SettingT<INISettingCollection> fAvoidPreferredTriangleCrossingMultiplierSC;
extern SettingT<INISettingCollection> fBadTriangleMultiplierSC;
extern SettingT<INISettingCollection> fMaxEdgeLengthSC;
extern SettingT<INISettingCollection> fWaterTriangleCostMultiplierSC;
extern SettingT<INISettingCollection> fWaterTriangleCrossingCostMultiplierSC;

static inline float GetSettingFloat(const Setting& arSetting) {
    return arSetting.uValue.f;
}

class BSNavmeshInfo;

struct BSFastNavmeshEdgeHandle {
    uint64_t handle;
};

template <typename T>
class BSScrapArray {
public:
    void* allocator;
    T* data;
    uint32_t capacity;
    uint32_t size;
};

struct BSPathingDoorData {
    uint64_t unk00;
    long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
};

struct BSPathingAvoidNodeArray {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    long refCount;
    void IncRef() { _InterlockedIncrement(&refCount); }
};

template <typename T>
struct NiPointer {
    T* ptr;
    NiPointer(const NiPointer& arOther) : ptr(arOther.ptr) {
        if (arOther.ptr) {
            arOther.ptr->IncRef();
        }
    }
};

template <typename T>
struct BSTSmartPointer {
    T* ptr;
    BSTSmartPointer(const BSTSmartPointer& arOther) : ptr(arOther.ptr) {
        Attach(arOther.ptr);
    }
    void Attach(T* apObject) {
        if (apObject) {
            apObject->IncRef();
        }
        ptr = apObject;
    }
};

struct BSPathingRestrictions {
    BSTSmartPointer<BSPathingAvoidNodeArray> spAvoidNodes;
    NiPoint3 Center;
    float fDistFromCenter;
};

struct BSPathingSearchParameters {
    uint64_t unk00;
    uint16_t unk08;
    uint8_t flags;
    uint8_t pad0b[5];
};

struct BSPathingActorAttributes {
    uint64_t unk00;
    uint64_t unk08;
    NiPointer<BSPathingDoorData> spDoorData;
    uint32_t doorFlags;
    uint8_t flags;
    uint8_t pad1d[3];
};

class BSPathingRequest {
public:
    uint64_t vftable;
    uint64_t refCount;
    uint8_t Start[0x38];
    uint8_t Goal[0x50];
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;

    bool GetLargeCreature() const;
    bool GetAvoidPreferred() const { return ((SearchParameters.flags >> 5) & 1) != 0; }
    bool GetCanSwim() const { return (ActorAttributes.flags & 1) != 0; }
    bool GetCanWalk() const { return ((ActorAttributes.flags >> 1) & 1) != 0; }
    bool GetCanFly() const { return ((ActorAttributes.flags >> 2) & 1) != 0; }
    bool GetCanOpenDoors() const { return ((ActorAttributes.flags >> 3) & 1) != 0; }
};

class BSNavmeshArrayLock {
public:
    BSNavmeshArrayLock(BSScrapArray<BSNavmeshInfo const*> const& arHighLevelSolution);
    uint8_t lockData[0x110];
};

struct NavmeshSearchHighLevelSolutionFilter {
    BSScrapArray<BSNavmeshInfo const*> const* pSolution;
    BSNavmeshArrayLock ArrayLock;

    NavmeshSearchHighLevelSolutionFilter(BSScrapArray<BSNavmeshInfo const*> const& arSolution)
        : pSolution(&arSolution), ArrayLock(arSolution) {}
};

struct NavmeshSearchLedgeFilter {
    uint64_t unk00;
};

struct NavmeshSearchDistFromCenterFilter {
    NiPoint3 const* pCenter;
    float fMaxDistSq;
    uint32_t pad0c;

    NavmeshSearchDistFromCenterFilter(NiPoint3 const& arCenter, float afMaxDist) {
        float fDist = (afMaxDist == FLT_MAX) ? 0.0f : afMaxDist;
        pCenter = &arCenter;
        fMaxDistSq = fDist * fDist;
    }
};

struct NavmeshSearchDoorFilter {
    NiPointer<BSPathingDoorData> spDoorData;
    bool bCanOpenDoors;
    bool bFlag4;
    uint8_t pad0a[6];

    NavmeshSearchDoorFilter(NiPointer<BSPathingDoorData> const& aspData, bool abCanOpen, bool abFlag4)
        : spDoorData(aspData), bCanOpenDoors(abCanOpen), bFlag4(abFlag4) {}
};

struct NavmeshSearchBadNodeFilter {
    BSScrapArray<BSFastNavmeshEdgeHandle> const* pBadNodes;
    float fCostMultiplier;
    uint32_t pad0c;

    NavmeshSearchBadNodeFilter(BSScrapArray<BSFastNavmeshEdgeHandle> const& arBadNodes, float afMult)
        : fCostMultiplier(afMult), pBadNodes(&arBadNodes) {}
};

class NavmeshSearchTriangleFlagFilter {
public:
    NavmeshSearchTriangleFlagFilter(
        float afPrefMult,
        float afPrefCrossMult,
        bool abBit0,
        bool abBit1,
        bool abBit3,
        bool abBit2,
        float afWaterMult,
        float afWaterCrossMult,
        bool abLarge);
    uint8_t filterData[0x58];
};

struct NavmeshSearchAvoidNodeFilter {
    BSTSmartPointer<BSPathingAvoidNodeArray> spAvoidNodes;

    NavmeshSearchAvoidNodeFilter(BSTSmartPointer<BSPathingAvoidNodeArray> const& aspNodes)
        : spAvoidNodes(aspNodes) {}
};

struct NavmeshSearchEdgeLengthFilter {
    float fMaxEdgeLength;
    uint32_t pad04;

    NavmeshSearchEdgeLengthFilter(float afMaxLen) : fMaxEdgeLength(afMaxLen) {}
};

struct INavmeshSearchFilterSet {
    virtual void DestroyFilterSet();
    virtual bool CanCrossEdge(void const* arData, float& arfCost) = 0;
};

struct BSNavmeshSearchFilters : INavmeshSearchFilterSet {
    NavmeshSearchHighLevelSolutionFilter HighLevelSolutionFilter;
    NavmeshSearchLedgeFilter LedgeFilter;
    NavmeshSearchDistFromCenterFilter DistFromCenterFilter;
    NavmeshSearchDoorFilter DoorFilter;
    NavmeshSearchBadNodeFilter BadNodeFilter;
    NavmeshSearchTriangleFlagFilter TriangleFlagsFilter;
    NavmeshSearchAvoidNodeFilter AvoidNodeFilter;
    NavmeshSearchEdgeLengthFilter EdgeLengthFilter;

    BSNavmeshSearchFilters(
        BSPathingRequest const& arRequest,
        BSScrapArray<BSNavmeshInfo const*> const& arHighLevelSolution,
        BSScrapArray<BSFastNavmeshEdgeHandle> const& arBadNodes);
    virtual void DestroyFilterSet();
    virtual bool CanCrossEdge(void const* arData, float& arfCost);
};

// src: PC_PDB_2019 0x142519dd0
BSNavmeshSearchFilters::BSNavmeshSearchFilters(
    BSPathingRequest const& arRequest,
    BSScrapArray<BSNavmeshInfo const*> const& arHighLevelSolution,
    BSScrapArray<BSFastNavmeshEdgeHandle> const& arBadNodes)
    : HighLevelSolutionFilter(arHighLevelSolution),
      DistFromCenterFilter(arRequest.Restrictions.Center, arRequest.Restrictions.fDistFromCenter),
      DoorFilter(
          arRequest.ActorAttributes.spDoorData,
          (arRequest.ActorAttributes.doorFlags & 0xc) != 8,
          (arRequest.ActorAttributes.doorFlags & 0xc) == 4),
      BadNodeFilter(arBadNodes, fBadTriangleMultiplierSC.uValue.f),
      TriangleFlagsFilter(
          arRequest.GetAvoidPreferred() ? fAvoidPreferredTriangleMultiplierSC.uValue.f : fPreferredTriangleMultiplierSC.uValue.f,
          arRequest.GetAvoidPreferred() ? fAvoidPreferredTriangleCrossingMultiplierSC.uValue.f : 1.0f,
          arRequest.GetCanSwim(),
          arRequest.GetCanWalk(),
          arRequest.GetCanOpenDoors(),
          arRequest.GetCanFly(),
          GetSettingFloat(fWaterTriangleCostMultiplierSC),
          GetSettingFloat(fWaterTriangleCrossingCostMultiplierSC),
          arRequest.GetLargeCreature()),
      AvoidNodeFilter(arRequest.Restrictions.spAvoidNodes),
      EdgeLengthFilter(fMaxEdgeLengthSC.uValue.f)
{
}
}   // namespace f4m_142519dd0
