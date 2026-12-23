// src/f4staging/f4blk_1424c0000_f_f2_mnipoint3copy-nipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include <math.h>

// @f4 0x1424cffd0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_1424cffd0 {
// src: PC_PDB_2019 0x1424cffd0
// The PDB gives the types, members, parameters and the local names seg, delta,
// result, point1Angle and point2Angle. The PDB's sphere is a temporary here.
// Other local names, enum labels, SetDirection and the distance helper names are ours.
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const float DAT_1438a3e40;  // Two pi
extern const float DAT_142c48d60;
extern const float DAT_142c52e94;  // Q14: read the shared 10.0f arc threshold.
extern const float DAT_1438a3e6c;  // Squared direction tolerance

struct AngleSinCos
{
    // Q14: copy the angle members individually.
    AngleSinCos() {}
    AngleSinCos(const AngleSinCos& arSinCos) : fCos(arSinCos.fCos), fSin(arSinCos.fSin) {}
    AngleSinCos& operator=(const AngleSinCos& arSinCos)
    {
        fCos = arSinCos.fCos;
        fSin = arSinCos.fSin;
        return *this;
    }

    // Q14: form the cosine and sine of this minus the other angle directly.
    AngleSinCos operator-(const AngleSinCos& arOther) const
    {
        AngleSinCos kDiff;
        kDiff.fCos = arOther.fCos * fCos + arOther.fSin * fSin;
        kDiff.fSin = arOther.fCos * fSin - arOther.fSin * fCos;
        return kDiff;
    }

    // Q14: take a temporary by value for each single crossing.
    void SetDirection(NiPoint3 dir, float fUnit)
    {
        if (dir.SqrXYLength() > DAT_1438a3e6c)
        {
            dir.Unitize();
            fCos = dir.x;
            fSin = dir.y;
        }
        else
        {
            fCos = fUnit;
            fSin = 0.0f;
        }
    }

    float fCos;
    float fSin;
};

struct Sphere
{
    NiPoint3 Center;
    float fRadius;
};

struct Segment
{
    NiPoint3 Start;
    NiPoint3 End;
    Segment(const NiPoint3& a, const NiPoint3& b) : Start(a), End(b) {}
};

struct BSFastNavmeshTriHandle
{
    class BSNavmesh* pNavMesh;
    unsigned short usTriangle;
};

struct BSFastNavmeshTriLocation : BSFastNavmeshTriHandle
{
    NiPoint3 Location;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle
{
    int iEdgeIndex;
};

struct BSPathSmootherPOV
{
    enum POV_TYPE
    {
        POV_TYPE_0,
        POV_TYPE_1,
        POV_TYPE_2,
        POV_TYPE_3,
        POV_TYPE_4,
        POV_TYPE_5,
        POV_TYPE_6,
        POV_TYPE_7,
        POV_TYPE_8,
        POV_TYPE_9
    };

    POV_TYPE eType;
    Sphere SphereData;
    BSFastNavmeshEdgeHandle EdgeHandle;
    float fCostFactor;
    BSPathSmootherPOV* pAvoidNode;
};

class BSNavmeshMath
{
public:
    // Enum values named here by the cases that consume them.
    enum CIRCLE_SEGMENT_INTERSECTION { NoContact, StartInside, EndInside, Tangent, TwoHits, BothInside };
    enum CIRCLE_SEGMENT_INTERSECTION_TYPE { Unclassified, Interior, Endpoint };

    struct CSIResult
    {
        CIRCLE_SEGMENT_INTERSECTION_TYPE eType;
        AngleSinCos CircleParam;
        float fSegmentParam;
    };

    struct CSIResults
    {
        CIRCLE_SEGMENT_INTERSECTION eType;
        CSIResult Results[2];
    };

    static bool DoCircleAndSegmentIntersect(const NiPoint3& arCenter, float afRadius,
                                            const NiPoint3& arStart, const NiPoint3& arEnd);
    static bool CircleSegmentIntersection(const Sphere& arSphere, const Segment& arSegment, CSIResults& arResults);
};

// Q14: square the coordinate differences separately for the containment tests.
inline float SqrDistance(const NiPoint3& arA, const NiPoint3& arB)
{
    float fX = arA.x - arB.x;
    float fY = arA.y - arB.y;
    float fZ = arA.z - arB.z;
    return fX * fX + fY * fY + fZ * fZ;
}

// Q14: take the length of the vector difference for the path lengths.
inline float Distance(const NiPoint3& arA, const NiPoint3& arB)
{
    return (arA - arB).Length();
}

// Direction names inferred from the two angle calculations.
enum ANGLE_DIRECTION { Counterclockwise, Clockwise };

struct AngleSinCosArc
{
    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;

