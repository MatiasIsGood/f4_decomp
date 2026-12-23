// src/f4staging/f4blk_141950000_0_f5_mhkmaskalign-hkdisableimplicitsimdrealfloatconversion-hkdisablemathconstructors-hkmasktocmpfdat142de0cf0.cpp: Fallout 4 staging unit (functions of one address window and flag set, until the unit map moves them
// into their original files: standards Q8).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_MASKTOCMP_F DAT_142de0cf0
#include "f4_common.h"
#include "hkPlanarPrelude.h"

// @f4 0x141950ed0
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma push_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma push_macro("HK_MASKTOCMP_F")
namespace f4m_141950ed0 {
#define HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_OLD_VECTOR4_INTERFACE
#define HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION
#define HK_MASKTOCMP_F DAT_142de0cf0
#define HKMASKALIGN_SPECIAL_MEMBERS

struct hkStridedVertices
{
    const float* m_vertices;
    int m_numVertices;
    int m_striding;
};

class hkgpConvexHull : public hkReferencedObject
{
public:
    struct BuildConfig
    {
        BuildConfig();
        hkBool m_allowLowerDimensions;
        hkBool m_alwaysComputeProjectionPlane;
        float m_minCosAngle;
        hkBool m_setSourceIndices;
        hkBool m_buildIndices;
        hkBool m_buildMassProperties;
        hkBool m_sortInputs;
        hkBool m_internalInputs;
        hkBool m_checkForDegeneratedMassProperties;
        hkBool m_ensurePlaneEnclosing;
    };

    hkgpConvexHull();
    virtual ~hkgpConvexHull();

    int build(const hkStridedVertices& vertices, const BuildConfig& config);
    hkBool isPointInside(const hkVector4f& point, hkBool test, float tolerance) const;

    void* m_data;
    void* m_userData;
    void* m_userObject;
};

struct hkGeometryProcessing
{
    static void __cdecl normalizeAspectRatio(hkAabb& aabb);
};

class hkgpMesh
{
public:
    struct Vertex
    {
        Vertex* m_next;
        void* m_pad08;
        void* m_pad10;
        void* m_pad18;
        hkVector4f m_position;
    };

    int fetchPositions(hkArray<hkVector4f, hkContainerHeapAllocator>& positionsOut) const;
    hkAabb getBoundingBox() const;
    hkSimdFloat32 squaredDistanceToPoint(const hkVector4f& point, hkVector4f& normalOut, hkVector4fComparison& insideOut) const;
    void generateEmptySpaceSamples(int maxOctreeDepth, float scaling, hkArray<hkVector4f, hkContainerHeapAllocator>& samplesOut, bool negate) const;

    void* m_pad00;
    void* m_pad08;
    void* m_pad10;
    Vertex* m_vertices;
    void* m_pad20;
    void* m_pad28;
    void* m_pad30;
    void* m_pad38;
    const void* m_iconvexoverlap;
    void* m_trianglesTree;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_randSamples;
    hkArray<hkVector4f, hkContainerHeapAllocator> m_planes;
    hkArray<void*, hkContainerHeapAllocator> m_planeRoots;
    hkgpConvexHull* m_convexHull;
    bool m_hasErrors;
    bool m_hasPerVertexNormals;
    float m_epsMinEdgeSqLength;
    float m_epsMinTwiceTriangleArea;
};

// Defined in hkgpMesh.cpp so the compiler knows getBoundingBox does not alias stack locals
hkAabb hkgpMesh::getBoundingBox() const
{
    const Vertex* v = m_vertices;
    hkAabb bb;
    bb.m_min = v->m_position;
    bb.m_max = v->m_position;
    while (v)
    {
        bb.m_min.setMin(bb.m_min, v->m_position);
        bb.m_max.setMax(bb.m_max, v->m_position);
        v = v->m_next;
    }
    return bb;
}

// src: PC_PDB_2019 0x141950ed0
void hkgpMesh::generateEmptySpaceSamples(int maxOctreeDepth, float scaling, hkArray<hkVector4f, hkContainerHeapAllocator>& samplesOut, bool negate) const
{
    hkgpConvexHull ch;

    {
        hkArray<hkVector4f, hkContainerHeapAllocator> vertices;
        fetchPositions(vertices);

        hkStridedVertices sv;
        sv.m_vertices = reinterpret_cast<const float*>(vertices.begin());
        sv.m_numVertices = vertices.getSize();
        sv.m_striding = sizeof(hkVector4f);

        if (ch.build(sv, hkgpConvexHull::BuildConfig()) != 3)
            return;
    }

    hkArray<hkAabb, hkContainerHeapAllocator> stack;
    stack.pushBack(getBoundingBox());
    hkGeometryProcessing::normalizeAspectRatio(stack[0]);
    stack[0].m_min.setInt24W(0);

    do
    {
        hkAabb current = stack.back();
        stack.popBack();

        int depth = current.m_min.getInt24W();
        hkVector4f center;
        current.getCenter(center);

        hkSimdFloat32 radiusSq = center.distanceToSquared(current.m_max);

        hkVector4f normal;
        hkVector4fComparison inside;
        hkSimdFloat32 distanceSquared = squaredDistanceToPoint(center, normal, inside);
        if (negate)
            inside.setNot(inside);

        const hkSimdFloat32 d = distanceSquared;
        if (d > radiusSq)
        {
            if (inside.anyIsSet())
                continue;
            if (ch.isPointInside(center, false, 0.0f))
            {
                hkVector4f pt = center;
                hkSimdFloat32 simdScaling;
                simdScaling.setFromFloat(scaling);
                hkSimdFloat32 dist = d.sqrt<HK_ACC_23_BIT, HK_SQRT_SET_ZERO>();
                dist.mul(simdScaling);
                pt.setComponent<3>(dist);
                samplesOut.pushBack(pt);
            }
        }
        else
        {
            if (depth >= maxOctreeDepth)
                continue;

            for (int i = 0; i < 8; ++i)
            {
                hkAabb& child = stack.expandOne();
                hkVector4f corner;
                switch (i)
                {
                case 0: corner = current.m_min; break;
                case 1: corner.setSelect<hkVector4ComparisonMask::MASK_X>(current.m_max, current.m_min); break;
                case 2: corner.setSelect<hkVector4ComparisonMask::MASK_XY>(current.m_max, current.m_min); break;
                case 3: corner.setSelect<hkVector4ComparisonMask::MASK_Y>(current.m_max, current.m_min); break;
                case 4: corner.setSelect<hkVector4ComparisonMask::MASK_Z>(current.m_max, current.m_min); break;
                case 5: corner.setSelect<hkVector4ComparisonMask::MASK_XZ>(current.m_max, current.m_min); break;
                case 6: corner = current.m_max; break;
                case 7: corner.setSelect<hkVector4ComparisonMask::MASK_YZ>(current.m_max, current.m_min); break;
                default: current.getCenter(corner); break;
                }
                corner.setXYZ_0(corner);
                child.m_min.setMin(center, corner);
                child.m_max.setMax(center, corner);
                child.m_min.setInt24W(depth + 1);
            }
        }
    }
    while (!stack.isEmpty());
}
}   // namespace f4m_141950ed0
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_DISABLE_IMPLICIT_SIMDREAL_FLOAT_CONVERSION")
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")
#pragma pop_macro("HK_DISABLE_OLD_VECTOR4_INTERFACE")
#pragma pop_macro("HK_MASKTOCMP_F")
