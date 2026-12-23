// src/f4staging/f4blk_141000000_c_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x14100c130
namespace f4m_14100c130 {
// src: checked FO4 field-buffer reference; complete target component calls, field order and bit12 recomputation independently reconstructed.
struct Buffer{void FUN_14001de60(unsigned*);void FUN_140d06e20(void*,unsigned,unsigned);};struct Point{float x,y,z;};
struct Member58{void* field0;void* field8;void* field10;void* field18;void* field20;void* field28;void* field30;void* field38;void* field40;void* field48;void* field50;void FUN_141008df0(Buffer*);};struct Member18{void* first;void* second;void* third;void FUN_141008fb0(Buffer*);};
struct Flags{union{unsigned value;struct{unsigned low:12;unsigned enabled:1;unsigned high:19;}bits;};bool Enabled()const{return (unsigned char)(value>>12)&1;}void FUN_1408ab020(Buffer*);};
struct Owner{void* field0;void* field8;Member58 member10;Member18 member68;Point field80,field8c,field98;unsigned fielda4,fielda8;Flags flags;unsigned fieldb0,fieldb4;unsigned char fieldb8,fieldb9;void FUN_14108b4c0(Buffer*);void FUN_14100c130(Buffer*);};struct Manager{bool FUN_141005410(Owner*);};extern Manager* DAT_145ad73f0;
void Owner::FUN_14100c130(Buffer* b){FUN_14108b4c0(b);member10.FUN_141008df0(b);member68.FUN_141008fb0(b);b->FUN_14001de60(&fielda4);
b->FUN_140d06e20(&field80,12,4);b->FUN_140d06e20(&field8c,12,4);b->FUN_140d06e20(&field98,12,4);b->FUN_140d06e20(&fielda8,4,4);flags.FUN_1408ab020(b);b->FUN_140d06e20(&fieldb0,4,4);b->FUN_140d06e20(&fieldb4,4,4);b->FUN_140d06e20(&fieldb8,1,1);b->FUN_140d06e20(&fieldb9,1,1);if(flags.Enabled()){flags.bits.enabled=0;if(!flags.Enabled()){if(DAT_145ad73f0->FUN_141005410(this))flags.value|=0x1000;else flags.value&=~0x1000;}}}
}   // namespace f4m_14100c130

// @f4 0x14100c2b0
namespace f4m_14100c2b0 {
extern uint32_t DAT_145ad74d4;
extern const char DAT_142d5a4b0[];
extern uint32_t DAT_145ad74d0;
uint32_t FUN_14108a550(const void* argument);

uint32_t FUN_14100c2b0()
{
    if ((DAT_145ad74d4 & 1) == 0) {
        DAT_145ad74d4 |= 1;
        DAT_145ad74d0 = FUN_14108a550(DAT_142d5a4b0);
    }
    return DAT_145ad74d0;
}
}   // namespace f4m_14100c2b0

// @f4 0x14100c370
namespace f4m_14100c370 {
class NiPoint3
{
public:
    float x, y, z;

    NiPoint3& operator=(const NiPoint3& point)
    {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};

struct BSNavmeshTriangle
{
    uint16_t vertices[3];
    uint16_t adjacentTriangles[3];
    float height;
    uint32_t edgeFlags;
    uint8_t flags;
};

struct BSIntrusiveRefCounted
{
    long refCount;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
};

class BSNavmesh : public BSIntrusiveRefCounted
{
public:
    virtual ~BSNavmesh();
    virtual uint32_t GetNavmeshID() const = 0;

    bool GetEdgeVertices(uint16_t triangleIndex, int edgeIndex, NiPoint3* first, NiPoint3* second);
    uint16_t GetCoverIndexForEdge(uint16_t triangleIndex, int edgeIndex) const;

