// src/f4staging/f4blk_1424b0000_4_f2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "BSTArray.h"

// @f4 0x1424b4a60
namespace f4m_1424b4a60 {
class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }

    bool operator==(const NiPoint3& point) const {
        return x == point.x && y == point.y && z == point.z;
    }
    bool operator!=(const NiPoint3& point) const { return !(*this == point); }

    float x, y, z;
};

struct BSNavmeshTriangle {
    uint16_t vertices[3];
    uint16_t edges[3];
    uint32_t flags;
    uint32_t edgeFlags;
    uint32_t coverFlags;
};

namespace BSNavMeshInternal {
struct FIEResult {
    enum Type { kNone, kIntersection = 3 };
    Type type;
    int edge;
    NiPoint3 point;
};
}

class BSNavmeshMath {
public:
    static bool Find2DIntersectionStable(const NiPoint3& a, const NiPoint3& b, const NiPoint3& start,
                                         const NiPoint3& end, NiPoint3* point);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    const T& operator[](size_t index) const { return static_cast<const T*>(data)[index]; }
};

class BSNavmesh {
public:
    void FindInterectingEdge2(BSNavMeshInternal::FIEResult& result, uint16_t triangleIndex, int ignoreEdge,
                               const NiPoint3& start, NiPoint3& end);

private:
    char meshBase[0x10];
    BSTArray<NiPoint3> vertices;
    BSTArray<BSNavmeshTriangle> triangles;
};

// src: PC_PDB_2019 0x1424b4a60
void BSNavmesh::FindInterectingEdge2(BSNavMeshInternal::FIEResult& result, uint16_t triangleIndex,
                                    int ignoreEdge, const NiPoint3& start, NiPoint3& end) {
    using BSNavMeshInternal::FIEResult;
    result.edge = -1;
    result.type = FIEResult::kNone;

    NiPoint3 points[3];
    for (int corner = 0; corner < 3; ++corner)
        points[corner] = vertices[triangles[triangleIndex].vertices[corner]];

    for (int edge = 0; edge < 3 && result.type == FIEResult::kNone; ++edge) {
        const int next = (edge + 1) % 3;
        if (edge != ignoreEdge && points[edge] != points[next] &&
            BSNavmeshMath::Find2DIntersectionStable(points[edge], points[next], start, end, &result.point)) {
            result.type = FIEResult::kIntersection;
            result.edge = edge;
        }
    }
}
}   // namespace f4m_1424b4a60

// @f4 0x1424b4c10
namespace f4m_1424b4c10 {
namespace Edge2994 {
struct NiPoint3 { float x,y,z; NiPoint3(){} NiPoint3& operator=(const NiPoint3& p){x=p.x;y=p.y;z=p.z;return *this;} };
struct NavMeshTriangle {unsigned short indices[3];short neighbors[3];unsigned traversalData[3];unsigned short GetIndex(int i){return indices[i];}};
struct Mesh {unsigned char base[0x10];NiPoint3* vertices;unsigned char arrayState[0x10];NavMeshTriangle* triangles;
NavMeshTriangle* GetTriangle(unsigned short i){return triangles+i;}
const NiPoint3& GetVertex(unsigned short i){return vertices[i];}
int FUN_1424b4c10(unsigned short,int,const NiPoint3*,const NiPoint3*);
};

int Mesh::FUN_1424b4c10(unsigned short ausTri, int aIgnoreEdge, const NiPoint3* aStartPoint,
                                    const NiPoint3* aEndPoint)
{
    NiPoint3 edgeVerts[3];
    NavMeshTriangle* ptri = GetTriangle(ausTri);
    edgeVerts[0] = GetVertex(ptri->GetIndex(0));
    edgeVerts[1] = GetVertex(ptri->GetIndex(1));
    edgeVerts[2] = GetVertex(ptri->GetIndex(2));
    for (int i = 0; i < 3; i++)
    {
        if (i == aIgnoreEdge)
            continue;
        int j = i + 1;
        if (j == 3)
            j = 0;
        float fa1 = (edgeVerts[i].x - aEndPoint->x) * (edgeVerts[j].y - aEndPoint->y) -
                    (edgeVerts[i].y - aEndPoint->y) * (edgeVerts[j].x - aEndPoint->x);
        float fa2 = (edgeVerts[i].x - aStartPoint->x) * (edgeVerts[j].y - aStartPoint->y) -
                    (edgeVerts[i].y - aStartPoint->y) * (edgeVerts[j].x - aStartPoint->x);
        float fa3 = (aStartPoint->x - edgeVerts[i].x) * (aEndPoint->y - edgeVerts[i].y) -
                    (aStartPoint->y - edgeVerts[i].y) * (aEndPoint->x - edgeVerts[i].x);
        float fa4 = (aStartPoint->x - edgeVerts[j].x) * (aEndPoint->y - edgeVerts[j].y) -
                    (aStartPoint->y - edgeVerts[j].y) * (aEndPoint->x - edgeVerts[j].x);
        if (fa1 * fa2 <= 0.0 && fa3 * fa4 <= 0.0)
        {
            if (fa1 == 0.0)
                continue;
            if (fa4 == 0.0)
                continue;
            return i;
        }
    }
    return -1;
}

}
}   // namespace f4m_1424b4c10
