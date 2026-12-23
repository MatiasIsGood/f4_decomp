// src/f4staging/f4blk_1424b0000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include <float.h>
#include "BSTArray.h"

// @f4 0x1424b3120
namespace f4m_1424b3120 {
// The global owner of the queried object.  src: reasoned name
extern "C" void* DAT_1458ceb18;

// Queries the object for its identifier.  src: reasoned name
extern "C" unsigned short FUN_1424b2700(void* a1, void* a2, void* a3, void* aOut);

// Reports whether the object has a valid identifier.
// src: reasoned name
bool FUN_1424b3120(void* a1, void* a2)
{
    unsigned short local;
    unsigned short id = FUN_1424b2700(a1, a2, (char*)DAT_1458ceb18 + 8, &local);
    return id != 0xFFFF;
}
}   // namespace f4m_1424b3120

// @f4 0x1424b3150
namespace f4m_1424b3150 {
uint16_t FUN_1424b2700(void* a, void* b, void* c, void* out);

bool FUN_1424b3150(void* a, void* b, void* c)
{
    uint64_t out;
    return FUN_1424b2700(a, b, c, &out) != 0xffff;
}
}   // namespace f4m_1424b3150

// @f4 0x1424b3180
namespace f4m_1424b3180 {
extern unsigned __int64 DAT_1458ceb18;
void FUN_1424b31b0(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void FUN_1424b3180(unsigned __int64 auiArg0, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	FUN_1424b31b0(auiArg0, auiArg1, auiArg2, DAT_1458ceb18 + 8, auiArg3);
}
}   // namespace f4m_1424b3180

// @f4 0x1424b31b0
namespace f4m_1424b31b0 {
// src: PC_PDB_2019 0x1424b31b0

class NiPoint3 {
public:
	float x;
	float y;
	float z;

	NiPoint3() {}
	NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
	NiPoint3& operator=(const NiPoint3& o) { x = o.x; y = o.y; z = o.z; return *this; }
};

struct BSNavmeshTriangle {
	unsigned short Vertex0;
	unsigned short Vertex1;
	unsigned short Vertex2;
	unsigned short Triangle0;
	unsigned short Triangle1;
	unsigned short Triangle2;
	float fHeight;
	unsigned int TriangleFlags;
	unsigned char ucTraversalFlags;
};

struct NavVertexAllocator {
	NiPoint3* data;
	unsigned int capacity;
};

struct NavVertexArray : NavVertexAllocator {
	unsigned int size;
};

struct NavTriangleAllocator {
	BSNavmeshTriangle* data;
	unsigned int capacity;
};

struct NavTriangleArray : NavTriangleAllocator {
	unsigned int size;
};

class BSNavmesh;

class FindTriangleForLocationFilter {
public:
	virtual void Reserved00();
	virtual bool Accept(const NiPoint3& arLocation, const BSNavmesh& arNavmesh, unsigned short asTriangleIndex, const NiPoint3& arAdjusted);
};

class BSNavmeshMath {
public:
	static bool IsPointInsideTriangle(const NiPoint3& arP0, const NiPoint3& arP1, const NiPoint3& arP2,
	                                  const NiPoint3& arPoint, float& arfRetZDiff, float afEpsilon0, float afEpsilon1);
};

class BSNavmesh {
public:
	void* vtable;
	int refCount;
	NavVertexArray Vertices;
	NavTriangleArray Triangles;

