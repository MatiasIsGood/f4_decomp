// src/f4staging/f4blk_141830000_3_o2.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x1418335c0
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace f4m_1418335c0 {
#define g_vectorfConstants DAT_143828450
#define hkSse_floatThree DAT_142db9ea0
#define hkSse_floatHalf DAT_142db9eb0
#undef hkSse_floatHalf
#undef hkSse_floatThree
#undef g_vectorfConstants

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        hkBool::CompileTimeTrueType operator==(const hkTrait::TypeIsPod&) const;

        int m_a;
        int m_b;
        int m_c;
        int m_material;

        void set(int a, int b, int c, int material = -1)
        {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = material;
        }
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

class hkGeometryUtils
{
public:
    static void createCylinderGeometry(const hkVector4f& end, const hkVector4f& start, float radius,
                                       int radialSegments, int heightSegments, hkGeometry& geometry);
};

// src: PC_PDB_2019
void hkGeometryUtils::createCylinderGeometry(const hkVector4f& end, const hkVector4f& start, float radius,
                                             int radialSegments, int heightSegments, hkGeometry& geometry)
{
    {
        hkVector4f step;
        step.setSub(end, start);
        step.mul(hkSimdFloat32::fromFloat(1.0f / float(heightSegments)));

        hkQuaternionf radialRotation;
        hkVector4f radialOffset;
        hkVector4f offset;
        hkQuaternionf radialStep;
        {
            hkVector4f axis = step;
            axis.normalize<3>();
            hkVector4f basis;
            if (hkMath::fabs(axis(0)) > 0.5f) {
                basis.setConstant<HK_QUADREAL_0100>();
            } else if (hkMath::fabs(axis(1)) > 0.5f) {
                basis.setConstant<HK_QUADREAL_0010>();
            } else {
                basis.setConstant<HK_QUADREAL_1000>();
            }

            radialOffset.setCross(axis, basis);
            radialOffset.normalize<3>();
            radialOffset.mul(hkSimdFloat32::fromFloat(radius));

            radialStep.setAxisAngle(axis, 6.28318530717958647692f / float(radialSegments));
            radialRotation.setAxisAngle(axis, 0.0f);
        }

        *geometry.m_vertices.expandBy(1) = start;
        hkVector4f endCenter;
        endCenter.setAddMul(start, step, hkSimdFloat32::fromFloat(float(heightSegments)));
        *geometry.m_vertices.expandBy(1) = endCenter;

        for (int radial = 0; radial < radialSegments; ++radial) {
            offset.setRotatedDir(radialRotation, radialOffset);
            hkVector4f vertex;
            vertex.setAdd(offset, start);
            for (int height = 0; height < heightSegments; ++height) {
                *geometry.m_vertices.expandBy(1) = vertex;
                vertex.add(step);
            }
            *geometry.m_vertices.expandBy(1) = vertex;
            hkQuaternionf turned;
            turned.setMul(radialRotation, radialStep);
            radialRotation = turned;
        }
    }

    const int stride = heightSegments + 1;
    const int firstRim = 2;
    const int rimEnd = firstRim + stride * radialSegments;
    int a = firstRim;
    int b = firstRim + stride;
    int c = firstRim + 1;
    int d = firstRim + stride + 1;
    for (int radial = 0; radial < radialSegments; ++radial) {
        for (int height = 0; height < heightSegments; ++height) {
            geometry.m_triangles.expandBy(1)->set(a, b, c);
            geometry.m_triangles.expandBy(1)->set(c, b, d);
            ++a;
            ++b;
            ++c;
            ++d;
        }
        ++d;
        ++a;
        ++b;
        ++c;
        if (d >= rimEnd) {
            b += firstRim - rimEnd;
            d += firstRim - rimEnd;
        }
    }

    for (int cap = 0; cap < 2; ++cap) {
        int rim = firstRim + (cap ? heightSegments : 0);
        for (int radial = 0; radial < radialSegments; ++radial) {
            int next = rim + stride;
            if (next >= rimEnd) {
                next += firstRim - rimEnd;
            }
            if (cap) {
                geometry.m_triangles.expandBy(1)->set(cap, rim, next);
            } else {
                geometry.m_triangles.expandBy(1)->set(cap, next, rim);
            }
            rim = next;
        }
    }
}
}   // namespace f4m_1418335c0
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141833c70
namespace f4m_141833c70 {
struct hkGeometry : public hkReferencedObject {
    struct Triangle {
        int m_a;
        int m_b;
        int m_c;
        int m_material;

