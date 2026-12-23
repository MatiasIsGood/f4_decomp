// src/f4staging/f4blk_142550000_9_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "NiPoint3.h"

// @f4 0x1425598f0
namespace f4m_1425598f0 {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3(const NiPoint3& pt) : x(pt.x), y(pt.y), z(pt.z) {}
};

class BSNavmesh;
struct BSFastNavmeshTriHandle {
    const BSNavmesh* pNavMesh;
    unsigned short usTriangle;
    BSFastNavmeshTriHandle(const BSFastNavmeshTriHandle& rhs)
        : pNavMesh(rhs.pNavMesh), usTriangle(rhs.usTriangle) {}
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int iEdge;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
};

class ScrapHeap;
class BSScrapArrayAllocator {
protected:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned uiAllocSize;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class P> void ConstructItems(unsigned, unsigned, P);
};

template<> template<>
// src: PC_PDB_2019 0x1425598f0
void BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>::ConstructItems<const BSFastNavmeshEdgeLocation&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFastNavmeshEdgeLocation& aP0) {
    BSFastNavmeshEdgeLocation* next = static_cast<BSFastNavmeshEdgeLocation*>(pBuffer) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) BSFastNavmeshEdgeLocation(aP0);
}
}   // namespace f4m_1425598f0

// @f4 0x142559a70
namespace f4m_142559a70 {
struct Elem_142559a70
{
    char data[0x48];
};

struct Source_142559a70;
struct Extra_142559a70;

void FUN_1424cace0(Elem_142559a70* element, Source_142559a70* source, Extra_142559a70* extra);
void FUN_1424891c0(Source_142559a70* source);

struct Container_142559a70
{
    char pad[8];
    Elem_142559a70* elements;   // 0x08

    void FUN_142559a70(uint32_t index, uint32_t count, Source_142559a70* source, Extra_142559a70* extra);
};

void Container_142559a70::FUN_142559a70(uint32_t index, uint32_t count, Source_142559a70* source, Extra_142559a70* extra)
{
    Elem_142559a70* p = &elements[index];
    if (count != 0)
    {
        uint64_t i = count;
        do
        {
            if (p)
                FUN_1424cace0(p, source, extra);
            ++p;
            --i;
        } while (i != 0);
    }
    FUN_1424891c0(source);
}
}   // namespace f4m_142559a70

// @f4 0x142559c40
namespace f4m_142559c40 {
// src: PC_PDB_2019 (layout)
struct AngleSinCos
{
    float fCos;     // 00
    float fSin;     // 04
};

// src: PC_PDB_2019 (enum key)
enum ANGLE_DIRECTION
{
};

// src: PC_PDB_2019 (layout); GetAngleLength 0x1424d5350
struct AngleSinCosArc
{
    float GetAngleLength() const;

    AngleSinCos Start;          // 00
    AngleSinCos End;            // 08
    ANGLE_DIRECTION Dir;        // 10
};

// src: PC_PDB_2019 (layout)
struct Sphere
{
    NiPoint3 Center;    // 00
    float fRadius;      // 0c
};

// src: PC_PDB_2019 (layout up to the sphere; the edge handle, cost factor and avoid node are not used here)
struct BSPathSmootherPOV
{
    int eType;              // 00
    Sphere SphereData;      // 04
};

// src: PC_PDB_2019 (class key, 0x28 bytes; its members are not read here)
struct BSFastNavmeshEdgeLocation
{
    uint64_t uiData[5];
};

// src: PC_PDB_2019 (layout)
struct GenerateNodeForArcParameters
{
    float fMinThresholdAngle;   // 00
    float fMinThresholdRadius;  // 04
    float fMaxThresholdAngle;   // 08
    float fStepAngle;           // 0c
};

// src: PC_PDB_2019 (anonymous-namespace NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor>; its operator() is 0x14255a570)
class NodeAndTangentFunctor
{
public:
    bool FUN_14255a570(const AngleSinCos& arAngle, ANGLE_DIRECTION aeDir, const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arLocation) const;
};

// src: PC_PDB_2019 anonymous-namespace FindArcMidPoint and IterateOverArc<NodeAndTangentFunctor<...> > (addresses only: the
// anonymous namespace names cannot be spelled here)
bool FUN_142558790(const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc, const BSFastNavmeshEdgeLocation& arEntryLocation, AngleSinCos& arMidPointAngle, BSFastNavmeshEdgeLocation& arMidPointLocation);
bool FUN_14255a170(NodeAndTangentFunctor& arFunctor, const BSPathSmootherPOV& arPOV, const AngleSinCosArc& arArc, const BSFastNavmeshEdgeLocation& arEntryLocation, const BSFastNavmeshEdgeLocation& arExitLocation, float afStepAngle);

// src: PC_PDB_2019 0x142559c40 (anonymous-namespace GenerateNodesForArc<NodeAndTangentFunctor<WaterNodeAndTangentModifyFunctor> >)
bool FUN_142559c40(const AngleSinCosArc& arArc, const BSPathSmootherPOV& arPOV, const BSFastNavmeshEdgeLocation& arEntryLocation,
                   const BSFastNavmeshEdgeLocation& arExitLocation, const GenerateNodeForArcParameters& arParameters,
                   NodeAndTangentFunctor& arNodeAndTangentFunctor)
{
    const float fAngleLength = arArc.GetAngleLength();
    bool bResult;
    // Q14: the radius test spelled !(threshold >= radius) gives the game's comiss threshold, radius / jb
    if ((fAngleLength > arParameters.fMinThresholdAngle && !(arParameters.fMinThresholdRadius >= arPOV.SphereData.fRadius))
        || fAngleLength > arParameters.fMaxThresholdAngle)
    {
        bResult = FUN_14255a170(arNodeAndTangentFunctor, arPOV, arArc, arEntryLocation, arExitLocation, arParameters.fStepAngle);
    }
    else
    {
        AngleSinCos midPointAngle;
        BSFastNavmeshEdgeLocation midPointLocation;
        bResult = FUN_142558790(arPOV, arArc, arEntryLocation, midPointAngle, midPointLocation);
        if (bResult)
            arNodeAndTangentFunctor.FUN_14255a570(midPointAngle, arArc.Dir, arPOV, midPointLocation);
    }
    return bResult;
}
}   // namespace f4m_142559c40