	bool IsPointInsideTriangle(unsigned short asTriangleIndex, const NiPoint3& arLocation,
	                           FindTriangleForLocationFilter& arFilter, float& arfRetZDiff) const;
};

bool BSNavmesh::IsPointInsideTriangle(unsigned short asTriangleIndex, const NiPoint3& arLocation,
                                      FindTriangleForLocationFilter& arFilter, float& arfRetZDiff) const
{
	const BSNavmeshTriangle& kTriangle = Triangles.data[asTriangleIndex];
	unsigned short usV0 = kTriangle.Vertex0;
	unsigned short usV1 = kTriangle.Vertex1;
	unsigned short usV2 = kTriangle.Vertex2;
	NiPoint3 kP0 = Vertices.data[usV0];
	NiPoint3 kP1 = Vertices.data[usV1];
	NiPoint3 kP2 = Vertices.data[usV2];
	float fZDiff = FLT_MAX;
	bool bResult = false;
	if (BSNavmeshMath::IsPointInsideTriangle(kP0, kP1, kP2, arLocation, fZDiff, FLT_MAX, FLT_MAX)) {
		float fRetZDiff;
		if (fZDiff > kTriangle.fHeight) {
			fRetZDiff = fZDiff - kTriangle.fHeight;
		} else {
			fRetZDiff = 0.0f;
			if (!(fZDiff >= 0.0f)) {
				fRetZDiff = fZDiff;
			}
		}
		arfRetZDiff = fRetZDiff;
		NiPoint3 kAdjusted;
		kAdjusted.x = arLocation.x;
		kAdjusted.y = arLocation.y;
		kAdjusted.z = arLocation.z - fZDiff;
		bResult = arFilter.Accept(arLocation, *this, asTriangleIndex, kAdjusted);
	}
	return bResult;
}
}   // namespace f4m_1424b31b0

// @f4 0x1424b34d0
namespace f4m_1424b34d0 {
struct FindTriangleForLocationFilterCheckDeltaZ {
  virtual void Check();
  float x;
  float z;
};

void FUN_1424b3510(void *object, void *location,
                   FindTriangleForLocationFilterCheckDeltaZ *filter,
                   void *extra);

void FUN_1424b34d0(void *object, void *location, float x, float z,
                   void *extra) {
  FindTriangleForLocationFilterCheckDeltaZ filter;
  filter.x = x;
  filter.z = z;
  FUN_1424b3510(object, location, &filter, extra);
}
}   // namespace f4m_1424b34d0

// @f4 0x1424b3510
namespace f4m_1424b3510 {
// A point or direction in world space.
struct NiPoint3 {
    NiPoint3() {}
    NiPoint3(float x, float y, float z) : x(x), y(y), z(z) {}

    float x;
    float y;
    float z;
};

// One triangle of the mesh: the indices of its three corners.
struct MeshTriangle {
    uint16_t vertices[3];
    uint16_t unk06;
    uint32_t unk08;
    uint32_t unk0C;
    uint64_t unk10;
};

// A BSTArray of triangle indices on the heap allocator.
struct TriangleIndexArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// The spatial lookup that returns the triangles near a point.
struct TriangleGrid {
    void* unk00;
};

// A triangle mesh with a lookup grid.
struct TriangleMesh {
    void* unk00;
    void* unk08;
    NiPoint3* vertices;
    void* unk18;
    void* unk20;
    MeshTriangle* triangles;
    char unk30[0xD0 - 0x30];
    TriangleGrid grid;
};

// Decides whether a hit on a triangle is accepted.
class TriangleHitFilter {
public:
    virtual void Unk_00();
    virtual bool Accept(const NiPoint3* point, TriangleMesh* mesh, uint16_t triangle, NiPoint3* hitPoint);
};

void FUN_14250c420(TriangleGrid* grid, const NiPoint3* point, TriangleIndexArray** triangles);
bool FUN_1424c6560(const NiPoint3* corner0, const NiPoint3* corner1, const NiPoint3* corner2, const NiPoint3* point,
                   float* distance, float tolerance, float maxDistance);

bool FUN_1424b3510(TriangleMesh* mesh, const NiPoint3* point, TriangleHitFilter* filter, float* height)
{
    bool hit = false;
    TriangleIndexArray* triangles = 0;
    FUN_14250c420(&mesh->grid, point, &triangles);
    if (triangles) {
        float distance = 0.0f;
        uint32_t count = triangles->base.size;
        for (uint32_t i = 0; i < count && !hit; ++i) {
            uint16_t index = static_cast<uint16_t*>(triangles->allocator.data)[i];
            const MeshTriangle& triangle = mesh->triangles[index];
            const NiPoint3& vertex0 = mesh->vertices[triangle.vertices[0]];
            NiPoint3 corner0;
            corner0.x = vertex0.x;
            corner0.y = vertex0.y;
            corner0.z = vertex0.z;
            const NiPoint3& vertex1 = mesh->vertices[triangle.vertices[1]];
            NiPoint3 corner1;
            corner1.x = vertex1.x;
            corner1.y = vertex1.y;
            corner1.z = vertex1.z;
            const NiPoint3& vertex2 = mesh->vertices[triangle.vertices[2]];
            NiPoint3 corner2;
            corner2.x = vertex2.x;
            corner2.y = vertex2.y;
            corner2.z = vertex2.z;
            hit = FUN_1424c6560(&corner0, &corner1, &corner2, point, &distance, FLT_MAX, FLT_MAX);
            if (hit) {
                NiPoint3 hitPoint;
                hitPoint.x = point->x;
                hitPoint.y = point->y;
                hitPoint.z = point->z - distance;
                hit = filter->Accept(point, mesh, index, &hitPoint);
                if (hit)
                    *height = hitPoint.z;
            }
        }
    }
    return hit;
}
}   // namespace f4m_1424b3510
