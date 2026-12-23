// src/f4staging/f4blk_1411e0000_5_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"
#include "BSTArray.h"
#include "BSTArray_inst.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1411e54a0
namespace f4m_1411e54a0 {
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    T* pPtr;
};

class MovementMessage;

class BSPathingNode
{
public:
    BSPathingLocation Location;
    BSTSmartPointer<MovementMessage, BSTSmartPointerIntrusiveRefCount> spActionAtNode;
    NiPoint3 Tangent;
    uint32_t unk44;
};

class BSPathingSolution : public BSIntrusiveRefCounted
{
public:
    uint32_t unk04;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    int iFirstLoadedVirtualNodeIndex;
    int iLastLoadedVirtualNodeIndex;
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> CurrentPathingNodes;
    float fGoalRadius;
    bool bIncompletePath;
    bool bRequestGoalUnused;
    uint8_t unkAE;
    uint8_t unkAF;

    unsigned int GetNodeCount() const { return CurrentPathingNodes.size; }
    BSPathingNode* GetLastNode()
    {
        return CurrentPathingNodes.size == 0
            ? 0
            : &static_cast<BSPathingNode*>(CurrentPathingNodes.data)[CurrentPathingNodes.size - 1];
    }
};

class BSPathingRequest : public BSIntrusiveRefCounted
{
public:
    virtual ~BSPathingRequest();

    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    NiPoint3 GoalTargetPoint;
    float fGoalTargetAngleTolerance;
    BSPathingLocation GoalLocation;
    float fGoalZDelta;
    float fGoalRadius;
    float fGoalNormalizedSpeed;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    float fActorRadius;
    float fActorHeight;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
};

class CombatPathingRequest : public BSPathingRequest
{
public:
    virtual ~CombatPathingRequest();

    uint32_t unk140;
    unsigned int Flags;
    float fTargetHeight;
};

class CombatPathBuilder
{
public:
    virtual ~CombatPathBuilder();
    virtual bool BuildPath() = 0;
    virtual bool CheckSearchFinished() const = 0;
    virtual float GetGoalRadius() const;
    virtual void BuildPathStep() = 0;

protected:
    virtual void FinishPath();

public:
    float GetGoalHeight() const
    {
        return spSolution->bRequestGoalUnused ? 10.0f : spRequest->fTargetHeight;
    }

    BSTSmartPointer<CombatPathingRequest, BSTSmartPointerIntrusiveRefCount> spRequest;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spSolution;
};

class CombatPathBuilderStandard : public CombatPathBuilder
{
protected:
    virtual void FinishPath();
};

class CombatUtilities
{
public:
    static float CalculatePathingHeightOffset(
        const NiPoint3& arLocation1,
        const NiPoint3& arLocation2,
        float afLocationHeight1,
        float afLocationHeight2);
};

// src: PC_PDB_2019 0x1411e54a0
void CombatPathBuilderStandard::FinishPath()
{
    CombatPathBuilder::FinishPath();

    if (spSolution->bRequestGoalUnused)
        return;

    if (!spSolution->GetNodeCount())
        return;

    float fHeightOffset = CombatUtilities::CalculatePathingHeightOffset(
        spSolution->GetLastNode()->Location.Location,
        spRequest->GoalLocation.Location,
        spRequest->fActorHeight,
        GetGoalHeight());
    if (fHeightOffset <= 0.0f)
        return;

    float fGoalRadius = spRequest->fGoalRadius;
    float fAdjustedGoalRadius = fHeightOffset <= fGoalRadius
        ? sqrtf(fGoalRadius * fGoalRadius - fHeightOffset * fHeightOffset)
        : 10.0f;
    if (fAdjustedGoalRadius <= 10.0f)
        fAdjustedGoalRadius = 10.0f;
    spSolution->fGoalRadius = fAdjustedGoalRadius;
}
}   // namespace f4m_1411e54a0