    AngleSinCosArc(const AngleSinCos& arStart, const AngleSinCos& arEnd, ANGLE_DIRECTION aeDir)
        : Start(arStart), End(arEnd), Dir(aeDir) {}

    // Q14: compute the signed angle inside each arc before applying its direction.
    float GetAngleLength() const
    {
        AngleSinCos diff = End - Start;
        float fAngle = atan2f(diff.fSin, diff.fCos);
        if (Dir == Counterclockwise)
        {
            if (fAngle < 0.0f)
                fAngle += DAT_1438a3e40;
        }
        else if (fAngle < 0.0f)
            fAngle = -fAngle;
        else
            fAngle = DAT_1438a3e40 - fAngle;
        return fAngle;
    }

    float GetLength(float afRadius) const
    {
        return GetAngleLength() * afRadius;
    }
};

// PC_PDB_2019 layout of the POV search's AStarSearch base.
// Local type names describe the relevant template instances.
class AStarSearchBase : public BSIntrusiveRefCounted {};

struct POVSearchState : AStarSearchBase
{
    virtual ~POVSearchState();  // src: PC_PDB_2019 0x1424d3bb0
    struct Node;
    struct NodeHeapLayout
    {
        struct ArenaLayout
        {
            struct Page;
            Page* pHead;
            Page** ppTail;
            Page* pCurr;
            Page* pAvail;
            char* pCurrAddPos;
            char* pCurrHeadPos;
            uint32_t Size;
        } Arena;
    } NodeHeap;

    struct NodeMapLayout
    {
        // The empty traits base precedes the tree policy at offset 8.
        struct TraitsLayout {} Traits;
        struct PolicyLayout
        {
            struct TreeNode;
            uint32_t uiActiveEntry;
            uint32_t uiAllocatedSize;
            TreeNode* pRoot;
            TreeNode* pAvailNodes;
        } Policy;
    } AStarNodeMap;

    struct QueueLayout
    {
        float fMaxFitness;
        Node* Buckets[20];
    } SearchQueue;

    Node* pBestNodeSoFar;
    Node* pLastSearchedNode;
    Node* pStartAStarNode;
    struct TimerLayout
    {
        int64_t iStartTime;
        int64_t iTargetTime;
    } SearchTimer;

    // Local models the twelve inline node pointers of the small array.
    struct NodeArrayLayout
    {
        struct
        {
            unsigned uiAllocSize : 31;
            unsigned uiUsingInternalBuffer : 1;
            union
            {
                Node** pHeap;
                Node* Local[12];
            } Buffer;
        } ExtendedBuffer;
        unsigned size;
    } ConnectedNodes;
    bool bIsRunningInTasklet;
};

class BSPathingRequest;
class IPathSmootherRayCast;
class ISmoothingRayValidator;
class IPathingNodeGenerator;
class IPathSmootherTracker;

class BSPathSmootherPOVSearch : public POVSearchState
{
private:
    bool CheckSegmentAgainstAvoidNodes(const BSPathSmootherPOV& arPrevPOV, const BSPathSmootherPOV& arNextPOV,
                                       const NiPoint3& arStart, const NiPoint3& arGoal, float& arfRetCost);

