// src/f4staging/f4blk_140780000_d_f5_mnipoint2-nipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT2_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <math.h>
#include "NiPoint2.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSPathingLocation.h"

// @f4 0x14078d980
#pragma push_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14078d980 {
// Target: 0x14078d980 (NavMeshSearchSLPoint::CheckPointOnGoalCircle)
// src: PC_PDB_2019 (NavMeshSearchSLPoint, PathingRequestSafeStraightLine, BSPathingGoal, BSPathingActorAttributes, BSNavmesh, BSPathing)
// src: fnv_decomp 0x006ac8b0 (structure and local names)

#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT2_SPECIAL_MEMBERS


class BSNavmeshInfo;
class BSPathingLockData;
template <class T> class BSScrapArray;
struct BSFastNavmeshEdgeHandle;

// src: PC_PDB_2019
class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual unsigned int QNavmeshID() = 0;

    bool IsPointInsideTriangle(unsigned short ausTriangle, const NiPoint3& arPoint, float& arZDiff) const;
};

// src: PC_PDB_2019
template <>
class BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        BSNavmesh* pObj = pPtr;
        if (pObj && _InterlockedDecrement(reinterpret_cast<long*>(&pObj->uiRefCount)) == 0)
        {
            delete pObj;
        }
    }

    BSNavmesh* pPtr;
};

// src: PC_PDB_2019
class BSPathing
{
public:
    struct CheckLineOfSightFilter;

    bool CheckLineOfSight(BSPathingLocation& arStart, BSPathingLocation& arEnd, BSPathingLocation* apOutHit, CheckLineOfSightFilter* apFilter);
};

extern BSPathing* DAT_1458ceb18;

const BSNavmeshInfo* FUN_1424acdf0(const BSNavmesh* apMesh);
BSPathingLocation* FUN_142489070(BSPathingLocation* apThis, const NiPoint3& arPoint, const BSNavmeshInfo* apMeshInfo);
BSPathingLocation* FUN_142489110(BSPathingLocation* apThis, const NiPoint3& arPoint, const BSPathingLocation& arOther);
void FUN_1424891c0(BSPathingLocation* apThis);
bool FUN_1424898f0(const BSPathingLocation* apThis, BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount>& arMesh, unsigned short& arTriangle);

struct LocalPathingLocation : public BSPathingLocation
{
    LocalPathingLocation(const NiPoint3& arPoint, const BSNavmeshInfo* apMeshInfo)
    {
        FUN_142489070(this, arPoint, apMeshInfo);
    }
    LocalPathingLocation(const NiPoint3& arPoint, const BSPathingLocation& arOther)
    {
        FUN_142489110(this, arPoint, arOther);
    }
    ~LocalPathingLocation()
    {
        FUN_1424891c0(this);
    }
};

// src: PC_PDB_2019
class BSPathingGoal
{
public:
    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// src: PC_PDB_2019
class BSPathingActorAttributes
{
public:
    float fRadius;
    float fHeight;
    float fFloatHeight;
    void* spLockData;
    unsigned int uiData;
    unsigned char ucTraversalFlags;
};

// src: PC_PDB_2019
class PathingRequestSafeStraightLine
{
public:
    virtual ~PathingRequestSafeStraightLine();
    char pad08[0x40];
    BSPathingGoal Goal;
    char pad98[0x28];
    BSPathingActorAttributes ActorAttributes;
};

// src: PC_PDB_2019
class BSNavmeshSearch
{
public:
    virtual ~BSNavmeshSearch();
    char pad08[0x1b0];
};

// src: PC_PDB_2019
class NavMeshSearchSLPoint : public BSNavmeshSearch
{
public:
    NiPoint3 GoalLocation;
    NiPoint3 RightUnitVector;
    NiPoint3 TestStartPoint;
    const PathingRequestSafeStraightLine& rCurrentRequest;
    const BSScrapArray<BSFastNavmeshEdgeHandle>& rBadNodes;
    const BSScrapArray<const BSNavmeshInfo*>& rHighLevelSolution;
    float fMinValidRadius;
    float fMaxValidRadius;