// @f4 0x142559d20
namespace f4m_142559d20 {
struct BSFastNavmeshEdgeHandle {
    uint64_t navmesh;
    uint64_t edgeData;
    uint64_t extraData;
};

struct BSFastNavmeshEdgeLocation : BSFastNavmeshEdgeHandle {
    NiPoint3 Location;
    uint32_t pad24;
};

class FindMatchingEdgeFunctorUseHandles {
};

struct BSPathingNode;

class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t pad14;
};

template <class T, class Allocator = BSScrapArrayAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    bool Insert(uint32_t index, const T& item);
};

class PathSmootherAddNodeForLargeZDeltaFunctor {
public:
    BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator> Intersections;
    const BSFastNavmeshEdgeLocation& rStart;
    const BSFastNavmeshEdgeLocation& rEnd;
    const NiPoint3& rUnitDelta;
    float fActorRadius;
    bool bCanFloat;
    float fMaxDistanceFromNavmesh;
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& rOutNodes;
};

class BSNavmeshRaycast {
public:
    BSNavmeshRaycast(const BSFastNavmeshEdgeLocation& exitLoc, const NiPoint3& entryPos)
        : exitLocation(&exitLoc), entryPosition(&entryPos) {}

    template <class FindFunctor, class AddFunctor>
    bool Cast(FindFunctor& findFunctor, AddFunctor& addFunctor, BSFastNavmeshEdgeLocation& ignoreLoc);

    const BSFastNavmeshEdgeLocation* exitLocation;
    const NiPoint3* entryPosition;
};

bool FUN_142558890(
    const BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>& intersections,
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& outNodes,
    const NiPoint3& unitDelta,
    float maxDistanceFromNavmesh,
    float actorRadius);

bool FUN_142558ae0(
    const BSTArray<BSFastNavmeshEdgeLocation, BSScrapArrayAllocator>& intersections,
    BSTArray<BSPathingNode, BSScrapArrayAllocator>& outNodes,
    const NiPoint3& unitDelta,
    float maxDistanceFromNavmesh,
    float actorRadius);

bool FUN_142559d20(
    const BSFastNavmeshEdgeLocation& arExitLocation,
    const BSFastNavmeshEdgeLocation& arEntryLocation,
    PathSmootherAddNodeForLargeZDeltaFunctor& arAddNodeFunctor)
{
    FindMatchingEdgeFunctorUseHandles findMatchingEdgeFunctor;
    BSNavmeshRaycast rayCast(arExitLocation, arEntryLocation.Location);
    BSFastNavmeshEdgeLocation ignoreLoc;
    rayCast.Cast(findMatchingEdgeFunctor, arAddNodeFunctor, ignoreLoc);

    bool hasIntersections = arAddNodeFunctor.Intersections.size != 0;
    if (hasIntersections) {
        arAddNodeFunctor.Intersections.Insert(0, arAddNodeFunctor.rStart);
        arAddNodeFunctor.Intersections.Add(arAddNodeFunctor.rEnd);
        if (arAddNodeFunctor.bCanFloat) {
            hasIntersections = FUN_142558ae0(
                arAddNodeFunctor.Intersections,
                arAddNodeFunctor.rOutNodes,
                arAddNodeFunctor.rUnitDelta,
                arAddNodeFunctor.fMaxDistanceFromNavmesh,
                arAddNodeFunctor.fActorRadius);
        } else {
            hasIntersections = FUN_142558890(
                arAddNodeFunctor.Intersections,
                arAddNodeFunctor.rOutNodes,
                arAddNodeFunctor.rUnitDelta,
                arAddNodeFunctor.fMaxDistanceFromNavmesh,
                arAddNodeFunctor.fActorRadius);
        }
    }
    return hasIntersections;
}
}   // namespace f4m_142559d20

// @f4 0x142559db0
namespace f4m_142559db0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18;
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    void* m30;
    float m38;
    float m3c;
    uint8_t pad40[0x10];
    void* m50;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

extern "C" void* FUN_142558890(void*, void*, void*, float, float);
extern "C" void* FUN_142559400(void*, void*, void*, void*);
extern "C" void* FUN_14255a9a0(void*, void*);
extern "C" void* FUN_14255aa30(void*, int, void*);

void FUN_142559db0(void* apArg1, Object* apArg2, Object2* apArg3)
{
    StackObj30 tmp;
    unsigned char tmp2[48];
    __int64 tmp3;
    tmp.m0 = apArg1;
    tmp.m8 = &apArg2->m18;
    FUN_142559400(&tmp, &tmp3, apArg3, tmp2);
    bool notEmpty = apArg3->m18 != 0;
    if (notEmpty & notEmpty)
    {
        FUN_14255aa30(apArg3, 0, apArg3->m20);
        FUN_14255a9a0(apArg3, apArg3->m28);
        FUN_142558890(apArg3, apArg3->m50, apArg3->m30, apArg3->m3c, apArg3->m38);
    }
}
}   // namespace f4m_142559db0
