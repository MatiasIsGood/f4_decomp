// src/f4staging/f4blk_140740000_1_f2_mnipoint3math-nipoint3ops-nipoint3.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray_inst.h"

// @f4 0x140741ab0
#pragma push_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace f4m_140741ab0 {
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS

extern const float DAT_142c48d60;
extern const float DAT_142c4b190;
extern float DAT_1438a65a8;

struct BSNavmeshTriangle
{
    unsigned short Vertices[3];
    unsigned short Triangles[3];
    float fHeight;
    unsigned int TriangleFlags;
    unsigned char ucTraversalFlags;
};

struct BSNavmeshVertex
{
    NiPoint3 Location;
};

class BSNavmesh
{
public:
    unsigned short AddTriangle(const BSNavmeshTriangle& tri);
    virtual void Unk_00();

    unsigned int uiRefCount;
    BSTArray<BSNavmeshVertex, BSTArrayHeapAllocator> Vertices;
};

class NavMesh
{
public:
    unsigned short AddNewTriangle(unsigned short ausVert1, unsigned short ausVert2, unsigned short ausVert3); // src: PC_PDB_2019 0x140741ab0

    unsigned char pad00[0x28];
    BSNavmesh navmesh;
};

unsigned short NavMesh::AddNewTriangle(unsigned short ausVert1, unsigned short ausVert2, unsigned short ausVert3)
{
    BSNavmeshTriangle tri;
    tri.Vertices[0] = 0xffff;
    tri.Vertices[1] = 0xffff;
    tri.Vertices[2] = 0xffff;
    tri.Triangles[0] = 0xffff;
    tri.Triangles[1] = 0xffff;
    tri.Triangles[2] = 0xffff;
    tri.fHeight = DAT_1438a65a8;
    tri.TriangleFlags = 0;
    tri.ucTraversalFlags = 0;

    NiPoint3 kEdge1 = static_cast<BSNavmeshVertex*>(navmesh.Vertices.data)[ausVert2].Location - static_cast<BSNavmeshVertex*>(navmesh.Vertices.data)[ausVert1].Location;
    NiPoint3 kEdge2 = static_cast<BSNavmeshVertex*>(navmesh.Vertices.data)[ausVert3].Location - static_cast<BSNavmeshVertex*>(navmesh.Vertices.data)[ausVert1].Location;
    NiPoint3 kNormal(kEdge1.y * kEdge2.z - kEdge1.z * kEdge2.y, kEdge1.z * kEdge2.x - kEdge1.x * kEdge2.z, kEdge1.x * (&kEdge2.y)[0] - kEdge1.y * kEdge2.x);
    float fLength = kNormal.Length();
    if (fLength > DAT_142c4b190 && (DAT_142c48d60 / fLength) * kNormal.z < 0.0f)
    {
        tri.Vertices[1] = ausVert3;
        tri.Vertices[2] = ausVert2;
    }
    else
    {
        tri.Vertices[1] = ausVert2;
        tri.Vertices[2] = ausVert3;
    }
    tri.Vertices[0] = ausVert1;
    return navmesh.AddTriangle(tri);
}
}   // namespace f4m_140741ab0
#pragma pop_macro("NIPOINT3MATH_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