    bool CheckPointOnGoalCircle(const NiPoint3& aCheck, const NiPoint3& aTarget, BSNavmesh* apMesh, NiPoint3& aOutValidPoint);
};

static inline float UnitizePoint2(NiPoint2& arVec)
{
    float fLength = sqrtf(arVec.SqrLength());
    if (fLength > 1e-6f)
    {
        float fRecip = 1.0f / fLength;
        arVec.x *= fRecip;
        arVec.y *= fRecip;
        return fLength;
    }
    arVec.x = 0.0f;
    arVec.y = 0.0f;
    return 0.0f;
}

bool NavMeshSearchSLPoint::CheckPointOnGoalCircle(const NiPoint3& aCheck, const NiPoint3& aTarget, BSNavmesh* apMesh, NiPoint3& aOutValidPoint)
{
    NiPoint3 targetToCheckVec = aCheck;
    targetToCheckVec -= aTarget;
    targetToCheckVec.z = 0.0f;
    float fVectorLen = targetToCheckVec.Length();
    if (fVectorLen < 1e-4f)
    {
        targetToCheckVec = aCheck;
        targetToCheckVec.x += 10.0f;
        targetToCheckVec -= aTarget;
        fVectorLen = targetToCheckVec.Length();
    }

    float fScale = fMaxValidRadius / fVectorLen;
    float fTestStartDistanceScale = (fMaxValidRadius + rCurrentRequest.ActorAttributes.fRadius) / fVectorLen;

    NiPoint3 validPoint = targetToCheckVec * fScale;
    TestStartPoint = targetToCheckVec * fTestStartDistanceScale;
    NiPoint3 testEndPoint = aTarget;
    validPoint += aTarget;
    TestStartPoint += aTarget;

    RightUnitVector = targetToCheckVec.UnitCross(NiPoint3::UNIT_Z);
    NiPoint3 rightVec = RightUnitVector * rCurrentRequest.ActorAttributes.fRadius;

    LocalPathingLocation startLocation(TestStartPoint, FUN_1424acdf0(apMesh));
    LocalPathingLocation endLocation(testEndPoint, rCurrentRequest.Goal.Location);
    if (!DAT_1458ceb18->CheckLineOfSight(startLocation, endLocation, 0, 0))
    {
        return false;
    }

    LocalPathingLocation startLeft(TestStartPoint - rightVec, startLocation);
    LocalPathingLocation goalLeft(testEndPoint - rightVec, endLocation);
    if (!DAT_1458ceb18->CheckLineOfSight(startLeft, goalLeft, 0, 0))
    {
        return false;
    }

    LocalPathingLocation startRight(TestStartPoint + rightVec, startLocation);
    LocalPathingLocation goalRight(testEndPoint + rightVec, endLocation);
    if (!DAT_1458ceb18->CheckLineOfSight(startRight, goalRight, 0, 0))
    {
        return false;
    }

    LocalPathingLocation validLocation(validPoint, startLocation);
    BSTSmartPointer<BSNavmesh, ::BSTSmartPointerIntrusiveRefCount> spmesh;
    unsigned short ifoundTri;
    if (!FUN_1424898f0(&validLocation, spmesh, ifoundTri))
    {
        return false;
    }

    float fzdiff;
    spmesh.pPtr->IsPointInsideTriangle(ifoundTri, validPoint, fzdiff);

    if (fzdiff < 0.0f && (testEndPoint.z - TestStartPoint.z) > 0.0f)
    {
        NiPoint3 diff = aTarget;
        diff -= validPoint;
        float fDiffLen = diff.Length();
        float fDesiredDist = (fDiffLen - rCurrentRequest.Goal.fGoalRadius) - rCurrentRequest.ActorAttributes.fRadius;
        diff *= (fDesiredDist / fDiffLen);
        NiPoint3 adjustedTarget = validPoint + diff;
        NiPoint2 xyTranslate(diff.x, diff.y);
        float fXYLen = UnitizePoint2(xyTranslate);
        float fRSqr = fDesiredDist * fDesiredDist;
        float fZDiffAdj = adjustedTarget.z - (validPoint.z + fzdiff);
        float fZDiffSqr = fZDiffAdj * fZDiffAdj;
        if (fZDiffSqr > fRSqr)
        {
            return false;
        }
        float fNewXY = sqrtf(fRSqr - fZDiffSqr);
        if (fNewXY >= fXYLen)
        {
            return false;
        }
        float fStep = fXYLen - fNewXY;
        validPoint.x += xyTranslate.x * fStep;
        validPoint.y += xyTranslate.y * fStep;
    }

    validPoint.z += fzdiff;
    aOutValidPoint = validPoint;
    return true;
}
}   // namespace f4m_14078d980
#pragma pop_macro("NIPOINT2_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