    const BSNavmeshTriangle& GetTriangle(uint16_t index) const
    {
        return static_cast<const BSNavmeshTriangle*>(triangles.data)[index];
    }

private:
    BSTArray<NiPoint3> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

struct BSFastNavmeshTriangleHandle
{
    BSNavmesh* navmesh;
    uint16_t triangleIndex;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriangleHandle
{
    BSFastNavmeshEdgeHandle(BSNavmesh* navmesh, uint16_t triangleIndex, int edgeIndex) : edgeIndex(edgeIndex)
    {
        this->navmesh = navmesh;
        this->triangleIndex = triangleIndex;
    }

    int edgeIndex;
};

class CombatNavmeshCoverEdge
{
public:
    explicit CombatNavmeshCoverEdge(const BSFastNavmeshEdgeHandle& handle)
        : edge(handle.navmesh, handle.triangleIndex, handle.edgeIndex)
    {
        edge.navmesh->GetEdgeVertices(edge.triangleIndex, edge.edgeIndex, &end, &start);
        const uint16_t index = edge.navmesh->GetCoverIndexForEdge(edge.triangleIndex, edge.edgeIndex);
        coverIndex = index;
        coverKey = (edge.navmesh->GetNavmeshID() << 16) | index;
    }

private:
    NiPoint3 start;
    NiPoint3 end;
    BSFastNavmeshEdgeHandle edge;
    uint32_t coverKey;
    uint16_t coverIndex;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriangleHandle
{
public:
    NiPoint3 position;
};

class CombatCoverSearch
{
public:
    unsigned char precedingMembers[0x158];
    NiPoint3 nodePosition;
};

extern const uint32_t DAT_142d5a3b8[3];

class CombatCoverUtilities
{
public:
    static bool CheckCoverEdges(const CombatNavmeshSearchNode& node, CombatCoverSearch* search);

protected:
    static bool CheckCoverEdge(const CombatNavmeshCoverEdge& edge, CombatCoverSearch* search);
};

// src: PC_PDB_2019 0x14100c370
bool CombatCoverUtilities::CheckCoverEdges(const CombatNavmeshSearchNode& node, CombatCoverSearch* search)
{
    search->nodePosition = node.position;
    bool foundCover = false;
    const BSNavmeshTriangle& triangle = node.navmesh->GetTriangle(node.triangleIndex);
    for (unsigned int edgeIndex = 0; edgeIndex < 3; ++edgeIndex) {
        if ((DAT_142d5a3b8[edgeIndex] & triangle.edgeFlags) > 0) {
            const BSFastNavmeshEdgeHandle handle(node.navmesh, node.triangleIndex, edgeIndex);
            const CombatNavmeshCoverEdge edge(handle);
            if (CheckCoverEdge(edge, search)) {
                foundCover = true;
            }
        }
    }
    return foundCover;
}
}   // namespace f4m_14100c370

// @f4 0x14100c490
namespace f4m_14100c490 {
typedef void (code_t)(void*);

struct CombatNavmeshSearchNode
{
    uint8_t pad0[0x20];
    int32_t value_20;
    uint16_t index_24;
};

struct CombatCoverEdgeLocation
{
    uint16_t edgeIndex;
    uint16_t segmentIndex;
    float value;
};

struct CombatCoverEdge
{
    uint8_t pad[0x58];
};

struct CombatCoverEdgeSegment
{
    uint8_t pad[0x18];
};

struct CombatCoverSearch
{
    uint8_t pad0[0x88];
    uint64_t edgeArrayData;
    uint8_t pad90[0x10];
    uint64_t segmentArrayData;
    uint8_t pada8[0x10];
    uint64_t locationArrayData;
    uint8_t padc0[0xa4];
    uint32_t currentDistance;
};

int64_t* FUN_14100c530(CombatCoverEdge* edge, CombatCoverEdgeSegment* segment, float value, CombatCoverSearch* search);
void FUN_14100ae70(CombatCoverSearch* search, void* pLocationPtr);

bool FUN_14100c490(CombatNavmeshSearchNode& arNode, CombatCoverSearch* apCoverSearch)
{
    uint32_t uiDistance = *(uint32_t*)&arNode.value_20;
    CombatCoverEdgeLocation* pLocations = (CombatCoverEdgeLocation*)apCoverSearch->locationArrayData;
    CombatCoverEdgeSegment* pSegments = (CombatCoverEdgeSegment*)(&apCoverSearch->segmentArrayData)[0];
    apCoverSearch->currentDistance = uiDistance;
    uint16_t usIndex = arNode.index_24;
    CombatCoverEdgeLocation* pLoc = pLocations + usIndex;
    uint16_t usSegmentIndex = pLoc->segmentIndex;
    float fValue = pLoc->value;
    CombatCoverEdgeSegment* pSegment = pSegments + usSegmentIndex;
    uint16_t usEdgeIndex = (&pLoc->edgeIndex)[0];
    CombatCoverEdge* pEdge = (CombatCoverEdge*)apCoverSearch->edgeArrayData + usEdgeIndex;
    int64_t* pResult = FUN_14100c530(pEdge, pSegment, fValue, apCoverSearch);
    if (pResult)
    {
        int64_t* spLocation = pResult;
        _InterlockedIncrement((long*)((uint8_t*)pResult + 8));
        FUN_14100ae70(apCoverSearch, &spLocation);
        if (_InterlockedDecrement((long*)((uint8_t*)pResult + 8)) == 0)
        {
            (*(code_t**)(*(int64_t*)pResult + 8))(pResult);
        }
    }
    return pResult != 0;
}
}   // namespace f4m_14100c490

// @f4 0x14100cb20
namespace f4m_14100cb20 {
extern const float DAT_145ad7400; // const float DEG_1
extern const float DAT_145ad7490; // const float DEG_180
extern const float DAT_143720468; // 30.0f
extern const float DAT_143720480; // 60.0f
extern const float DAT_143720498; // 65.0f

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    float GetUnclampedZAngleFromVector() const; // 0x141b8f7d0
};

float GetAngleDelta(float afFrom, float afTo); // 0x1406c7d90

class CombatCoverEdge {
public:
    unsigned char hEdge[24];
    NiPoint3 VertexArray[2];
    NiPoint3 Normal;
    NiPoint3 EdgeVector;
    float fLength;
    unsigned int uiCoverKey;
    unsigned short usCoverEdgeIndexArray[2];
};

class CombatCoverUtilities {
public:
    // src: PC_PDB_2019 0x14100cb20
    static bool CheckCoverAngle(CombatCoverEdge const& arCoverEdge, NiPoint3 const& arAttackLocation,
                                NiPoint3 const& arThreatLocation, bool abUseEdge, unsigned int auiDirection,
                                float afAngleOffset);
};

bool CombatCoverUtilities::CheckCoverAngle(CombatCoverEdge const& arCoverEdge, NiPoint3 const& arAttackLocation,
                                           NiPoint3 const& arThreatLocation, bool abUseEdge, unsigned int auiDirection,
                                           float afAngleOffset)
{
    NiPoint3 threatVec;
    threatVec.x = arThreatLocation.x - arAttackLocation.x;
    threatVec.y = arThreatLocation.y - arAttackLocation.y;
    threatVec.z = arThreatLocation.z - arAttackLocation.z;

    const float fThreatAngle = threatVec.GetUnclampedZAngleFromVector();
    const float fEdgeAngle = arCoverEdge.Normal.GetUnclampedZAngleFromVector();
    float fDelta = GetAngleDelta(fThreatAngle, fEdgeAngle - DAT_145ad7490);

    bool bResult;
    if (abUseEdge) {
        if (auiDirection != 0) {
            fDelta = -fDelta;
        }
        const float fMinAngle = DAT_145ad7400 * DAT_143720468;
        const float fMaxAngle = DAT_145ad7400 * DAT_143720480;
        bResult = (fDelta >= afAngleOffset - fMinAngle) && !(fMaxAngle - afAngleOffset < fDelta);
    } else {
        const float fAngle = DAT_143720498 * DAT_145ad7400;
        bResult = (fDelta >= afAngleOffset - fAngle) && !(fAngle - afAngleOffset < fDelta);
    }
    return bResult;
}
}   // namespace f4m_14100cb20