        __forceinline void set(int a, int b, int c, int m = -1) {
            m_a = a;
            m_b = b;
            m_c = c;
            m_material = m;
        }
    };

    hkArray<hkVector4f> m_vertices;
    hkArray<Triangle> m_triangles;
};

void createPlaneGeometry(const hkVector4f& normal, const hkVector4f& dir, const hkVector4f& center, const hkVector4f& halfExtents, hkGeometry& geomOut) {
    geomOut.m_vertices.setSize(5);
    geomOut.m_triangles.setSize(4);

    hkVector4f side;
    side.setCross(normal, dir);
    side.mul(halfExtents);

    hkVector4f fwd;
    fwd.setMul(halfExtents, dir);

    geomOut.m_vertices[0].setAdd(center, side);
    geomOut.m_vertices[0].add(fwd);
    geomOut.m_vertices[1].setAdd(center, side);
    geomOut.m_vertices[1].sub(fwd);
    geomOut.m_vertices[2].setSub(center, side);
    geomOut.m_vertices[2].setAdd(geomOut.m_vertices[2], fwd);
    geomOut.m_vertices[3].setSub(center, side);
    geomOut.m_vertices[3].sub(fwd);
    geomOut.m_vertices[4] = center;

    geomOut.m_triangles[0].set(2, 4, 3);
    geomOut.m_triangles[1].set(0, 4, 2);
    geomOut.m_triangles[2].set(1, 4, 0);
    geomOut.m_triangles[3].set(3, 4, 1);
}
}   // namespace f4m_141833c70

// @f4 0x141833ec0
namespace f4m_141833ec0 {
// Appending one geometry to another: the vertices are appended, then the triangles, with their vertex indices
// shifted past the vertices that were already there.

// The container heap allocator's static instance (hkContainerHeapAllocator::s_alloc) is not in the symbol map, so the
// arrays reach it through its placeholder. The allocator only decides where memory comes from; the arrays are the
// SDK's hkArray.
extern hkContainerHeapAllocator::Allocator DAT_14382a4d0;

struct ContainerHeap
{
    hkMemoryAllocator& get(const void*) { return DAT_14382a4d0; }
};

struct hkGeometry : public hkReferencedObject
{
    struct Triangle
    {
        int m_a;
        int m_b;
        int m_c;
        int m_material;
    };

    hkArray<hkVector4f, ContainerHeap> m_vertices;
    hkArray<Triangle, ContainerHeap> m_triangles;
};

class hkGeometryUtils
{
public:
    static void appendGeometry(const hkGeometry& input, hkGeometry& geomInOut);
};

// src: PC_PDB_2019 0x141833ec0
void hkGeometryUtils::appendGeometry(const hkGeometry& input, hkGeometry& geomInOut)
{
    const int vertexOffset = geomInOut.m_vertices.getSize();
    geomInOut.m_vertices.append(input.m_vertices.begin(), input.m_vertices.getSize());

    hkGeometry::Triangle* tris = geomInOut.m_triangles.expandBy(input.m_triangles.getSize());
    const int numTriangles = input.m_triangles.getSize();
    for (int i = 0; i < numTriangles; i++)
    {
        hkGeometry::Triangle& t = tris[i];
        t = input.m_triangles[i];
        t.m_a += vertexOffset;
        t.m_b += vertexOffset;
        t.m_c += vertexOffset;
    }
}
}   // namespace f4m_141833ec0

// @f4 0x141833fb0
namespace f4m_141833fb0 {
class Allocator;
extern uint8_t DAT_14382a4d0[];

class Allocator_141833fb0 {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

struct ValueBuffer_141833fb0 {
    void* data;             
    uint32_t unk08;         
    int32_t count;          
};

void FUN_141834030(void* obj, void* arg2, void* arg3, void* arg4, ValueBuffer_141833fb0* buffer, uint32_t value);

void* FUN_141833fb0(void* obj, void* arg2, void* arg3, void* arg4, uint32_t value)
{
    ValueBuffer_141833fb0 buffer;
    buffer.data = 0;
    buffer.unk08 = 0;
    buffer.count = static_cast<int32_t>(0x80000000u);

    FUN_141834030(obj, arg2, arg3, arg4, &buffer, value);

    int32_t count = buffer.count;
    buffer.unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator_141833fb0* allocator = reinterpret_cast<Allocator_141833fb0*>(reinterpret_cast<Allocator*>(DAT_14382a4d0));
        allocator->unk20(buffer.data, bytes);
    }
    return obj;
}
}   // namespace f4m_141833fb0
