// src/f4staging/f4blk_142550000_d_f2_mnipoint3copy-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "NiTransform.h"
#include "BSTArray.h"
#include <xmmintrin.h>

// @f4 0x14255d060
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_14255d060 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS

static inline void SetRow(NiPoint4 &row, float x, float y, float z, float w) {
    row.v.x = x;
    row.v.y = y;
    row.v.z = z;
    row.v.w = w;
}
static inline void CopyRow(NiPoint4 &dest, const NiPoint4 &src) {
    SetRow(dest, src.v.x, src.v.y, src.v.z, src.v.w);
}

struct BSNavmeshVertex : NiPoint3 {
    BSNavmeshVertex(const NiPoint3 &p) : NiPoint3(p) {}
};
struct BSNavmeshTriangle {
    unsigned short Vertices[3], Triangles[3];
    float fHeight;
    unsigned TriangleFlags;
    unsigned char ucTraversalFlags;
};
template <class T> struct NavArray : BSTArrayHeapAllocator, BSTArrayBase {
    T &operator[](unsigned i) { return static_cast<T *>(data)[i]; }
};
class BSNavmesh {
  public:
    char baseData[0x10];
    NavArray<BSNavmeshVertex> Vertices;
    NavArray<BSNavmeshTriangle> Triangles;
    unsigned short AddVertex(const BSNavmeshVertex &aVertex);
};
static inline __m128 AsVector(const NiPoint3A &p) { return _mm_load_ps(&p.x); }
struct __declspec(align(16)) Margin : NiPoint3A {
    Margin(float v) {
        x = v;
        y = v;
        z = v;
    }
};
class BSNavmeshObstacleData {
  public:
    char header[0x20];
    NiPoint3 position;
    char obstacleShape[0x70 - 0x2c];
    NiMatrix3 rotation;
    char localBounds[0x20];
    __declspec(align(16)) NiPoint3A boundMin, boundMax;
};
namespace BSNavmeshMath {
struct OrientedBoundingBox {
    OrientedBoundingBox() { transform.m_fScale = 1.0f; }
    NiTransform transform;
    NiPoint3 min, max;
    bool Contains2D(const NiPoint3 &arPoint) const;
};
}
static inline NiPoint3 PointFromVector(__m128 p) { return NiPoint3(p.m128_f32[0], p.m128_f32[1], p.m128_f32[2]); }

class BSNavmeshObstacleCutter {
    BSNavmeshObstacleData *spObstacle;
    struct Segment {
        NiPoint3 start, end;
        Segment(const NiPoint3 &a, const NiPoint3 &b) : start(a), end(b) {}
    };
    struct Plane;
    void SplitEdge(BSNavmesh &arNavmesh, unsigned short ausPrimaryTriIndex, int aiPrimarySplitEdgeIndex,
                   unsigned short ausCutVertIndex);
    bool ClipTriangle(BSNavmesh &arNavmesh, unsigned short ausTriIndex, const Plane &arPlane);
};

struct BSNavmeshObstacleCutter::Plane {
    NiPoint3 normal;
    float distance;
    float Distance(const NiPoint3 &p) const { return normal.Dot(p) - distance; }
    bool GetIntersection(const Segment &arSegment, NiPoint3 &arOutIntersection) const;
};

// src: PC_PDB_2019 0x14255d060
bool BSNavmeshObstacleCutter::ClipTriangle(BSNavmesh &arNavmesh, unsigned short ausTriIndex,
                                           const Plane &arPlane) {
    bool clipped = false;
    BSNavmeshMath::OrientedBoundingBox obb;
    const NiMatrix3 &rotation = spObstacle->rotation;
    CopyRow(obb.transform.m_Rotate.m_pEntry[0], rotation.m_pEntry[0]);
    CopyRow(obb.transform.m_Rotate.m_pEntry[1], rotation.m_pEntry[1]);
    CopyRow(obb.transform.m_Rotate.m_pEntry[2], rotation.m_pEntry[2]);
    obb.transform.m_Translate = spObstacle->position;
    obb.transform.m_fScale = 1.0f;
    obb.min = PointFromVector(_mm_sub_ps(AsVector(spObstacle->boundMin), AsVector(Margin(0.1f))));
    obb.max = PointFromVector(_mm_add_ps(AsVector(spObstacle->boundMax), AsVector(Margin(0.1f))));

    const BSNavmeshTriangle &tri = arNavmesh.Triangles[ausTriIndex];
    unsigned short first = tri.Vertices[0], second = tri.Vertices[1], third = tri.Vertices[2];
    NiPoint3 vertPos[3] = {arNavmesh.Vertices[first], arNavmesh.Vertices[second], arNavmesh.Vertices[third]};
    Segment edges[3] = {Segment(vertPos[0], vertPos[1]), Segment(vertPos[1], vertPos[2]),
                        Segment(vertPos[2], vertPos[0])};

    bool bisVertOnPlane[3];
    int behind = 0, on = 0;
    for (int i = 0; i < 3; ++i) {
        float d = arPlane.Distance(vertPos[i]);
        bisVertOnPlane[i] = d >= -7.5f && d <= 0.1f;
        if (d < 0.1f)
            ++behind;
        if (bisVertOnPlane[i])
            ++on;
    }

    if (behind != 3 && on != 2) {
        if (on == 3) {
            clipped = true;
        } else {
            for (int i = 0; i < 3 && !clipped; ++i) {
                if (bisVertOnPlane[i])
                    continue;
                int next = (i + 1) % 3;
                if (bisVertOnPlane[next])
                    continue;
                NiPoint3 intersection;
                if (arPlane.GetIntersection(edges[i], intersection) && obb.Contains2D(intersection) &&
                    (vertPos[i] - intersection).SqrXYLength() > 56.25f &&
                    (vertPos[next] - intersection).SqrXYLength() > 56.25f) {
                    unsigned short index = arNavmesh.AddVertex(BSNavmeshVertex(intersection));
                    if (index != first && index != second && index != third) {
                        SplitEdge(arNavmesh, ausTriIndex, i, index);
                        clipped = true;
                    }
                }
            }
        }
    }
    return clipped;
}
}   // namespace f4m_14255d060
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