    BSPathingRequest& rRequest;
    BSFastNavmeshTriLocation StartTriLocation;
    BSFastNavmeshTriLocation GoalTriLocation;
    IPathSmootherRayCast& rPreferredRayCast;
    ISmoothingRayValidator& rRayValidator;
    IPathingNodeGenerator& rNodeGenerator;
    const BSTArray<BSFastNavmeshTriLocation, BSScrapArrayAllocator>& rTriangles;
    const BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& rEdges;
    BSTArray<BSFastNavmeshEdgeHandle, BSScrapArrayAllocator>& rBadNodes;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> LeftPOVs;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> RightPOVs;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> AvoidNodePOVs;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> StartEdgeHelperPOVs;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> GoalEdgeHelperPOVs;
    BSTArray<BSPathSmootherPOV*, BSScrapArrayAllocator> AvoidNodeHelpers;
    BSPathSmootherPOV* pStartPov;
    BSPathSmootherPOV* pGoalPov;
    IPathSmootherTracker* pTracker;
};

static_assert(sizeof(POVSearchState) == 432, "POV search base layout");
static_assert(sizeof(BSPathSmootherPOVSearch) == 768, "POV search layout");
static_assert(sizeof(BSPathSmootherPOV) == 64, "POV layout");
static_assert(sizeof(BSNavmeshMath::CSIResults) == 36, "Intersection results layout");

// src: PC_PDB_2019 0x1424cffd0
bool BSPathSmootherPOVSearch::CheckSegmentAgainstAvoidNodes(const BSPathSmootherPOV& arPrevPOV,
                                                            const BSPathSmootherPOV& arNextPOV, const NiPoint3& arStart,
                                                            const NiPoint3& arGoal, float& arfRetCost)
{
    bool bValid = true;
    // Q14: construct the delta from the vector difference before clearing the cost.
    NiPoint3 delta = arGoal - arStart;
    arfRetCost = 0.0f;

    Segment seg(arStart, arGoal);

    // Q14: keep the angle pair in the outer scope across node visits.
    AngleSinCos point1Angle;
    AngleSinCos point2Angle;

    // Q14: group the squared terms and sum Y before X.
    if ((delta.y * delta.y + delta.x * delta.x) >= 0.1f)
    {
        for (uint32_t i = 0; i < AvoidNodePOVs.size && bValid; ++i)
        {
            BSPathSmootherPOV* pAvoidNode = static_cast<BSPathSmootherPOV**>(AvoidNodePOVs.QBuffer())[i];
            if (!pAvoidNode || pAvoidNode == &arPrevPOV || pAvoidNode == &arNextPOV)
                continue;
            if (!BSNavmeshMath::DoCircleAndSegmentIntersect(
                    pAvoidNode->SphereData.Center, pAvoidNode->SphereData.fRadius, arStart, arGoal))
                continue;
            bValid = pAvoidNode->eType != BSPathSmootherPOV::POV_TYPE_5 ||
                     (arPrevPOV.eType == BSPathSmootherPOV::POV_TYPE_2 && arNextPOV.eType == BSPathSmootherPOV::POV_TYPE_8) ||
                     (arNextPOV.eType == BSPathSmootherPOV::POV_TYPE_3 && arPrevPOV.eType == BSPathSmootherPOV::POV_TYPE_9) ||
                     (arPrevPOV.eType == BSPathSmootherPOV::POV_TYPE_8 && arPrevPOV.pAvoidNode == &arNextPOV) ||
                     (arNextPOV.eType == BSPathSmootherPOV::POV_TYPE_9 && arNextPOV.pAvoidNode == &arPrevPOV);
            if (!bValid)
                continue;

            BSNavmeshMath::CSIResults result;
            // Q14: pass a temporary sphere so the center loads can overlap the copy.
            BSNavmeshMath::CircleSegmentIntersection(Sphere(pAvoidNode->SphereData), seg, result);

            // Q14: initialize the two arc points before the segment points.
            NiPoint3 arcPoint1 = NiPoint3::ZERO;
            NiPoint3 arcPoint2 = NiPoint3::ZERO;
            NiPoint3 segPoint1 = NiPoint3::ZERO;
            NiPoint3 segPoint2 = NiPoint3::ZERO;

            // Q14: share the unit constant across the direction fallbacks and arc floor.
            const float fUnit = DAT_142c48d60;
            switch (result.eType)
            {
            case BSNavmeshMath::NoContact:
            case BSNavmeshMath::Tangent:
                continue;
            case BSNavmeshMath::BothInside:
            {
                // Q14: bind one temporary for both directions. Subtract the first center in place.
                NiPoint3&& dir = NiPoint3(arStart.x, arStart.y, 0.0f);
                dir.x -= pAvoidNode->SphereData.Center.x;
                dir.y -= pAvoidNode->SphereData.Center.y;
                if (dir.SqrXYLength() > DAT_1438a3e6c)
                {
                    dir.Unitize();
                    point1Angle.fCos = dir.x;
                    point1Angle.fSin = dir.y;
                }
                else
                {
                    point1Angle.fCos = fUnit;
                    point1Angle.fSin = 0.0f;
                }

                // Q14: cache the radius for the first projection.
                const float radius = pAvoidNode->SphereData.fRadius;
                arcPoint1 = NiPoint3(pAvoidNode->SphereData.Center.x + radius * point1Angle.fCos,
                                     pAvoidNode->SphereData.Center.y + radius * point1Angle.fSin,
                                     pAvoidNode->SphereData.Center.z);

                // Q14: form the goal direction before copying the start endpoint.
                dir = NiPoint3(arGoal.x - pAvoidNode->SphereData.Center.x, arGoal.y - pAvoidNode->SphereData.Center.y, 0.0f);
                segPoint1 = arStart;
                if (dir.SqrXYLength() > DAT_1438a3e6c)
                {
                    dir.Unitize();
                    point2Angle.fCos = dir.x;
                    point2Angle.fSin = dir.y;
                }
                else
                {
                    point2Angle.fCos = fUnit;
                    point2Angle.fSin = 0.0f;
                }
                arcPoint2 = NiPoint3(pAvoidNode->SphereData.Center.x + pAvoidNode->SphereData.fRadius * point2Angle.fCos,
                                     pAvoidNode->SphereData.Center.y + pAvoidNode->SphereData.fRadius * point2Angle.fSin,
                                     pAvoidNode->SphereData.Center.z);
                segPoint2 = arGoal;
                break;
            }
            case BSNavmeshMath::TwoHits:
                // Q14: scale both hits in place, adding the start after each scale.
                // Q14: copy the angles and segment points after both interpolations.
                arcPoint1 = delta;
                arcPoint1 *= result.Results[0].fSegmentParam;
                arcPoint1 += arStart;
                arcPoint2 = delta;
                arcPoint2 *= result.Results[1].fSegmentParam;
                arcPoint2 += arStart;
                point1Angle = result.Results[0].CircleParam;
                point2Angle = result.Results[1].CircleParam;
                segPoint1 = arcPoint1;
                segPoint2 = arcPoint2;
                break;
            case BSNavmeshMath::StartInside:
            {
                point1Angle.SetDirection(
                    NiPoint3(arStart.x - pAvoidNode->SphereData.Center.x,
                             arStart.y - pAvoidNode->SphereData.Center.y, 0.0f), fUnit);
                point2Angle = result.Results[0].CircleParam;
                arcPoint1 = NiPoint3(pAvoidNode->SphereData.Center.x + pAvoidNode->SphereData.fRadius * point1Angle.fCos,
                                     pAvoidNode->SphereData.Center.y + pAvoidNode->SphereData.fRadius * point1Angle.fSin,
                                     pAvoidNode->SphereData.Center.z);
                segPoint1 = arStart;
                // Q14: scale and translate the exit after the start projection.
                arcPoint2 = delta;
                arcPoint2 *= result.Results[0].fSegmentParam;
                arcPoint2 += arStart;
                segPoint2 = arcPoint2;
                break;
            }
            case BSNavmeshMath::EndInside:
            {
                point1Angle = result.Results[0].CircleParam;
                point2Angle.SetDirection(
                    NiPoint3(arGoal.x - pAvoidNode->SphereData.Center.x,
                             arGoal.y - pAvoidNode->SphereData.Center.y, 0.0f), fUnit);
                // Q14: interpolate by component and copy endpoints after both projections.
                arcPoint1.x = arStart.x + delta.x * result.Results[0].fSegmentParam;
                arcPoint1.y = arStart.y + delta.y * result.Results[0].fSegmentParam;
                arcPoint1.z = arStart.z + delta.z * result.Results[0].fSegmentParam;
                arcPoint2 = NiPoint3(pAvoidNode->SphereData.Center.x + pAvoidNode->SphereData.fRadius * point2Angle.fCos,
                                     pAvoidNode->SphereData.Center.y + pAvoidNode->SphereData.fRadius * point2Angle.fSin,
                                     pAvoidNode->SphereData.Center.z);
                segPoint1 = arcPoint1;
                segPoint2 = arGoal;
                break;
            }
            }

            float fRadius = pAvoidNode->SphereData.fRadius;
            float fCCWArc = AngleSinCosArc(point1Angle, point2Angle, Counterclockwise).GetLength(fRadius);
            float fCWArc = AngleSinCosArc(point1Angle, point2Angle, Clockwise).GetLength(fRadius);

            float fArc = fCCWArc < fCWArc ? fCCWArc : fCWArc;
            if (fCCWArc > DAT_142c52e94 && fCWArc > DAT_142c52e94 &&
                !(arPrevPOV.eType == BSPathSmootherPOV::POV_TYPE_2 && arNextPOV.eType == BSPathSmootherPOV::POV_TYPE_5))
                fArc = fCCWArc > fCWArc ? fCCWArc : fCWArc;
            if (fArc < fUnit)
                fArc = fUnit;

            float fRadiusSqr = fRadius * fRadius;
            bool bPrevInside = arPrevPOV.eType == BSPathSmootherPOV::POV_TYPE_5 &&
                               SqrDistance(arPrevPOV.SphereData.Center, pAvoidNode->SphereData.Center) < fRadiusSqr;
            bool bNextInside = arNextPOV.eType == BSPathSmootherPOV::POV_TYPE_5 &&
                               SqrDistance(arNextPOV.SphereData.Center, pAvoidNode->SphereData.Center) < fRadiusSqr;
            // Q14: measure the chord from the first segment point to the second.
            float fSegmentLength = Distance(segPoint2, segPoint1);
            float fPrevLength = bPrevInside ? 0.0f : Distance(segPoint1, arcPoint1);
            float fNextLength = bNextInside ? 0.0f : Distance(segPoint2, arcPoint2);

            if (bPrevInside != bNextInside)
                fArc *= 0.5f;
            else if (bPrevInside && bNextInside)
                fArc = 0.0f;

            float fCost = (fPrevLength + fArc + fNextLength) * pAvoidNode->fCostFactor - fSegmentLength;
            if (fCost > 0.0f)
                arfRetCost += fCost;
        }
    }
    return bValid;
}
}   // namespace f4m_1424cffd0
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
